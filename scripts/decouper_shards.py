#!/usr/bin/env python3
"""decouper_shards.py - decoupe un source Rose en K shards compilables.

Chaque shard contient TOUTES les fonctions (en-tetes identiques) mais un
sous-ensemble seulement garde son VRAI corps ; les autres recoivent un corps
neutre minimal (`retour <valeur neutre du type>`). Le code de niveau
superieur (globales, dispatch) est recopie tel quel dans chaque shard.

Le RIR d'une fonction ne depend que de sa signature et des signatures des
autres fonctions, pas des corps : les RIR des fonctions reelles se
reassemblent en un RIR complet identique au monolithique (verifie par
comparaison texte).

Usage :
  decouper_shards.py SOURCE.rose K SORTIE_DIR [--strategie equilibre|contigu|cyclique]
  decouper_shards.py SOURCE.rose 0 SORTIE_DIR    # tous en stubs (mesure du plancher)

Ecrit shard_0.rose .. shard_K-1.rose et manifeste.json dans SORTIE_DIR.
"""
import json
import os
import sys


# ── scan structurel (lexeur Rose : commentaires #, chaines " et ') ─────────
def _sauter_chaine(src, j, n):
    q = src[j]
    j += 1
    while j < n:
        if src[j] == '\\':
            j += 2
            continue
        if src[j] == q:
            return j + 1
        j += 1
    return n


def _sauter_commentaire(src, j, n):
    k = src.find('\n', j)
    return n if k < 0 else k


def scanner(src):
    """Rend [(nom, debut_octet, fin_octet)] des `fn` de premier niveau."""
    n = len(src)
    fns = []
    j = 0
    while j < n:
        c = src[j]
        if c == '\n':
            j += 1
            continue
        if c == '#':
            prev = src[j - 1] if j > 0 else '\n'
            if j == 0 or prev in ' \t\n':
                j = _sauter_commentaire(src, j, n)
                continue
        if c in '"\'':
            j = _sauter_chaine(src, j, n)
            continue
        if c == '{':
            depth = 1
            j += 1
            while j < n and depth > 0:
                d = src[j]
                if d == '#':
                    prev = src[j - 1] if j > 0 else '\n'
                    if j == 0 or prev in ' \t\n':
                        j = _sauter_commentaire(src, j, n)
                        continue
                if d in '"\'':
                    j = _sauter_chaine(src, j, n)
                    continue
                if d == '{':
                    depth += 1
                elif d == '}':
                    depth -= 1
                j += 1
            continue
        mot = j == 0 or not (src[j - 1].isalnum() or src[j - 1] in '_$')
        if mot and (src.startswith('fn ', j) or src.startswith('fn\t', j)):
            k = j + 2
            while k < n and src[k] in ' \t':
                k += 1
            m = k
            while m < n and (src[m].isalnum() or src[m] in '_$'):
                m += 1
            nom = src[k:m]
            q = m
            while q < n and src[q] != '{':
                if src[q] == '#':
                    prev = src[q - 1] if q > 0 else '\n'
                    if q == 0 or prev in ' \t\n':
                        q = _sauter_commentaire(src, q, n)
                        continue
                if src[q] in '"\'':
                    q = _sauter_chaine(src, q, n)
                    continue
                q += 1
            depth = 1
            r = q + 1
            while r < n and depth > 0:
                d = src[r]
                if d == '#':
                    prev = src[r - 1] if r > 0 else '\n'
                    if r == 0 or prev in ' \t\n':
                        r = _sauter_commentaire(src, r, n)
                        continue
                if d in '"\'':
                    r = _sauter_chaine(src, r, n)
                    continue
                if d == '{':
                    depth += 1
                elif d == '}':
                    depth -= 1
                r += 1
            fns.append((nom, j, r))
            j = r
            continue
        j += 1
    return fns


# ── stubs ──────────────────────────────────────────────────────────────────
def valeur_neutre(typ):
    """Valeur neutre (valide au type) d'un type Rose, ou None si inconnu."""
    typ = typ.strip()
    if typ == 'entier':
        return '0'
    if typ == 'flottant':
        return '0.0'
    if typ == 'booleen':
        return 'faux'
    if typ == 'chaine':
        return '""'
    if typ == 'table':
        return 'table()'
    if typ.startswith('liste<') and typ.endswith('>'):
        v = valeur_neutre(typ[6:-1])
        return None if v is None else '[' + v + ']'
    return None


def noms_params(entete):
    p = entete.find('(')
    if p < 0:
        return []
    prof = 0
    fin = -1
    for i in range(p, len(entete)):
        if entete[i] == '(':
            prof += 1
        elif entete[i] == ')':
            prof -= 1
            if prof == 0:
                fin = i
                break
    if fin < 0:
        return []
    morceaux = []
    prof = 0
    cur = ''
    for c in entete[p + 1:fin]:
        if c in '(<[':
            prof += 1
        elif c in ')>]':
            prof -= 1
        if c == ',' and prof == 0:
            morceaux.append(cur)
            cur = ''
        else:
            cur += c
    if cur.strip():
        morceaux.append(cur)
    noms = []
    for m in morceaux:
        nom = m.split(':')[0].strip().lstrip('$')
        if nom:
            noms.append(nom)
    return noms


def corps_neutre(entete, nom):
    """Corps minimal valide pour une signature `fn nom(...) -> type {`."""
    p = entete.rfind('->')
    if p < 0:
        return ''
    typ = ' '.join(entete[p + 2:].replace('{', ' ').split())
    if typ == 'vide':
        return ''
    v = valeur_neutre(typ)
    if v is not None:
        return 'retour ' + v
    # type inconnu : retourne une valeur neutre selon le type le plus probable
    # (pas d'auto-appel qui créerait une référence circulaire ou vers une fonction absente)
    if 'chaine' in typ or 'liste<chaine>' in typ:
        return 'retour ""'
    if 'entier' in typ or 'flottant' in typ or 'rationnel' in typ:
        return 'retour 0'
    if 'booleen' in typ:
        return 'retour faux'
    if 'table' in typ:
        return 'retour table()'
    if 'liste<' in typ:
        return 'retour []'
    # dernier recours : chaîne vide
    return 'retour ""'


# ── decoupage ──────────────────────────────────────────────────────────────
def preparer(src, K, strategie='equilibre'):
    """Rend [(texte_shard, [noms des fonctions reelles])] pour K shards."""
    fns = scanner(src)
    tailles = []
    for idx, (nom, a, b) in enumerate(fns):
        tailles.append((b - a, idx))
    if K == 0:  # mode mesure : tout en stubs, aucun vrai corps
        affect = [-1] * len(fns)
        K = 1
    elif strategie == 'contigu':
        affect = [min(idx * K // len(fns), K - 1) for idx in range(len(fns))]
    elif strategie == 'cyclique':
        affect = [idx % K for idx in range(len(fns))]
    else:  # equilibre : plus gros d'abord sur le shard le moins charge
        charge = [0] * K
        affect = [0] * len(fns)
        for taille, idx in sorted(tailles, reverse=True):
            s = min(range(K), key=lambda x: charge[x])
            affect[idx] = s
            charge[s] += taille
    morceaux = []
    pos = 0
    for idx, (nom, a, b) in enumerate(fns):
        if a > pos:
            morceaux.append(('fixe', src[pos:a]))
        morceaux.append(('fn', idx))
        pos = b
    if pos < len(src):
        morceaux.append(('fixe', src[pos:]))
    shards = []
    for s in range(K):
        out = []
        noms = []
        for kind, val in morceaux:
            if kind == 'fixe':
                out.append(val)
            else:
                nom, a, b = fns[val]
                texte = src[a:b]
                if affect[val] == s:
                    out.append(texte)
                    noms.append(nom)
                else:
                    q = texte.index('{')
                    entete = texte[:q + 1]
                    corps = corps_neutre(entete, nom)
                    out.append(entete + (' ' + corps + ' ' if corps else '') + '}')
        shards.append((''.join(out), noms))
    return shards


def main():
    source, K, sortie = sys.argv[1], int(sys.argv[2]), sys.argv[3]
    strategie = 'equilibre'
    if '--strategie' in sys.argv:
        strategie = sys.argv[sys.argv.index('--strategie') + 1]
    os.makedirs(sortie, exist_ok=True)
    src = open(source, encoding='utf-8').read()
    shards = preparer(src, K, strategie)
    manifeste = {'source': source, 'K': K, 'strategie': strategie, 'shards': []}
    for s, (texte, noms) in enumerate(shards):
        chemin = os.path.join(sortie, f'shard_{s}.rose')
        with open(chemin, 'w', encoding='utf-8') as f:
            f.write(texte)
        manifeste['shards'].append({'fichier': chemin, 'fonctions': noms,
                                    'octets': len(texte.encode())})
    with open(os.path.join(sortie, 'manifeste.json'), 'w', encoding='utf-8') as f:
        json.dump(manifeste, f, ensure_ascii=False, indent=1)
    print(f"{len(shards)} shards dans {sortie}")


if __name__ == '__main__':
    main()

#!/usr/bin/env python3
"""Génère `exemples/asciiverse_rapide.rose` depuis `asciiverse_vite.rose`.

Optimisation mesurée : dans le moteur Rose 0.1.73, une table à clé ENTIÈRE
coûte ~7,2 us à l'écriture et ~2,3 us à la lecture, contre ~0,53 us / ~0,46 us
avec une clé CHAÎNE (micro-bench `bench_ops3/4`). Toutes les tables du
framebuffer utilisent des clés entières : on les convertit en clés chaîne.
Le rendu est identique (les clés ne servent qu'à l'adressage).

  python3 scripts/gen_noyau_rapide.py
  ROSE_SANS_JIT=1 ./rose/rose exemples/asciiverse_rapide.rose --frames 240 --mode 16 --no-auto
"""
import os
import re
import sys

RACINE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(RACINE, 'exemples/asciiverse_vite.rose')
DST = os.path.join(RACINE, 'exemples/asciiverse_rapide.rose')
if '--src' in sys.argv:
    SRC = sys.argv[sys.argv.index('--src') + 1]
if '--dst' in sys.argv:
    DST = sys.argv[sys.argv.index('--dst') + 1]
# Tables dont les clés sont des entiers (framebuffer + caches).
NOMS = {
    'ch', 'co', 'zb', 'vig', 'bz', 'bits', 'bcol', 'bzc',
    'pch', 'pco', 'gr', 'gg', 'gb', 'bright', 'cache', 'STARST', 'stars',
}
if '--exclude' in sys.argv:  # noms devenus des listes typées (ex. vig en v7)
    NOMS -= set(sys.argv[sys.argv.index('--exclude') + 1].split(','))


def cible(expr):
    """Vrai si l'expression désigne une table à clé entière."""
    e = expr.strip()
    if re.fullmatch(r'\$[A-Za-z_][A-Za-z0-9_]*', e):
        return e[1:] in NOMS
    if re.fullmatch(r'[A-Za-z_][A-Za-z0-9_]*', e):  # paramètre sans $
        return e in NOMS
    m = re.fullmatch(r'e\["([A-Za-z_]+)"\]', e)
    return bool(m and m.group(1) in NOMS)


def fermer(texte, i, ouverture='(', fermeture=')'):
    """Index du caractère fermant correspondant à texte[i] == ouverture."""
    prof = 0
    while i < len(texte):
        c = texte[i]
        if c == ouverture:
            prof += 1
        elif c == fermeture:
            prof -= 1
            if prof == 0:
                return i
        i += 1
    return -1


def decouper(texte):
    """Découpe le contenu d'un appel en arguments de premier niveau."""
    args = []
    debut = 0
    prof = 0
    for i, c in enumerate(texte):
        if c in '([':
            prof += 1
        elif c in ')]':
            prof -= 1
        elif c == ',' and prof == 0:
            args.append(texte[debut:i])
            debut = i + 1
    args.append(texte[debut:])
    return args


def cle_chaine(expr):
    e = expr.strip()
    if re.fullmatch(r'"[^"]*"', e) or e.startswith('chaine('):
        return expr
    return 'chaine(' + e + ')'


def transformer(texte):
    # 1. inserer(table, cle, valeur) -> inserer(table, chaine(cle), valeur)
    pos = 0
    while True:
        debut = texte.find('inserer(', pos)
        if debut < 0:
            break
        o = debut + len('inserer')  # index du '('
        f = fermer(texte, o)
        if f < 0:
            break
        args = decouper(texte[o + 1:f])
        if len(args) >= 2 and cible(args[0]):
            args[1] = cle_chaine(args[1])
            texte = texte[:o + 1] + ','.join(args) + texte[f:]
            f = o + 1 + len(','.join(args))
        pos = f + 1

    # 2. cle_existe(table, cle)
    pos = 0
    while True:
        debut = texte.find('cle_existe(', pos)
        if debut < 0:
            break
        o = debut + len('cle_existe')
        f = fermer(texte, o)
        if f < 0:
            break
        args = decouper(texte[o + 1:f])
        if len(args) >= 2 and cible(args[0]):
            args[1] = cle_chaine(args[1])
            texte = texte[:o + 1] + ','.join(args) + texte[f:]
            f = o + 1 + len(','.join(args))
        pos = f + 1

    # 3. table[cle] -> table[chaine(cle)]
    for nom in sorted(NOMS, key=len, reverse=True):
        motifs = [re.compile(r'\$' + nom + r'\['),
                  re.compile(r'e\["' + nom + r'"\]\[')]
        if nom in {'stars'}:  # paramètre sans $ dans av_starfield
            motifs.append(re.compile(r'(?<![\w$])' + nom + r'\['))
        for motif in motifs:
            pos = 0
            while True:
                m = motif.search(texte, pos)
                if not m:
                    break
                o = m.end() - 1  # index du '[' de l'accès
                f = fermer(texte, o, '[', ']')
                if f < 0:
                    break
                cle = cle_chaine(texte[o + 1:f])
                texte = texte[:o + 1] + cle + texte[f:]
                pos = o + 1 + len(cle) + 1
    return texte


def main():
    texte = open(SRC, encoding='utf-8').read()
    sortie = transformer(texte)
    with open(DST, 'w', encoding='utf-8') as f:
        f.write(sortie)
    print('noyau rapide généré :', DST, os.path.getsize(DST), 'octets')


if __name__ == '__main__':
    main()

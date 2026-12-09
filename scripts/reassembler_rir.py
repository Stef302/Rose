#!/usr/bin/env python3
"""reassembler_rir.py - reassemble les RIR de shards en un RIR complet.

Chaque shard produit un RIR contenant TOUTES les fonctions (les non-possédées
en version stub). Le RIR complet se reconstitue en prenant, pour chaque
fonction, le bloc du shard qui la possède (manifeste.json), dans l'ordre du
shard 0 (tous les shards suivent l'ordre du source).

Usage :
  reassembler_rir.py SORTIE.rir MANIFESTE.json SHARD0.rir [SHARD1.rir ...]
  reassembler_rir.py SORTIE.rir MANIFESTE.json SHARD0.rir ... --verifier REF.rir

--verifier compare bloc a bloc avec un RIR de reference (monolithique) et
sort en code 1 au moindre ecart : c'est le garde-fou du build.
"""
import json
import sys


def lire_blocs(chemin):
    """Rend (ordre, blocs) : ordre = liste des noms, blocs = nom -> texte."""
    ordre = []
    blocs = {}
    courant = None
    morceaux = []
    with open(chemin, encoding='utf-8', errors='replace') as f:
        for ligne in f:
            if ligne.startswith('fonction '):
                if courant is not None:
                    blocs[courant] = ''.join(morceaux)
                courant = ligne[len('fonction '):].strip()
                ordre.append(courant)
                morceaux = [ligne]
            elif courant is not None:
                morceaux.append(ligne)
    if courant is not None:
        blocs[courant] = ''.join(morceaux)
    return ordre, blocs


def main():
    args = [a for a in sys.argv[1:]]
    reference = None
    if '--verifier' in args:
        i = args.index('--verifier')
        reference = args[i + 1]
        del args[i:i + 2]
    sortie, manifeste, shards = args[0], args[1], args[2:]
    m = json.load(open(manifeste, encoding='utf-8'))
    proprietaire = {}
    for i, s in enumerate(m['shards']):
        for nom in s['fonctions']:
            proprietaire[nom] = i
    ordre0, blocs0 = lire_blocs(shards[0])
    shards_blocs = [blocs0]
    for s in shards[1:]:
        shards_blocs.append(lire_blocs(s)[1])
    lignes = ['rir\n']
    manquants = []
    for nom in ordre0:
        if nom == '$principal':
            idx = 0
        else:
            idx = proprietaire.get(nom, 0)
        b = shards_blocs[idx].get(nom)
        if b is None:
            manquants.append(nom)
            b = blocs0.get(nom, '')
        lignes.append(b)
    if manquants:
        print('MANQUANTS %d : %s' % (len(manquants), manquants[:5]), file=sys.stderr)
        return 2
    assemble = ''.join(lignes)
    open(sortie, 'w', encoding='utf-8').write(assemble)
    print('assemblé : %d fonctions, %d octets' % (len(ordre0), len(assemble)))
    if reference:
        ordre_ref, blocs_ref = lire_blocs(reference)
        if ordre_ref != ordre0:
            diff = [n for n in ordre_ref if n not in blocs0][:5]
            print('ORDRE/ENSEMBLE DIFFERENT (absents: %s)' % diff, file=sys.stderr)
            return 1
        mauvais = []
        for n in ordre_ref:
            pb = propre(n, proprietaire, shards_blocs)
            if n not in pb or blocs_ref[n] != pb[n]:
                mauvais.append(n)
        if mauvais:
            print('DIVERGENTS %d : %s' % (len(mauvais), mauvais[:5]), file=sys.stderr)
            return 1
        print('ÉGAL au RIR de référence : %d/%d blocs identiques' % (len(ordre_ref), len(ordre_ref)))
    return 0


def propre(nom, proprietaire, shards_blocs):
    idx = 0 if nom == '$principal' else proprietaire.get(nom, 0)
    return shards_blocs[idx]


if __name__ == '__main__':
    sys.exit(main())

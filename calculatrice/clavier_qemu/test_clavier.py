#!/usr/bin/env python3
# test_clavier.py -- rejoue CHAQUE evenement de eadk.h dans l'editeur de
# Rose Studio (ui6.c) sous qemu et verifie l'effet attendu, touche par touche.
#
# Le banc (clavier.elf) est l'UI REELLE liee a une EADK simulee qui lit les
# evenements sur stdin et capture les appels d'ecran (R/S/E).
#
# Usage : ./build_clavier.sh && python3 test_clavier.py [-v]
import os
import re
import struct
import subprocess
import sys

EADK_H = os.environ.get('EADK_H', '/tmp/opencode/nwa/epsilon/epsilon/eadk/include/eadk/eadk.h')
ELF = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'clavier.elf')
QUIT = 65532
OK, UP, DOWN, LEFT, RIGHT, BACK, EXE, TOOLBOX, BS = 4, 1, 2, 0, 3, 5, 52, 16, 17

# ---------------------------------------------------------------- eadk.h ---
def evenements_eadk():
    src = open(EADK_H, encoding='utf-8').read()
    bloc = src[src.index('typedef uint16_t eadk_event_t;'):]
    bloc = bloc[:bloc.index('};')]
    noms = {}
    for nom, val in re.findall(r'eadk_event_(\w+)\s*=\s*(\d+)', bloc):
        noms[nom] = int(val)
    return noms

NOM = evenements_eadk()
CODE = {v: k for k, v in NOM.items()}

# ------------------------------------------------------------- le banc ---
def executer(evts):
    data = b''.join(struct.pack('<H', e & 0xFFFF) for e in evts)
    r = subprocess.run(['qemu-arm-static', ELF], input=data,
                       capture_output=True, timeout=120)
    return r.stdout.decode('utf-8', 'replace').splitlines()

def trames(lignes):
    out = []
    for l in lignes:
        if l.startswith('R 0 0 320 240'):
            out.append([])
        if out and (l.startswith('R ') or l.startswith('S ')):
            out[-1].append(l)
    return out

def texte_ligne(trame, n):
    y = 20 + (n - 1) * 15
    morceaux = []
    for l in trame:
        if l.startswith('S '):
            c = l.split(' ', 6)
            if len(c) == 7 and int(c[2]) == y:
                morceaux.append((int(c[1]), c[6]))
    morceaux.sort()
    return ''.join(t for _, t in morceaux)

def selection_ligne(trame, n):
    y = 20 + (n - 1) * 15
    morceaux = []
    for l in trame:
        if l.startswith('S '):
            c = l.split(' ', 6)
            if len(c) == 7 and int(c[2]) == y and int(c[5]) == 2016:
                morceaux.append((int(c[1]), c[6]))
    morceaux.sort()
    return ''.join(t for _, t in morceaux)

def curseur_ligne(trame, n):
    y = 20 + (n - 1) * 15
    x = None
    for l in trame:
        if l.startswith('R '):
            _, a, b, w, h, c = l.split()
            if int(b) == y and int(h) == 13:
                x = (int(a), int(w))
    return x

def entete(trame):
    # tout l'en-tete (y = 1), gauche et droite, dans l'ordre de lecture
    morceaux = []
    for l in trame:
        if l.startswith('S '):
            c = l.split(' ', 6)
            if len(c) == 7 and int(c[2]) == 1:
                morceaux.append((int(c[1]), c[6]))
    morceaux.sort()
    return ''.join(t for _, t in morceaux)

def resultats(trame):
    out = []
    for l in trame:
        if l.startswith('S '):
            c = l.split(' ', 6)
            if len(c) == 7 and 127 <= int(c[2]) <= 225 and c[6].startswith('= '):
                out.append(c[6])
    return out

# ------------------------------------------------------------- scenarios ---
# (code, nom lisible, preparation, [verifications])
# verification = (genre, argument, attendu)
L = lambda c: c  # lisibilite
TESTS = []

def t(code, nom, prep, checks, post=()):
    TESTS.append((code, nom, list(prep), checks, list(post)))

def texte(n, attendu):
    return ('texte', n, attendu)

def sel(n, attendu):
    return ('sel', n, attendu)

def curseur(n, x, w=2):
    return ('curseur', n, (x, w))

def titre(attendu):
    return ('entete', None, attendu)

def res(attendu):
    return ('res', None, attendu)

def identique():
    return ('identique', None, None)

def redessine():
    return ('redessine', None, None)

# caracteres simples : (evenement, texte attendu)
CARS = [
    ('zero', '0'), ('one', '1'), ('two', '2'), ('three', '3'), ('four', '4'),
    ('five', '5'), ('six', '6'), ('seven', '7'), ('eight', '8'), ('nine', '9'),
    ('plus', '+'), ('minus', '-'), ('multiplication', '*'), ('division', '/'),
    ('power', '^'), ('left_parenthesis', '('), ('right_parenthesis', ')'),
    ('comma', ','), ('dot', '.'), ('equal', '='), ('sto', '='),
    ('lower', '<'), ('greater', '>'), ('percent', '%'),
    ('exclamation', '!'), ('underscore', '_'), ('colon', ':'),
    ('semicolon', ';'), ('double_quotes', '"'), ('space', ' '),
    ('question', '?'), ('left_bracket', '['), ('right_bracket', ']'),
    ('left_brace', '{'), ('right_brace', '}'),
    ('pi', '\u03c0'), ('sqrt', '\u221a'), ('square', '\u00b2'),
    ('imaginary', 'i'), ('ee', '×10^'), ('xnt', 'x'), ('var', '$'), ('ans', 'ans'),
    ('exp', 'e^'), ('ln', 'ln('), ('log', 'log('),
    ('sine', 'sin('), ('cosine', 'cos('), ('tangent', 'tan('),
    ('arcsine', 'asin('), ('arccosine', 'acos('), ('arctangent', 'atan('),
]
for nom, attendu in CARS:
    t(NOM[nom], nom, [], [texte(1, attendu)])

# lettres minuscules et majuscules : le nom de l'evenement porte la lettre
for nom, code in sorted(NOM.items()):
    if nom.startswith('lower_') and len(nom) == 7:
        t(code, nom, [], [texte(1, nom[-1])])
    if nom.startswith('upper_') and len(nom) == 7:
        t(code, nom, [], [texte(1, nom[-1].upper())])

a, b, z = NOM['lower_a'], NOM['lower_b'], NOM['lower_z']

# --- touches d'action
t(LEFT, 'left', [a, b], [curseur(1, 11)])
t(RIGHT, 'right', [a, b, LEFT, LEFT], [curseur(1, 11)])
t(UP, 'up', [a, OK, b], [curseur(1, 11)])
t(DOWN, 'down', [a, OK, b, UP], [curseur(2, 11)])
t(OK, 'ok', [a], [titre('ligne 2')])
t(BACK, 'back', [a], [titre('ROSE STUDIO')])
t(NOM['shift'], 'shift', [], [identique()])
t(NOM['alpha'], 'alpha', [], [identique()])
t(NOM['alpha_lock'], 'alpha_lock', [], [identique()])
t(TOOLBOX, 'toolbox', [], [titre('SYMBOLES')])
t(BS, 'backspace', [a], [texte(1, '')])
t(EXE, 'exe', [NOM['greater'], NOM['greater'], NOM['one'], NOM['plus'], NOM['two']], [res('= 3')])
t(NOM['shift_left'], 'shift_left', [a, b], [sel(1, 'b')])
t(NOM['shift_right'], 'shift_right', [a, b, LEFT, LEFT], [sel(1, 'a')])
# MAJ+HAUT puis une lettre : la selection multi-lignes est remplacee
t(NOM['shift_up'], 'shift_up', [a, OK, b, NOM['lower_c']], [sel(2, 'bc')])
t(NOM['shift_down'], 'shift_down', [a, b, OK, NOM['lower_c'], UP, UP, LEFT], [texte(1, 'zc'), titre('ligne 1')], [z])
t(NOM['cut'], 'cut', [a, b, NOM['shift_left']], [texte(1, 'a')])
t(NOM['copy'], 'copy', [a, b, NOM['shift_left']], [texte(1, 'abb')], [RIGHT, NOM['paste']])
t(NOM['paste'], 'paste', [a, NOM['copy']], [texte(1, 'aa')])
t(NOM['cut'], 'cut_multiligne', [a, OK, b, UP, LEFT, NOM['shift_down']],
  [texte(1, 'a'), texte(2, 'b')], [NOM['paste']])
t(NOM['clear'], 'clear', [a, b], [texte(1, '')])
t(8, 'on_off', [], [redessine()])
t(NOM['space'], 'espace insere', [], [texte(1, ' ')])
t(223, 'idle', [], [curseur(1, 4, 7)])   # clignotement : curseur eteint (7 px)

# ------------------------------------------------------------- execution ---
BASELINE_EVTS = [OK, QUIT]

def executer_baseline():
    return trames(executer(BASELINE_EVTS))

def verifier(code, checks, trame, nb_trames, nb_base, base):
    for genre, arg, attendu in checks:
        if genre == 'texte':
            got = texte_ligne(trame, arg)
            if got != attendu:
                return 'ligne %d = %r, attendu %r' % (arg, got, attendu)
        elif genre == 'sel':
            got = selection_ligne(trame, arg)
            if got != attendu:
                return 'selection ligne %d = %r, attendu %r' % (arg, got, attendu)
        elif genre == 'curseur':
            got = curseur_ligne(trame, arg)
            if got != attendu:
                return 'curseur ligne %d = %r, attendu %r' % (arg, got, attendu)
        elif genre == 'entete':
            got = entete(trame)
            if attendu not in got:
                return 'entete = %r, attendu (contient) %r' % (got, attendu)
        elif genre == 'res':
            got = resultats(trame)
            if attendu not in got:
                return 'resultats %r, attendu %r' % (got, attendu)
        elif genre == 'identique':
            if trame != base:
                return 'ecran final different du repos'
        elif genre == 'redessine':
            if nb_trames <= nb_base:
                return 'aucun nouvel ecran (pas de repeint)'
    return None

def main():
    verbeux = '-v' in sys.argv
    base_trames = executer_baseline()
    base = base_trames[-1]
    nb_base = len(base_trames)
    vus = set()
    echecs = []
    for code, nom, prep, checks, post in TESTS:
        vus.add(code)
        evts = [OK] + prep + [code] + post + [QUIT]
        sortie = executer(evts)
        tr = trames(sortie)
        erreur = verifier(code, checks, tr[-1] if tr else [], len(tr), nb_base, base)
        if erreur:
            echecs.append((nom, code, erreur))
            print('ECHEC %-22s (%3d) : %s' % (nom, code, erreur))
        elif verbeux:
            print('ok    %-22s (%3d)' % (nom, code))
    # completude : chaque evenement de eadk.h doit avoir un test
    manquants = sorted(set(NOM.values()) - vus)
    print('\n%d touches testees, %d echec(s)' % (len(TESTS), len(echecs)))
    if manquants:
        print('evenements eadk.h SANS test : %r' % [(m, CODE.get(m)) for m in manquants])
    return 1 if echecs or manquants else 0

if __name__ == '__main__':
    sys.exit(main())

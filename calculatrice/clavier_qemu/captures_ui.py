#!/usr/bin/env python3
# captures_ui.py -- 4 captures de l'UI Rose Studio, avant/apres le portage HAL.
#
# "Avant" = ui6.c du commit de reference (celui qui precede l'introduction de
# hal.rose), lie aux objets preconstruits /tmp/opencode/studio_final.
# "Apres" = ui6.c du depot, porte sur la HAL, lie a clavier.elf (build_clavier.sh).
#
# Chaque scenario est une suite d'evenements EADK envoyee au banc clavier ;
# la capture est la SORTIE BRUTE complete du banc (lignes R/S/E), c.-a-d. la
# suite exacte des appels d'ecran. Avant et apres doivent etre identiques.
#
# Usage : ./build_clavier.sh && python3 captures_ui.py
import os
import subprocess
import sys

ICI = os.path.dirname(os.path.abspath(__file__))
R = os.path.abspath(os.path.join(ICI, '..', '..'))
S = '/tmp/opencode/studio_final'
CRT = '/tmp/opencode/phase2/crt_cap.o'
EADK = '/tmp/opencode/nwa/epsilon/epsilon/eadk/include/eadk'
# reference = commit qui precede l'INTRODUCTION de hal.rose (premier commit
# qui l'a touche) : stable meme quand d'autres commits HAL arrivent.
_PREMIER = subprocess.run(['git', '-C', R, 'log', '--reverse', '--format=%H', '--',
                           'calculatrice/hal.rose'],
                          capture_output=True, text=True).stdout.split()[0]
BASE = subprocess.run(['git', '-C', R, 'rev-parse', _PREMIER + '^'],
                      capture_output=True, text=True).stdout.strip()

from test_clavier import NOM  # table eadk_event_* -> code

CF = ('--target=arm-none-eabi -mcpu=cortex-m7 -mthumb -ffreestanding -fno-builtin -Os '
      '-fshort-enums -mfloat-abi=hard -mfpu=fpv5-sp-d16 -Wno-inline-asm '
      '-DPLATFORM_DEVICE=1 -I%s -I%s -I%s' % (EADK, S, ICI))
QUIT = 65532


def eclate(code):
    return [code & 0xFFFF]


def texte(s):
    # lettre minuscule -> eadk_event_lower_x ; chiffre -> eadk_event_<mot>
    noms = {'0': 'zero', '1': 'one', '2': 'two', '3': 'three', '4': 'four', '5': 'five',
            '6': 'six', '7': 'seven', '8': 'eight', '9': 'nine', '+': 'plus',
            '-': 'minus', '*': 'multiplication', '/': 'division', '=': 'equal',
            ' ': 'space', '(': 'left_parenthesis', ')': 'right_parenthesis',
            '>': 'greater', '<': 'lower', '[': 'left_bracket', ']': 'right_bracket',
            '{': 'left_brace', '}': 'right_brace', '_': 'underscore', ',': 'comma',
            '.': 'dot', '"': 'double_quotes', '%': 'percent', '!': 'exclamation',
            '?': 'question', ':': 'colon', ';': 'semicolon'}
    out = []
    for c in s:
        if c in noms:
            out.append(NOM[noms[c]])
        elif 'a' <= c <= 'z':
            out.append(NOM['lower_' + c])
        elif 'A' <= c <= 'Z':
            out.append(NOM['upper_' + c.lower()])
        else:
            raise SystemExit('caractere non rejouable : %r' % c)
    return out


SCENARIOS = {
    # menu principal
    'menu': [QUIT],
    # editeur : saisie, execution, resultat
    'edition': [NOM['ok']] + texte('x = 12') + [NOM['exe']] +
               texte('si x > 3 { >> x * 2 }') + [NOM['exe'], QUIT],
    # menu Exemples : navigation puis chargement d'un exemple
    'exemples': [NOM['down'], NOM['ok'], NOM['down'], NOM['ok'], NOM['exe'], QUIT],
    # palette de symboles : TOOLBOX, navigation, insertion
    'symboles': [NOM['ok'], NOM['toolbox'], NOM['right'], NOM['down'], NOM['ok'], QUIT],
}


def lancer(elf, evts):
    data = b''.join(bytes([e & 0xFF, (e >> 8) & 0xFF]) for e in evts)
    r = subprocess.run(['qemu-arm-static', elf], input=data, capture_output=True, timeout=300)
    return r.stdout.decode('utf-8', 'replace')


def construire_avant(dossier):
    """ui6.c du commit de reference, lie aux objets preconstruits."""
    os.makedirs(dossier, exist_ok=True)
    src = os.path.join(dossier, 'ui6_avant.c')
    open(src, 'w', encoding='utf-8').write(
        subprocess.run(['git', '-C', R, 'show', BASE + ':calculatrice/ui6.c'],
                       capture_output=True, text=True, check=True).stdout)
    obj = os.path.join(dossier, 'ui6_avant.o')
    subprocess.run(['clang'] + CF.split() + ['-c', src, '-o', obj], check=True)
    elf = os.path.join(dossier, 'clavier_avant.elf')
    subprocess.run(['ld.lld', '-Ttext=0x10000', '-e', '_start', CRT, obj,
                    S + '/runtime_app_final.o', S + '/runtime_valeurs_final.o',
                    S + '/runtime_graph_final.o', S + '/rose_app_final.o',
                    os.path.join(ICI, 'stub_clavier.o'), '-o', elf], check=True)
    return elf


def main():
    dossier = '/tmp/opencode/captures_ui'
    avant = construire_avant(dossier)
    apres = os.path.join(ICI, 'clavier.elf')
    captures = os.path.join(ICI, 'captures_ui')
    os.makedirs(captures, exist_ok=True)
    echecs = 0
    for nom, evts in SCENARIOS.items():
        a = lancer(avant, evts)
        b = lancer(apres, evts)
        open(os.path.join(captures, nom + '.txt'), 'w', encoding='utf-8').write(b)
        if a == b:
            print('capture %-9s : IDENTIQUE (%d lignes)' % (nom, len(b.splitlines())))
        else:
            echecs += 1
            print('capture %-9s : DIFFERENTE' % nom)
            import difflib
            for l in list(difflib.unified_diff(a.splitlines(), b.splitlines(),
                                              'avant', 'apres', lineterm=''))[:40]:
                print(l)
    print('%d capture(s) sur %d identiques' % (len(SCENARIOS) - echecs, len(SCENARIOS)))
    return 1 if echecs else 0


if __name__ == '__main__':
    sys.exit(main())

#!/usr/bin/env python3
"""Génère la police bitmap 7x14 du banc Node (docs/outils/flasher/tests_emulateur).

La page utilise la police du navigateur (canvas) pour dessiner le texte ;
les tests Node n'ont pas de canvas, donc une petite police bitmap déterministe
est générée ici depuis DejaVu Sans Mono (même famille que les captures de
référence) et embarquée dans police_bitmap.js. À relancer seulement si on
veut régénérer la police.

Usage : python3 gen_police_bitmap.py
"""
import os
from PIL import Image, ImageDraw, ImageFont

RACINE = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))))
SORTIE = os.path.join(RACINE, 'docs', 'outils', 'flasher', 'tests_emulateur', 'police_bitmap.js')
POLICE = '/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf'

LARGE, HAUT = 7, 14


def glyphe(font, c):
    img = Image.new('L', (LARGE, HAUT), 0)
    d = ImageDraw.Draw(img)
    d.text((0, 0), c, font=font, fill=255)
    lignes = []
    for y in range(HAUT):
        bits = 0
        for x in range(LARGE):
            if img.getpixel((x, y)) > 110:
                bits |= 1 << x
        lignes.append(bits)
    return lignes


def main():
    font = ImageFont.truetype(POLICE, 12)
    donnees = []
    for code in range(32, 127):
        donnees.extend(glyphe(font, chr(code)))
    # un glyphe « inconnu » pour le reste
    donnees.extend(glyphe(font, '?'))
    lignes = []
    for i in range(0, len(donnees), 14):
        lignes.append('  ' + ','.join('0x%02x' % v for v in donnees[i:i + 14]) + ',')
    contenu = ('/* Police bitmap 7x14 du banc Node, générée depuis DejaVu Sans Mono\n'
               ' * (12 px) par gen_police_bitmap.py : 95 glyphes ASCII imprimables\n'
               ' * (32..126) puis un glyphe « inconnu ». Chaque glyphe = 14 octets,\n'
               ' * un par ligne, bit x = pixel x. Fichier généré, ne pas éditer à la main. */\n'
               '(function (root) {\n'
               '  \'use strict\';\n'
               '  const LARGE = 7, HAUT = 14;\n'
               '  const DONNEES = new Uint8Array([\n' + '\n'.join(lignes) + '\n  ]);\n'
               '  root.RoseFlasher = root.RoseFlasher || {};\n'
               '  root.RoseFlasher.POLICE_BITMAP = { large: LARGE, haut: HAUT, donnees: DONNEES };\n'
               '})(typeof globalThis !== \'undefined\' ? globalThis : this);\n')
    os.makedirs(os.path.dirname(SORTIE), exist_ok=True)
    with open(SORTIE, 'w') as f:
        f.write(contenu)
    print('écrit', SORTIE, len(donnees), 'octets de glyphes')


if __name__ == '__main__':
    main()

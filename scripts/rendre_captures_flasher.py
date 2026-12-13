#!/usr/bin/env python3
"""Rend les captures d'écran qemu de Rose Studio en PNG.

Les traces `calculatrice/clavier_qemu/captures_ui/*.txt` sont la suite exacte
des appels d'affichage émis par l'UI (lignes R/S/E) :
  R x y w h couleur            rectangle plein (couleur RGB565)
  S x y large fg bg texte      chaîne de caractères
  E code                       événement (ignoré pour l'image finale)

On rejoue la séquence sur une image 320x240 : c'est le dernier écran affiché.
La police de la calculatrice est approchée par DejaVu Sans Mono.
"""
import os

from PIL import Image, ImageDraw, ImageFont

RACINE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TRACES = os.path.join(RACINE, 'calculatrice', 'clavier_qemu', 'captures_ui')
SORTIE = os.path.join(RACINE, 'docs', 'outils', 'flasher', 'captures')
POLICE = '/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf'


def rgb565(c):
    r = ((c >> 11) & 0x1F) * 255 // 31
    g = ((c >> 5) & 0x3F) * 255 // 63
    b = (c & 0x1F) * 255 // 31
    return (r, g, b)


def rendre(chemin):
    img = Image.new('RGB', (320, 240), (0, 0, 0))
    d = ImageDraw.Draw(img)
    with open(chemin, encoding='utf-8', errors='replace') as f:
        for ligne in f:
            p = ligne.rstrip('\n').split(' ', 6)
            if not p or not p[0]:
                continue
            if p[0] == 'R' and len(p) >= 6:
                x, y, w, h, c = map(int, p[1:6])
                d.rectangle([x, y, x + w - 1, y + h - 1], fill=rgb565(c))
            elif p[0] == 'S' and len(p) >= 7:
                x, y, large, fg, bg = map(int, p[1:6])
                texte = p[6]
                font = ImageFont.truetype(POLICE, 18 if large else 12)
                bbox = d.textbbox((0, 0), texte or ' ', font=font)
                if bg:
                    d.rectangle([x, y, x + bbox[2], y + bbox[3]], fill=rgb565(bg))
                d.text((x, y), texte, font=font, fill=rgb565(fg))
    return img


def main():
    os.makedirs(SORTIE, exist_ok=True)
    for nom in ['menu', 'edition', 'symboles', 'exemples']:
        src = os.path.join(TRACES, nom + '.txt')
        if not os.path.exists(src):
            print('absent :', src)
            continue
        img = rendre(src)
        dst = os.path.join(SORTIE, nom + '.png')
        img.save(dst)
        print('écrit', dst)


if __name__ == '__main__':
    main()

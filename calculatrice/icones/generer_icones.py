#!/usr/bin/env python3
# generer_icones.py -- fabrique les variantes d'icone 55x56 (NWI) de Rose
# Studio et Rose V3+ a partir de la rose officielle (docs/assets/img/logorose.svg)
# et des icones historiques retrouvees dans l'historique git.
#
# Chaque variante : PNG 55x56 -> `nwlink png-nwi` -> .nwi, plus une capture
# agrandie x8 pour l'oeil humain. Les coins arrondis (rayon 10) sont peints a
# la couleur du fond de l'ecran d'accueil (blanc) : le NWI RGB565 n'a pas de
# transparence.
#
# Usage : python3 generer_icones.py   (depuis calculatrice/icones/)
import os
import subprocess
import sys

from PIL import Image

ICI = os.path.dirname(os.path.abspath(__file__))
RACINE = os.path.abspath(os.path.join(ICI, '..', '..'))
NWLINK = '/tmp/opencode/nwa/nwlink/bin/nwlink'
ROSE_SVG = os.path.join(RACINE, 'docs', 'assets', 'img', 'logorose.svg')

L, H = 55, 56
RAYON = 10
FOND = (255, 255, 255)          # fond de l'ecran d'accueil (coins arrondis)
ROUGE = (232, 0, 0)             # rouge vif de la tuile
NOIR = (0, 0, 0)


def rendre_rose(taille=550):
    """rend le SVG officiel et recadre sur l'alpha."""
    png = os.path.join(ICI, 'tmp_rose.png')
    subprocess.run(['rsvg-convert', '-w', str(taille), '-h', str(taille), ROSE_SVG, '-o', png],
                   check=True)
    im = Image.open(png).convert('RGBA')
    im = im.crop(im.split()[3].getbbox())
    os.remove(png)
    return im


def tuile(couleur, rose, marge=5):
    """55x56 arrondi de `couleur`, rose centree, coins a la couleur du fond."""
    im = Image.new('RGB', (L, H), FOND)
    plein = Image.new('RGB', (L, H), couleur)
    masque = Image.new('L', (L, H), 0)
    from PIL import ImageDraw
    ImageDraw.Draw(masque).rounded_rectangle([0, 0, L - 1, H - 1], RAYON, fill=255)
    im.paste(plein, (0, 0), masque)
    dispo_l, dispo_h = L - 2 * marge, H - 2 * marge
    r = rose.copy()
    r.thumbnail((dispo_l, dispo_h), Image.LANCZOS)
    x = (L - r.width) // 2
    y = (H - r.height) // 2
    im.paste(r, (x, y), r)
    return im


def tuile_silhouette(couleur, rose, marge=5):
    """la meme tuile, rose peinte en blanc (contraste sur rouge vif)."""
    blanche = Image.new('RGBA', rose.size, (255, 255, 255, 0))
    blanche.putalpha(rose.split()[3])
    return tuile(couleur, blanche, marge)


def nwi_depuis_png(png):
    nwi = png[:-4] + '.nwi'
    subprocess.run(['node', NWLINK, 'png-nwi', png, nwi], check=True)
    return nwi


def agrandir(png):
    im = Image.open(png)
    im.resize((im.width * 8, im.height * 8), Image.NEAREST).save(png[:-4] + '_x8.png')


def depuis_nwi(src, dst_png):
    """decompresse une NWI historique (LZ4 de RGB565 55x56) en PNG."""
    import lz4.block
    raw = open(src, 'rb').read()
    px = lz4.block.decompress(raw, uncompressed_size=L * H * 2)
    if len(px) != L * H * 2:          # une icone ancienne est 55x55
        px = lz4.block.decompress(raw, uncompressed_size=55 * 55 * 2)
        h = 55
    else:
        h = H
    im = Image.new('RGB', (L, H), FOND)
    donnees = []
    for i in range(55 * h):
        v = px[2 * i] | (px[2 * i + 1] << 8)
        donnees.append((((v >> 11) & 31) * 255 // 31,
                        ((v >> 5) & 63) * 255 // 63,
                        (v & 31) * 255 // 31))
    im.putdata(donnees)
    im.save(dst_png)
    return im


def proche(a, b, seuil=30):
    return sum((x - y) * (x - y) for x, y in zip(a, b)) ** 0.5 < seuil


def main():
    rose = rendre_rose()
    variantes = {
        'rose_rouge': lambda: tuile(ROUGE, rose),
        'rose_noire': lambda: tuile(NOIR, rose),
        'rose_rouge_blanche': lambda: tuile_silhouette(ROUGE, rose),
    }
    for nom, fabrique in variantes.items():
        png = os.path.join(ICI, nom + '.png')
        fabrique().save(png)
        nwi = nwi_depuis_png(png)
        agrandir(png)
        print('%-22s %s  (%d o)' % (nom, os.path.basename(nwi), os.path.getsize(nwi)))

    # icones historiques deja extraites de git (blobs immuables)
    for nom, src in [('rose_ancienne', 'historique_642d6907.nwi'),
                     ('rose_mini', 'historique_b13a85a5.nwi')]:
        png = os.path.join(ICI, nom + '.png')
        depuis_nwi(os.path.join(ICI, src), png)
        agrandir(png)
        print('%-22s %s (historique)' % (nom, src))

    # part de la rose officielle qui se confond avec la tuile rouge
    t = tuile(ROUGE, rose)
    n = 0
    total = 0
    for p in rose.convert('RGB').getdata():
        total += 1
        if proche(p, ROUGE):
            n += 1
    print('rose officielle sur tuile rouge : %d/%d px a moins de 30 de distance (%.0f%%)'
          % (n, total, 100.0 * n / total))


if __name__ == '__main__':
    sys.exit(main())

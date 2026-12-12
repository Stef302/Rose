#!/usr/bin/env python3
# verifie_trace.py -- vérifie la sortie du traceur Mini Rose sous qemu.
#
# Entrée : trace_hote.out = des lignes "E <code>" (stub EADK) puis le tampon
# binaire d'enregistrement : triples (r0, r1, r2) de 32 bits petit-boutistes.
# Chaque panneau commence par le fond (0, 0, 320|18<<16, 0), se termine par le
# marqueur (319, 0, 1|1<<16, 0x0ABC) ; le svc tracé suit (mode harnais) pour
# les svc #20.
#
# Vérifications :
#   1. 184 événements OK consommés par les 184 panneaux du lancement ;
#   2. les 184 panneaux décodent les champs étape/svc/sp/r0..r3 ;
#   3. étape 1..184, svc 1 = 2, svc 2..183 = 20, svc 184 = 23 ;
#   4. r0..r3 de chaque svc #20 = le rectangle de référence (mêmes valeurs) ;
#   5. rectangle dans les bornes 320x240, w,h > 0 ;
#   6. sp identique à toutes les étapes (= base du cadre) et r0 de l'étape 184
#      = sp + 4 (adresse du délai) ;
#   7. le svc #2 part avec r0 = 240.
import struct, sys

SEG = {  # (dx, dy, w, h) -> bit
    (1, 0, 3, 1): 0,
    (4, 1, 1, 2): 1,
    (4, 4, 1, 2): 2,
    (1, 6, 3, 1): 3,
    (0, 4, 1, 2): 4,
    (0, 1, 1, 2): 5,
    (1, 3, 3, 1): 6,
}
MASKS = [63, 6, 91, 79, 102, 109, 125, 7, 127, 111, 119, 124, 57, 94, 121, 113]
INV = {m: i for i, m in enumerate(MASKS)}
CHAMPS = [  # (nom, x0, y0)
    ("etape", 8, 0), ("svc", 66, 0), ("sp", 132, 0),
    ("r0", 8, 9), ("r1", 66, 9), ("r2", 124, 9), ("r3", 182, 9),
]


def lire_rects(chemin):
    d = open(chemin, "rb").read()
    # lignes "E n\n" en tête
    ev = []
    i = 0
    while d[i:i + 2] == b"E ":
        j = d.index(b"\n", i)
        ev.append(int(d[i + 2:j]))
        i = j + 1
    bin_ = d[i:]
    assert len(bin_) % 12 == 0, f"tampon non multiple de 12 : {len(bin_)}"
    return ev, [struct.unpack_from("<III", bin_, k) for k in range(0, len(bin_), 12)]


def dec_chiffre(rects, X, Y):
    masque = 0
    for (r0, r1, r2) in rects:
        x, y = r0 & 0xFFFF, r0 >> 16
        w, h = r1 & 0xFFFF, r1 >> 16
        if X <= x and x < X + 5 and Y <= y and y < Y + 7:
            cle = (x - X, y - Y, w, h)
            if cle not in SEG:
                raise SystemExit(f"rectangle inconnu dans le chiffre ({X},{Y}) : {cle}")
            masque |= 1 << SEG[cle]
    if masque not in INV:
        raise SystemExit(f"masque {masque:#x} invalide au chiffre ({X},{Y})")
    return INV[masque]


def main():
    ev, rects = lire_rects("trace_hote.out")
    # référence du dessin non tracé (mode harnais, mini_hote.nwa)
    ref = [struct.unpack_from("<III", open("ref_rects.bin", "rb").read(), k)
           for k in range(0, len(open("ref_rects.bin", "rb").read()), 12)][:-1]

    erreurs = []
    # tous les rectangles enregistrés doivent tenir dans 320x240
    for n, (r0, r1, r2) in enumerate(rects):
        x, y = r0 & 0xFFFF, r0 >> 16
        w, h = r1 & 0xFFFF, r1 >> 16
        if not (0 <= x and x + w <= 320 and 0 <= y and y + h <= 240 and w > 0 and h > 0):
            erreurs.append(f"record {n} hors bornes : {(x, y, w, h)}")
            break
    if len(ev) != 184:
        erreurs.append(f"événements : {len(ev)} (184 attendus)")
    if any(e != 4 for e in ev):
        erreurs.append("un événement n'est pas OK (4)")

    FOND = (0, 320 | 18 << 16, 0)
    MARQ = (319, 1 | 1 << 16, 0x0ABC)
    panneaux = []
    i = 0
    while i < len(rects):
        if rects[i] != FOND:
            erreurs.append(f"record {i} : fond attendu, vu {rects[i]}")
            break
        j = i + 1
        while j < len(rects) and rects[j] != MARQ:
            j += 1
        if j >= len(rects):
            erreurs.append(f"panneau {len(panneaux)} sans marqueur")
            break
        contenu = rects[i + 1:j]
        vals = {}
        for (nom, X, Y) in CHAMPS:
            v = 0
            for k in range(8):
                v = (v << 4) | dec_chiffre(contenu, X + 6 * k, Y)
            vals[nom] = v
        panneaux.append(vals)
        i = j + 1
        # le svc tracé suit pour #20
        if vals["svc"] == 20:
            if i >= len(rects):
                erreurs.append(f"étape {vals['etape']} : rectangle tracé manquant")
                break
            vals["trac"] = rects[i]
            i += 1
        elif vals["svc"] == 2:
            if vals["r0"] != 240:
                erreurs.append(f"svc #2 : r0 = {vals['r0']} (240 attendu)")
        elif vals["svc"] == 23:
            if vals["r0"] != vals["sp"] + 4:
                erreurs.append(f"svc #23 : r0 = {vals['r0']:#x} != sp + 4 = {vals['sp'] + 4:#x}")

    if len(panneaux) != 184:
        erreurs.append(f"panneaux : {len(panneaux)} (184 attendus)")

    # séquence des svc
    if panneaux:
        if panneaux[0]["svc"] != 2:
            erreurs.append(f"étape 1 : svc {panneaux[0]['svc']} (2 attendu)")
        for p in panneaux[1:183]:
            if p["svc"] != 20:
                erreurs.append(f"étape {p['etape']} : svc {p['svc']} (20 attendu)")
                break
        if len(panneaux) > 183 and panneaux[183]["svc"] != 23:
            erreurs.append(f"étape 184 : svc {panneaux[183]['svc']} (23 attendu)")

    # étapes séquentielles + sp constant
    sps = set()
    for n, p in enumerate(panneaux):
        if p["etape"] != n + 1:
            erreurs.append(f"panneau {n} : étape {p['etape']} (attendu {n + 1})")
            break
        sps.add(p["sp"])
    if len(sps) != 1:
        erreurs.append(f"sp non constant : {sorted(sps)[:5]}…")

    # rectangles tracés = référence, et bornes
    for n, p in enumerate(panneaux):
        if "trac" not in p:
            continue
        (r0, r1, r2) = p["trac"]
        x, y = r0 & 0xFFFF, r0 >> 16
        w, h = r1 & 0xFFFF, r1 >> 16
        if not (0 <= x and x + w <= 320 and 0 <= y and y + h <= 240 and w > 0 and h > 0):
            erreurs.append(f"étape {p['etape']} : rectangle hors bornes {(x, y, w, h)}")
            break
        if n - 1 < len(ref) and (r0, r1, r2) != ref[n - 1]:
            erreurs.append(f"étape {p['etape']} : tracé {p['trac']} != référence {ref[n - 1]}")
            break
        a = (p["r0"], p["r1"], p["r2"])
        if a != (r0, r1, r2):
            erreurs.append(f"étape {p['etape']} : panneau {a} != svc réel {(r0, r1, r2)}")
            break

    print(f"événements OK : {len(ev)}")
    print(f"panneaux décodés : {len(panneaux)}")
    print(f"sp affiché : {[hex(s) for s in sps]}")
    if erreurs:
        print("ÉCHEC")
        for e in erreurs[:10]:
            print("  -", e)
        return 1
    print("OK : 184 étapes, svc 2 puis 20x182 puis 23, args tracés == référence, sp constant")
    return 0


if __name__ == "__main__":
    sys.exit(main())

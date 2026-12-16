#!/usr/bin/env python3
"""icone_pe.py - pose une icône (RT_ICON + RT_GROUP_ICON) dans un PE existant.

Usage : icone_pe.py <fichier.exe> <source.ico> [--sortie fichier.exe]

L'arbre de ressources est reconstruit ENTIÈREMENT dans la section .rsrc
(dernière section) : les autres sections ne bougent pas d'un octet, seuls
VirtualSize/SizeOfRawData de .rsrc, SizeOfImage et le répertoire de
ressources (dir 2) sont mis à jour. Refuse tout PE dont .rsrc n'est pas la
dernière section, pour ne jamais déplacer des données référencées.
"""
import pathlib
import struct
import sys

RT_ICON = 3
RT_GROUP_ICON = 14


def ico_images(donnees):
    """(groupe RT_GROUP_ICON, blobs RT_ICON) d'un .ico."""
    if struct.unpack_from("<HH", donnees, 0)[0] != 0:
        raise ValueError("ICO : magic 0 attendu")
    if struct.unpack_from("<H", donnees, 2)[0] != 1:
        raise ValueError("ICO : type 1 attendu")
    n = struct.unpack_from("<H", donnees, 4)[0]
    entrees, images = [], []
    for i in range(n):
        w, h, couleurs, zero, plans, bits, taille, decalage = struct.unpack_from(
            "<BBBBHHII", donnees, 6 + 16 * i)
        images.append(donnees[decalage:decalage + taille])
        entrees.append(struct.pack("<BBBBHHIH", w % 256, h % 256, couleurs, 0,
                                   plans or 1, bits or 32, taille, i + 1))
    groupe = struct.pack("<HHH", 0, 1, n) + b"".join(entrees)
    return groupe, images


def aligner(valeur, align):
    return (valeur + align - 1) // align * align


def arbre_ressources(ressources, rva_rsrc):
    """ressources = [(type, id, langue, octets)] -> octets de .rsrc."""
    par_type = {}
    for type_, id_, langue, octets in ressources:
        par_type.setdefault(type_, {}).setdefault(id_, []).append((langue, octets))

    def taille_dir(noeuds):
        # IMAGE_RESOURCE_DIRECTORY + ses entrées ; un enfant liste est un
        # niveau langue (entrées vers des IMAGE_RESOURCE_DATA_ENTRY).
        t = 16 + 8 * len(noeuds)
        for cle in noeuds:
            v = noeuds[cle]
            t += taille_dir(v) if isinstance(v, dict) else 16 + 8 * len(v)
        return t

    taille_tables = taille_dir(par_type)
    nb_data = sum(len(l) for ids in par_type.values() for l in ids.values())
    pos_data = aligner(taille_tables + 16 * nb_data, 8)
    sortie = bytearray()
    specs = []   # (offset du champ OffsetToData, octets de la ressource)

    def ecrire_dir(noeuds):
        debut = len(sortie)
        sortie.extend(b"\0" * (16 + 8 * len(noeuds)))
        # IMAGE_RESOURCE_DIRECTORY : Characteristics(4), TimeDateStamp(4),
        # MajorVersion(2), MinorVersion(2), NumberOfNamedEntries(2),
        # NumberOfIdEntries(2). Toutes nos cles sont des IDs numeriques
        # (RT_ICON=3, RT_GROUP_ICON=14, identifiants 1..n, langue 1033) :
        # NumberOfNamedEntries doit valoir 0 et NumberOfIdEntries = len.
        # (Inverser ces deux champs fait lire du CODE a la place des
        # ressources : « Cette application ne peut pas s'executer ».)
        struct.pack_into("<IIHHHH", sortie, debut, 0, 0, 0, 0, 0, len(noeuds))
        for k, cle in enumerate(sorted(noeuds)):
            valeur = noeuds[cle]
            entree = debut + 16 + 8 * k
            struct.pack_into("<I", sortie, entree, cle)
            struct.pack_into("<I", sortie, entree + 4, len(sortie) | 0x80000000)
            if isinstance(valeur, dict):
                ecrire_dir(valeur)
            else:
                ecrire_langues(valeur)

    def ecrire_langues(langues):
        debut = len(sortie)
        sortie.extend(b"\0" * (16 + 8 * len(langues)))
        # Voir ecrire_dir : cles = IDs de langue (1033), donc 0 nomme,
        # len(noeuds) dans NumberOfIdEntries.
        struct.pack_into("<IIHHHH", sortie, debut, 0, 0, 0, 0, 0, len(langues))
        for k, (langue, octets) in enumerate(sorted(langues)):
            entree = debut + 16 + 8 * k
            struct.pack_into("<II", sortie, entree, langue, 0)  # patché après
            specs.append((entree + 4, octets))

    ecrire_dir(par_type)
    assert len(sortie) == taille_tables, (len(sortie), taille_tables)
    pos_entree = len(sortie)
    sortie.extend(b"\0" * (16 * nb_data))
    sortie.extend(b"\0" * (pos_data - len(sortie)))
    for k, (champ, octets) in enumerate(specs):
        entree = pos_entree + 16 * k
        struct.pack_into("<I", sortie, champ, entree)
        pos_blob = len(sortie)
        sortie.extend(octets)
        sortie.extend(b"\0" * (aligner(len(sortie), 4) - len(sortie)))
        struct.pack_into("<IIII", sortie, entree, rva_rsrc + pos_blob,
                         len(octets), 0, 0)
    return bytes(sortie)


def main():
    args = sys.argv[1:]
    if len(args) < 2:
        print(__doc__)
        return 2
    chemin = pathlib.Path(args[0])
    ico = pathlib.Path(args[1]).read_bytes()
    sortie = pathlib.Path(args[args.index("--sortie") + 1]) if "--sortie" in args else chemin
    b = bytearray(chemin.read_bytes())
    if b[:2] != b"MZ":
        raise SystemExit("pas un PE (MZ absent)")
    pe = struct.unpack_from("<I", b, 0x3C)[0]
    if b[pe:pe + 4] != b"PE\0\0":
        raise SystemExit("pas un PE (signature)")
    nsec = struct.unpack_from("<H", b, pe + 6)[0]
    optsz = struct.unpack_from("<H", b, pe + 20)[0]
    opt = pe + 24
    magic = struct.unpack_from("<H", b, opt)[0]
    dd = opt + (112 if magic == 0x20B else 96)
    base = opt + optsz
    sections = []
    for i in range(nsec):
        o = base + 40 * i
        nom = bytes(b[o:o + 8]).rstrip(b"\0").decode("ascii", "replace")
        vs, va, rs, ra = struct.unpack_from("<IIII", b, o + 8)
        sections.append([nom, vs, va, rs, ra, o])
    rsrc = next((s for s in sections if s[0] == ".rsrc"), None)
    if rsrc is None or rsrc[4] + rsrc[3] != len(b):
        raise SystemExit(".rsrc absent ou pas en fin de fichier : refus")
    nom, vs, rva_rsrc, rs, ra, o_sec = rsrc
    groupe, images = ico_images(ico)
    ressources = [(RT_ICON, i + 1, 0x409, img) for i, img in enumerate(images)]
    ressources.append((RT_GROUP_ICON, 1, 0x409, groupe))
    arbre = arbre_ressources(ressources, rva_rsrc)
    brut = aligner(len(arbre), 512)
    del b[ra:]
    b += arbre + b"\0" * (brut - len(arbre))
    struct.pack_into("<II", b, o_sec + 8, len(arbre), rva_rsrc)
    struct.pack_into("<II", b, o_sec + 16, brut, ra)
    struct.pack_into("<I", b, opt + 56, aligner(rva_rsrc + len(arbre), 4096))
    struct.pack_into("<II", b, dd + 16, rva_rsrc, len(arbre))
    sortie.write_bytes(bytes(b))
    print("icône posée : %d images RT_ICON + RT_GROUP_ICON, .rsrc %d o "
          "(brut %d) dans %s" % (len(images), len(arbre), brut, sortie))
    return 0


if __name__ == "__main__":
    sys.exit(main())

# gen_tests_rose.py -- embarque les scripts de calculatrice/tests/*.rose dans
# un source Rose (tests_sources.rose), pour les rejouer par le moteur Mini Rose
# EN ROSE PUR sans lire_texte (interdit par le sous-ensemble AOT natif).
#
# C'est le miroir Rose de gen_tests.py (qui produit tests_sources.h pour le
# banc C) : les deux bancs doivent embarquer LES MEMES scripts, dans le MEMME
# ordre (tri lexicographique), pour que leurs journaux soient identiques.
#
# Usage : python3 gen_tests_rose.py <dossier tests> <tests_sources.rose>
import glob
import os
import sys

src, dst = sys.argv[1], sys.argv[2]
fichiers = sorted(glob.glob(os.path.join(src, "*.rose")))


def rose_str(s):
    # Echappement Rose : antislash, guillemet, saut de ligne, tabulation, CR.
    out = []
    for ch in s:
        if ch == "\\":
            out.append("\\\\")
        elif ch == '"':
            out.append('\\"')
        elif ch == "\n":
            out.append("\\n")
        elif ch == "\t":
            out.append("\\t")
        elif ch == "\r":
            out.append("\\r")
        else:
            out.append(ch)
    return '"' + "".join(out) + '"'


with open(dst, "w", encoding="utf-8") as f:
    f.write("# genere par gen_tests_rose.py -- ne pas editer\n")
    f.write("# miroir Rose de tests_sources.h (gen_tests.py) : memes scripts,\n")
    f.write("# meme ordre (trie lexicographique), pour une parite de journal.\n")
    f.write("fn ht_tests() -> liste<chaine> {\n")
    f.write("  $t = [\"\"]\n")
    for p in fichiers:
        f.write("  joindre($t, " + rose_str(open(p, encoding="utf-8").read()) + ")\n")
    f.write("  retour $t\n")
    f.write("}\n")
    f.write("fn ht_noms() -> liste<chaine> {\n")
    f.write("  $t = [\"\"]\n")
    for p in fichiers:
        f.write("  joindre($t, " + rose_str(os.path.basename(p)) + ")\n")
    f.write("  retour $t\n")
    f.write("}\n")
print("gen_tests_rose : %d scripts" % len(fichiers))

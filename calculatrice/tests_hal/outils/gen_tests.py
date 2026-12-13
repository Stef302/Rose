# gen_tests.py -- embarque les scripts de calculatrice/tests/*.rose dans un
# en-tete C (tests_sources.h), pour les rejouer par le moteur dans le banc.
# Usage : python3 gen_tests.py <dossier tests> <tests_sources.h>
import glob
import os
import sys

src, dst = sys.argv[1], sys.argv[2]
fichiers = sorted(glob.glob(os.path.join(src, "*.rose")))


def cstr(s):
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
    f.write("/* genere par gen_tests.py -- ne pas editer */\n")
    f.write("static const char *k_tests[] = {\n")
    for p in fichiers:
        f.write("  " + cstr(open(p, encoding="utf-8").read()) + ",\n")
    f.write("};\nstatic const char *k_test_noms[] = {\n")
    for p in fichiers:
        f.write("  " + cstr(os.path.basename(p)) + ",\n")
    f.write("};\nstatic const int k_ntests = %d;\n" % len(fichiers))
print("gen_tests : %d scripts" % len(fichiers))

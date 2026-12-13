#!/usr/bin/env python3
# gen_inc.py -- transforme un fichier .rose en chaîne C (une seule source de
# vérité pour le jardin embarqué dans l'app et dans le banc qemu).
#   gen_inc.py source.rose NOM sortie.h [static|const]
import sys

src, nom, dst = sys.argv[1], sys.argv[2], sys.argv[3]
portee = sys.argv[4] if len(sys.argv) > 4 else "const"
texte = open(src, encoding="utf-8").read()
morceaux = []
for ligne in texte.splitlines(keepends=True):
    e = (ligne.replace("\\", "\\\\").replace('"', '\\"')
               .replace("\n", "\\n").replace("\t", "\\t"))
    morceaux.append('  "%s"' % e)
with open(dst, "w", encoding="utf-8") as f:
    f.write("/* genere par gen_inc.py depuis %s -- ne pas editer */\n" % src)
    f.write("%s char %s[] =\n%s;\n" % (portee, nom, "\n".join(morceaux)))
print("%s : %d octets -> %s" % (src, len(texte), dst))

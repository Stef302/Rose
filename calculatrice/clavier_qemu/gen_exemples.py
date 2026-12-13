#!/usr/bin/env python3
# gen_exemples.py -- extrait les sections « # ==== nom » de exemples_dessin.rose
# et écrit exemples_inc.h : un tableau de chaînes C + NEX_DESSIN.
import sys

src, dst = sys.argv[1], sys.argv[2]
sections = []
courant = None
for ligne in open(src, encoding="utf-8").read().splitlines():
    if ligne.startswith("# ==== "):
        courant = [ligne[7:].strip(), []]
        sections.append(courant)
    elif courant is not None:
        courant[1].append(ligne)
# retire les lignes vides de tête / queue de chaque section
for s in sections:
    corps = s[1]
    while corps and not corps[0].strip():
        corps.pop(0)
    while corps and not corps[-1].strip():
        corps.pop()
    s[1] = corps

def echappe(texte):
    return (texte.replace("\\", "\\\\").replace('"', '\\"')
                  .replace("\n", "\\n"))

with open(dst, "w", encoding="utf-8") as f:
    f.write("/* genere par gen_exemples.py depuis %s -- ne pas editer */\n" % src)
    f.write("static const char *const exemple_dessin_noms[] = {\n")
    for nom, _ in sections:
        f.write('  "%s",\n' % nom)
    f.write("};\n")
    f.write("static const char *const exemple_dessin_code[] = {\n")
    for _, corps in sections:
        f.write('  "%s",\n' % echappe("\n".join(corps)))
    f.write("};\n")
    f.write("#define NEX_DESSIN %d\n" % len(sections))
print("%d exemples -> %s" % (len(sections), dst))

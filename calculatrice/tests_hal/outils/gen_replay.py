# gen_replay.py -- depuis outils/evenements.txt, ecrit deux rejeux :
#   replay_eadk.c : les evenements EADK (symboles verifies par eadk.h) ;
#   replay_hote.c : les memes evenements en codes NEUTRES (hal.h).
# Usage : python3 gen_replay.py <evenements.txt> <dossier de sortie>
import sys

src = sys.argv[1]
dst = sys.argv[2].rstrip("/")
paires = []
for ligne in open(src, encoding="utf-8"):
    ligne = ligne.strip()
    if not ligne or ligne.startswith("#"):
        continue
    nom, neutre = ligne.split()
    # un nom symbolique (eadk_event_*) ou un nombre litteral (223, 0xFFFC)
    try:
        litteral = int(nom, 0)
        nom = str(litteral) if litteral >= 0 else nom
    except ValueError:
        pass
    paires.append((nom, int(neutre)))

entete = "/* genere par gen_replay.py depuis outils/evenements.txt -- ne pas editer */\n"
with open(dst + "/replay_eadk.c", "w", encoding="utf-8") as f:
    f.write(entete + "#include <eadk.h>\n")
    f.write("const unsigned short k_replay[] = {\n  ")
    f.write(", ".join(nom for nom, _ in paires))
    f.write("\n};\nconst int k_nreplay = %d;\n" % len(paires))
with open(dst + "/replay_hote.c", "w", encoding="utf-8") as f:
    f.write(entete)
    f.write("const unsigned short k_replay[] = {\n  ")
    f.write(", ".join(str(n) for _, n in paires))
    f.write("\n};\nconst int k_nreplay = %d;\n" % len(paires))
print("gen_replay : %d evenements" % len(paires))

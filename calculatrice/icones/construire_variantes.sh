#!/bin/bash
# construire_variantes.sh -- fabrique les .nwa d'icones de Rose Studio et
# Rose V3+ a partir des sources du depot.
#
#   - Rose Studio : ui6.c recompile (depot), lie aux objets de l'app courante
#     (interpreteur/runtimes deja construits dans $OBJETS), une icone par
#     variante, nom d'app distinct (section .rodata.eadk_app_name patchee).
#   - Rose V3+ : le .nwa de reference est seulement RECOPIE puis ses sections
#     icone/nom sont remplacees : aucun octet de code ne change.
#
# Usage : ./construire_variantes.sh
#   OBJETS=/tmp/opencode/studio_final        objets de l'app (defaut)
set -e
cd "$(dirname "$0")"
RACINE=$(cd ../.. && pwd)
OBJETS=${OBJETS:-/tmp/opencode/studio_final}
NWLINK=${NWLINK:-/tmp/opencode/nwa/nwlink/bin/nwlink}
TRAVAIL=${TRAVAIL:-/tmp/opencode/variantes_icones}
mkdir -p "$TRAVAIL"

CF="--target=arm-none-eabi -mcpu=cortex-m7 -mthumb -ffreestanding -fno-builtin -Os \
 -fshort-enums -mfloat-abi=hard -mfpu=fpv5-sp-d16 -DPLATFORM_DEVICE=1 \
 -I$TRAVAIL -I$OBJETS -I/tmp/opencode/nwa/epsilon/epsilon/eadk/include/eadk"

# --- en-tetes embarques (memes generateurs que l'app : sources du depot) ---
python3 - "$RACINE" "$TRAVAIL" <<'PY'
import sys
racine, travail = sys.argv[1], sys.argv[2]
# exemples_inc.h : sections « # ==== nom » de exemples_dessin.rose
sections, courant = [], None
for ligne in open(racine + '/calculatrice/exemples_dessin.rose', encoding='utf-8').read().splitlines():
    if ligne.startswith('# ==== '):
        courant = [ligne[7:].strip(), []]
        sections.append(courant)
    elif courant is not None:
        courant[1].append(ligne)
for s in sections:
    corps = s[1]
    while corps and not corps[0].strip(): corps.pop(0)
    while corps and not corps[-1].strip(): corps.pop()
    s[1] = corps
ech = lambda t: t.replace('\\', '\\\\').replace('"', '\\"').replace('\n', '\\n')
with open(travail + '/exemples_inc.h', 'w', encoding='utf-8') as f:
    f.write('static const char *const exemple_dessin_noms[] = {\n')
    for nom, _ in sections: f.write('  "%s",\n' % nom)
    f.write('};\nstatic const char *const exemple_dessin_code[] = {\n')
    for _, corps in sections: f.write('  "%s",\n' % ech('\n'.join(corps)))
    f.write('};\n#define NEX_DESSIN %d\n' % len(sections))
# jardin_inc.h : jardins/graphique.rose en chaine C
texte = open(racine + '/jardins/graphique.rose', encoding='utf-8').read()
morceaux = []
for ligne in texte.splitlines(keepends=True):
    e = ligne.replace('\\', '\\\\').replace('"', '\\"').replace('\n', '\\n').replace('\t', '\\t')
    morceaux.append('  "%s"' % e)
with open(travail + '/jardin_inc.h', 'w', encoding='utf-8') as f:
    f.write('const char JARDIN_SOURCE[] =\n%s;\n' % '\n'.join(morceaux))
print('entetes embarquees generees dans', travail)
PY

# --- UI de Rose Studio (une seule compilation pour toutes les variantes) ---
clang $CF -c "$RACINE/calculatrice/ui6.c" -o "$TRAVAIL/ui6.o"

nommer() {  # nommer <nwa> <nom d'app>
  printf '%s\0' "$2" > "$TRAVAIL/nom.bin"
  llvm-objcopy --update-section ".rodata.eadk_app_name=$TRAVAIL/nom.bin" "$1" "$1"
}

lister() {  # lister <nwa> <bin>
  printf '  %-28s ' "$(basename "$1")"
  node "$NWLINK" nwa-name "$1"
  node "$NWLINK" nwa-bin "$1" "$2" >/dev/null
}

# --- Rose Studio : 5 icones ---
for v in rose_rouge rose_noire rose_rouge_blanche rose_ancienne rose_mini; do
  node "$NWLINK" png-icon-o "$v.png" "$TRAVAIL/icon_$v.o"
  ld.lld -r "$TRAVAIL/ui6.o" "$OBJETS/runtime_app_final.o" "$OBJETS/runtime_valeurs_final.o" \
    "$OBJETS/runtime_graph_final.o" "$OBJETS/rose_app_final.o" "$TRAVAIL/icon_$v.o" \
    -o "$v.nwa"
done
nommer rose_rouge.nwa 'Rose Rouge'
nommer rose_noire.nwa 'Rose Noire'
nommer rose_rouge_blanche.nwa 'Rose Rouge B'
nommer rose_ancienne.nwa 'Rose Ancienne'
nommer rose_mini.nwa 'Rose Mini'

# --- Rose V3+ : copie du .nwa de reference, icone et nom seulement ---
for v in v3plus_rouge v3plus_noire; do
  cp "$RACINE/calculatrice/echelle/rose_v3plus.nwa" "$v.nwa"
done
printf 'V3+ Rouge\0' > "$TRAVAIL/nom_v3r.bin"
printf 'V3+ Noire\0' > "$TRAVAIL/nom_v3n.bin"
llvm-objcopy --update-section ".rodata.eadk_app_icon=$(pwd)/rose_rouge.nwi" \
  --update-section ".rodata.eadk_app_name=$TRAVAIL/nom_v3r.bin" v3plus_rouge.nwa v3plus_rouge.nwa
llvm-objcopy --update-section ".rodata.eadk_app_icon=$(pwd)/rose_noire.nwi" \
  --update-section ".rodata.eadk_app_name=$TRAVAIL/nom_v3n.bin" v3plus_noire.nwa v3plus_noire.nwa

echo "== variantes .nwa"
for v in rose_rouge rose_noire rose_rouge_blanche rose_ancienne rose_mini v3plus_rouge v3plus_noire; do
  lister "$v.nwa" "$TRAVAIL/$v.bin"
done

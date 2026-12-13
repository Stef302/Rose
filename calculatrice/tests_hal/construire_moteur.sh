#!/bin/bash
# construire_moteur.sh -- construit Mini Rose abaisse en Thumb et les objets
# C communs, reutilises par le banc de parite (build_parite.sh) et par le
# banc clavier (calculatrice/clavier_qemu/build_clavier.sh).
#
# Usage : ./construire_moteur.sh <dossier_de_travail>
# Produit dans le dossier :
#   rose_app5.o         app5.rose + hal.rose + externes_calc5.rose (Thumb)
#   runtime_app5.o runtime_valeurs5.o graph6.o crt_test.o
#   replay_eadk.c replay_hote.c   (meme table d'evenements, deux encodages)
#
# Prerequis : FIX (compilateur Rose 0.1.98), clang, ld.lld, llvm-mc, python3.
# Tout le travail se fait hors du depot.
set -e

R=$(cd "$(dirname "$0")/../.." && pwd)
W=$1
FIX=${FIX:-/tmp/opencode/fix25/opt.elf}
SCOPE="systemd-run --user --scope -q -p MemoryMax=4G -p MemorySwapMax=0"
CF="--target=arm-none-eabi -mcpu=cortex-m7 -mthumb -ffreestanding -fno-builtin -Os \
 -fshort-enums -mfloat-abi=hard -mfpu=fpv5-sp-d16 -I$R/calculatrice -Wno-inline-asm"
OUTILS=$R/calculatrice/tests_hal/outils

[ -n "$W" ] || { echo "usage : construire_moteur.sh <dossier>" >&2; exit 2; }
[ -e "$FIX" ] || { echo "prerequis manquant : $FIX" >&2; exit 1; }
# Jamais deux compilations C0 en parallele.
if pgrep -f "build_shards" >/dev/null 2>&1; then
  echo "build_shards tourne deja : compiler en parallele est interdit." >&2
  exit 1
fi

mkdir -p "$W"
cd "$W"

echo "-- rejeu d'evenements (une seule table, deux encodages)"
python3 "$OUTILS/gen_replay.py" "$OUTILS/evenements.txt" .

echo "-- moteur Rose -> RIR -> Thumb"
cat "$R/calculatrice/app5.rose" "$R/calculatrice/hal.rose" \
    "$R/calculatrice/externes_calc5.rose" > moteur_hal.rose
"$FIX" rir moteur_hal.rose > moteur_hal.rir
python3 "$OUTILS/rir_litteral.py" moteur_hal.rir moteur_rir.rose
cat "$R/compilateur/emetteur_thumb_arm.rose" \
    "$R/compilateur/abaissement_rir_arm.rose" \
    moteur_rir.rose "$OUTILS/pilote_arm.rose" > prog.rose
$SCOPE "$FIX" aot prog.rose -o prog_aot
./prog_aot > manifeste.txt
grep -E '^DIAG|^TAILLE|^ENTRY' manifeste.txt
python3 "$OUTILS/gen_s.py" < manifeste.txt
llvm-mc --triple=thumbv7 -filetype=obj rose_app.s -o rose_app5.o

echo "-- objets C communs (runtime + graphique + entree de test)"
clang $CF -c "$R/calculatrice/runtime_app5.c" -o runtime_app5.o
clang $CF -c "$R/calculatrice/runtime_valeurs5.c" -o runtime_valeurs5.o
clang $CF -c "$R/calculatrice/calculatrice_runtime_graph6.c" -o graph6.o
clang $CF -c "$R/calculatrice/tests_hal/crt_test.c" -o crt_test.o

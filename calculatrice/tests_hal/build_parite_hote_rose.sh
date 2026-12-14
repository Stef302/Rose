#!/bin/bash
# build_parite_hote_rose.sh -- PARITE du backend HAL hote de Mini Rose :
# le MEME enchainement d'appels HAL, execute deux fois, journaux diffes :
#
#   cote C    : pilote_hote_c.c + hal_hote.c          -> Thumb -> qemu-arm
#   cote Rose : pilote_hote_rose.rose + hal_hote.rose  -> G5 AOT -> natif
#
#   MOTEUR=/tmp/opencode/subq_build1/moteur_b10.elf ./build_parite_hote_rose.sh
#
# MOTEUR doit etre un moteur Rose qui connait les globales mutees et tas_*
# en AOT G5 (moteur auto-heberge du depot). Tout le travail se fait hors du
# depot ; les sources sont salees d'un nonce avant compilation.
set -e
R=$(cd "$(dirname "$0")/../.." && pwd)
W=${1:-/tmp/opencode/parite_hote_rose}
MOTEUR=${MOTEUR:?chemin du moteur Rose (ELF aarch64) requis}
CF="--target=arm-none-eabi -mcpu=cortex-m7 -mthumb -ffreestanding -fno-builtin -Os \
 -fshort-enums -mfloat-abi=hard -mfpu=fpv5-sp-d16 -I$R/calculatrice -Wno-inline-asm"

if pgrep -f "build_shards" >/dev/null 2>&1; then
  echo "build_shards tourne deja : compiler en parallele est interdit." >&2
  exit 1
fi
mkdir -p "$W"
cd "$W"

echo "== 1. cote C (Thumb, qemu-arm)"
clang $CF -c "$R/calculatrice/hal_hote.c" -o hal_hote.o
clang $CF -c "$R/calculatrice/tests_hal/pilote_hote_c.c" -o pilote_hote_c.o
clang $CF -c "$R/calculatrice/tests_hal/crt_test.c" -o crt_test.o
ld.lld -Ttext=0x10000 -e _start crt_test.o pilote_hote_c.o hal_hote.o -o pilote_c.elf
qemu-arm-static ./pilote_c.elf > journal_c.txt
echo "   $(wc -l < journal_c.txt) lignes, md5 $(md5sum journal_c.txt | cut -d' ' -f1)"

echo "== 2. cote Rose (G5 AOT, natif)"
cat "$R/calculatrice/hal_hote.rose" \
    "$R/calculatrice/tests_hal/pilote_hote_rose.rose" > pilote_rose.rose
printf '\n# nonce %s-%s\n' "$$" "$(date +%s)" >> pilote_rose.rose
"$MOTEUR" aot pilote_rose.rose -o pilote_rose.elf >/dev/null
chmod +x pilote_rose.elf
./pilote_rose.elf > journal_rose.txt
echo "   $(wc -l < journal_rose.txt) lignes, md5 $(md5sum journal_rose.txt | cut -d' ' -f1)"

echo "== 3. parite (diff a l'octet pres)"
if diff -u journal_c.txt journal_rose.txt; then
  echo "PARITE HAL HOTE OK : journaux identiques"
else
  echo "PARITE HAL HOTE ECHOUEE" >&2
  exit 1
fi

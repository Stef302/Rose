#!/bin/bash
# construire_banc.sh -- construit l'image ELF du banc qemu et sa trace de
# référence, à partir du VRAI .nwa du catalogue et de stub_eadk.c.
#
#   ./construire_banc.sh [scenario]
#
# scenario : liste de codes d'événements eadk séparés par des virgules
# (défaut : le scénario large ci-dessous). Écrit dans ce dossier :
#   rose-studio-banc.elf   image liée (app + EADK simulée + crt0)
#   reference.txt          trace qemu attendue (R/S/E)
#
# Prérequis : clang (cible ARM), ld.lld, qemu-arm-static.
set -e
cd "$(dirname "$0")"

NWA=../apps/rose-studio.nwa
INC=${EADK_INC:-/tmp/opencode/nwa/epsilon/epsilon/eadk/include/eadk}
SCENARIO=${1:-"4,42,45,43,52,16,2,2,4,5,5,2,4,4,52,5,2,2,2,4,42,45,43,52,5,5"}

CF="--target=arm-none-eabi -mcpu=cortex-m7 -mthumb -ffreestanding -fno-builtin
    -Os -DPLATFORM_DEVICE=1 -I$INC -Wno-inline-asm"

clang $CF -DSCENARIO_DEF=$SCENARIO -c stub_eadk.c -o stub_eadk.o
clang --target=arm-none-eabi -mcpu=cortex-m7 -mthumb -ffreestanding -fno-builtin -Os -c crt0.c -o crt0.o
ld.lld -Ttext=0x10000 -e _debut "$NWA" stub_eadk.o crt0.o -o rose-studio-banc.elf
timeout 60 qemu-arm-static ./rose-studio-banc.elf > reference.txt 2>&1 || true
echo "image : $(stat -c %s rose-studio-banc.elf) octets"
echo "trace : $(wc -l < reference.txt) lignes"

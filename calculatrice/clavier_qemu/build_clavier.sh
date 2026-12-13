#!/bin/bash
# build_clavier.sh -- banc qemu du clavier de l'editeur Rose Studio, sur la HAL.
#
# Lie l'UI REELLE du depot (calculatrice/ui6.c, portee sur hal.h) a l'EADK
# simulee (stub_clavier.c, evenements lus sur stdin) et au moteur Mini Rose
# construit par la MEME chaine que le banc de parite
# (calculatrice/tests_hal/construire_moteur.sh).
set -e
cd "$(dirname "$0")"
R=/home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release
W=${W:-/tmp/opencode/clavier_hal}
EADK_INC=${EADK_INC:-/tmp/opencode/nwa/epsilon/epsilon/eadk/include/eadk}
CF="--target=arm-none-eabi -mcpu=cortex-m7 -mthumb -ffreestanding -fno-builtin -Os \
 -fshort-enums -mfloat-abi=hard -mfpu=fpv5-sp-d16 -I$R/calculatrice -Wno-inline-asm"

# 1. moteur abaisse en Thumb + runtime + graphique + entree de test
FIX=${FIX:-/tmp/opencode/fix25/opt.elf} \
  "$R/calculatrice/tests_hal/construire_moteur.sh" "$W"

# 2. en-tetes generes depuis les sources uniques du depot
python3 gen_exemples.py "$R/calculatrice/exemples_dessin.rose" exemples_inc.h
python3 gen_inc.py "$R/jardins/graphique.rose" JARDIN_SOURCE jardin_inc.h

# 3. UI portee sur la HAL + stockage embarque + EADK simulee
clang $CF -I"$W" -I. -c "$R/calculatrice/ui6.c" -o ui_kb.o
clang $CF -I"$W" -I. -c "$R/calculatrice/externes_embarques.c" -o externes_embarques.o
# PLATFORM_DEVICE=1 : le stub fournit eadk_timing_millis (comme le noyau)
clang $CF -DPLATFORM_DEVICE=1 -I"$EADK_INC" -c "$R/calculatrice/hal_eadk.c" -o hal_eadk_clavier.o
clang $CF -DPLATFORM_DEVICE=1 -I"$EADK_INC" -c stub_clavier.c -o stub_clavier.o

ld.lld -Ttext=0x10000 -e _start "$W/crt_test.o" ui_kb.o externes_embarques.o \
  "$W/rose_app5.o" "$W/runtime_app5.o" "$W/runtime_valeurs5.o" "$W/graph6.o" \
  hal_eadk_clavier.o stub_clavier.o -o clavier.elf
echo "clavier.elf construit ($(stat -c%s clavier.elf) o)"

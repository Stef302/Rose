#!/bin/bash
# build_clavier.sh -- banc qemu du clavier de l'editeur Rose Studio.
# Lie l'UI REELLE du depot (calculatrice/ui6.c) a l'EADK simulee
# (stub_clavier.c, evenements lus sur stdin) et a l'interpreteur deja construit
# (objets _final.o de /tmp/opencode/studio_final, memes sources .rose que HEAD).
set -e
cd "$(dirname "$0")"
R=/home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release
S=/tmp/opencode/studio_final
CF="--target=arm-none-eabi -mcpu=cortex-m7 -mthumb -ffreestanding -fno-builtin -Os \
 -fshort-enums -mfloat-abi=hard -mfpu=fpv5-sp-d16 -DPLATFORM_DEVICE=1 \
 -I/tmp/opencode/nwa/epsilon/epsilon/eadk/include/eadk -I$S"

clang $CF -c "$R/calculatrice/ui6.c" -o ui_kb.o
clang $CF -c stub_clavier.c -o stub_clavier.o
ld.lld -Ttext=0x10000 -e _start /tmp/opencode/phase2/crt_cap.o ui_kb.o \
  $S/runtime_app_final.o $S/runtime_valeurs_final.o $S/runtime_graph_final.o \
  $S/rose_app_final.o stub_clavier.o -o clavier.elf
echo "clavier.elf construit ($(stat -c%s clavier.elf) o)"

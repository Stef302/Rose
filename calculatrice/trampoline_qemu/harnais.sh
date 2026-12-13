#!/bin/bash
# harnais.sh -- preuve qemu de Mini Rose TRQ (appel draw_string par la table
# trampoline userland). Voir rose/docs/TRAMPOLINE_0x90020038.md.
#
# mini_rose_trq.nwa porte UNE relocation R_ARM_ABS32 sur `stub_draw_table`,
# une VARIABLE qui contient le pointeur de fonction -- exactement la forme de
# la table EADK ([0x90020038] contient le pointeur draw_string). stub_draw.o
# la définit et écrit sur stdout les arguments reçus par l'appel :
#   D <texte> point=<x|y<<16> grand=<n> coul=<n> fond=<n>
#
# Prérequis : clang (cible ARM), ld.lld, qemu-arm-static.
set -e
cd "$(dirname "$0")"
CF="--target=arm-none-eabi -mcpu=cortex-m7 -mthumb -ffreestanding -fno-builtin
    -Os -fomit-frame-pointer -mfloat-abi=hard -mfpu=fpv5-sp-d16"
clang $CF -c stub_draw.c -o stub_draw.o
ld.lld -Ttext=0x10000 -e main mini_rose_trq.nwa stub_draw.o -o trq.elf
timeout 30 qemu-arm-static ./trq.elf

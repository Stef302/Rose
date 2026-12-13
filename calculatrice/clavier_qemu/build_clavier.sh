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

# 4. .nwa COMPLET de Rose Studio (UI portee + moteur + HAL EADK), valide par
#    nwlink : c'est l'artefact de l'appareil, produit hors du depot.
NWL=${NWL:-/tmp/opencode/nwa/nwlink/bin/nwlink}
if [ -e "$NWL" ] && command -v node >/dev/null 2>&1; then
  python3 - "$W/icon.png" <<'PY'
import struct, sys, zlib
w, h = 55, 56
raw = b"".join(b"\x00" + bytes([200, 30, 60]) * w for _ in range(h))
def bloc(t, d):
    c = struct.pack(">I", len(d)) + t + d
    return c + struct.pack(">I", zlib.crc32(t + d) & 0xFFFFFFFF)
png = (b"\x89PNG\r\n\x1a\n" + bloc(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 2, 0, 0, 0))
       + bloc(b"IDAT", zlib.compress(raw)) + bloc(b"IEND", b""))
open(sys.argv[1], "wb").write(png)
PY
  node "$NWL" png-icon-o "$W/icon.png" "$W/icon.o"
  clang $CF -I"$W" -I. -c "$R/calculatrice/app_metadata.c" -o app_metadata.o
  ld.lld -r ui_kb.o externes_embarques.o app_metadata.o "$W/rose_app5.o" \
    "$W/runtime_app5.o" "$W/runtime_valeurs5.o" "$W/graph6.o" \
    hal_eadk_clavier.o "$W/icon.o" -o "$W/rose_studio_hal.nwa"
  echo "   .nwa complet : $(node "$NWL" nwa-name "$W/rose_studio_hal.nwa")"
  printf 'HAL!' > "$W/donnees.bin"
  node "$NWL" nwa-bin "$W/rose_studio_hal.nwa" "$W/rose_studio_hal.bin" --external-data "$W/donnees.bin"
  node "$NWL" nwa-elf "$W/rose_studio_hal.nwa" "$W/rose_studio_hal.elf" --external-data "$W/donnees.bin"
  echo "   .nwa $(stat -c%s "$W/rose_studio_hal.nwa") o, .bin $(stat -c%s "$W/rose_studio_hal.bin") o"
fi

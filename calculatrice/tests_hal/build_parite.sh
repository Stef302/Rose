#!/bin/bash
# build_parite.sh -- banc de parite HAL de Mini Rose (calculatrice/).
#
# Construit le MEME moteur Rose (app5.rose + hal.rose + externes_calc5.rose)
# abaisse en Thumb, le lie a DEUX backends HAL, execute les deux sous
# qemu-arm-static et compare leurs journaux a l'octet pres :
#
#   harnais_eadk.elf : hal_eadk.c + EADK simulee (stub_eadk_hal.c)
#   harnais_hote.elf : hal_hote.c (hote terminal)
#
# Prerequis (outils de la machine, pas du depot) :
#   FIX       compilateur Rose 0.1.98 (fix25.elf / opt.elf)
#   EADK_INC  dossier contenant eadk.h (depot epsilon NumWorks)
#   clang, ld.lld, llvm-mc, qemu-arm-static, python3
# Usage :
#   ./build_parite.sh [dossier_de_travail]
# Tout le travail se fait hors du depot (defaut /tmp/opencode/hal_parite).
set -e

R=$(cd "$(dirname "$0")/../.." && pwd)
W=${1:-/tmp/opencode/hal_parite}
FIX=${FIX:-/tmp/opencode/fix25/opt.elf}
EADK_INC=${EADK_INC:-/tmp/opencode/nwa/epsilon/epsilon/eadk/include/eadk}
SCOPE="systemd-run --user --scope -q -p MemoryMax=4G -p MemorySwapMax=0"
CF="--target=arm-none-eabi -mcpu=cortex-m7 -mthumb -ffreestanding -fno-builtin -Os \
 -fshort-enums -mfloat-abi=hard -mfpu=fpv5-sp-d16 -I$R/calculatrice -Wno-inline-asm"
OUTILS=$R/calculatrice/tests_hal/outils

# Jamais deux compilations C0 en parallele.
if pgrep -f "build_shards" >/dev/null 2>&1; then
  echo "build_shards tourne deja : compiler en parallele est interdit." >&2
  exit 1
fi
for f in "$FIX" "$EADK_INC/eadk.h"; do
  [ -e "$f" ] || { echo "prerequis manquant : $f" >&2; exit 1; }
done

rm -rf "$W"
mkdir -p "$W"
cd "$W"

echo "== 1. rejeu d'evenements (une seule table, deux encodages)"
python3 "$OUTILS/gen_replay.py" "$OUTILS/evenements.txt" .

echo "== 2. moteur Rose -> RIR -> Thumb"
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

echo "== 3. objets C communs (moteur + runtime + graphique)"
clang $CF -c "$R/calculatrice/runtime_app5.c" -o runtime_app5.o
clang $CF -c "$R/calculatrice/runtime_valeurs5.c" -o runtime_valeurs5.o
clang $CF -c "$R/calculatrice/calculatrice_runtime_graph6.c" -o graph6.o
clang $CF -c "$R/calculatrice/tests_hal/crt_test.c" -o crt_test.o
clang $CF -c "$R/calculatrice/tests_hal/harnais_hal.c" -o harnais_hal_eadk.o
clang $CF -DHAL_HOTE -c "$R/calculatrice/tests_hal/harnais_hal.c" -o harnais_hal_hote.o

echo "== 4. backend EADK (NumWorks)"
clang $CF -I"$EADK_INC" -c "$R/calculatrice/hal_eadk.c" -o hal_eadk.o
clang $CF -I"$EADK_INC" -c "$R/calculatrice/tests_hal/stub_eadk_hal.c" -o stub_eadk_hal.o
clang $CF -I"$EADK_INC" -c replay_eadk.c -o replay_eadk.o
ld.lld -Ttext=0x10000 -e _start crt_test.o harnais_hal_eadk.o rose_app5.o \
  runtime_app5.o runtime_valeurs5.o graph6.o hal_eadk.o stub_eadk_hal.o replay_eadk.o \
  -o harnais_eadk.elf
qemu-arm-static ./harnais_eadk.elf > journal_eadk.txt
echo "   journal EADK : $(wc -l < journal_eadk.txt) lignes"

echo "== 5. backend hote terminal"
clang $CF -DHAL_HOTE -c "$R/calculatrice/hal_hote.c" -o hal_hote.o
clang $CF -DHAL_HOTE -c replay_hote.c -o replay_hote.o
ld.lld -Ttext=0x10000 -e _start crt_test.o harnais_hal_hote.o rose_app5.o \
  runtime_app5.o runtime_valeurs5.o graph6.o hal_hote.o replay_hote.o \
  -o harnais_hote.elf
qemu-arm-static ./harnais_hote.elf < /dev/null > journal_hote.txt
echo "   journal hote : $(wc -l < journal_hote.txt) lignes"

echo "== 6. parite (diff a l'octet pres)"
if diff -u journal_eadk.txt journal_hote.txt; then
  echo "PARITE OK : journaux identiques ($(md5sum journal_eadk.txt | cut -d' ' -f1))"
else
  echo "PARITE ECHOUEE" >&2
  exit 1
fi

echo "== 7. non-regression : les tests de reference (calculatrice/tests/*.rose)"
python3 "$OUTILS/gen_tests.py" "$R/calculatrice/tests" tests_sources.h
clang $CF -I. -c "$R/calculatrice/tests_hal/harnais_tests.c" -o harnais_tests.o
mkdir -p avant
# reference AVANT la HAL : le commit qui precede l'introduction de hal.rose
# (stable meme si d'autres commits arrivent ensuite).
BASE=$(git -C "$R" rev-parse "$(git -C "$R" log --format=%H -1 -- calculatrice/hal.rose)^")
echo "   reference : $BASE"
git -C "$R" show "$BASE:calculatrice/app5.rose" > avant/app5.rose
git -C "$R" show "$BASE:calculatrice/externes_calc5.rose" > avant/externes_calc5.rose
git -C "$R" show "$BASE:calculatrice/calculatrice_runtime_graph6.c" > avant/graph6.c
cat avant/app5.rose avant/externes_calc5.rose > avant/moteur.rose
"$FIX" rir avant/moteur.rose > avant/moteur.rir
python3 "$OUTILS/rir_litteral.py" avant/moteur.rir avant/moteur_rir.rose
cat "$R/compilateur/emetteur_thumb_arm.rose" \
    "$R/compilateur/abaissement_rir_arm.rose" \
    avant/moteur_rir.rose "$OUTILS/pilote_arm.rose" > avant/prog.rose
$SCOPE "$FIX" aot avant/prog.rose -o avant/prog_aot
(cd avant && ./prog_aot > manifeste.txt && python3 "$OUTILS/gen_s.py" < manifeste.txt \
  && llvm-mc --triple=thumbv7 -filetype=obj rose_app.s -o rose_app.o)
clang $CF -I"$EADK_INC" -c avant/graph6.c -o avant/graph6.o
ld.lld -Ttext=0x10000 -e _start crt_test.o harnais_tests.o avant/rose_app.o \
  runtime_app5.o runtime_valeurs5.o avant/graph6.o stub_eadk_hal.o replay_eadk.o \
  -o tests_avant.elf
qemu-arm-static ./tests_avant.elf > journal_tests_avant.txt
ld.lld -Ttext=0x10000 -e _start crt_test.o harnais_tests.o rose_app5.o \
  runtime_app5.o runtime_valeurs5.o hal_hote.o replay_hote.o \
  -o tests_apres.elf
qemu-arm-static ./tests_apres.elf < /dev/null > journal_tests_apres.txt
# meme moteur, mais backend EADK : le journal doit etre identique a l'ANCIEN
# chemin direct (captures UI identiques, y compris les lignes R de l'EADK).
ld.lld -Ttext=0x10000 -e _start crt_test.o harnais_tests.o rose_app5.o \
  runtime_app5.o runtime_valeurs5.o hal_eadk.o stub_eadk_hal.o replay_eadk.o \
  -o tests_apres_eadk.elf
qemu-arm-static ./tests_apres_eadk.elf > journal_tests_apres_eadk.txt
echo "   avant     : $(grep -c 'erreur=0' journal_tests_avant.txt)/$(wc -l < journal_tests_avant.txt) sans erreur"
echo "   apres     : $(grep -c 'erreur=0' journal_tests_apres.txt)/$(wc -l < journal_tests_apres.txt) sans erreur"
echo "   apres EADK: $(grep -c 'erreur=0' journal_tests_apres_eadk.txt)/$(wc -l < journal_tests_apres_eadk.txt) sans erreur"
if diff -u journal_tests_avant.txt journal_tests_apres.txt; then
  echo "NON-REGRESSION OK : les $(wc -l < journal_tests_apres.txt) tests rendent exactement pareil"
else
  echo "NON-REGRESSION ECHOUEE" >&2
  exit 1
fi
if diff -u journal_tests_avant.txt journal_tests_apres_eadk.txt; then
  echo "CAPTURES EADK OK : ancien chemin direct et nouveau chemin HAL identiques"
else
  echo "CAPTURES EADK DIFFERENTES" >&2
  exit 1
fi

echo "== 8. .nwa NumWorks du backend EADK (format valide par nwlink)"
NWL=${NWL:-/tmp/opencode/nwa/nwlink/bin/nwlink}
if [ -e "$NWL" ] && command -v node >/dev/null 2>&1; then
  # icone 55x56 generee (aucun binaire dans le depot)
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
  # PLATFORM_DEVICE=1 : la vraie EADK (eadk_timing_millis est une fonction)
  clang $CF -DPLATFORM_DEVICE=1 -I"$EADK_INC" -c "$R/calculatrice/tests_hal/nwa_main.c" -o nwa_main.o
  clang $CF -DPLATFORM_DEVICE=1 -I"$EADK_INC" -c "$R/calculatrice/hal_eadk.c" -o hal_eadk_device.o
  node "$NWL" png-icon-o icon.png icon.o
  ld.lld -r nwa_main.o rose_app5.o runtime_app5.o runtime_valeurs5.o hal_eadk_device.o icon.o \
    -o mini_rose_hal.nwa
  echo "   nom : $(node "$NWL" nwa-name mini_rose_hal.nwa)"
  # donnees externes : le backend EADK expose eadk_external_data (stockage
  # en lecture du contrat HAL) ; nwlink exige donc un fichier de donnees.
  printf 'HAL!' > donnees.bin
  node "$NWL" nwa-bin mini_rose_hal.nwa mini_rose_hal.bin --external-data donnees.bin
  node "$NWL" nwa-elf mini_rose_hal.nwa mini_rose_hal.elf --external-data donnees.bin
  echo "   .nwa $(stat -c%s mini_rose_hal.nwa) o, .bin $(stat -c%s mini_rose_hal.bin) o"
else
  echo "   nwlink ou node absent : .nwa non construit (parite et tests deja prouves)"
fi

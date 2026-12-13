#!/usr/bin/env bash
# construire.sh -- construit l'app de test « Rose Stockage » (.nwa).
#
# Chaine du depot :
#   1. fix25.elf rir   rose_stockage.rose
#   2. rir_litteral.py RIR -> litteral Rose
#   3. fix25.elf aot   (emetteur Thumb ARM)  sous systemd-run (4 Gio max)
#   4. gen_s.py        manifeste -> rose_app.s
#   5. llvm-mc         rose_app.s -> rose_app.o (Thumb)
#   6. clang           stockage_runtime.c -> stockage_runtime.o (EADK)
#   7. nwlink png-icon-o  icone 55x56 -> icon.o
#   8. ld.lld -r       runtime.o + rose_app.o + icon.o -> rose_stockage.nwa
#   9. nwlink          nwa-name / nwa-bin / nwa-elf (validation)
#
# Usage : ./construire.sh [dossier_de_travail]
# Tout le travail se fait hors du depot (defaut /tmp/opencode/stockage_rose_build).
set -euo pipefail

R=$(cd "$(dirname "$0")/../.." && pwd)
W=${1:-/tmp/opencode/stockage_rose_build}
FIX=${FIX:-/tmp/opencode/fix25/opt.elf}
NWL=${NWL:-/tmp/opencode/nwa/nwlink/bin/nwlink}
EADK_INC=${EADK_INC:-/tmp/opencode/nwa/epsilon/epsilon/eadk/include/eadk}
OUTILS=$R/calculatrice/tests_hal/outils
SCOPE="systemd-run --user --scope -q -p MemoryMax=4G -p MemorySwapMax=0"
CF="--target=arm-none-eabi -mcpu=cortex-m7 -mthumb -ffreestanding -fno-builtin -Os \
 -fshort-enums -mfloat-abi=hard -mfpu=fpv5-sp-d16 -Wno-inline-asm"

for f in "$FIX" "$NWL" "$EADK_INC/eadk.h"; do
  [ -e "$f" ] || { echo "prerequis manquant : $f" >&2; exit 1; }
done
command -v clang ld.lld llvm-mc node python3 >/dev/null || {
  echo "outil manquant (clang, ld.lld, llvm-mc, node, python3)" >&2; exit 1; }
# Jamais deux compilations C0 en parallele.
if pgrep -f "build_shards" >/dev/null 2>&1; then
  echo "build_shards tourne deja : compiler en parallele est interdit." >&2
  exit 1
fi

rm -rf "$W"
mkdir -p "$W"
cd "$W"

echo "== 1. RIR de rose_stockage.rose"
"$FIX" rir "$R/calculatrice/stockage_rose/rose_stockage.rose" > stockage.rir
python3 "$OUTILS/rir_litteral.py" stockage.rir stockage_rir.rose

echo "== 2. abaissement RIR -> ARM et AOT fix25 (systemd-run 4G)"
cat "$R/compilateur/emetteur_thumb_arm.rose" \
    "$R/compilateur/abaissement_rir_arm.rose" \
    stockage_rir.rose "$OUTILS/pilote_arm.rose" > prog.rose
$SCOPE "$FIX" aot prog.rose -o prog_aot
./prog_aot > manifeste.txt
grep -E '^(DIAG|TAILLE|ENTRY)' manifeste.txt

echo "== 3. manifeste -> assembleur -> objet Thumb"
python3 "$OUTILS/gen_s.py" < manifeste.txt
llvm-mc --triple=thumbv7 -filetype=obj rose_app.s -o rose_app.o

echo "== 4. runtime C (EADK)"
clang $CF -DPLATFORM_DEVICE=1 -I"$EADK_INC" \
  -c "$R/calculatrice/stockage_rose/stockage_runtime.c" -o stockage_runtime.o

echo "== 5. icone 55x56 -> icon.o"
python3 - "$W/icon.png" <<'PY'
import struct, sys, zlib
w, h = 55, 56
def px(x, y):
    dx, dy = x - 27, y - 27
    d2 = dx * dx + dy * dy
    if d2 <= 18 * 18:
        # petales simples : anneaux rouges/blancs
        if d2 <= 5 * 5:
            return (255, 220, 90)
        if (d2 // 30) % 2 == 0:
            return (200, 30, 60)
        return (255, 120, 140)
    return (20, 20, 40)
raw = b"".join(b"\x00" + b"".join(bytes(px(x, y)) for x in range(w)) for y in range(h))
def bloc(t, d):
    c = struct.pack(">I", len(d)) + t + d
    return c + struct.pack(">I", zlib.crc32(t + d) & 0xFFFFFFFF)
png = (b"\x89PNG\r\n\x1a\n" + bloc(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 2, 0, 0, 0))
       + bloc(b"IDAT", zlib.compress(raw)) + bloc(b"IEND", b""))
open(sys.argv[1], "wb").write(png)
PY
node "$NWL" png-icon-o icon.png icon.o

echo "== 6. liaison relogeable -> .nwa"
# Le runtime C passe en premier : il porte les attributs ARM (cortex-m7).
ld.lld -r stockage_runtime.o rose_app.o icon.o -o rose_stockage.nwa

echo "== 7. validation nwlink"
node "$NWL" nwa-name rose_stockage.nwa

echo "== 8. donnees externes d'essai (en-tete + reserve 0xFF)"
python3 - "$W/donnees_stockage.bin" <<'PY'
import sys
entete = b"ROSE-STOCKAGE-1\x00"
assert len(entete) == 16
open(sys.argv[1], "wb").write(entete + b"\xff" * 160)
PY
node "$NWL" nwa-bin rose_stockage.nwa rose_stockage.bin --external-data donnees_stockage.bin
node "$NWL" nwa-elf rose_stockage.nwa rose_stockage.elf --external-data donnees_stockage.bin

cp rose_stockage.nwa "$R/calculatrice/stockage_rose/rose_stockage.nwa"
cp donnees_stockage.bin "$R/calculatrice/stockage_rose/donnees_stockage.bin"
echo "== OK"
echo "nwa  : $(stat -c%s "$R/calculatrice/stockage_rose/rose_stockage.nwa") o  sha256 $(sha256sum "$R/calculatrice/stockage_rose/rose_stockage.nwa" | cut -d' ' -f1)"
echo "data : $(stat -c%s "$R/calculatrice/stockage_rose/donnees_stockage.bin") o"
echo "bin  : $(stat -c%s rose_stockage.bin) o"

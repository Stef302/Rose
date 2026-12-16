#!/usr/bin/env bash
# emit_win_pe.sh — émet le PE Windows à partir du RIR réassemblé (shards).
#
# Usage : emit_win_pe.sh <RIR_ASSEMBLE> <EMETTEUR_PE> <SORTIE_DIR>
#
# Étapes :
#   1. Émettre le PE à partir du RIR (avec l'émetteur PE x64).
#   2. Valider le PE (PE32+ console x86-64, >= 1 Mio).
#   3. Poser l'icône fleur (rose/rose.ico) dans le PE.
#   4. Copier vers rose.exe.
set -euo pipefail

RIR="$1"
EMIT="$2"
SORTIE="$3"

mkdir -p "$SORTIE"

echo "=== 1. Émission du PE à partir du RIR ==="
echo "RIR : $RIR ($(stat -c%s "$RIR") octets)"
echo "Émetteur : $EMIT"
timeout 600 "$EMIT" "$RIR" > "$SORTIE/rose_complet.exe" 2> "$SORTIE/rose_complet.exe.err" || {
  echo "ÉCHEC émission PE" >&2
  cat "$SORTIE/rose_complet.exe.err" >&2
  exit 1
}
echo "PE émis : $(stat -c%s "$SORTIE/rose_complet.exe") octets"

echo "=== 2. Validation du PE ==="
python3 - "$SORTIE/rose_complet.exe" <<'PY'
import pathlib, struct, sys
b = pathlib.Path(sys.argv[1]).read_bytes()
errs = []
if b[:2] != b"MZ": errs.append("magic MZ absent")
pe = struct.unpack_from("<I", b, 0x3C)[0] if len(b) >= 0x40 else 0
if pe + 70 > len(b) or b[pe:pe+4] != b"PE\0\0":
    errs.append("signature PE absente")
else:
    if struct.unpack_from("<H", b, pe+4)[0] != 0x8664: errs.append("machine != 0x8664")
    if struct.unpack_from("<H", b, pe+24)[0] != 0x20B: errs.append("magic != 0x20B")
    if struct.unpack_from("<H", b, pe+24+68)[0] != 3: errs.append("subsystem != 3 (console)")
if len(b) < 1_000_000: errs.append("moteur trop petit (%d o)" % len(b))
if errs:
    print("PE INVALIDE : " + "; ".join(errs), file=sys.stderr)
    sys.exit(1)
print("PE valide : %d o, PE32+ console x86-64" % len(b))
PY

echo "=== 3. Pose de l'icône fleur ==="
python3 scripts/icone_pe.py "$SORTIE/rose_complet.exe" rose/rose.ico --sortie "$SORTIE/rose.exe"
echo "Icône posée : $(stat -c%s "$SORTIE/rose.exe") octets"

echo "=== SUCCÈS ==="
echo "PE Windows émis, validé, icône posée : $SORTIE/rose.exe"

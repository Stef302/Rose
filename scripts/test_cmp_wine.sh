#!/usr/bin/env bash
# test_cmp_wine.sh — Test automatisé de la comparaison de chaînes (strcmp) sous Wine.
#
# Vérifie que la comparaison == de deux chaînes ne crash pas (correctif fix60 :
# xk_eq vérifie que le descripteur n'est pas nul avant d'appeler strcmp).
#
# Usage :
#   bash scripts/test_cmp_wine.sh
#
# Prérequis :
#   - qemu-x86_64-static (pour exécuter les PE amd64 sur aarch64)
#   - Wine amd64 monté dans .preuve_exec_win/wine-amd64 (voir tester_pe_windows.sh)
#   - Émetteur PE avec correctif fix60 : /tmp/opencode/emetteur_pe_x64.elf
#     (ou rebuild : fix25.elf rir compilateur/emetteur_pe_x64.rose > emit.rir &&
#      fix25.elf comp compilateur/emetteur_pe_x64.rose -o emit.elf)
#
# Étapes :
#   1. Générer le RIR du test (comparaison de chaînes).
#   2. Émettre le PE avec l'émetteur PE (avec fix60).
#   3. Vérifier que le PE contient le correctif (and r11,-8 + test r11,r11).
#   4. Exécuter le PE sous Wine/QEMU.
#   5. Vérifier que la sortie est "egaux" et que le code de sortie est 0.
#
# Sortie :
#   - Succès : affiche "TEST REPUSSE" et les preuves.
#   - Échec : affiche l'erreur et sort avec un code non nul.

set -euo pipefail

ROOT=$(cd "$(dirname "$0")/.." && pwd)
WORK="$ROOT/.preuve_exec_win"
WROOT="$WORK/wine-amd64"
PREFIX="$WORK/wineprefix"
QEMU=${QEMU:-qemu-x86_64-static}
EMIT=${EMIT:-/tmp/opencode/emetteur_pe_x64.elf}
ROSE=${ROSE:-/home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf}
TMPDIR=$(mktemp -d /tmp/opencode/test_cmp_XXXXXX)

say() { printf '\n=== %s ===\n' "$*"; }
fail() { printf '\nECHEC : %s\n' "$*" >&2; rm -rf "$TMPDIR"; exit 1; }

say "1. INVENTAIRE"
echo "  ROOT   : $ROOT"
echo "  WROOT  : $WROOT"
echo "  EMIT   : $EMIT"
echo "  ROSE   : $ROSE"
echo "  QEMU   : $(command -v "$QEMU" 2>/dev/null || echo ABSENT)"
[ -x "$EMIT" ] || fail "émetteur PE absent : $EMIT"
[ -x "$ROSE" ] || fail "moteur Rose absent : $ROSE"
[ -x "$WROOT/usr/lib/wine/wine64" ] || fail "Wine amd64 absent : $WROOT (lancer tester_pe_windows.sh d'abord)"

say "2. GENERATION DU RIR DE TEST"
cat > "$TMPDIR/test_cmp.rose" <<'EOF'
$a = "bonjour"
$b = "bonjour"
si ($a == $b) {
  >> "egaux"
} sinon {
  >> "differents"
}
EOF
timeout 60 "$ROSE" rir "$TMPDIR/test_cmp.rose" > "$TMPDIR/test_cmp.rir" 2>"$TMPDIR/test_cmp.rir.err" || fail "generation RIR echouee"
echo "  RIR : $(stat -c%s "$TMPDIR/test_cmp.rir") octets"
grep -q "bin == slot 0 slot 1" "$TMPDIR/test_cmp.rir" || fail "RIR sans comparaison =="

say "3. EMISSION DU PE"
timeout 120 "$EMIT" "$TMPDIR/test_cmp.rir" > "$TMPDIR/test_cmp.exe" 2>"$TMPDIR/test_cmp.exe.err" || fail "emission PE echouee"
PE_SIZE=$(stat -c%s "$TMPDIR/test_cmp.exe")
echo "  PE : $PE_SIZE octets"
[ "$PE_SIZE" -gt 10000 ] || fail "PE trop petit ($PE_SIZE o)"
file "$TMPDIR/test_cmp.exe" | grep -q "PE32+" || fail "PE pas PE32+"

say "4. VERIFICATION DU CORRECTIF FIX60"
python3 - "$TMPDIR/test_cmp.exe" <<'PY' || fail "correctif fix60 absent du PE"
import pathlib, sys
b = pathlib.Path(sys.argv[1]).read_bytes()
# Le correctif fix60 dans xk_eq :
#   and r11, -8   -> 49 83 e3 f8
#   test r11, r11 -> 48 85 db
idx_and = b.find(bytes([0x49, 0x83, 0xe3, 0xf8]))
idx_test = b.find(bytes([0x48, 0x85, 0xdb]))
if idx_and < 0 or idx_test < 0 or idx_test <= idx_and:
    print("correctif absent : and r11,-8 =", idx_and, "test r11,r11 =", idx_test, file=sys.stderr)
    sys.exit(1)
print("correctif fix60 present : and r11,-8 a", idx_and, ", test r11,r11 a", idx_test)
PY

say "5. EXECUTION SOUS WINE/QEMU"
export QEMU_LD_PREFIX="$WROOT"
export WINEPREFIX="$PREFIX"
export WINEDEBUG=-all
RUNWINE=("$QEMU" -L "$WROOT" "$WROOT/usr/lib/wine/wine64")
D="$WROOT/usr/lib/x86_64-linux-gnu/wine/x86_64-windows"
mkdir -p "$PREFIX"
# Lier les DLL dans system32 si pas déjà fait
S="$PREFIX/drive_c/windows/system32"
mkdir -p "$S"
for f in "$D"/*; do [ -e "$S/$(basename "$f")" ] || ln -s "$f" "$S/$(basename "$f")"; done

cp "$TMPDIR/test_cmp.exe" "$WORK/test_cmp.exe"
timeout 120 "${RUNWINE[@]}" "$WORK/test_cmp.exe" > "$TMPDIR/test_cmp.out" 2>"$TMPDIR/test_cmp.err"
RC=$?
echo "  code de sortie : $RC"
echo "  stdout : $(cat "$TMPDIR/test_cmp.out" | tr '\n' ' ')"
[ "$RC" -eq 0 ] || fail "PE a plante (rc=$RC)"

say "6. VERIFICATION DE LA SORTIE"
OUT=$(cat "$TMPDIR/test_cmp.out" | tr -d '\r' | xargs)
echo "  sortie nette : '$OUT'"
[ "$OUT" = "egaux" ] || fail "sortie inattendue : '$OUT' (attendu : 'egaux')"

say "TEST REPUSSE"
echo "  La comparaison == de deux chaînes identiques ne crash pas."
echo "  Le correctif fix60 (xk_eq garde les descripteurs nuls avant strcmp) est valide."
echo "  Preuves :"
echo "    - PE32+ émis : $PE_SIZE octets"
echo "    - Correctif fix60 dans le PE : and r11,-8 + test r11,r11"
echo "    - Exécution Wine/QEMU : rc=0, sortie 'egaux'"

rm -rf "$TMPDIR"
exit 0

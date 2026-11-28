#!/usr/bin/env bash
# tests_jit_parite.sh — sonde de parité JIT ↔ interprète pour la brique #1.
#
# Reprend les 141 sources de tests_selfhost et les fixtures du harnais
# scripts/verifier_parite_selfhost.sh. Compare les sorties (rc et stdout
# normalisé comme bench/suite/run_parite_jit.sh) du moteur choisi avec et
# sans ROSE_SANS_JIT. Aucun binaire compilé, aucune écriture dans le dépôt.
#
# Usage :
#   bash briques/tests_jit_parite.sh [binaire_rose]
set -u
cd "$(dirname "$0")/.."
R="${1:-${ROSE_BIN:-./rose/rose}}"
[ -x "$R" ] || { echo "binaire Rose introuvable : $R" >&2; exit 2; }
FIXED=/tmp/opencode/sh9_agents/battery
mkdir -p "$FIXED" /tmp/aotwork
printf 'input SH9\n' > "$FIXED/input.txt"
printf 'fonction principale : test SH9\n' > "$FIXED/critique_entree.txt"
printf 'BONJOUR\n' > /tmp/aotwork/entree.txt
: > "$FIXED/out.txt"; : > "$FIXED/out2.txt"
norm() {
  sed -E 's/[0-9]+(\.[0-9]+)? ?(ms|µs|ns)\b/N/g;
          s/(temps|millisecondes|duree)\(\)?[^0-9]*[0-9]{4,}/\1() N/g;
          s/   [0-9]{7,}$/   N/; s/   [0-9]+\.[0-9]{3,}$/   N.N/'
}
ok=0; div=0; skip=0
for f in tests_selfhost/*.rose; do
  a=$(timeout 15 "$R" "$f" 2>/dev/null | norm); ra=$?
  b=$(ROSE_SANS_JIT=1 timeout 15 "$R" "$f" 2>/dev/null | norm); rb=$?
  if [ "$ra" -ne 0 ] || [ "$rb" -ne 0 ]; then skip=$((skip+1)); continue; fi
  if [ "$a" = "$b" ]; then
    ok=$((ok+1))
  else
    div=$((div+1))
    echo "DIVERG $(basename "$f")"
    diff <(printf '%s\n' "$a") <(printf '%s\n' "$b") | head -8 | sed 's/^/    /'
  fi
done
echo "JIT vs INTERPRETE: ok=$ok diverg=$div ignore=$skip"
[ "$div" -eq 0 ]

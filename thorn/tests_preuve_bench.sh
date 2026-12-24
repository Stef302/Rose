#!/usr/bin/env bash
# ═══════════════════════════════════════════════════════════════════════════
# thorn/tests_preuve_bench.sh — GARDE-FOU « PREUVE AVANT EXÉCUTION »
# ═══════════════════════════════════════════════════════════════════════════
# 1. Vérifie les certificats Thorn (thorn/preuve_bench.rose) : identités
#    BigInt exactes + termes de preuve re-soumis au noyau + rejets négatifs.
# 2. UNIQUEMENT si la preuve réussit, lance le banc de compétition
#    (bench/competition/run.py) qui vérifie RESULT avant chaque mesure.
#
# Usage : bash thorn/tests_preuve_bench.sh [--verify-only] [--langs ...]
# ═══════════════════════════════════════════════════════════════════════════
set -uo pipefail
RACINE="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$RACINE" || exit 1

ROSE="${ROSE_BIN:-/home/clausake/Stefan/ROSE/rose/target/release/rose}"
echo "=== ÉTAPE 1 : preuve Thorn (avant toute exécution de benchmark) ==="
timeout 600 "$ROSE" thorn/preuve_bench.rose > /tmp/opencode/preuve_bench.out 2>&1
rc=$?
cat /tmp/opencode/preuve_bench.out
if [[ $rc -ne 0 ]] || ! grep -q '^RESULTAT: OK$' /tmp/opencode/preuve_bench.out; then
  echo "PREUVE REFUSÉE (rc=$rc) : benchmark NON EXÉCUTÉ." >&2
  exit 1
fi

echo "=== ÉTAPE 2 : banc de compétition (RESULT vérifié avant chrono) ==="
python3 bench/competition/run.py "$@"

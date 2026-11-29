#!/usr/bin/env bash
# valider_chat.sh — protocole reproductible de LIA (chatbot Rose pur).
# Aucune écriture dans rose/src/, aucun .rs, aucun téléchargement de modèle,
# aucune prise du verrou C0 (la validation tourne sur l'oracle Rust).
set -uo pipefail
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
cd "$ROOT" || exit 1
ROSE="${ROSE_BIN:-/home/clausake/Stefan/ROSE/rose/rose}"
OUT=/tmp/opencode/lia_validation
mkdir -p "$OUT"
FAILED=0
pass() { echo "[PASS] $1"; }
bad()  { echo "[BLOQUE] $1"; FAILED=$((FAILED+1)); }

for f in briques/ia/chatbot.rose briques/ia/demo_chat.rose briques/tests_chatbot.rose; do
  if "$ROSE" verif "$f" > "$OUT/verif.txt" 2>&1 && grep -q 'vérifié' "$OUT/verif.txt"; then
    pass "rose verif $f"
  else
    bad "rose verif $f ($(head -1 "$OUT/verif.txt"))"
  fi
done

if ROSE_SANS_JIT=1 "$ROSE" briques/tests_chatbot.rose > "$OUT/tests.txt" 2>&1 \
   && grep -q 'TESTS CHATBOT VERTS : 50/50 cas' "$OUT/tests.txt"; then
  pass "50/50 tests chatbot (oracle Rust, interprète)"
else
  bad "tests chatbot : $(tail -2 "$OUT/tests.txt")"
fi

if ROSE_SANS_JIT=1 "$ROSE" briques/ia/demo_chat.rose > "$OUT/demo.txt" 2>&1; then
  if grep -q '10 echanges, 1 refus explicite' "$OUT/demo.txt" \
     && grep -q 'Je ne sais pas' "$OUT/demo.txt" \
     && grep -q 'Suite :' "$OUT/demo.txt"; then
    pass "démo 10 tours, refus + contexte réels"
    grep -E '^TOUR|^  LIA|^TOTAL' "$OUT/demo.txt" | head -8
  else
    bad "démo : contenus manquants"
  fi
else
  bad "démo : exécution"
fi

"$ROSE" rir compilateur/emetteur.rose > "$OUT/pf1.rir" 2> "$OUT/pf1.err"
"$ROSE" rir compilateur/emetteur.rose > "$OUT/pf2.rir" 2> "$OUT/pf2.err"
h1=$(md5sum "$OUT/pf1.rir" | cut -d' ' -f1)
h2=$(md5sum "$OUT/pf2.rir" | cut -d' ' -f1)
if [[ "$h1" = b3ed9262dd54776a6dbd07bc12368d0e && "$h1" = "$h2" ]] \
   && cmp -s "$OUT/pf1.rir" "$OUT/pf2.rir" && [[ ! -s "$OUT/pf1.err" ]]; then
  pass "point fixe b3ed9262 × 2 (263 520 o, cmp=0)"
else
  bad "point fixe $h1 / $h2"
fi

changed=$(git status --short | grep -E '\.rs$|huggingface|\.bin$|\.safetensors$' | head -5 || true)
if [[ -z "$changed" ]]; then
  pass "aucun .rs, aucun poids modifié"
else
  bad "fichiers suspects : $changed"
fi

if [[ $FAILED -eq 0 ]]; then echo "VERDICT : OK"; else echo "VERDICT : PARTIEL ($FAILED blocage(s))"; fi
exit $FAILED

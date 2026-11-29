#!/usr/bin/env bash
# verifier_llm_mini.sh — protocole reproductible de l'exploration LLM mini.
# Oracle Rose uniquement, mode interprète (ROSE_SANS_JIT=1),aucun build,
# aucun poids externe, aucun .rs modifié, aucun push.
set -uo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT" || exit 1
ROSE="${ROSE_BIN:-$ROOT/docs/telechargements/rose-aarch64-linux}"
OUT=/tmp/opencode/llm_mini_validation
mkdir -p "$OUT"
FAILED=0
pass() { echo "[PASS] $1"; }
bad()  { echo "[BLOQUE] $1"; FAILED=$((FAILED+1)); }
log()  { echo "  $*"; }

# 0. identité de l'oracle
if "$ROSE" version 2>&1 | grep -q 'Rose 0.1.73'; then
  pass "oracle Rose 0.1.73 : $ROSE"
else
  bad "oracle introuvable ou version inattendue : $ROSE"
fi

# 1. vérification syntaxique
for f in briques/ia/llm_mini.rose briques/tests_llm_mini.rose briques/ia/demo_llm_mini.rose; do
  if "$ROSE" verif "$f" > "$OUT/verif.txt" 2>&1 && grep -q 'vérifié' "$OUT/verif.txt"; then
    pass "rose verif $f"
  else
    bad "rose verif $f ($(head -1 "$OUT/verif.txt"))"
  fi
done

# 2. banc de 44 tests (interprète : JIT 0.1.73 écrase les variables appelantes)
if ROSE_SANS_JIT=1 "$ROSE" briques/tests_llm_mini.rose > "$OUT/tests.txt" 2>&1 \
   && grep -q 'TESTS LLM MINI VERTS : 44/44 cas' "$OUT/tests.txt"; then
  pass "44/44 tests LLM mini (oracle, interprète)"
  log "$(grep 'VERTS' "$OUT/tests.txt")"
else
  bad "tests LLM mini : $(tail -3 "$OUT/tests.txt")"
fi

# 3. démo et mesures réelles
if ROSE_SANS_JIT=1 "$ROSE" briques/ia/demo_llm_mini.rose > "$OUT/demo.txt" 2>&1; then
  pass "démo + mesures (oracle, interprète)"
  grep -E 'modele entiers|inf_1pos|inf_corpus|train_100pas|correct_|exp_|softmax_shift|mlp_' "$OUT/demo.txt" | while read -r l; do log "$l"; done
else
  bad "démo : $(tail -3 "$OUT/demo.txt")"
fi

# 4. point fixe de l'émetteur (source inchangée)
"$ROSE" rir compilateur/emetteur.rose > "$OUT/pf1.rir" 2>/dev/null
"$ROSE" rir compilateur/emetteur.rose > "$OUT/pf2.rir" 2>/dev/null
h1=$(md5sum "$OUT/pf1.rir" | cut -d' ' -f1)
h2=$(md5sum "$OUT/pf2.rir" | cut -d' ' -f1)
if [[ "$h1" = b3ed9262dd54776a6dbd07bc12368d0e && "$h1" = "$h2" ]]; then
  pass "point fixe b3ed9262dd54776a6dbd07bc12368d0e × 2 ($(stat -c%s "$OUT/pf1.rir") octets)"
else
  bad "point fixe $h1 / $h2"
fi

# 5. aucune modification Rust / poids
changed=$(git status --short | grep -E '\.rs$|huggingface|\.bin$|\.safetensors$' | head -5 || true)
if [[ -z "$changed" ]]; then
  pass "aucun .rs, aucun poids modifié"
else
  bad "fichiers suspects : $changed"
fi

if [[ $FAILED -eq 0 ]]; then echo "VERDICT : OK (exploration, pas un LLM fonctionnel)"; else echo "VERDICT : PARTIEL ($FAILED blocage(s))"; fi
exit $FAILED

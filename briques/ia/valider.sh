#!/usr/bin/env bash
# valider.sh — protocole reproductible de la brique IA légère (Rose pur).
# Aucune écriture dans rose/src/, aucun .rs, aucun téléchargement de modèle.
set -uo pipefail
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
cd "$ROOT" || exit 1
ROSE="${ROSE_BIN:-/home/clausake/Stefan/ROSE/rose/rose}"
MOTEUR="${MOTEUR_ELF:-/tmp/opencode/final_moteur.elf}"
OUT=/tmp/opencode/ia_validation_v29ia
mkdir -p "$OUT"
FAILED=0
pass() { echo "[PASS] $1"; }
bad()  { echo "[BLOQUE] $1"; FAILED=$((FAILED+1)); }
log()  { echo "  $*"; }

# 1. vérification syntaxique
for f in briques/ia/reseau.rose briques/ia/demo.rose briques/tests_ia.rose; do
  if "$ROSE" verif "$f" > "$OUT/verif.txt" 2>&1 && grep -q 'vérifié' "$OUT/verif.txt"; then
    pass "rose verif $f"
  else
    bad "rose verif $f ($(head -1 "$OUT/verif.txt"))"
  fi
done

# 2. banc de 41 tests (interprète : voir rose/docs/IA_LEGERE.md §8)
if ROSE_SANS_JIT=1 "$ROSE" briques/tests_ia.rose > "$OUT/tests.txt" 2>&1 \
   && grep -q 'TESTS IA VERTS : 41/41 cas' "$OUT/tests.txt"; then
  pass "41/41 tests IA (oracle Rust, interprète)"
else
  bad "tests IA : $(tail -2 "$OUT/tests.txt")"
fi

# 3. démonstration réelle XOR
if ROSE_SANS_JIT=1 "$ROSE" briques/ia/demo.rose > "$OUT/demo.txt" 2>&1; then
  e0=$(grep 'Erreur AVANT' "$OUT/demo.txt" | sed 's/.*: //')
  e1=$(grep 'Erreur APRES' "$OUT/demo.txt" | sed 's/.*: //')
  log "erreur AVANT=$e0  APRES=$e1"
  if grep -q 'Sauvegarde/chargement exact : vrai / vrai' "$OUT/demo.txt"; then
    pass "démo XOR + sauvegarde/chargement exacts"
  else
    bad "démo XOR : sauvegarde/chargement"
  fi
else
  bad "démo XOR : exécution"
fi

# 4. self-host C0 : concaténation des sources (importer non géré)
cat briques/ia/reseau.rose briques/ia/elf_corps.rose > "$OUT/elf_src.rose"
ROSE_SANS_JIT=1 "$ROSE" "$OUT/elf_src.rose" > "$OUT/elf_nat.txt" 2>&1
if [[ -x "$MOTEUR" ]]; then
  timeout 120 "$MOTEUR" "$OUT/elf_src.rose" > "$OUT/elf_self.txt" 2>&1
  rc=$?
  if [[ $rc -eq 0 ]] && cmp -s "$OUT/elf_nat.txt" "$OUT/elf_self.txt"; then
    pass "ELF self-host : rc=0, sortie octet-pour-octet = oracle"
    log "$(tr '\n' ' ' < "$OUT/elf_self.txt" | head -c 200)"
  else
    bad "ELF self-host : rc=$rc ; $(head -2 "$OUT/elf_self.txt")"
  fi
else
  bad "ELF self-host absent : $MOTEUR"
fi

# 5. point fixe de l'émetteur (source inchangée)
"$ROSE" rir compilateur/emetteur.rose > "$OUT/pf1.rir" 2>/dev/null
"$ROSE" rir compilateur/emetteur.rose > "$OUT/pf2.rir" 2>/dev/null
h1=$(md5sum "$OUT/pf1.rir" | cut -d' ' -f1)
h2=$(md5sum "$OUT/pf2.rir" | cut -d' ' -f1)
if [[ "$h1" = b3ed9262dd54776a6dbd07bc12368d0e && "$h1" = "$h2" ]]; then
  pass "point fixe b3ed9262 × 2"
else
  bad "point fixe $h1 / $h2"
fi

# 6. PE structurel (émetteur Rose pur, non modifié)
printf 'ecrire_bytes("/dev/stdout", "ia legere PE")\n' > "$OUT/pe_src.rose"
"$ROSE" compilateur/rose_natif_pe.rose "$OUT/pe_src.rose" > "$OUT/ia.pe" 2> "$OUT/pe.err"
if [[ -s "$OUT/ia.pe" ]] && python3 briques/reversible/verifier_pe.py "$OUT/ia.pe" > "$OUT/pe_check.txt" 2>&1; then
  pass "PE32+ structurel valide ($(stat -c%s "$OUT/ia.pe") octets)"
else
  bad "PE structurel ($(head -1 "$OUT/pe.err"))"
fi

# 7. aucune modification Rust / poids
changed=$(git status --short | grep -E '\.rs$|huggingface|\.bin$|\.safetensors$' | head -5 || true)
if [[ -z "$changed" ]]; then
  pass "aucun .rs, aucun poids modifié"
else
  bad "fichiers suspects : $changed"
fi

if [[ $FAILED -eq 0 ]]; then echo "VERDICT : OK"; else echo "VERDICT : PARTIEL ($FAILED blocage(s))"; fi
exit $FAILED

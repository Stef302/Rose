#!/usr/bin/env bash
# valider_align.sh — protocole reproductible de l'alignement de mots en Rose pur.
# Aucune écriture dans rose/src/, aucun .rs, aucun téléchargement de modèle.
set -uo pipefail
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
cd "$ROOT" || exit 1
ROSE="${ROSE_BIN:-/home/clausake/Stefan/ROSE/rose/rose}"
MOTEUR="${MOTEUR_ELF:-/tmp/opencode/final_moteur.elf}"
OUT=/tmp/opencode/align_validation_v30align
mkdir -p "$OUT"
FAILED=0
pass() { echo "[PASS] $1"; }
bad()  { echo "[BLOQUE] $1"; FAILED=$((FAILED+1)); }
log()  { echo "  $*"; }

# 1. vérification syntaxique
for f in briques/ia/alignement.rose briques/ia/demo_align.rose briques/tests_alignement.rose; do
  if "$ROSE" verif "$f" > "$OUT/verif.txt" 2>&1 && grep -q 'vérifié' "$OUT/verif.txt"; then
    pass "rose verif $f"
  else
    bad "rose verif $f ($(head -1 "$OUT/verif.txt"))"
  fi
done

# 2. banc de 39 tests (interprète : voir IA_LEGERE.md §8 / IA_ALIGNEMENT.md)
if ROSE_SANS_JIT=1 "$ROSE" briques/tests_alignement.rose > "$OUT/tests.txt" 2>&1 \
   && grep -q 'TESTS ALIGNEMENT VERTS : 39/39 cas' "$OUT/tests.txt"; then
  pass "39/39 tests alignement (oracle Rust, interprète)"
else
  bad "tests alignement : $(tail -2 "$OUT/tests.txt")"
fi

# 3. démonstration réelle (bilingue + formel)
if ROSE_SANS_JIT=1 "$ROSE" briques/ia/demo_align.rose > "$OUT/demo.txt" 2>&1; then
  if grep -q 'chat|cat|' "$OUT/demo.txt" && grep -q '3x-7x|-4x|' "$OUT/demo.txt"; then
    pass "démo alignement bilingue + lien formel"
    log "$(grep -m1 '^\[chat' "$OUT/demo.txt")"
    log "$(grep -m1 '^\[3x-7x' "$OUT/demo.txt")"
  else
    bad "démo alignement : paires manquantes"
  fi
else
  bad "démo alignement : exécution"
fi

# 4. self-host C0 : concaténation des sources (importer non géré)
cat briques/ia/reseau.rose <(grep -v '^importer ' briques/ia/alignement.rose) > "$OUT/base.rose"
# Le C0 self-host n'imprime que les `>>` (pas `afficher`). L'entraînement
# complet reste sur l'oracle Rust : même 6 itérations dépassent 180 s sous C0.
# On valide ici la parité bit-à-bit du tokenizer, du modèle, des plongements,
# de l'alignement et du plus proche voisin sur un modèle non entraîné.
cat > "$OUT/corps.rose" <<'EOF'
$corpus = ["chat","cat","chien","dog","rouge","red","bleu","blue"]
$m = al_modele_creer($corpus, 0, ia_entier(3))
>> $m[0]
>> $m[2]
>> al_aligner_modele($m, "chat chien", "cat dog")
>> al_mot_proche_modele($m, "chat", ["cat","dog"])
>> ia_dec(al_sim_mots_modele($m,"chat","cat"),5)
>> ia_dec(al_sim_mots_modele($m,"chat","dog"),5)
EOF
cat "$OUT/base.rose" "$OUT/corps.rose" > "$OUT/elf_src.rose"
ROSE_SANS_JIT=1 "$ROSE" "$OUT/elf_src.rose" > "$OUT/elf_nat.txt" 2>&1
if [[ -x "$MOTEUR" ]]; then
  # Exécution d'un moteur DÉJÀ compilé (pas un build C0) : le verrou
  # /tmp/opencode/c0-build.lock ne s'applique qu'aux builds. Ce programme
  # 8 mots, 0 itération) reste très sous le garde-fou 12 Go.
  timeout 300 "$MOTEUR" "$OUT/elf_src.rose" > "$OUT/elf_self.txt" 2>&1
  rc=$?
  if [[ "$rc" = 0 ]] && cmp -s "$OUT/elf_nat.txt" "$OUT/elf_self.txt"; then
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
printf 'ecrire_bytes("/dev/stdout", "alignement PE Rose")\n' > "$OUT/pe_src.rose"
"$ROSE" compilateur/rose_natif_pe.rose "$OUT/pe_src.rose" > "$OUT/alignement.pe" 2> "$OUT/pe.err"
if [[ -s "$OUT/alignement.pe" ]] && python3 briques/reversible/verifier_pe.py "$OUT/alignement.pe" > "$OUT/pe_check.txt" 2>&1; then
  pass "PE32+ structurel valide ($(stat -c%s "$OUT/alignement.pe") octets)"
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

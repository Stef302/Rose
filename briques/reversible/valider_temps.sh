#!/usr/bin/env bash
# valider_temps.sh — protocole de validation du TEMPS RÉVERSIBLE Rose pur.
#
#   bash briques/reversible/valider_temps.sh [CHEMIN_MOTEUR_ELF]
#
# Chaque étape imprime PASS/BLOQUÉ avec sa preuve (rc, tally, md5).
# Aucune étape n'écrit dans rose/src/ ni n'ajoute de fichier .rs.
set -uo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
cd "$ROOT" || exit 1
ROSE="${ROSE_BIN:-/home/clausake/Stefan/ROSE/rose/rose}"
MOTEUR="${1:-${MOTEUR_ELF:-/tmp/opencode/v33temps_build/moteur_complet_final.elf}}"
OUT=/tmp/opencode/v33temps_validation
mkdir -p "$OUT"
pass() { echo "[PASS] $1"; }
bad()  { echo "[BLOQUÉ] $1"; FAILED=1; }
FAILED=0

# 1. vérification syntaxique (oracle Rust)
for f in briques/reversible/temps.rose briques/tests_temps.rose \
         briques/reversible/exemple_temps.rose \
         briques/reversible/tests_temps_inline.rose; do
  if "$ROSE" verif "$f" > "$OUT/verif.out" 2> "$OUT/verif.err" \
     && grep -q 'vérifié' "$OUT/verif.out"; then
    pass "rose verif $f"
  else
    bad "rose verif $f ($(head -1 "$OUT/verif.err"))"
  fi
done

# 2. batterie de 43 cas sur l'oracle
if "$ROSE" briques/tests_temps.rose > "$OUT/tests.out" 2> "$OUT/tests.err" \
   && grep -q '43/43 cas réussis' "$OUT/tests.out"; then
  pass "oracle Rust : 43/43 cas, accord journal/trace"
else
  bad "oracle Rust : $(tail -1 "$OUT/tests.out") $(head -1 "$OUT/tests.err")"
fi

# 3. démo : historique complet + état ancien précis
if "$ROSE" briques/reversible/exemple_temps.rose > "$OUT/demo.out" 2> "$OUT/demo.err" \
   && grep -q '^i:15$' "$OUT/demo.out" \
   && grep -q 'i:0, i:3, i:6, i:9, i:12, i:15, i:18, i:21, i:24, i:27, i:30' "$OUT/demo.out" \
   && grep -q 'Accord journal/trace : vrai' "$OUT/demo.out"; then
  pass "démo : historique 11 états + etat ancien i:15 (trace = journal)"
else
  bad "démo : $(cat "$OUT/demo.out" | tr '\n' '|') $(head -1 "$OUT/demo.err")"
fi

# 4. moteur auto-hébergé : les 43 cas avec bibliothèques INLINE.
#    L'ELF n'imprime pas `afficher` : la preuve est le `>> $score` final = 43.
if [[ -x "$MOTEUR" ]]; then
  "$MOTEUR" briques/reversible/tests_temps_inline.rose > "$OUT/elf_tests.out" 2> "$OUT/elf_tests.err"
  rc=$?
  if [[ $rc -eq 0 ]] && grep -qx '43' "$OUT/elf_tests.out"; then
    pass "ELF self-host : 43/43 cas (sortie 43, rc=0)"
  else
    bad "ELF self-host : rc=$rc $(tail -1 "$OUT/elf_tests.out") $(head -1 "$OUT/elf_tests.err")"
  fi
else
  bad "ELF auto-hébergé absent : $MOTEUR"
fi

# 5. PE structurel (émetteur Rose pur, non modifié)
printf 'ecrire_bytes("/dev/stdout", "temps reversible PE")\n' > "$OUT/pe_src.rose"
"$ROSE" compilateur/rose_natif_pe.rose "$OUT/pe_src.rose" > "$OUT/temps.pe" 2> "$OUT/pe.err"
if [[ -s "$OUT/temps.pe" ]] && python3 briques/reversible/verifier_pe.py "$OUT/temps.pe"; then
  pass "PE32+ produit par l'émetteur Rose pur, structure valide"
else
  bad "PE structurel ($(head -1 "$OUT/pe.err"))"
fi

# 6. point fixe b3ed9262
"$ROSE" rir compilateur/emetteur.rose > "$OUT/pf1.rir" 2>/dev/null
"$ROSE" rir compilateur/emetteur.rose > "$OUT/pf2.rir" 2>/dev/null
H1=$(md5sum "$OUT/pf1.rir" | cut -d' ' -f1)
H2=$(md5sum "$OUT/pf2.rir" | cut -d' ' -f1)
if [[ "$H1" == b3ed9262dd54776a6dbd07bc12368d0e && "$H1" == "$H2" ]]; then
  pass "point fixe b3ed9262 × 2"
else
  bad "point fixe $H1 / $H2"
fi

# 7. parité 141 cas (oracle Rust vs moteur self-hosté)
if [[ -x "$MOTEUR" ]]; then
  bash scripts/verifier_parite_selfhost.sh --moteur "$MOTEUR" > "$OUT/parite.out" 2> "$OUT/parite.err"
  if grep -q 'VERDICT : 0 cas où Rose self-hosté se trompe' "$OUT/parite.out"; then
    pass "parité self-host : $(grep '^tests=' "$OUT/parite.out" | head -1)"
  else
    bad "parité : $(tail -2 "$OUT/parite.out")"
  fi
fi

echo "VERDICT : $([[ $FAILED -eq 0 ]] && echo OK || echo PARTIEL)"
exit $FAILED

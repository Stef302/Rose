#!/usr/bin/env bash
# valider.sh — protocole de validation du langage réversible Rose pur.
#
#   bash briques/reversible/valider.sh [CHEMIN_MOTEUR_ELF]
#
# Constat daté : chaque étape imprime PASS/BLOCKÉ avec sa preuve (rc, md5).
# Aucune étape n'écrit dans rose/src/ ni n'ajoute de fichier .rs.
set -uo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
cd "$ROOT" || exit 1
ROSE="${ROSE_BIN:-/home/clausake/Stefan/ROSE/rose/target/release/rose}"
MOTEUR="${1:-${MOTEUR_ELF:-/tmp/opencode/rev_build/moteur.elf}}"
OUT=/tmp/opencode/rev_validation
mkdir -p "$OUT"
pass() { echo "[PASS] $1"; }
bad()  { echo "[BLOQUÉ] $1"; FAILED=1; }
FAILED=0

# 1. Vérification syntaxique (oracle Rust 0.1.93)
for f in briques/reversible/reversible.rose briques/tests_reversible.rose \
         briques/reversible/exemple.rose compilateur/moteur_complet.rose; do
  if "$ROSE" verif "$f" > "$OUT/verif.out" 2> "$OUT/verif.err" && grep -q 'vérifié' "$OUT/verif.out"; then
    pass "rose verif $f"
  else
    bad "rose verif $f ($(head -1 "$OUT/verif.err"))"
  fi
done

# 2. Batterie de 23 cas sur l'oracle
if "$ROSE" briques/tests_reversible.rose > "$OUT/tests.out" 2> "$OUT/tests.err" \
   && grep -q '23/23 cas réussis' "$OUT/tests.out"; then
  pass "oracle Rust : 23/23 cas"
else
  bad "oracle Rust : $(tail -1 "$OUT/tests.out") $(head -1 "$OUT/tests.err")"
fi

# 3. Exemple aller/retour : md5 initial == restauré
"$ROSE" briques/reversible/exemple.rose > "$OUT/exemple.out" 2> "$OUT/exemple.err"
H1=$(md5sum /tmp/opencode/rev_demo_initial.etat | cut -d' ' -f1)
H2=$(md5sum /tmp/opencode/rev_demo_restaure.etat | cut -d' ' -f1)
H3=$(md5sum /tmp/opencode/rev_demo_final.etat | cut -d' ' -f1)
if [[ "$H1" == "$H2" && "$H1" != "$H3" ]]; then
  pass "md5 initial=restauré=$H1, final=$H3"
else
  bad "md5 initial=$H1 restauré=$H2 final=$H3"
fi

# 4. Moteur auto-hébergé : commandes, preuves et refus
if [[ -x "$MOTEUR" ]]; then
  "$MOTEUR" reversible briques/tests_reversible.rose > "$OUT/elf_tests.out" 2> "$OUT/elf_tests.err"
  rc=$?
  if [[ $rc -eq 0 ]] && grep -q '23/23 cas réussis' "$OUT/elf_tests.out"; then
    pass "ELF auto-hébergé : 23/23 cas (rc=0)"
  else
    bad "ELF auto-hébergé : rc=$rc $(tail -1 "$OUT/elf_tests.out") $(head -1 "$OUT/elf_tests.err")"
  fi
  for f in briques/reversible/refus/*.rose; do
    "$MOTEUR" reversible "$f" > "$OUT/refus.out" 2> "$OUT/refus.err"
    rc=$?
    cause=$(head -1 "$OUT/refus.err")
    if [[ $rc -eq 3 && "$cause" == *"Rose : erreur — Réversible —"* ]]; then
      pass "refus $(basename "$f") rc=3 : $cause"
    else
      bad "refus $(basename "$f") rc=$rc : $cause"
    fi
  done
else
  bad "ELF auto-hébergé absent : $MOTEUR"
fi

# 5. PE structurel (émetteur Rose pur, non modifié)
printf 'ecrire_bytes("/dev/stdout", "reversible PE")\n' > "$OUT/pe_src.rose"
"$ROSE" compilateur/rose_natif_pe.rose "$OUT/pe_src.rose" > "$OUT/reversible.pe" 2> "$OUT/pe.err"
if [[ -s "$OUT/reversible.pe" ]] && python3 briques/reversible/verifier_pe.py "$OUT/reversible.pe"; then
  pass "PE32+ produit par l'émetteur Rose pur, structure valide"
else
  bad "PE structurel ($(head -1 "$OUT/pe.err"))"
fi

# 6. Point fixe b3ed9262 (source emetteur.rose inchangé)
"$ROSE" rir compilateur/emetteur.rose > "$OUT/pf1.rir" 2>/dev/null
"$ROSE" rir compilateur/emetteur.rose > "$OUT/pf2.rir" 2>/dev/null
H1=$(md5sum "$OUT/pf1.rir" | cut -d' ' -f1)
H2=$(md5sum "$OUT/pf2.rir" | cut -d' ' -f1)
if [[ "$H1" == b3ed9262dd54776a6dbd07bc12368d0e && "$H1" == "$H2" ]]; then
  pass "point fixe b3ed9262 × 2 (cmp octet pour octet)"
else
  bad "point fixe $H1 / $H2"
fi

echo "VERDICT : $([[ $FAILED -eq 0 ]] && echo OK || echo PARTIEL)"
exit $FAILED

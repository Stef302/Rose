#!/usr/bin/env bash
# valider_inverses.sh — protocole de validation des INVERSES explicites Rose pur.
#
#   bash briques/reversible/valider_inverses.sh [CHEMIN_MOTEUR_ELF]
#
# Constat daté : chaque étape imprime PASS/BLOQUÉ avec sa preuve (rc, md5).
# Aucune étape n'écrit dans rose/src/ ni n'ajoute de fichier .rs.
set -uo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
cd "$ROOT" || exit 1
ROSE="${ROSE_BIN:-/home/clausake/Stefan/ROSE/rose/target/release/rose}"
MOTEUR="${1:-${MOTEUR_ELF:-/tmp/opencode/inv_build/moteur_complet.elf}}"
OUT=/tmp/opencode/inv_validation
mkdir -p "$OUT"
pass() { echo "[PASS] $1"; }
bad()  { echo "[BLOQUÉ] $1"; FAILED=1; }
FAILED=0

# 1. Vérification syntaxique (oracle Rust 0.1.93)
for f in briques/reversible/inverses.rose briques/tests_inverses.rose \
         briques/reversible/exemple_inverses_pur.rose \
         compilateur/moteur_complet.rose; do
  if "$ROSE" verif "$f" > "$OUT/verif.out" 2> "$OUT/verif.err" && grep -q 'vérifié' "$OUT/verif.out"; then
    pass "rose verif $f"
  else
    bad "rose verif $f ($(head -1 "$OUT/verif.err"))"
  fi
done

# 2. Batterie de 31 cas sur l'oracle, journal désactivé
if "$ROSE" briques/tests_inverses.rose > "$OUT/tests.out" 2> "$OUT/tests.err" \
   && grep -q '31/31 cas réussis' "$OUT/tests.out"; then
  pass "oracle Rust : 31/31 cas d'inverses, journal désactivé"
else
  bad "oracle Rust : $(tail -1 "$OUT/tests.out") $(head -1 "$OUT/tests.err")"
fi

# 3. Exemple pur : md5 initial == restauré PAR LES INVERSES SEULS
"$ROSE" briques/reversible/exemple_inverses_pur.rose > "$OUT/pur.out" 2> "$OUT/pur.err"
H1=$(md5sum /tmp/opencode/inv_pure_initial.etat | cut -d' ' -f1)
H2=$(md5sum /tmp/opencode/inv_pure_restaure.etat | cut -d' ' -f1)
H3=$(md5sum /tmp/opencode/inv_pure_final.etat | cut -d' ' -f1)
if [[ "$H1" == "$H2" && "$H1" != "$H3" ]]; then
  pass "md5 initial=restauré=$H1, final=$H3 (inverses seuls)"
else
  bad "md5 initial=$H1 restauré=$H2 final=$H3"
fi

# 4. Moteur auto-hébergé : renverser + trace-inverses
if [[ -x "$MOTEUR" ]]; then
  "$MOTEUR" renverser briques/reversible/exemple_inverses.rose > "$OUT/elf_inv.out" 2> "$OUT/elf_inv.err"
  rc=$?
  HASH=$(ls -t /tmp/opencode/rev_etat_*.initial.etat 2>/dev/null | head -1 | sed 's/.*rev_etat_//; s/\.initial\.etat//')
  I=$(md5sum "/tmp/opencode/rev_etat_${HASH}.initial.etat" 2>/dev/null | cut -d' ' -f1)
  R=$(md5sum "/tmp/opencode/rev_etat_${HASH}.restaure.etat" 2>/dev/null | cut -d' ' -f1)
  F=$(md5sum "/tmp/opencode/rev_etat_${HASH}.final.etat" 2>/dev/null | cut -d' ' -f1)
  if [[ $rc -eq 0 && -n "$I" && "$I" == "$R" && "$I" != "$F" && -s "/tmp/opencode/rev_etat_${HASH}.trace.txt" ]]; then
    pass "ELF renverser : rc=0 md5 initial=restauré=$I final=$F"
  else
    bad "ELF renverser : rc=$rc I=$I R=$R F=$F $(head -2 "$OUT/elf_inv.err")"
  fi
  "$MOTEUR" trace-inverses briques/reversible/exemple_inverses.rose > "$OUT/elf_trace.out" 2> "$OUT/elf_trace.err"
  rc=$?
  if [[ $rc -eq 0 ]] && grep -q '^1 [A-Z]|' "/tmp/opencode/rev_etat_${HASH}.trace.txt" && [[ -s "/tmp/opencode/rev_etat_${HASH}.trace.txt" ]]; then
    pass "ELF trace-inverses : rc=0, $(grep -c '^[0-9]* [A-Z]|' "/tmp/opencode/rev_etat_${HASH}.trace.txt") codes dans la trace"
  else
    bad "ELF trace-inverses : rc=$rc $(head -2 "$OUT/elf_trace.err")"
  fi
  # Filet de sécurité : journal de versions toujours actif en mode 1 (sans
  # import : le moteur G5 résout deux fois un import relatif depuis briques/).
  "$MOTEUR" reversible briques/reversible/journal_noimport.rose > "$OUT/elf_journal.out" 2> "$OUT/elf_journal.err"
  rc=$?
  JH=$(ls -t /tmp/opencode/rev_etat_*.initial.etat | head -1 | sed 's/.*rev_etat_//; s/\.initial\.etat//')
  JI=$(md5sum "/tmp/opencode/rev_etat_${JH}.initial.etat" 2>/dev/null | cut -d' ' -f1)
  JR=$(md5sum "/tmp/opencode/rev_etat_${JH}.restaure.etat" 2>/dev/null | cut -d' ' -f1)
  if [[ $rc -eq 0 && -n "$JI" && "$JI" == "$JR" ]]; then
    pass "ELF journal (modes 1-3) intact : initial=restauré=$JI"
  else
    bad "ELF journal : rc=$rc I=$JI R=$JR $(head -1 "$OUT/elf_journal.err")"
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
printf 'ecrire_bytes("/dev/stdout", "inverse PE")\n' > "$OUT/pe_src.rose"
"$ROSE" compilateur/rose_natif_pe.rose "$OUT/pe_src.rose" > "$OUT/inverses.pe" 2> "$OUT/pe.err"
if [[ -s "$OUT/inverses.pe" ]] && python3 briques/reversible/verifier_pe.py "$OUT/inverses.pe"; then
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

# 7. Parité 141 cas (oracle Rust vs moteur self-hosté)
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

#!/usr/bin/env bash
# tests_abs_refus.sh — refus explicites de |x| sur les types non supportés.
#
#   ROSE=/chemin/moteur.elf bash briques/tests_abs_refus.sh
#
# Le programme fautif ne peut PAS être inclus dans briques/tests_abs.rose :
# le vérificateur refuserait la batterie entière avant exécution. On teste
# donc `rose verif` sur deux fichiers d'une ligne, et on exige la cause
# nominée. Sortie : deux lignes OK/ECHEC, rc=0 si les deux refus sont exacts.

set -uo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
ROSE="${ROSE:-$ROOT/moteur_complet.elf}"
OUT=/tmp/opencode/tests_abs_refus
mkdir -p "$OUT"
printf '>> | "abc" |\n' > "$OUT/chaine.rose"
printf '>> | 3 + 4i |\n' > "$OUT/complexe.rose"

verifier() {
  local nom="$1" fichier="$2" attendu="$3"
  local sortie
  sortie=$("$ROSE" verif "$fichier" 2>&1)
  local rc=$?
  if [[ $rc -ne 0 && "$sortie" == *"$attendu"* ]]; then
    echo "OK $nom : $sortie"
    return 0
  fi
  echo "ECHEC $nom : rc=$rc $sortie"
  return 1
}

r=0
verifier chaine "$OUT/chaine.rose" "abs: un nombre est attendu, reçu chaine" || r=1
verifier complexe "$OUT/complexe.rose" "abs: un nombre est attendu, reçu complexe" || r=1
exit $r

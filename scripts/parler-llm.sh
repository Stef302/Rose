#!/usr/bin/env bash
# parler-llm.sh — continuer un préfixe avec le PETIT LLM GÉNÉRATIF Rose pur.
#
#   scripts/parler-llm.sh ro
#   scripts/parler-llm.sh "fl"
#
# Le modèle est entraîné à chaque appel sur les 167 mots d'entraînement du
# corpus LOCAL intégré au source (41 mots tenus à l'écart pour la validation)
# : aucun poids téléchargé, aucune réponse codée en dur. Le préfixe est
# tokenisé caractère par caractère, puis le modèle prédit la suite jusqu'au
# jeton de fin ou à 14 caractères (avec un plancher de 6 pour ne pas rendre
# un mot vide).
#
# ROSE_SANS_JIT=1 est OBLIGATOIRE : le JIT du binaire présent casse les
# boucles imbriquées du prototype LLM (voir briques/tests_llm_mini.rose).
set -uo pipefail
RACINE="$(cd "$(dirname "$0")/.." && pwd)"
cd "$RACINE" || exit 1
ROSE="${ROSE_BIN:-$RACINE/rose/target/release/rose}"
DEMO="$RACINE/briques/ia/demo_llm_mots.rose"
if [[ ! -x "$ROSE" || ! -r "$DEMO" ]]; then
  echo "Binaire Rose ou démo LLM introuvable : $ROSE / $DEMO" >&2
  exit 2
fi
if [[ $# -lt 1 ]]; then
  echo "Usage : $0 <préfixe>  (ex. : $0 ro)" >&2
  exit 1
fi
exec env ROSE_SANS_JIT=1 "$ROSE" "$DEMO" "$1"

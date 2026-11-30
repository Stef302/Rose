#!/usr/bin/env bash
# parler-rose.sh — parler à PLOCK (assistant Rose réel, poids appris).
#
#   scripts/parler-rose.sh "qu est ce que rose"
#   scripts/parler-rose.sh "simplifier 3x-7x"
#   scripts/parler-rose.sh < messages.txt      # un message par ligne
#
# ROSE_SANS_JIT=1 est OBLIGATOIRE : avec le JIT du binaire présent, la boucle
# de conversation casse sur `joindre($CTX, $question)` (erreur mesurée
# « joindre attend une liste ») après la première réponse. L'interprète pur,
# lui, enchaîne les tours correctement.
set -uo pipefail
RACINE="$(cd "$(dirname "$0")/.." && pwd)"
cd "$RACINE" || exit 1
ROSE="${ROSE_BIN:-$RACINE/rose/target/release/rose}"
REPL="$RACINE/briques/ia/plock_repl.rose"
if [[ ! -x "$ROSE" || ! -r "$REPL" ]]; then
  echo "Binaire Rose ou REPL PLOCK introuvable : $ROSE / $REPL" >&2
  exit 2
fi
exec env ROSE_SANS_JIT=1 "$ROSE" "$REPL" "$@"

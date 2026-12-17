#!/usr/bin/env bash
# garde_fou_boucle.sh — détecte quand la même commande est lancée 3 fois de suite
# et bloque la 3e tentative. Usage :
#   ./garde_fou_boucle.sh <commande> [args...]
# Sort :
#   0 = commande exécutée (1re ou 2e fois)
#   2 = bloquée (3e fois identique)
# Le compteur est stocké dans /tmp/opencode/.boucle_counter_<hash>.

set -euo pipefail

if [[ $# -lt 1 ]]; then
  echo "Usage: $0 <commande> [args...]" >&2
  exit 1
fi

CMD="$*"
HASH=$(echo -n "$CMD" | md5sum | cut -d' ' -f1)
COUNTER_FILE="/tmp/opencode/.boucle_counter_${HASH}"

mkdir -p /tmp/opencode

# Lire le compteur actuel
COUNT=0
if [[ -f "$COUNTER_FILE" ]]; then
  COUNT=$(cat "$COUNTER_FILE")
fi

# Incrémenter
COUNT=$((COUNT + 1))
echo "$COUNT" > "$COUNTER_FILE"

# Bloquer à partir de la 3e tentative
if [[ $COUNT -ge 3 ]]; then
  echo "BLOQUÉ : commande identique lancée $COUNT fois de suite :" >&2
  echo "  $CMD" >&2
  echo "Change d'approche ou rends la main." >&2
  exit 2
fi

# Exécuter la commande
exec bash -c "$CMD"

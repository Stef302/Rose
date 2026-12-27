#!/usr/bin/env bash
# thorn/pnp/lean/jouer.sh — rejoue l'équivalent Lean 4 core du prototype Thorn.
# Lean vit HORS dépôt ; son chemin change entre sessions (28/11 : /dev/shm/leanhome
# a disparu, installation réelle sous ~/.elan). On détecte, on ne recopie pas.
# Usage : bash thorn/pnp/lean/jouer.sh
set -uo pipefail
RACINE=$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)
cd "$RACINE" || exit 1

export ELAN_HOME="${ELAN_HOME:-$HOME/.elan}"
export RUSTUP_HOME="${RUSTUP_HOME:-$ELAN_HOME/rustup}"
export CARGO_HOME="${CARGO_HOME:-$ELAN_HOME/cargo}"
LEAN=""
for c in "$HOME/.elan/bin/lean" /dev/shm/leanhome/bin/lean "$(command -v lean 2>/dev/null)"; do
  if [ -n "$c" ] && [ -x "$c" ]; then LEAN="$c"; break; fi
done
if [ -z "$LEAN" ]; then
  echo "Lean introuvable (~/.elan, /dev/shm/leanhome, PATH) — voir thorn/docs/BENCH_LEAN.md §4" >&2
  exit 2
fi
"$LEAN" --version

echo "═══ pnp.lean (attendu : rc=0, silencieux) ═══"
"$LEAN" thorn/pnp/lean/pnp.lean
rc1=$?
echo "rc=$rc1"

echo
echo "═══ faux_pnp.lean (attendu : rc=1, erreur de rfl) ═══"
"$LEAN" thorn/pnp/lean/faux_pnp.lean
rc2=$?
echo "rc=$rc2"

echo
if [ "$rc1" -eq 0 ] && [ "$rc2" -ne 0 ]; then
  echo "BILAN Lean : preuve acceptée, fausse preuve refusée — conforme à l'attendu."
  echo "Note : la direction dure est PROUVABLE en Lean core (Nat.add_right_cancel),"
  echo "       alors que les tactiques Thorn la refusent. Aucun résultat sur le vrai P vs NP."
  exit 0
fi
echo "BILAN Lean : ÉCHEC DU PROTOCOLE"
exit 1

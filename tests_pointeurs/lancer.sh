#!/usr/bin/env bash
# lancer.sh — batterie pointeurs/structures (interpréteur).
#
#   tests_pointeurs/lancer.sh MOTEUR.elf [MODE]
#
# MODE (défaut interprete) est passé à la CLI du moteur : interprete, jit, run.
# Chaque source est jouée depuis une COPIE salée d'un nonce (commentaire en
# fin de fichier) : les caches de résultat du moteur sont indexés par le
# contenu, une copie identique rejouerait une sortie périmée après correction.
# p*.rose : doivent réussir ; la sortie est comparée à p*.attendu (octet pour
#           octet, une ligne par >>).
# e*.rose : doivent ÉCHOUER (rc != 0) et afficher le motif de e*.attendu.
set -u
MOTEUR="${1:?moteur requis}"
MODE="${2:-interprete}"
DIR="$(cd "$(dirname "$0")" && pwd)"
TMP="$(mktemp -d /tmp/opencode/ptr_suite.XXXXXX)"
PASS=0
FAIL=0
NONCE="$$-$RANDOM"

verifier() {
  local prog="$1"
  local nom
  nom="$(basename "$prog" .rose)"
  local attendu="$DIR/$nom.attendu"
  local sale="$TMP/$nom.rose"
  cp "$prog" "$sale"
  printf '\n# nonce %s\n' "$NONCE" >> "$sale"
  local got rc
  got="$("$MOTEUR" "$MODE" "$sale" 2>&1)"
  rc=$?
  # L'écran d'erreur est coloré (ANSI) : on garde le texte lisible.
  got="$(printf '%s' "$got" | sed 's/\x1b\[[0-9;]*[A-Za-z]//g')"
  case "$nom" in
    p*)
      if [ "$rc" -eq 0 ] && [ "$got" = "$(cat "$attendu")" ]; then
        PASS=$((PASS+1)); echo "✓ $nom"
      else
        FAIL=$((FAIL+1)); echo "✗ $nom (rc=$rc)"
        echo "  attendu : $(cat "$attendu" | head -5 | tr '\n' ' ')"
        echo "  obtenu  : $(printf '%s' "$got" | head -5 | tr '\n' ' ')"
      fi
      ;;
    e*)
      local motif
      motif="$(cat "$attendu")"
      if [ "$rc" -ne 0 ] && printf '%s' "$got" | grep -qF -- "$motif"; then
        PASS=$((PASS+1)); echo "✓ $nom"
      else
        FAIL=$((FAIL+1)); echo "✗ $nom (rc=$rc, motif « $motif » attendu)"
        echo "  obtenu  : $(printf '%s' "$got" | head -3 | tr '\n' ' ')"
      fi
      ;;
  esac
}

for prog in "$DIR"/p*.rose "$DIR"/e*.rose; do
  [ -e "$prog" ] || continue
  verifier "$prog"
done
rm -rf "$TMP"

echo "── $PASS ok, $FAIL échec(s) ──"
[ "$FAIL" -eq 0 ]

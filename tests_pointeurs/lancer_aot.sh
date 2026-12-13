#!/usr/bin/env bash
# lancer_aot.sh — batterie pointeurs/structures par le chemin NATIF G5.
#
#   tests_pointeurs/lancer_aot.sh MOTEUR.elf
#
# Chaque p*.rose est copié avec un nonce (cache), compilé (`aot`) puis l'ELF
# produit est exécuté ; sa sortie est comparée à p*.attendu. C'est ce qui
# prouve que les routines tas_* AArch64 de l'émetteur G5 s'exécutent vraiment.
set -u
MOTEUR="${1:?moteur requis}"
DIR="$(cd "$(dirname "$0")" && pwd)"
TMP="$(mktemp -d /tmp/opencode/aot_ptr.XXXXXX)"
PASS=0
FAIL=0
NONCE="$$-$RANDOM"
for prog in "$DIR"/p*.rose; do
  [ -e "$prog" ] || continue
  nom="$(basename "$prog" .rose)"
  attendu="$DIR/$nom.attendu"
  sale="$TMP/$nom.rose"
  cp "$prog" "$sale"
  printf '\n# nonce %s\n' "$NONCE" >> "$sale"
  elf="$TMP/$nom.elf"
  if ! "$MOTEUR" aot "$sale" -o "$elf" > "$TMP/$nom.comp" 2>&1; then
    FAIL=$((FAIL+1)); echo "✗ $nom (compilation aot)"
    tail -2 "$TMP/$nom.comp" | sed 's/^/    /'
    continue
  fi
  chmod +x "$elf"
  got="$(timeout 30 "$elf" 2>&1)"
  rc=$?
  if [ "$rc" -eq 0 ] && [ "$got" = "$(cat "$attendu")" ]; then
    PASS=$((PASS+1)); echo "✓ $nom"
  else
    FAIL=$((FAIL+1)); echo "✗ $nom (rc=$rc)"
    echo "  attendu : $(cat "$attendu" | head -5 | tr '\n' ' ')"
    echo "  obtenu  : $(printf '%s' "$got" | head -5 | tr '\n' ' ')"
  fi
done
rm -rf "$TMP"
echo "── AOT : $PASS ok, $FAIL échec(s) ──"
[ "$FAIL" -eq 0 ]

#!/usr/bin/env bash
# corpus.sh — rejoue tests_selfhost/*.rose sur UN moteur et écrit un TSV
# (nom, code de sortie, md5 de stdout). Deux TSV se comparent avec diff :
# c'est la non-régression A/B entre l'ancien et le nouveau moteur.
#
#   tests_pointeurs/corpus.sh MOTEUR.elf SORTIE.tsv [FILTRE]
#
# Les fixtures attendues par t83/t84/t86/t999 sont créées si besoin.
set -u
MOTEUR="${1:?moteur requis}"
SORTIE="${2:?sortie tsv requise}"
FILTRE="${3:-}"
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
FIXED=/tmp/opencode/sh9_agents/battery
mkdir -p "$FIXED"
printf 'input SH9\n' > "$FIXED/input.txt"
printf 'fonction principale : test SH9\n' > "$FIXED/critique_entree.txt"

printf 'nom\trc\tmd5_stdout\n' > "$SORTIE"
for prog in "$ROOT"/tests_selfhost/t*.rose "$ROOT"/jardins/tests/*.rose; do
  [ -e "$prog" ] || continue
  nom="$(basename "$prog" .rose)"
  if [ -n "$FILTRE" ] && [[ "$nom" != *"$FILTRE"* ]]; then continue; fi
  args=()
  case "$nom" in
    t80_*|t81_*|t999_*) args=("$FIXED/critique_entree.txt") ;;
  esac
  out="$(mktemp /tmp/opencode/corpus.XXXXXX)"
  # interprete explicite : isole le chemin interpréteur (l'AOT automatique de
  # `run` dépend de l'état du chantier AOT-RUN, pas de cette fonctionnalité).
  timeout 60 "$MOTEUR" interprete "$prog" "${args[@]}" > "$out" 2>/dev/null
  rc=$?
  md5="$(md5sum "$out" | cut -d' ' -f1)"
  printf '%s\t%s\t%s\n' "$nom" "$rc" "$md5" >> "$SORTIE"
  rm -f "$out"
done
echo "écrit $SORTIE"

#!/bin/bash
# build_mini_rose_rose.sh -- construit et execute Mini Rose EN ROSE PUR sur la
# cible hote G5 (AArch64), puis compare son journal a celui du banc C.
#
#   MOTEUR=/chemin/moteur.elf ./build_mini_rose_rose.sh [dossier]
#
# Le programme est la concatenation, dans cet ordre :
#   calculatrice/app5.rose              moteur Mini Rose
#   calculatrice/hal_hote.rose          backend HAL hote en Rose
#   calculatrice/runtime_app.rose       runtime des cadres (portage du C)
#   calculatrice/runtime_valeurs.rose   runtime des valeurs (portage du C)
#   tests_sources.rose                  scripts de reference embarques
#   calculatrice/tests_hal/harnais_tests.rose
#
# MOTEUR doit connaitre pointeurs/structures et tas_* (moteur auto-heberge du
# depot). Tout le travail se fait hors du depot.
set -e
R=$(cd "$(dirname "$0")/../.." && pwd)
W=${1:-/tmp/opencode/mini_rose_rose}
MOTEUR=${MOTEUR:?chemin du moteur Rose (ELF aarch64) requis}
SCOPE="systemd-run --user --scope -q -p MemoryMax=3950M -p MemorySwapMax=0"

[ -x "$MOTEUR" ] || { echo "moteur introuvable : $MOTEUR" >&2; exit 1; }
if pgrep -f "build_shards" >/dev/null 2>&1; then
  echo "build_shards tourne deja : compiler en parallele est interdit." >&2
  exit 1
fi
mkdir -p "$W"
cd "$W"

# Embarque les scripts de reference dans un source Rose (miroir de
# tests_sources.h du banc C) : lire_texte est interdit par le sous-ensemble
# AOT natif, donc le harnais Rose lit les scripts depuis ce source genere.
python3 "$R/calculatrice/tests_hal/outils/gen_tests_rose.py" \
  "$R/calculatrice/tests" tests_sources.rose

NONCE="$$-$(date +%s)"
cat "$R/calculatrice/app5.rose" \
    "$R/calculatrice/hal_hote.rose" \
    "$R/calculatrice/runtime_app.rose" \
    "$R/calculatrice/runtime_valeurs.rose" \
    tests_sources.rose \
    "$R/calculatrice/tests_hal/harnais_tests.rose" > mini_rose_g5.rose
printf '\n# nonce %s\n' "$NONCE" >> mini_rose_g5.rose

echo "== compilation AOT G5 (Rose pur)"
$SCOPE "$MOTEUR" aot mini_rose_g5.rose -o mini_rose_g5.elf

echo "== execution des tests de reference"
chmod +x mini_rose_g5.elf
./mini_rose_g5.elf "$R"/calculatrice/tests/*.rose > journal_rose_tests.txt

if [ -n "${REF:-}" ]; then
  echo "== comparaison avec le journal C de reference ($REF)"
  diff -u "$REF" journal_rose_tests.txt
  echo "PARITE RUNTIME OK : journaux identiques"
fi

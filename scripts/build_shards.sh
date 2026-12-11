#!/bin/bash
# build_shards.sh - build du moteur Rose en parallèle par shards.
#
#   build_shards.sh --c0 C0.elf --source moteur.rose --sortie moteur.elf
#                   [--shards 4] [--par 2] [--memoire 2G] [--reference mono.rir]
#
# Front-end : la source est découpée en K shards (scripts/decouper_shards.py),
# chaque shard compilé en RIR séparément, P shards à la fois, chaque processus
# sous un plafond mémoire (systemd-run --scope) quand disponible. Les RIR sont
# réassemblés (scripts/reassembler_rir.py) puis l'émetteur série produit l'ELF
# (aot-rir). Avec --reference, le RIR réassemblé est comparé au monolithique :
# tout écart échoue AVANT l'émission.
#
# Équivalence prouvée (08/12) : RIR réassemblé octet pour octet identique.
set -u
C0="" SOURCE="" SORTIE="" SHARDS=2 PAR=2 MEMOIRE=2G REFERENCE="" RIR_SEULEMENT=0
TRAVAIL="${TMPDIR:-/tmp}/opencode/build_shards"
while [ $# -gt 0 ]; do
  case "$1" in
    --c0) C0="$2"; shift 2;;
    --source) SOURCE="$2"; shift 2;;
    --sortie) SORTIE="$2"; shift 2;;
    --shards) SHARDS="$2"; shift 2;;
    --par) PAR="$2"; shift 2;;
    --memoire) MEMOIRE="$2"; shift 2;;
    --reference) REFERENCE="$2"; shift 2;;
    --travail) TRAVAIL="$2"; shift 2;;
    --rir-seulement) RIR_SEULEMENT=1; shift;;
    *) echo "argument inconnu : $1" >&2; exit 2;;
  esac
done
[ -n "$C0" ] && [ -n "$SOURCE" ] && [ -n "$SORTIE" ] || { echo "usage : build_shards.sh --c0 C0 --source S --sortie O [--shards K] [--par P] [--reference R.rir]" >&2; exit 2; }
ICI="$(cd "$(dirname "$0")" && pwd)"
mkdir -p "$TRAVAIL/shards" "$TRAVAIL/rir"
DEB=$(date +%s)

python3 "$ICI/decouper_shards.py" "$SOURCE" "$SHARDS" "$TRAVAIL/shards" > /dev/null || exit 1
echo "découpé en $SHARDS shards"

# Lance P shards à la fois.
lancer() {
  local i="$1"
  local f="$TRAVAIL/shards/shard_$i.rose"
  local r="$TRAVAIL/rir/shard_$i.rir"
  if command -v systemd-run > /dev/null 2>&1; then
    systemd-run --user --scope -p "MemoryMax=$MEMOIRE" -p MemorySwapMax=0 -q \
      "$C0" rir "$f" > "$r" 2> "$TRAVAIL/rir/shard_$i.err" && echo "shard $i ok" || echo "shard $i ÉCHEC"
  else
    "$C0" rir "$f" > "$r" 2> "$TRAVAIL/rir/shard_$i.err" && echo "shard $i ok" || echo "shard $i ÉCHEC"
  fi
}
i=0
while [ "$i" -lt "$SHARDS" ]; do
  j=0
  while [ "$j" -lt "$PAR" ] && [ "$i" -lt "$SHARDS" ]; do
    lancer "$i" &
    i=$((i + 1))
    j=$((j + 1))
  done
  wait
done
for ((k = 0; k < SHARDS; k++)); do
  [ -s "$TRAVAIL/rir/shard_$k.rir" ] || { echo "shard $k vide : $(tail -2 "$TRAVAIL/rir/shard_$k.err" 2>/dev/null)" >&2; exit 1; }
done
echo "front-end fini en $(( $(date +%s) - DEB )) s"

LISTE=""
for ((k = 0; k < SHARDS; k++)); do LISTE="$LISTE $TRAVAIL/rir/shard_$k.rir"; done
if [ -n "$REFERENCE" ]; then
  python3 "$ICI/reassembler_rir.py" "$TRAVAIL/assemble.rir" "$TRAVAIL/shards/manifeste.json" $LISTE --verifier "$REFERENCE" || { echo "GARDE-FOU : RIR réassemblé divergent" >&2; exit 1; }
else
  python3 "$ICI/reassembler_rir.py" "$TRAVAIL/assemble.rir" "$TRAVAIL/shards/manifeste.json" $LISTE || exit 1
fi
DEB2=$(date +%s)
if [ "$RIR_SEULEMENT" -eq 1 ]; then
  cp "$TRAVAIL/assemble.rir" "$SORTIE" || exit 1
  echo "RIR seul : $SORTIE ($(stat -c%s "$SORTIE") o) ; total $(( $(date +%s) - DEB )) s"
  exit 0
fi
"$C0" aot-rir "$TRAVAIL/assemble.rir" -o "$SORTIE" || exit 1
chmod +x "$SORTIE" 2>/dev/null
echo "émission en $(( $(date +%s) - DEB2 )) s ; total $(( $(date +%s) - DEB )) s ; ELF $(stat -c %s "$SORTIE" 2>/dev/null) o"

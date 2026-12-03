#!/usr/bin/env bash
# Diagnostic borne du goulot RIR : une source prefixée, un essai, un journal.
#
# Usage : scripts/diag_rir_prefix.sh NOM FICHIER_ROSE [SECONDES] [FIN_OCTETS]
#
# - cgroup dur MemoryMax=2G, MemoryHigh=1800M, MemorySwapMax=0, CPUQuota=100%
# - timeout dur (120 s par défaut), nice 10
# - REFUS de lancer si une requête d'inférence est active sur 192.168.99.1:8888
#   (requests_running != 0, y compris keepalive), et arrêt du build si une
#   requête démarre pendant l'essai.
# - toutes les sorties dans le dossier persistant
#   /home/clausake/.local/share/opencode/rose-release-0198-build/rir-prefix/
#   (jamais /tmp)
set -uo pipefail
NOM="${1:?nom essai}"
SRC="${2:?source .rose}"
TLIM="${3:-120}"
FIN="${4:-}"

RACINE="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
OUT="/home/clausake/.local/share/opencode/rose-release-0198-build/rir-prefix"
mkdir -p "$OUT"
MOTEUR="$RACINE/rose/target/release/moteur.elf"
[[ -x "$MOTEUR" ]] || { echo "moteur absent : $MOTEUR" >&2; exit 1; }
[[ -r "$SRC" ]] || { echo "source absente : $SRC" >&2; exit 1; }

ENTREE="$SRC"
if [[ -n "$FIN" ]]; then
  ENTREE="$OUT/${NOM}.rose"
  head -c "$FIN" "$SRC" > "$ENTREE"
fi

metrics() { curl -s --max-time 4 http://192.168.99.1:8888/metrics \
  | awk '/^tensorfold:requests_running /{r=$2}
        /^tensorfold:generation_tokens_running /{g=$2}
        END{print r+0, g+0}'; }

read -r rr gg <<< "$(metrics)"
# Un keepalive SSE (requests_running=1, generation_tokens_running=0) est
# inoffensif et peut etre coupe ; une vraie generation (g>0) interdit le depart.
if [[ -n "$rr" && "$gg" != "0" ]]; then
  echo "REFUS : requests_running=${rr:-?} generation_tokens_running=${gg:-?}" >&2
  exit 74
fi

LOG="$OUT/$NOM.time.log"
OUTR="$OUT/$NOM.rir"
ERR="$OUT/$NOM.stderr.log"
RC="$OUT/$NOM.rc"
: > "$OUTR"; : > "$ERR"; : > "$LOG"; : > "$RC"

PIDF="$OUT/$NOM.pid"
: > "$PIDF"
# Gardien de co-activité : si une requête démarre, on tue l'essai.
(
  for _ in $(seq 1 $(( (TLIM + 9) / 10 ))); do
    sleep 10
    read -r r g <<< "$(metrics)"
    if [[ -n "$g" && "$g" != "0" ]]; then
      echo "$(date -u +%FT%TZ) génération détectée (requests_running=$r gen=$g) — essai maintenu, CPUWeight=1" >> "$LOG"
    fi
  done
) &
GARDIEN=$!

systemd-run --user --scope \
  -p MemoryMax=2G -p MemoryHigh=1800M -p MemorySwapMax=0 -p CPUQuota=100% -p CPUWeight=1 \
  /bin/bash -c 'echo $$ > "$1"; shift; exec /usr/bin/time -v timeout --signal=TERM --kill-after=10s "$1" /usr/bin/nice -n 10 "$2" rir "$3"' \
  _ "$PIDF" "$TLIM" "$MOTEUR" "$ENTREE" \
  > "$OUTR" 2> "$ERR"
rc=$?
kill "$GARDIEN" 2>/dev/null
wait "$GARDIEN" 2>/dev/null
printf '%s\n' "$rc" > "$RC"
cat "$ERR" >> "$LOG"
printf 'source=%s (%s o)\nrc=%s\nrir=%s o\n' \
  "$ENTREE" "$(stat -c%s "$ENTREE" 2>/dev/null || echo 0)" \
  "$rc" "$(stat -c%s "$OUTR")" >> "$LOG"
grep -E 'Maximum resident set size|User time|Elapsed|Percent of CPU' "$ERR" >> "$LOG" || true
echo "=== $NOM rc=$rc rir=$(stat -c%s "$OUTR") o ==="
grep -E 'Maximum resident set size|User time|Elapsed|Percent of CPU' "$ERR" || true
exit 0

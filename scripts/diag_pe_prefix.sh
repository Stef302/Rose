#!/usr/bin/env bash
# Diagnostic borne de l'émetteur PE sur un SOUS-ENSEMBLE de fonctions d'un RIR.
# Usage : scripts/diag_pe_prefix.sh NOM RIR N_FONCTIONS [SECONDES]
# Le bloc `$principal` est toujours ajouté en fin pour satisfaire le point
# d'entrée. cgroup dur 2 Gio, CPUQuota 100 %, timeout court, nice 10.
set -uo pipefail
NOM="${1:?nom essai}"
RIR="${2:?RIR source}"
NF="${3:?nombre de fonctions}"
TLIM="${4:-120}"
RACINE="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
OUT="/home/clausake/.local/share/opencode/rose-release-0198-build/pe-prefix"
mkdir -p "$OUT"
EMIT="${ROSE_EMITTEUR:-/home/clausake/.local/share/opencode/rose-release-0198-build/w98-win/emetteur_pe_x64.elf}"
ENTREE="$OUT/$NOM.rir"
python3 - "$RIR" "$ENTREE" "$NF" <<'PY'
import sys, pathlib
src, dst, nf = pathlib.Path(sys.argv[1]), pathlib.Path(sys.argv[2]), int(sys.argv[3])
blocs, cur, principal = [], None, []
for ligne in src.read_bytes().decode('utf-8', 'replace').splitlines():
    if ligne.startswith('fonction '):
        if cur: blocs.append(cur)
        cur = [ligne]
    elif cur is not None:
        cur.append(ligne)
if cur: blocs.append(cur)
for b in blocs:
    if b[0] == 'fonction $principal':
        principal = b
        break
choisis = [b for b in blocs if b[0] != 'fonction $principal'][:nf]
parts = ['rir'] + [l for b in choisis for l in b] + principal
dst.write_text('\n'.join(parts) + '\n', encoding='utf-8')
print(f"{dst} : {len(choisis)} fonctions + principal, {dst.stat().st_size} octets")
PY

metrics() { curl -s --max-time 4 http://192.168.99.1:8888/metrics \
  | awk '/^tensorfold:requests_running /{r=$2}
        /^tensorfold:generation_tokens_running /{g=$2}
        END{print r+0, g+0}'; }
read -r rr gg <<< "$(metrics)"
if [[ -n "$rr" && "$gg" != "0" ]]; then
  echo "REFUS : requests_running=${rr:-?} generation_tokens_running=${gg:-?}" >&2
  exit 74
fi
LOG="$OUT/$NOM.time.log"; SORTIE="$OUT/$NOM.exe"; ERR="$OUT/$NOM.stderr.log"
: > "$LOG"; : > "$SORTIE"; : > "$ERR"
PIDF="$OUT/$NOM.pid"; : > "$PIDF"
(
  for _ in $(seq 1 $(( (TLIM + 9) / 10 ))); do
    sleep 10
    read -r r g <<< "$(metrics)"
    if [[ -n "$g" && "$g" != "0" ]]; then
      echo "$(date -u +%FT%TZ) génération détectée (r=$r g=$g) — essai maintenu, CPUWeight=1" >> "$LOG"
    fi
  done
) &
G=$!
systemd-run --user --scope \
  -p MemoryMax=2G -p MemoryHigh=1800M -p MemorySwapMax=0 -p CPUQuota=100% -p CPUWeight=1 \
  /bin/bash -c 'echo $$ > "$1"; shift; exec /usr/bin/time -v timeout --signal=TERM --kill-after=10s "$1" /usr/bin/nice -n 10 "$2" "$3"' \
  _ "$PIDF" "$TLIM" "$EMIT" "$ENTREE" > "$SORTIE" 2> "$ERR"
rc=$?
kill "$G" 2>/dev/null; wait "$G" 2>/dev/null
cat "$ERR" >> "$LOG"
printf 'rc=%s exe=%s o\n' "$rc" "$(stat -c%s "$SORTIE")" >> "$LOG"
grep -E 'Maximum resident set size|User time|Elapsed|Percent of CPU' "$ERR" >> "$LOG" || true
echo "=== $NOM rc=$rc exe=$(stat -c%s "$SORTIE") o ==="
grep -E 'Maximum resident set size|User time|Elapsed|Percent of CPU' "$ERR" || true
exit 0

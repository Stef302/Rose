#!/usr/bin/env bash
# Diagnostic PE sur une PLAGE de fonctions d'un RIR (pour isoler une fonction
# pathologique). Usage : diag_pe_range.sh NOM RIR DEBUT FIN [SECONDES]
set -uo pipefail
NOM="${1:?nom essai}"; RIR="${2:?RIR}"; DEB="${3:?debut}"; FIN="${4:?fin}"; TLIM="${5:-120}"
RACINE="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
OUT="/home/clausake/.local/share/opencode/rose-release-0198-build/pe-prefix"; mkdir -p "$OUT"
EMIT="${ROSE_EMITTEUR:-/home/clausake/.local/share/opencode/rose-release-0198-build/w98-win/emetteur_pe_x64.elf}"
ENTREE="$OUT/$NOM.rir"
python3 - "$RIR" "$ENTREE" "$DEB" "$FIN" <<'PY'
import sys, pathlib
src,dst,deb,fin = pathlib.Path(sys.argv[1]),pathlib.Path(sys.argv[2]),int(sys.argv[3]),int(sys.argv[4])
blocs,cur,principal=[],None,[]
for l in src.read_bytes().decode('utf-8','replace').splitlines():
    if l.startswith('fonction '):
        if cur: blocs.append(cur)
        cur=[l]
    elif cur is not None: cur.append(l)
if cur: blocs.append(cur)
for b in blocs:
    if b[0]=='fonction $principal': principal=b; break
choisis=[b for b in blocs if b[0]!='fonction $principal'][deb:fin]
parts=['rir']+[l for b in choisis for l in b]+principal
dst.write_text('\n'.join(parts)+'\n',encoding='utf-8')
print(f"{dst}: {len(choisis)} fn [{deb}:{fin}], {dst.stat().st_size} o, premiere={choisis[0][0] if choisis else '-'}, derniere={choisis[-1][0] if choisis else '-'}")
PY
metrics() { curl -s --max-time 4 http://192.168.99.1:8888/metrics | awk '/^tensorfold:generation_tokens_running /{print $2; exit}'; }
for i in $(seq 1 60); do g="$(metrics)"; [[ "$g" == "0" ]] && break; sleep 3; done
# Endpoint indisponible (moteur d'inférence arrêté) => aucun trafic à protéger.
if [[ -n "$g" && "$g" != "0" ]]; then echo "REFUS gen=$g" >&2; exit 74; fi
LOG="$OUT/$NOM.time.log"; SORTIE="$OUT/$NOM.exe"; ERR="$OUT/$NOM.stderr.log"
: > "$LOG"; : > "$SORTIE"; : > "$ERR"
systemd-run --user --scope -p MemoryMax=2G -p MemoryHigh=1800M -p MemorySwapMax=0 \
  -p CPUQuota=100% -p CPUWeight=1 \
  /usr/bin/time -v timeout --signal=TERM --kill-after=10s "${TLIM}s" \
  /usr/bin/nice -n 10 "$EMIT" "$ENTREE" > "$SORTIE" 2> "$ERR"
rc=$?
cat "$ERR" >> "$LOG"; printf 'rc=%s exe=%s o\n' "$rc" "$(stat -c%s "$SORTIE")" >> "$LOG"
grep -E 'Maximum resident set size|User time|Elapsed|Percent of CPU' "$ERR" >> "$LOG" || true
echo "=== $NOM rc=$rc exe=$(stat -c%s "$SORTIE") o ==="
grep -E 'Maximum resident set size|User time|Elapsed|Percent of CPU' "$ERR" || true
exit 0

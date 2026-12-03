#!/usr/bin/env bash
# bench_build_opt.sh — A/B entrelacé du cache incrémental des 4 ELF Windows.
#
# Mesure `ROSE_PRECOMP_ONLY=1` (4 compilations C0 indépendantes) avec et sans
# cache, dans des dossiers de sortie distincts, en alternant les modes pour
# neutraliser la dérive de charge. Aucune mesure n'est inventée : chaque
# série imprime wall/cpu/rss réels et les md5 des 4 artefacts + du rapport.
#
# Usage : bash scripts/bench_build_opt.sh [SERIES] [BASE]
#   SERIES = nombre de séries par mode (défaut 3), BASE = dossier racine
#   (défaut /tmp/opencode/bench-precomp-cache).
set -uo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
SERIES="${1:-3}"
BASE="${2:-/tmp/opencode/bench-precomp-cache}"
C0="${ROSE_C0:-/tmp/opencode/C0_h.elf}"
REF_ELF="${ROSE_REF_ELF:-/tmp/opencode/v097/moteur.elf}"
[[ -x "$C0" && -x "$REF_ELF" ]] || { echo "C0 ou ELF de référence absent" >&2; exit 1; }
mkdir -p "$BASE"
SRC="$BASE/source_snapshot.rose"
cp "$ROOT/compilateur/moteur_complet.rose" "$SRC"
RESULT="$BASE/resultats.tsv"
printf 'serie\tmode\twall_s\tcpu_pct\trss_ko\trc\tmd5_elfs\tmd5_rapport\n' > "$RESULT"
for i in $(seq 1 "$SERIES"); do
  for mode in nocache cache; do
    OUT="$BASE/${mode}-${i}"
    mkdir -p "$OUT"
    cp "$REF_ELF" "$OUT/moteur.elf"
    if [[ "$mode" == "nocache" ]]; then export ROSE_NO_PRECOMP_CACHE=1
    else unset ROSE_NO_PRECOMP_CACHE; fi
    export ROSE_PRECOMP_ONLY=1
    TIMELOG="$BASE/${mode}-${i}.time"
    /usr/bin/time -f 'wall=%e cpu=%P rss=%M' bash "$ROOT/scripts/build-sans-cargo.sh" \
      --c0 "$C0" --source "$SRC" \
      --sortie "$OUT" --reutiliser --sans-tests --windows \
      > "$BASE/${mode}-${i}.log" 2> "$TIMELOG"
    rc=$?
    wall="$(sed -n 's/^wall=//p' "$TIMELOG" | tail -1)"
    cpu="$(sed -n 's/^cpu=//p' "$TIMELOG" | tail -1)"
    rss="$(sed -n 's/^rss=//p' "$TIMELOG" | tail -1)"
    md5s="$(for f in emetteur_pe_x64.elf pe_stub_ressources.elf rose_shell_win.elf rose_tray_win.elf; do md5sum "$OUT/$f" 2>/dev/null | cut -d' ' -f1; done | paste -sd, -)"
    md5t="$(md5sum "$OUT/WINDOWS_TENTATIVES.txt" 2>/dev/null | cut -d' ' -f1)"
    printf '%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n' \
      "$i" "$mode" "$wall" "$cpu" "$rss" "$rc" "$md5s" "$md5t" >> "$RESULT"
    echo "série $i $mode : wall=${wall}s rc=$rc md5=$md5s"
  done
done
echo "RÉSULTAT : $RESULT"
column -t -s $'\t' "$RESULT" 2>/dev/null || cat "$RESULT"

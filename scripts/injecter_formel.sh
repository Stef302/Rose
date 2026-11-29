#!/usr/bin/env bash
# injecter_formel.sh — injecte la brique de calcul formel dans le moteur
# composite Rose, de façon DÉTERMINISTE et idempotente.
#
# Le moteur `compilateur/moteur_complet.rose` est un fichier GÉNÉRÉ par
# `scripts/build_moteur_sans_rust.sh`, qui ne connaît pas les briques.
# Ce script ajoute, après génération :
#   1. le module `briques/maths/formel.rose` (avant le point d'entrée unique) ;
#   2. le fragment de dispatch `compilateur/formel_cli.frag` (commande
#      `rose formel …`, avant le bloc Velopack).
#
# Usage :
#   bash scripts/injecter_formel.sh                     # en place
#   bash scripts/injecter_formel.sh --source BASE --sortie DEST
#
# Sans option, BASE = la version git de référence du composite
# (11ce385) et DEST = compilateur/moteur_complet.rose. Le résultat
# attendu a pour md5 cc82b121f335d9903a35d9122b78611c.
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
SRC="$ROOT/compilateur/moteur_complet.rose"
DST="$SRC"
BASE_OPT=""
while [[ $# -gt 0 ]]; do
  case "$1" in
    --source) BASE_OPT="${2:-}"; shift 2 ;;
    --sortie) DST="${2:-}"; shift 2 ;;
    -h|--help) sed -n '2,20p' "${BASH_SOURCE[0]}"; exit 0 ;;
    *) echo "OPTION INCONNUE : $1" >&2; exit 1 ;;
  esac
done

python3 - "$ROOT" "$SRC" "$DST" "$BASE_OPT" <<'PY'
import hashlib, pathlib, subprocess, sys
root, src, dst, base_opt = (pathlib.Path(x) if x else None for x in sys.argv[1:5])
attendu = 'cc82b121f335d9903a35d9122b78611c'
if base_opt is None:
    base = subprocess.run(
        ['git', '-C', str(root), 'show', '11ce385:compilateur/moteur_complet.rose'],
        capture_output=True, text=True, check=True).stdout
else:
    base = pathlib.Path(base_opt).read_text(encoding='utf-8')
formel = (root / 'briques/maths/formel.rose').read_text(encoding='utf-8')
frag = (root / 'compilateur/formel_cli.frag').read_text(encoding='utf-8')
a1 = "# ══════════════════ POINT D'ENTRÉE UNIQUE ══════════════════"
a2 = '# ── Velopack : args internes de relance'
for ancre in (a1, a2):
    if base.count(ancre) < 1:
        raise SystemExit('ancre introuvable : ' + ancre)
out = base.replace(
    a1, '# ── module : formel.rose (calcul formel, brique universelle) ──\n'
        + formel + '\n' + a1, 1)
out = out.replace(a2, '\n' + frag + a2, 1)
digest = hashlib.md5(out.encode('utf-8')).hexdigest()
dst.write_text(out, encoding='utf-8')
print('INJECTÉ : %s — %d lignes, md5 %s' % (dst, out.count('\n'), digest))
if digest != attendu:
    print('ATTENTION : md5 différent de la référence ' + attendu, file=sys.stderr)
PY

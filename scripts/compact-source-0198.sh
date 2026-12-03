#!/usr/bin/env bash
# compact-source-0198.sh — source Rose compactée pour compilation C0.
#
# Retire UNIQUEMENT les lignes vides et les lignes dont le premier caractère
# non-blanc est '#'. Les commentaires EN LIGNE après du code sont conservés.
# Aucun fichier suivi par git n'est modifié : la sortie est écrite sur stdout
# ou dans le fichier passé en argument.
#
# Mesure du 03/12/2026 (moteur_complet.rose corrigé, C0 b4ff6199, 4 Gio) :
#   source complète  26 588 lignes -> 37 min 14 s, ELF 3 764 900 o sha 253a16d5…
#   source compactée 22 387 lignes -> 28 min 51 s, ELF 3 764 900 o sha 253a16d5…
# Soit −22 % de temps de compilation, ELF OCTET POUR OCTET IDENTIQUE.
set -euo pipefail
src="${1:-compilateur/moteur_complet.rose}"
out="${2:-/dev/stdout}"
python3 - "$src" > "$out" <<'PY'
import sys
from pathlib import Path
lignes = Path(sys.argv[1]).read_text().splitlines(keepends=True)
for ligne in lignes:
    if not ligne.strip() or ligne.lstrip().startswith('#'):
        continue
    sys.stdout.write(ligne)
PY

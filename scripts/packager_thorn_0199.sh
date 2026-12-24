#!/usr/bin/env bash
# scripts/packager_thorn_0199.sh — assemble l'asset Thorn livré avec 0.1.99.
# Non destructif : n'écrit que docs/telechargements/thorn-preuves-0.1.99.zip.
set -euo pipefail
RACINE="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$RACINE"
TMP="$(mktemp -d /tmp/opencode/thorn_pack_XXXXXX)"
trap 'rm -rf "$TMP"' EXIT
cp -r thorn/src thorn/docs \
      thorn/preuve_bench.rose thorn/tests_preuve_bench.sh \
      thorn/tests_regression.sh thorn/LIVRABLE_0199.md "$TMP/"
DEST="$RACINE/docs/telechargements/thorn-preuves-0.1.99.zip"
mkdir -p "$(dirname "$DEST")"
(cd "$TMP" && zip -qr "$DEST" .)
echo "Asset Thorn produit : $DEST ($(stat -c%s "$DEST") o)"
sha256sum "$DEST"

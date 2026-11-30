#!/usr/bin/env bash
# Chaîne complète : Rose -> JavaScript -> APK Android signé.
#
#   rose transpile app.rose --cible js  ->  app_gen.js
#   app_gen.js + pont.js                ->  assets/rose/app.js
#   android/build.sh                    ->  dist/rose-android-0.1.0.apk
#
# Aucun commit, aucun push, aucun PID tiers touché.
set -euo pipefail

ICI="$(cd "$(dirname "$0")" && pwd)"
RACINE="$(cd "$ICI/.." && pwd)"
APP="$RACINE/android/app/src/main/assets/rose"

# Binaire Rust oracle : LE seul qui sait transpiler vers JS (le CLI C0 refuse,
# voir le commit 184d8c0). Le binaire `rose/rose` est un ancien oracle ; la
# chaîne utilisée ici est `rose/target/release/rose`, dont la sortie JS est
# conforme à app.rose (exemple 0 en >>~). Surchargeable avec ROSE_BIN.
ROSE_BIN="${ROSE_BIN:-/home/clausake/Stefan/ROSE/rose/target/release/rose}"
if [ ! -x "$ROSE_BIN" ]; then
  echo "ROSE_BIN introuvable : $ROSE_BIN" >&2; exit 2
fi

echo "[1/5] Vérification + transpilation Rose -> JS (oracle Rust)"
"$ROSE_BIN" --version
echo "      rose sha256 : $(sha256sum "$ROSE_BIN" | cut -d' ' -f1)"
"$ROSE_BIN" transpile "$ICI/app.rose" --cible js -o "$ICI/app_gen.js"

echo "[2/5] Assemblage de app.js (JS généré + pont hôte générique)"
{
  cat "$ICI/app_gen.js"
  printf '\n'
  cat "$ICI/pont.js"
} > "$APP/app.js"
echo "      app.js : $(stat -c %s "$APP/app.js") octets"

echo "[3/5] Test du pont sous Node (sans moteur factice : API Rose simulée)"
node "$ICI/tests/test-pont.js"

echo "[4/5] Construction de l'APK"
"$RACINE/android/build.sh"

echo "[5/5] Empreinte"
APK="$RACINE/android/dist/rose-android-0.1.0.apk"
sha256sum "$APK"
echo "TERMINÉ : $APK"

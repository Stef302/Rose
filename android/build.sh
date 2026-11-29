#!/usr/bin/env bash
# Construit l'APK Rose Android SANS Gradle, avec les outils réellement mesurés
# sur cette machine. Voir README.md et rose/docs/APP_ANDROID.md.
#
# Aucun commit, aucune publication, aucun PID tiers touché.
set -euo pipefail

RACINE="$(cd "$(dirname "$0")" && pwd)"
APP="$RACINE/app/src/main"

# Outils mesurés le 29/11/2026. Surchargeables par variables d'environnement.
AAPT2="${AAPT2:-/usr/lib/android-sdk/build-tools/29.0.3/aapt2}"         # aarch64 natif : fonctionne ici
ZIPALIGN="${ZIPALIGN:-/usr/lib/android-sdk/build-tools/29.0.3/zipalign}"
D8_JAR="${D8_JAR:-/home/clausake/androidsdk/build-tools/34.0.0/lib/d8.jar}"
APKSIGNER="${APKSIGNER:-/home/clausake/androidsdk/build-tools/34.0.0/apksigner}"
ANDROID_JAR="${ANDROID_JAR:-/home/clausake/androidsdk/platforms/android-34/android.jar}"
MIN_API=21
CIBLE_API=34

for outil in "$AAPT2" "$ZIPALIGN" "$D8_JAR" "$APKSIGNER" "$ANDROID_JAR"; do
  if [ ! -e "$outil" ]; then
    echo "OUTIL MANQUANT : $outil (définir la variable correspondante)" >&2
    exit 2
  fi
done

TMP="$(mktemp -d /tmp/rose-android-build.XXXXXX)"
trap 'rm -rf "$TMP"' EXIT
mkdir -p "$TMP/gen" "$TMP/obj" "$TMP/dex" "$TMP/out" "$RACINE/dist"

echo "[1/7] Ressources : aapt2 compile"
"$AAPT2" compile --dir "$APP/res" -o "$TMP/res.zip"

echo "[2/7] Ressources + manifeste + assets : aapt2 link (génère R.java)"
"$AAPT2" link \
  -o "$TMP/out/base.apk" \
  -I "$ANDROID_JAR" \
  --manifest "$APP/AndroidManifest.xml" \
  -A "$APP/assets" \
  --java "$TMP/gen" \
  -R "$TMP/res.zip" \
  --auto-add-overlay \
  --min-sdk-version "$MIN_API" --target-sdk-version "$CIBLE_API"

echo "[3/7] Java : javac --release 8"
SOURCES="$(find "$TMP/gen" "$APP/java" -name '*.java')"
javac --release 8 -encoding UTF-8 -cp "$ANDROID_JAR" -d "$TMP/obj" $SOURCES

echo "[4/7] Dex : d8 (via java -cp d8.jar, binaire 34 x86_64 non exécutable ici)"
java -cp "$D8_JAR" com.android.tools.r8.D8 \
  --lib "$ANDROID_JAR" --min-api "$MIN_API" --output "$TMP/dex" \
  $(find "$TMP/obj" -name '*.class')

echo "[5/7] Assemblage + alignement"
cp "$TMP/out/base.apk" "$TMP/out/unsigned.apk"
cp "$TMP/dex/classes.dex" "$TMP/out/classes.dex"
( cd "$TMP/out" && zip -q unsigned.apk classes.dex )
"$ZIPALIGN" -f 4 "$TMP/out/unsigned.apk" "$TMP/out/aligned.apk"

echo "[6/7] Signature de debug (keystore jetable, généré dans $TMP)"
keytool -genkeypair \
  -keystore "$TMP/debug.jks" -storepass android -keypass android \
  -alias rose-android -dname "CN=Rose Android Debug, OU=non-production" \
  -validity 3650 -keyalg RSA -keysize 2048 >/dev/null 2>&1
"$APKSIGNER" sign \
  --ks "$TMP/debug.jks" --ks-pass pass:android --key-pass pass:android \
  --v1-signing-enabled true --v2-signing-enabled true \
  "$TMP/out/aligned.apk"

echo "[7/7] Vérification et copie"
"$APKSIGNER" verify --verbose --print-certs "$TMP/out/aligned.apk"

APK="$RACINE/dist/rose-android-0.1.0.apk"
cp "$TMP/out/aligned.apk" "$APK"
{
  echo "date            : $(date -u +%FT%TZ)"
  echo "fichier         : $APK"
  echo "sha256          : $(sha256sum "$APK" | cut -d' ' -f1)"
  echo "taille          : $(stat -c %s "$APK") octets"
  echo "aapt2           : $($AAPT2 version 2>&1 | head -1)"
  echo "android.jar     : $ANDROID_JAR"
  echo "d8              : $(java -cp "$D8_JAR" com.android.tools.r8.D8 --version | head -1)"
  echo "minSdk/targetSdk: $MIN_API / $CIBLE_API"
} > "$RACINE/dist/build-info.txt"

echo "APK PRÊT : $APK"
echo "INFO     : $RACINE/dist/build-info.txt"

# Rose Android — projet complet (sans Gradle)

Application Android légère : **interface native Java, 5 écrans en XML, moteur Rose WASM réel exécuté dans une WebView locale**. Aucun React Native, aucun Capacitor, aucun serveur, aucun moteur factice.

Documentation détaillée : [`../rose/docs/APP_ANDROID.md`](../rose/docs/APP_ANDROID.md).

## Construire

```bash
cd /tmp/opencode/v26android/android
./build.sh
# -> dist/rose-android-0.1.0.apk
# -> dist/build-info.txt (sha256, taille, versions outils)
```

Outils mesurés le 29/11/2026 (surchargeables par variables d'environnement dans `build.sh`) :

| Variable | Valeur par défaut mesurée |
|---|---|
| `AAPT2` | `/usr/lib/android-sdk/build-tools/29.0.3/aapt2` (aarch64 natif) |
| `ZIPALIGN` | `/usr/lib/android-sdk/build-tools/29.0.3/zipalign` |
| `ANDROID_JAR` | `/home/clausake/androidsdk/platforms/android-34/android.jar` |
| `D8_JAR` | `/home/clausake/androidsdk/build-tools/34.0.0/lib/d8.jar` (appelé via `java -cp … com.android.tools.r8.D8`) |
| `APKSIGNER` | `/home/clausake/androidsdk/build-tools/34.0.0/apksigner` |

Le SDK de `/usr/lib/android-sdk` **seul** est partiel : il n'a ni `platforms/android-*/android.jar`, ni `d8`. Les binaires x86_64 des build-tools 34 de `/home/clausake/androidsdk` ne s'exécutent pas ici (binfmt cherche `/lib64/ld-linux-x86-64.so.2`, absent) : seul `d8.jar` est utilisé, via Java.

## Vérifier le moteur sans appareil

```bash
node test-pont.js
```

Ce test exécute les scripts JS **embarqués dans l'APK** (`assets/rose/rose-wasm.js` et `assets/rose/index.html`) avec le vrai `rose.wasm` : 7/7 cas validés, version lue `Rose 0.1.7`, y compris reprise après une erreur Rose.

## Écrans

| Écran | Layout |
|---|---|
| Éditeur (coloration, Exécuter/Analyser/LaTeX) | `app/src/main/res/layout/screen_editor.xml` |
| Console / sortie | `app/src/main/res/layout/screen_console.xml` |
| Exemples (`3x-7x`, réversibilité, brique PGCD, `40!`, Fibonacci) | `app/src/main/res/layout/screen_exemples.xml`, `item_exemple.xml` |
| Fichiers (ouvrir/enregistrer `.rose` via SAF) | `app/src/main/res/layout/screen_fichiers.xml` |
| À propos / réglages (versions, méthode, thèmes) | `app/src/main/res/layout/screen_apropos.xml` |

Coque : `app/src/main/res/layout/activity_main.xml`. Activité : `app/src/main/java/com/stef302/roseandroid/MainActivity.java`.

## Ce qui est prouvé

- `aapt2 compile` + `aapt2 link` (R.java généré, assets inclus) : OK.
- `javac --release 8 -encoding UTF-8` + `d8` : OK.
- `classes.dex` **à la racine de l'APK**, `zipalign`, signature v1/v2/v3 : OK (`apksigner verify` → `Verifies`).
- `aapt2 dump badging` : `com.stef302.roseandroid`, minSdk 21, targetSdk 34, activité lanceuse présente.
- Pont JS + WASM réels : 7/7 cas.

## Limites exactes

- **Pas d'émulateur ni d'appareil ici** : le rendu Android et le chargement WebView n'ont pas été observés à l'écran. APK signé ≠ APK exécuté.
- **Signature debug jetable** (keystore régénéré à chaque build, mot de passe `android`) : pas une clé de publication.
- **Moteur WASM 0.1.7 embarqué**, alors que la CLI locale annonce **0.1.93** : les deux versions sont affichées dans l'écran À propos. Certaines sémantiques récentes peuvent différer.
- **Gradle absent** : le build passe uniquement par `build.sh` ; aucun `build.gradle` n'est fourni ni testé.
- Pas d'AndroidX, pas d'adaptive icon, coloration syntaxique minimale, injection du WASM en base64 (~1,3 Mo) au démarrage (découpée en morceaux de 64 Kio pour la limite Binder).
- L'ELF aarch64 (`docs/telechargements/rose-aarch64-linux`, PIE statique) n'est pas intégré ; seul le WASM l'est. Procédure JNI documentée dans `APP_ANDROID.md`.
- Aucun commit, push ou publication effectué.

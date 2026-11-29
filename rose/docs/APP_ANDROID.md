# Rose sur Android — application native légère avec moteur WASM réel

**Constat daté : 29/11/2026. Aucun commit, aucun push, aucune publication.**
Worktree exclusif : `/tmp/opencode/v26android` (HEAD `b8e57ab`).

## 1. Stack choisie et pourquoi

**Interface 100 % native Java Android (une seule `Activity`, 5 écrans en XML) + moteur Rose WASM réel dans une `WebView` locale.**

| Option | Verdict mesuré |
|---|---|
| React Native | Rejeté : `npx react-native` absente, pas de SDK complet dans `/usr/lib/android-sdk`, pas d'émulateur. Lourd pour une app qui n'a besoin que d'un moteur et de 5 écrans. |
| Capacitor / Cordova | Rejeté : paquets absents (`npm ls -g` sans capacitor/cordova), et auraient ajouté une couche inutile. |
| **WebView native + WASM** | **Retenue.** `docs/rose.wasm` (962 115 o) et `docs/telechargements/rose-wasm.wasm` (967 750 o) sont de vrais modules WebAssembly (`0061 736d` en tête), sans aucun import, avec l'ABI C `rose_*`. Le glue `docs/rose-wasm.js` est sans dépendance externe. APK final : **365 773 octets**. |

L'application n'utilise **aucun moteur factice** : elle charge l'octet pour octet le module `docs/telechargements/rose-wasm.wasm` fourni par le dépôt Rose.

### Outils réellement mesurés sur cette machine

| Outil | Chemin mesuré | État |
|---|---|---|
| `java` / `javac` | `/usr/bin/java`, `/usr/bin/javac` | OpenJDK 17.0.21.1 — OK |
| `aapt2`, `zipalign` | `/usr/lib/android-sdk/build-tools/29.0.3/` | binaires **aarch64 natifs** — OK |
| `apksigner` | `/usr/lib/android-sdk/build-tools/29.0.3/apksigner` | script + `/usr/share/java/apksigner.jar` — OK |
| `android.jar` | `/home/clausake/androidsdk/platforms/android-34/android.jar` | présent — OK |
| `d8.jar` | `/home/clausake/androidsdk/build-tools/34.0.0/lib/d8.jar` | exécuté via `java -cp … com.android.tools.r8.D8` (D8 8.2.2-dev) — OK |
| build-tools 34 **binaires natifs** | `/home/clausake/androidsdk/build-tools/34.0.0/{aapt2,zipalign}` | **inutilisables ici** : ELF x86_64, binfmt cherche `/lib64/ld-linux-x86-64.so.2` absent |
| `/usr/lib/android-sdk/platforms/` | — | **absent** : c'est ce SDK seul qui est partiel |
| Gradle, React Native, Capacitor | — | absents |
| Émulateur / appareil | — | absent : **aucun test d'exécution sur écran Android** |

Important : le brief initial décrivait un SDK partiel sans `android.jar`. La re-mesure a trouvé `android.jar` (API 34) et `d8.jar` dans `/home/clausake/androidsdk` : **un APK signé installable a donc pu être produit**, contrairement à l'hypothèse de départ.

## 2. Les 5 écrans (vrais layouts XML)

Tous les écrans sont gonflés depuis `android/app/src/main/res/layout/` dans une `Activity` unique ; la barre de navigation en bas bascule leur visibilité.

| # | Écran | Layout | Contenu réel |
|---|---|---|---|
| 1 | **Éditeur** | `screen_editor.xml` | `EditText` monospace (`x = 5 / >> 3x - 7x` préchargé), coloration simple (mots-clés, nombres, `>>`) via `Coloration.java`, boutons Exécuter / Analyser / LaTeX / Effacer / Exemple. |
| 2 | **Console / sortie** | `screen_console.xml` | `TextView` sélectionnable dans un `ScrollView`, source + sortie + temps mesuré, bouton « Effacer la console ». |
| 3 | **Exemples** | `screen_exemples.xml` + `item_exemple.xml` | 5 cartes : calcul formel `3x-7x`, réversibilité (aller-retour exact), brique PGCD, `40!`, Fibonacci. Chaque carte a Charger et Exécuter. |
| 4 | **Fichiers** | `screen_fichiers.xml` | `ACTION_OPEN_DOCUMENT` / `ACTION_CREATE_DOCUMENT` (Storage Access Framework) pour ouvrir et enregistrer un `.rose` dans le stockage Android. |
| 5 | **À propos / réglages** | `screen_apropos.xml` | Versions (CLI Rose 0.1.93 **mesurée**, version du moteur WASM **lue au démarrage**), méthode interpréteur/JIT, limites, test moteur `>> 2 ^ 100`, thèmes clair/sombre persistés dans `SharedPreferences` via `recreate()`. |

Coque commune : `activity_main.xml` (conteneur + barre de navigation + WebView 1dp invisible). Lanceur vectoriel : `res/drawable/ic_launcher.xml`.

## 3. Intégration du moteur

- Assets embarqués dans l'APK : `assets/rose/rose.wasm`, `assets/rose/rose-wasm.js`, `assets/rose/index.html`.
- `rose-wasm.js` est une copie de `docs/rose-wasm.js` dont la seule ligne `export default Rose;` a été retirée (chargement comme script classique). Le reste est identique, licence incluse.
- Android lit `rose.wasm` depuis les assets, l'encode en base64 et l'injecte dans la WebView **par morceaux de 64 Kio** (limite ~1 Mo par transaction Binder) dans `window.roseOctets`, puis appelle `roseInitialiser(window.roseOctets.join(''))` ; le JS fait `WebAssembly.instantiate(octets, {})` puis `Rose.configure({ instance })`. Cela évite `fetch('file:///android_asset/…')`, refusé par les WebView pour cause d'origine nulle.
- ABI utilisée : `rose_alloc`, `rose_free`, `rose_execute`, `rose_execute_latex`, `rose_analyse`, `rose_version`, `rose_free_buffer`, `rose_prendre_sortie`, `rose_dernier_panic`.
- Le pont `AndroidBridge.onResultat(id, texte, erreur)` renvoie les résultats au UI thread ; les commandes sont citées avec `JSONObject.quote` (aucune injection JS depuis le code saisi).
- Une panique Rose (`panic = abort` en WASM) est récupérée par le glue ; le module reste réutilisable après l'erreur (vérifié : cas c6 puis c7).

### Versions mesurées — ne pas confondre

```
CLI locale  : rose --version -> Rose 0.1.93 — langage de programmation en français (maths exactes, JIT, AOT, compilation autonome)
docs/rose.wasm                          -> Rose 0.1.6 — compilateur Rust + JIT Cranelift (sémantique exacte)
docs/telechargements/rose-wasm.wasm     -> Rose 0.1.7 — compilateur Rust + JIT Cranelift (sémantique exacte)
```

C'est le module **0.1.7** qui est embarqué. L'écran À propos affiche les deux valeurs : la version du langage (0.1.93, mesurée sur la CLI de cette machine) et la version réellement chargée, lue au démarrage.

### Et l'ELF aarch64 ?

`docs/telechargements/rose-aarch64-linux` est un **exécutable PIE statique** aarch64 (`file` : `ELF 64-bit LSB pie executable, ARM aarch64, static-pie linked`, 5 456 976 o), pas une bibliothèque partagée. Il ne peut donc **pas** être chargé par `System.loadLibrary` en l'état.

Procédure documentée, **non implémentée** (l'app utilise le WASM à la place) :
1. dans Termux sur l'appareil : `termux-setup-storage`, copier l'ELF, `chmod +x rose-aarch64-linux`, puis `./rose-aarch64-linux programme.rose` ;
2. pour un vrai pont JNI : recompiler le moteur en bibliothèque partagée Android (`-shared -fPIC`, NDK Clang, cible `aarch64-linux-android`, sans dépendance à `/lib/ld-linux-aarch64.so.1`), déclarer `System.loadLibrary("rose")` et une classe `RoseNative` avec des méthodes `native String execute(String)` ;
3. l'ELF statique peut être embarqué comme asset et exécuté via un binaire helper, mais cela ajoute un processus et n'apporte rien face au WASM déjà intégré.

## 4. Build et preuves

```bash
cd /tmp/opencode/v26android/android
./build.sh
```

Sortie : `android/dist/rose-android-0.1.0.apk` + `android/dist/build-info.txt` (sha256, taille, versions des outils).

Chaîne validée (7 étapes) : `aapt2 compile --dir res` → `aapt2 link … -A assets --java … --auto-add-overlay` → `javac --release 8 -encoding UTF-8` → `java -cp d8.jar com.android.tools.r8.D8 --lib android.jar --min-api 21` → copie de `classes.dex` **à la racine de l'APK** → `zipalign -f 4` → `keytool` + `apksigner sign` + `apksigner verify`.

Preuves de sortie (exécutées le 29/11/2026) :

```
[1/7] Ressources : aapt2 compile
[2/7] Ressources + manifeste + assets : aapt2 link (génère R.java)
[3/7] Java : javac --release 8
[4/7] Dex : d8 (via java -cp d8.jar, binaire 34 x86_64 non exécutable ici)
[5/7] Assemblage + alignement
[6/7] Signature de debug (keystore jetable, généré dans /tmp/rose-android-build.*)
[7/7] Vérification et copie
Verifies
Verified using v1 scheme (JAR signing): true
Verified using v2 scheme (APK Signature Scheme v2): true
Verified using v3 scheme (APK Signature Scheme v3): true
APK PRÊT : …/android/dist/rose-android-0.1.0.apk
```

Contenu vérifié dans l'APK (`unzip -l`) : `AndroidManifest.xml`, `classes.dex` à la racine, `resources.arsc`, 7 layouts, `assets/rose/rose.wasm` (967 750 o), `assets/rose/rose-wasm.js`, `assets/rose/index.html`. `aapt2 dump badging` : paquet `com.stef302.roseandroid`, `versionCode=1`, `minSdk=21`, `targetSdk=34`, activité lanceuse `MainActivity`.

Pont JS testé avec les scripts **réels** de l'APK dans un contexte Node (`/tmp/opencode/test_js_bridge.js`) :

```
VERSION WASM -> Rose 0.1.7 — compilateur Rust + JIT Cranelift (sémantique exacte)
RESULTAT c1 -> "3\n"                       (x = 5 ; >> 3x - 7x)
RESULTAT c2 -> "17\n"                      (réversibilité)
RESULTAT c3 -> "6\n"                       (pgcd(48,18))
RESULTAT c4 -> "815915283247897734345611269596115894272000000000\n"  (40!)
RESULTAT c5 -> "55\n"                      (fib(10))
RESULTAT c6 -> "Rose : erreur — … Variable 'x' utilisée sans valeur\n"
RESULTAT c7 -> "2\n"                       (reprise après erreur)
PONT JS VALIDE : 7/7 cas
```

Les 5 exemples de l'écran Exemples ont aussi été comparés à la CLI Rose 0.1.93 (mêmes résultats).

## 5. Limites exactes

- **Aucun test sur appareil ou émulateur** : aucun n'est installé ici. L'APK est signé et vérifié, les layouts compilent, le pont JS est exécuté en Node avec le vrai WASM — mais le rendu Android et le chargement WebView n'ont pas été observés sur un écran.
- **Signature de debug jetable** : le keystore est régénéré à chaque `build.sh` (mot de passe `android`). Ce n'est **pas** une clé de publication ; les mises à jour installées dessus nécessiteraient la même clé.
- **Moteur WASM 0.1.7, pas 0.1.93** : le module fourni dans `docs/telechargements/` est ancien. Les programmes très récents ou dépendants de correctifs 0.1.93 peuvent différer. À noter : `>> 1/3 + 1/6` rend `0.5` dans ce WASM (comme dans la CLI mesurée ici), ce qui n'est pas l'arithmétique rationnelle exacte attendue d'un Rose récent.
- **Gradle absent** : pas de `build.gradle` exécuté. Le projet est construit par `android/build.sh`. Une migration Android Studio est possible (les sources utilisent uniquement le framework Android, sans AndroidX).
- **Pas d'adaptive icon**, pas de Material Design / AndroidX : volontaire, pour rester léger et compatible avec le SDK disponible.
- **Injection base64 ~1,3 Mo** dans la WebView au démarrage, découpée en morceaux de 64 Kio pour rester sous la limite Binder : fonctionnel mais non optimisé (un `WebViewAssetLoader` AndroidX serait plus propre si AndroidX était disponible).
- **Coloration syntaxique minimale** : mots-clés, nombres et `>>` uniquement ; pas de parseur complet.
- **ELF aarch64 non intégré** : voir §3 ; seul le WASM est embarqué.
- Rien n'a été publié (ni dépôt, ni release, ni artefact GitHub). Le profil GitHub du projet reste **Stef302** ; ce travail n'y a pas été poussé.

## 6. Fichiers créés

```
android/build.sh
android/README.md
android/test-pont.js
android/app/src/main/AndroidManifest.xml
android/app/src/main/java/com/stef302/roseandroid/{MainActivity,Exemples,Coloration}.java
android/app/src/main/res/layout/{activity_main,screen_editor,screen_console,screen_exemples,item_exemple,screen_fichiers,screen_apropos}.xml
android/app/src/main/res/values/{strings,colors,styles}.xml
android/app/src/main/res/drawable/ic_launcher.xml
android/app/src/main/assets/rose/{rose.wasm,rose-wasm.js,index.html}
android/dist/rose-android-0.1.0.apk          (artefact de build, signé)
android/dist/build-info.txt
rose/docs/APP_ANDROID.md                     (ce document)
```

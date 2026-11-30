# Rose Android — WebView + moteur WASM, construit sans Gradle

Application Android légère : **une `Activity` WebView** qui affiche une interface
écrite en Rose (`android-rose/app.rose`, transpilée en JS) et exécute le
**vrai moteur Rose WASM 0.1.97** embarqué dans les assets. Aucun React Native,
aucun Capacitor, aucun serveur, aucun moteur factice. Aucun layout XML d'écran.

Documentation historique (architecture XML antérieure, maintenant obsolète) :
`../rose/docs/APP_ANDROID.md` et `../rose/docs/APP_ANDROID_ROSE.md`.

## Construire

```bash
cd /home/clausake/Stefan/ROSE
bash android-rose/build.sh
# -> android/dist/rose-android-0.1.0.apk
# -> android/dist/build-info.txt (sha256, taille, versions outils)
```

`android-rose/build.sh` : `rose transpile … --cible js` (binaire
`rose/target/release/rose`) → `app_gen.js` + `pont.js` = `assets/rose/app.js`
→ tests Node → `android/build.sh` (aapt2 → javac → d8 → zipalign → apksigner).

| Variable | Valeur par défaut mesurée |
|---|---|
| `AAPT2` / `ZIPALIGN` | `/usr/lib/android-sdk/build-tools/29.0.3/` (aarch64 natifs) |
| `ANDROID_JAR` | `/home/clausake/androidsdk/platforms/android-34/android.jar` |
| `D8_JAR` | `/home/clausake/androidsdk/build-tools/34.0.0/lib/d8.jar` (via `java -cp … com.android.tools.r8.D8`) |
| `APKSIGNER` | `/home/clausake/androidsdk/build-tools/34.0.0/apksigner` |
| `ROSE_BIN` | `/home/clausake/Stefan/ROSE/rose/target/release/rose` |

## Vérifier sans appareil

```bash
node android-rose/tests/test-pont.js         # 16/16 — logique Rose transpilée, API Rose simulée
node android-rose/tests/test-regressions.js  # 5/5  — navigation/global/erreurs/chaîne de build
node android/test-pont.js                    # 7/7  — index.html + app.js + WASM réels, bout en bout
node android/test-pont-selfhost.js           # 7/7  — glue + WASM réels (version lue : 0.1.97)
```

Pour tester **l'APK** plutôt que les sources : extraire l'APK, copier ses
`assets/rose/*` sous `<extraction>/app/src/main/assets/rose/`, puis lancer les
deux scripts `android/test-pont*.js` copiés à la racine de l'extraction.

## Écrans

Les 5 écrans (Éditeur, Console, Exemples, Fichiers, À propos) et la barre de
navigation sont produits par la table de widgets de `vue()` en Rose et rendus
en DOM par le pont JS générique. La coque Java (`MainActivity.java`) ne fait
que charger `index.html`, injecter `rose.wasm` en base64 par morceaux de 64 Kio
et transmettre les erreurs d'asset au rendu.

## Bugs corrigés (30/11/2026)

- **Barre de navigation empilée** : les 5 boutons avaient `left:0` et se
  superposaient ; seul un bouton était visible, rendant l'app inutilisable
  (« vide et buggée »). Chaque `nav:N` a maintenant sa propre position.
- **`globalThis.pont` non protégé** : sur une WebView ancienne sans `globalThis`,
  une `ReferenceError` empêchait le premier rendu → écran blank. Le pont
  retombe sur `window`.
- **Statut bloqué sur « chargement du moteur WASM… »** même après succès :
  `v_pret` est appelé après initialisation.
- **Erreurs silencieuses** : `atob`, `WebAssembly.instantiate` et la lecture de
  l'asset `rose.wasm` remontent maintenant un message visible dans l'UI.
- **`onPageFinished` répété** : les morceaux base64 s'accumulaient (WASM
  concaténé, instantiation en échec) ; garde-fou + `morceaux.clear()`.
- **`app_gen.js` périmé** (exemple 0 en `>>` au lieu de `>>~`) : régénéré ;
  `app.js` = `app_gen.js` + `pont.js` est vérifié par un test.
- **`android/test-pont.js` cassé** (cherchait un `<script>` inline disparu) :
  réécrit comme test de bout en bout avec les vrais assets.

## Limites exactes

- **Pas d'émulateur ni d'appareil ici** : le rendu WebView Android n'a pas été
  observé sur appareil. Le rendu a été vérifié en navigateur headless (capture
  avant/après), la logique et le WASM en Node avec les fichiers de l'APK.
- Signature **debug jetable** (keystore régénéré à chaque build) : pas une clé
  de publication.
- Fichiers = `localStorage` WebView, pas Storage Access Framework.
- `res/values/*` contient encore des libellés historiques non utilisés par
  l'interface WebView.
- Aucun commit, push ou publication effectué.

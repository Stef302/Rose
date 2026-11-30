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
node android-rose/tests/test-nouveautes.js   # 50/50 — checksum, input(), multifichier, coloration, utilitaires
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

## Nouveautés du 30/11/2026 (demandes utilisateur)

### 1. Mise à jour auto du moteur WASM depuis le site

`res/values/strings.xml` porte trois **défauts** : `url_wasm`, `url_checksums`
(URL d'un fichier de checksums au format `sha256  rose-wasm.wasm`, accepté
aussi en JSON/ligne nue) et `sha_wasm_attendu` (= empreinte du module embarqué,
`96c16e29…`, module formel multi-variables embarqué). L'écran **À propos** permet de changer URL, URL de checksum et
empreinte : le choix est conservé dans `localStorage` (`rose-android-reglages.v1`)
et transmis à la coque Java via `pont.reglagesWasm()` / `pont.definirReglagesParDefaut()`.

La vérification est **automatique au premier chargement** (la coque Java appelle
`pont.definirReglagesParDefaut`, ce qui déclenche `verifierMiseAJour(true)` une
seule fois par session, sauf `majAuto=false`). Séquence réelle :
`GET checksum` → parseur (`pont.parserChecksums`, testé avec
une fixture locale) → `GET WASM` → SHA-256 (`WebCrypto`, repli JS exact) →
**comparaison** → écriture atomique d'une seule clé `localStorage`
(`rose-android-wasm.v1`) → ré-instanciation du moteur. Toute erreur (HTTP,
checksum absent/invalide, empreinte différente) affiche **la raison** dans
`ap:maj_statut` et dans le statut général ; le moteur embarqué reste utilisé
en repli **explicite**, jamais silencieux. Le module vérifié est conservé dans une
seule clé `localStorage` écrite d'un coup (remplacement atomique) et est
**réutilisé au démarrage suivant** uniquement si son empreinte et le réglage
courant concordent ; sinon repli affiché. Le bouton « Vérifier le moteur en
ligne » relance la vérification à la demande. Ajout de
`<uses-permission android:name="android.permission.INTERNET"/>` (HTTPS requis :
`usesCleartextTraffic="false"`). **Le réseau n'a pas pu être testé ici** : seuls
le parseur et la validation d'empreinte le sont (fixture locale, 9 cas).

### 2. Texte en rouge

Les titres qui étaient orange (`#e65100`) passent en rouge Variables CSS par
thème : `#ff6b6b` sur fond sombre (contraste ≈ 6,0:1), `#b71c1c` sur fond
clair (≈ 6,4:1). `colors.xml` passe aussi `accent` en `#C62828`. Vérifié par
capture headless + test des sélecteurs `.rich-A` / `.c-accent`.

### 3. Barre masquée

`MainActivity.appliquerAffichageBordEnBord()` masque la **barre de navigation
système Android** (et étend le contenu sous la barre d'état) avec détection
d'API : flags `HIDE_NAVIGATION | IMMERSIVE_STICKY` depuis API 19, barre
transparente API 21–34, couleur opaque `#212121` exigée par Android 15+ (API 35).
**Incertitude documentée** : la « barre rose » de la capture pourrait être, à la
place, la barre d'onglets de l'app ; un réglage simple est donc fourni —
bouton « Afficher/masquer la barre d'onglets » dans **À propos** (classe CSS
`sans-nav`) et `bool masquer_barre_onglets` dans `strings.xml`. Le rendu réel
des barres système n'a pas été observé (pas d'appareil/émulateur ici).

### 4. `input()` — saisie réelle

Syntaxe Rose : `x = input("Votre nom ?")` ou `>> input("Nombre ?")`. Le WASM
n'ayant pas de callback d'entrée, le pont réécrit le source AVANT exécution en
remplaçant chaque appel par une chaîne littérale fournie par le widget DOM
(champ + « Envoyer » + « Annuler »). Annulation, `Escape`, `pont.refuserSaisie()`
et timeout (30 s par défaut) rejettent avec un message visible dans la console :
**aucune valeur n'est simulée**. `Rose.input(prompt)` est aussi exposé aux
appels JS. 13 cas testés, y compris le chemin widget → moteur.

### 5. Multifichier + `importer`

L'onglet **Fichiers** gagne : Nouveau, Renommer, Supprimer (par bouton
individuel), Enregistrer, ouvrir/sélectionner le fichier courant, et un
compteur de fichiers/lignes/caractères. Le stockage reste le mapping
`localStorage` `nom → source` (rétrocompatible avec les fichiers existants).
`importer "lib.rose"` est résolu **côté pont** : le contenu du fichier est
inséré dans le source avant appel au WASM (profondeur max 8, cycles détectés,
fichier absent laissé au moteur pour que son erreur soit visible). Le module
WASM embarqué ne sait pas ouvrir plusieurs sources : cette inlining est la
limite exacte et la solution retenue. Les 5 exemples existants restent intacts.

### 6. Coloration syntaxique étendue

Le colorateur en Rose émet maintenant `§M` mots-clés, `§T` types (`entier`,
`chaine`, `booleen`, …), `§S` chaînes, `§C` commentaires complets, `§N` nombres
(décimaux inclus), `§O` opérateurs, `§F` appels de fonction et `§A` pour `>>`.
Les classes CSS correspondantes sont définies dans `index.html` pour les deux
thèmes. Un test unitaire vérifie chaque catégorie sur un extrait réel.

### 7. Utilitaires ajoutés

Copier le code (`navigator.clipboard` + repli `execCommand`), recherche dans le
code (occurrences + lignes), numéros de ligne (gouttière synchronisée avec la
coloration), statistiques de fichier (lignes/caractères/mots, calculés en Rose),
bascule de la barre d'onglets, clearing de la console (déjà présent). Tous sont
vérifiables via `test-nouveautes.js`.

## Vérification headless (capture réelle du 30/11/2026)

```bash
node android-rose/tests/capture-headless.js
# -> rose-editeur-sombre.png, rose-apropos-sombre.png,
#    rose-apropos-clair.png, rose-input.png
```

Mesuré par `getComputedStyle` sur la page servie en `file://` (Chromium
headless, 412×915) : `.c-accent` = `rgb(255,107,107)` en thème sombre et
`rgb(183,28,28)` en thème clair ; deux titres rouges visibles dans **À propos**
(« Rose · Android », « Mise à jour du moteur WASM ») ; widget `#pont-saisie`
présent avec champ + Envoyer + Annuler ; 0 erreur JavaScript de page. Les
captures sont dans `/tmp/opencode/` (hors du dépôt).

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

## Palette et navigation (30/11/2026)

- Plus aucun bleu : les accents sont **rouge vif** (`#ff3b3b` en sombre,
  `#d50000` en clair) et **lime** (`#bfff00` / `#558b00`).
- La barre d’onglets de l’APP reste **visible par défaut** (`navvisible = vrai`).
  Ce sont les **barres système Android** (status + navigation) qui sont
  masquées par la coque Java en mode immersif, avec réapplication au retour
  du focus. Le réglage « Afficher/masquer » de À propos ne concerne que la
  barre d’onglets de l’app.
- Les zones de texte sont limitées en hauteur (`34vh` / `42vh`) pour éviter
  les grands blocs vides sur écran de téléphone.

# WASM Android ↔ site ↔ SHA256SUMS — pourquoi le moteur Android « semble en avance »

**Constat mesuré le 01/12/2026 (UTC) depuis ce worktree isolé.** Ce document est
une analyse + une proposition de correction. Il **ne modifie ni l'APK, ni le
site, ni les fichiers de checksums** : ces changements doivent être faits dans
les chantiers dédiés, puis re-mesurés.

## 1. Ce qui a réellement été mesuré

Commandes exécutées (une seule salve, `curl -sS --max-time 20`, puis `sha256sum`
des réponses enregistrées dans `/tmp/opencode/`) :

```
curl -sS -o /tmp/opencode/rose-live-*.bin -w 'HTTP=%{http_code} BYTES=%{size_download}\n' <URL>
sha256sum /tmp/opencode/rose-live-*.bin
strings <fichier> | grep -Eo '0\.1\.[0-9]+' | sort -u
```

| URL / fichier | HTTP | Octets | SHA-256 | Version(s) lue(s) |
|---|---:|---:|---|---|
| `https://stef302.github.io/Rose/rose.wasm` | 200 | 962 115 | `9a4fd934f7f6f6053b3dc1a54d0433b4cf024607f3b5370a3829c8e857189718` | `0.1.47`, `0.1.6` |
| `https://stef302.github.io/Rose/telechargements/rose-wasm.wasm` | 200 | 8 347 | `96c16e29a89d83104d923fa2f49e9f6fafca1bb75021e0366244584b328d7cf9` | `0.1.97` |
| `https://stef302.github.io/Rose/telechargements/SHA256SUMS` | 200 | 3 853 | `edc5a6f7c85741e5fcba58f5bc14ba2a17e19e103b97c2dbb793dc88b6d0100c` | contient `96c16e29…  rose-wasm.wasm` |
| `https://raw.githubusercontent.com/Stef302/Rose/main/docs/telechargements/SHA256SUMS` | 200 | 3 853 | `edc5a6f7c85741e5fcba58f5bc14ba2a17e19e103b97c2dbb793dc88b6d0100c` | identique au fichier Pages |
| `https://stef302.github.io/Rose/telechargements/VERSION` | 200 | 6 | `ba57e7c7…` (contenu `0.1.7` au moment de la mesure) | sélecteur **historique** du site |
| `docs/telechargements/rose-wasm.wasm` (disque) | — | 8 347 | `c6a6f9e0…` | `0.1.98` (re-mesuré le 06/12/2026) |
| `android/app/src/main/assets/rose/rose.wasm` (embarqué APK) | — | 8 347 | `c6a6f9e0…` | `0.1.98` (re-mesuré le 06/12/2026) |
| `android/dist/rose-android-0.1.0.apk` | — | 115 767 | `fee4fb792846f8880c65d4e1150134b299bf7fa192a19657a21a862e756b22bf` | — |
| `docs/telechargements/releases.json` (manifeste) | — | — | annonce `140566e461398b6f7ca00aa1df84cfc84e9e4837eba3a587095326860ee0aafe` pour `rose-wasm.wasm` | **incohérent** avec les deux fichiers ci-dessus |

**Re-mesure en fin de chantier (même jour) :** les quatre empreintes WASM /
`SHA256SUMS` ci-dessus sont inchangées, mais `curl
https://stef302.github.io/Rose/telechargements/VERSION` renvoie encore
`0.1.7` alors que `docs/telechargements/VERSION` sur le disque est passé à
`0.1.98` (bump par l'agent dédié). C'est une **preuve directe de décalage de
déploiement Pages** : le miroir reste derrière le dépôt, exactement pourquoi
l'APK doit vérifier contre le checksum du tag et non contre une supposition
de synchronisation.

Autre état mesuré le même jour : la release GitHub publique est `v0.1.96`
(6 assets : `releases.win.json`, `Rose-0.1.96-full.nupkg`, `rose-shell.exe`,
`rose-tray.exe`, `Rose-win-Setup.exe`, `rose.exe`) — aucun `rose-wasm.wasm`
n'y est attaché. Le `gh` CLI est connecté comme `clausake`, le PAT comme
`Stef302` (voir `RELEASE_0198.md`).

## 2. Pourquoi ça « semble en avance »

Il y a **trois canaux WASM distincts**, et le mot « avance » vient de leur
mélange, pas d'un moteur non vérifié :

1. **Le terrain de jeu du site** (`docs/index.html`, `Rose.configure({ url:
   './rose.wasm' })`) charge `https://stef302.github.io/Rose/rose.wasm` :
   un module de 962 115 octets, dont les chaînes annoncent `0.1.47`/`0.1.6`.
   Il n'est **dans aucun `SHA256SUMS`**.
2. **L'asset téléchargeable** `telechargements/rose-wasm.wasm` est le module
   Rose/C0 `0.1.97` de 8 347 octets, sha `96c16e29…` — c'est celui que
   `SHA256SUMS` (Pages **et** `raw/main`) référence.
3. **L'APK** embarque exactement ce même module `96c16e29…` et son interface
   affiche `CLI Rose 0.1.97` (`android/app/src/main/assets/rose/app.js`),
   alors que la release publique est encore `v0.1.96` et que le site affiche
   `VERSION = 0.1.7`.

Donc : l'APK paraît « en avance » sur la release et sur la version affichée
par le site, mais **il est aligné sur le `SHA256SUMS` brut du dépôt** :
`96c16e29…` côté APK, côté fichier servi et côté checksum. En revanche le
terrain de jeu sert un **autre** moteur, plus gros et plus ancien par ses
chaînes de version, qui n'est pas checksummé : c'est lui qui donne
l'impression de décalage de déploiement Pages. Le champ
`releases.json` annonce une troisième empreinte (`140566e4…`) qui ne
correspond à aucun fichier mesuré : **ce manifeste ne doit jamais servir de
source de vérité pour vérifier un WASM.**

## 3. Source de vérité et URL à utiliser

Règle : **l'empreinte fait foi, pas le nom de fichier, pas la version affichée,
pas le manifeste du site, et pas `docs/telechargements/VERSION`.**

- Source de vérité pour une release : le **tag GitHub** (`v0.1.98`) et les
  assets attachés à ce tag, avec un `SHA256SUMS` généré dans le même commit
  que les binaires. Le `raw.githubusercontent.com/Stef302/Rose/<tag>/…`
  est une vue immuable de ce commit ; `main` est une cible mobile.
- Pages (`stef302.github.io/Rose/…`) est un **miroir**, éventuellement en
  retard d'un déploiement. Un miroir qui ne retrace pas l'empreinte du tag
  n'est pas une source d'installation.

| Situation | URL WASM à utiliser | URL checksum à utiliser | Conduite |
|---|---|---|---|
| Pages à jour (empreinte servie == empreinte du tag) | `https://stef302.github.io/Rose/telechargements/rose-wasm.wasm` | `https://raw.githubusercontent.com/Stef302/Rose/v0.1.98/docs/telechargements/SHA256SUMS` (ou asset `.sha256` attaché au tag) | Installer après vérification |
| Pages en retard (empreinte servie ≠ tag) | `https://github.com/Stef302/Rose/releases/download/v0.1.98/rose-wasm.wasm` (asset à créer avec la release) | même checksum **du tag**, jamais `main` | Installer depuis la release, pas depuis Pages |
| Release/Pages indisponibles ou checksum illisible | aucune | aucune | **Ne rien installer** ; conserver le moteur embarqué et afficher la raison |
| Site racine `https://stef302.github.io/Rose/rose.wasm` | — | — | **Jamais** comme source de mise à jour : fichier non checksummé |

La vérification doit rester **fail-closed** : empreinte calculée sur les
octets téléchargés comparée à l'empreinte lue dans le fichier de checksums du
tag ; différence = refus, conservation du module embarqué, message visible.
C'est déjà le comportement du code actuel en cas de différence
(`verifierMiseAJour` dans `android/app/src/main/assets/rose/app.js`) ; les
deux trous à corriger sont décrits ci-dessous.

## 4. Correction concrète proposée (à appliquer dans le chantier Android dédié)

1. **Épingler le checksum au tag**, et préférer l'asset de release pour le
   WASM ; garder Pages comme second choix, vérifié de la même façon :

   ```js
   var DEFAUT = {
     urlWasm: 'https://github.com/Stef302/Rose/releases/download/v0.1.98/rose-wasm.wasm',
     urlChecksums: 'https://raw.githubusercontent.com/Stef302/Rose/v0.1.98/docs/telechargements/SHA256SUMS',
     shaAttendu: '<empreinte du WASM 0.1.98 à calculer>',
     majAuto: true
   };
   ```

2. **Supprimer le repli silencieux sur une valeur locale** quand le checksum
   distant est illisible. Remplacer :

   ```js
   var attendu = parserChecksums(texteChecksums) || r.shaAttendu;
   ```

   par un échec explicite :

   ```js
   var attendu = parserChecksums(texteChecksums);
   if (!attendu) {
     statutWasm('ÉCHEC : checksum distant illisible — aucun moteur installé, asset embarqué conservé.');
     return false;
   }
   ```

   `r.shaAttendu` ne sert qu'à contrôler le module *déjà stocké* au
   démarrage ; il ne doit jamais « remplacer » une autorité distante absente.

3. **Rendre le parseur strict sur le nom** : n'accepter que la ligne dont le
   nom est exactement `rose-wasm.wasm` (ou, à défaut, un JSON dont la clé est
   `rose-wasm.wasm`), au lieu d'accepter la première ligne `wasm` ou une
   ligne nue ambiguë.

4. **Essayer successivement les deux sources WASM**, chacune vérifiée contre
   le même `attendu` ; ne retenir que celle dont l'empreinte correspond. Si
   aucune ne correspond, ne pas installer, afficher les deux empreintes
   reçues et conserver l'asset embarqué. Écriture atomique inchangée (une
   seule clé `localStorage`), ré-instanciation uniquement après validation.

5. **Côté release** : générer `SHA256SUMS` dans le même commit que
   `rose-wasm.wasm`, puis publier le tag avant de pousser Pages. La ligne
   `rose-wasm.wasm` du `SHA256SUMS` du tag doit être identique à
   `sha256sum` du fichier attaché au tag ; le manifeste `releases.json` doit
   être régénéré depuis le disque (`scripts/sync-site.py --regenerer`) ou
   corrigé dans le chantier site dédié.

## 5. Vérification de la correction (commandes reproductibles)

```bash
# 1) Empreinte attendue (tag) et empreinte réellement servie
curl -sS --max-time 20 https://raw.githubusercontent.com/Stef302/Rose/v0.1.98/docs/telechargements/SHA256SUMS \
  | grep -E '^[0-9a-f]{64}  rose-wasm\.wasm$'
curl -sS --max-time 20 -o /tmp/opencode/wasm-verifie \
  https://github.com/Stef302/Rose/releases/download/v0.1.98/rose-wasm.wasm
sha256sum /tmp/opencode/wasm-verifie

# 2) Miroir Pages : doit être identique (ou être explicitement ignoré)
curl -sS --max-time 20 -o /tmp/opencode/wasm-pages \
  https://stef302.github.io/Rose/telechargements/rose-wasm.wasm
sha256sum /tmp/opencode/wasm-pages

# 3) Bancs Android (aucun réseau requis)
cd /home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release
node android-rose/tests/test-nouveautes.js
node android/test-pont-selfhost.js

# 4) Cas de refus à ajouter au banc : checksum distant vide ou empreinte fausse
#    -> verifierMiseAJour renvoie false, statut contient « aucun moteur installé »,
#       le module embarqué (96c16e29… aujourd'hui) reste instancié.
```

Critère d'acceptation : les deux `sha256sum` de l'étape 1 et 2 sont égaux à
la ligne du `SHA256SUMS` du tag ; un checksum illisible ou une empreinte
différente produit un refus visible, jamais une installation. Tant que la
release `v0.1.98` n'existe pas, ces URL sont des **cibles proposées**, pas des
faits mesurés — ne pas les recopier comme preuve.

## 6. Addendum vérifié — branche de préparation 0.1.98, 01/12/2026

Le code Android a maintenant été corrigé dans le worktree de préparation :
- `url_checksums` pointe vers
  `https://raw.githubusercontent.com/Stef302/Rose/v0.1.98/docs/telechargements/SHA256SUMS`
  (tag immuable ; cette URL ne sera disponible qu'après création du tag) ;
- `parserChecksums()` n'accepte plus une ligne/hash nu ni un autre module wasm ;
  seul le nom exact `rose-wasm.wasm` (ou la clé JSON exacte) est accepté ;
- si le checksum distant est illisible ou ne contient pas l'asset attendu,
  l'application refuse l'installation, affiche la raison et conserve l'asset
  embarqué. Aucun fallback vers `shaAttendu` ne peut autoriser un téléchargement
  distant non identifié.

Après ce correctif, APK reconstruite (versionName `0.1.98`, versionCode `98`),
115 767 octets, SHA-256
`53a7a7033435694847fc78c78a1277749a5f6cc65a49106f86069766f3017318`.
Le WASM embarqué et celui du site restent identiques :
`c6a6f9e00036b8ebbbf14d496fbf29619546f217f60fe93ab0dcfcb5046502fe`.
Tests rejoués après correctif : `test-nouveautes` 50/50,
`test-pont` 16/16, régressions 5/5, pont APK 7/7, pont WASM self-host 7/7.

La référence taguée est une **configuration de future release**, pas encore une
preuve de téléchargement live : tant que `v0.1.98` n'est pas publié, la mise à
jour distante doit échouer fermée et laisser le WASM embarqué actif.

## 7. Re-mesure du 07/12/2026 — les canaux sont désormais COHÉRENTS

Re-mesure complète depuis ce worktree (`curl -sS --max-time 20` puis
`sha256sum`), pour clore l'analyse du 01/12 :

| Source | SHA-256 `rose-wasm.wasm` | État |
|---|---|---|
| disque `docs/telechargements/rose-wasm.wasm` | `c6a6f9e0…502fe` | référence |
| APK embarqué `android/app/src/main/assets/rose/rose.wasm` | `c6a6f9e0…502fe` | identique |
| `docs/telechargements/SHA256SUMS` (local) | `c6a6f9e0…502fe` | identique |
| `https://stef302.github.io/Rose/telechargements/SHA256SUMS` (live) | `c6a6f9e0…502fe` | identique |
| `docs/telechargements/releases.json` | `c6a6f9e0…502fe` | identique (l'incohérence `140566e4…` du 01/12 a disparu) |

Autres points vérifiés le même jour :
- `VERSION` live = disque = `0.1.98` (le décalage `0.1.7` du 01/12 est résorbé) ;
- `strings rose-wasm.wasm | grep -Eo '0\.1\.[0-9]+'` → `0.1.98` (un seul) ;
- APK `android/dist/rose-android-0.1.0.apk` : 115 767 o, SHA-256
  `53a7a703…17318`, identique à la ligne `rose-android-0.1.98.apk` du
  `SHA256SUMS` (même binaire ; seul le NOM de fichier local diffère de
  `0.1.98`, le contenu est bien celui référencé).

Conclusion : les trois canaux WASM (site, APK embarqué, manifeste) servent
maintenant le même binaire 0.1.98, et le site ne retarde plus le dépôt.

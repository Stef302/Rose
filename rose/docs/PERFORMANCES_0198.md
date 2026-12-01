# PERFORMANCES_0198 — rapport multiplateformes (pas seulement ELF)

**Constat daté : 01/12/2026, 06:15–06:18 (UTC+1).** Worktree isolé
`fork-rose-0198-release`, HEAD `03a92c9`. Aucun commit, aucune publication.

Règle appliquée : **mesurer, jamais citer une spec**. Chaque ligne indique si
elle a été **[R] rejouée ici** le 01/12/2026 ou **[C] citée** d'un document daté.
Les chiffres **[C]** ne sont pas des mesures de ce chantier et doivent être
re-mesurés après tout changement de code, d'artefact ou de topologie.

⚠ **Limite matérielle du worktree** : aucun binaire natif `rose` n'est présent
(`rose/rose`, `rose/target/release/rose`, `rose-20` introuvables **[R]**). Les
bancs ELF/PE/C0 ne peuvent donc **pas** être rejoués ici ; ils sont cités avec
leur date d'origine. Le WASM site saute explicitement la parité native dans
ces conditions (`rose/web/test-wasm.mjs:19-24`).

---

## 1. Synthèse par plateforme

| Plateforme | Mesure la plus forte | Statut |
|---|---|---|
| ELF natif | fib(35) JIT 210,25 ms (médiane 9) ; JIT/interprète 56,7× **[C 30/11]** | non rejoué (binaire absent) |
| PE Windows | précompilations C0 40,32 → 30,21 s (−25,1 %, md5 égaux) **[C 30/11]** ; validation PE **statique** **[C 30/11]** | non rejoué (pas de Windows, artefacts absents) |
| WASM (pont JS) | 14 contrôles moteur + 24 contrôles site, rc=0 **[R 01/12]** ; module formel 8 347 o 30/30 **[C 30/11]** | rejoué (sans parité native) |
| Android (pont + tests) | 16/16 + 5/5 + 7/7 + 7/7 + 50/50, rc=0 **[R 01/12]** | rejoué en Node, **pas sur appareil** |
| Extension VS Code | `vsce package` 72 399 o, sha `44848415…` **[C 20/11]** ; 529 tests Rust **[C 20/11]** | artefact 0.1.97 non reconstruit en 0.1.98 |
| Compilateur C0 / RIR | oracles 150/0 ×4, point fixe `bdbef636…` **[C 18/11]** ; RIR selfhost **bloqué** (`rc=1`, 0 o) **[C 30/11]** | non rejoué ; source depuis modifiée |
| IA / LLM | chat 70/70, 31,4 ms/inférence, 121 ms/pas, **8/250 → échec** **[C 30/11]** | non rejoué (binaire absent) |
| Intégrité site/release | `sync-site.py --verifier-local` → **rc=1** **[R 01/12]** | rejoué, échec ouvert |

---

## 2. ELF natif — chiffres de bancs datés, non rejoués ici

Source : `rose/docs/BENCH.md` (protocole : 9 échantillons, médiane, min/max,
A/A/A entrelacé, rc=0 sauf mention), constat 30/11/2026 **[C]**.

| Charge | Commande | Médiane | Min | Max |
|---|---|---:|---:|---:|
| `fib(35)` récursif (JIT) | banc complexe (9 tirs) | **210,25 ms** | 209,25 | 225,22 |
| jardin `premiers` (20 tests + cross-check 0..499) | idem | **2,61 ms** | 2,29 | 4,06 |
| `bench_global` (fib 317811 + factorielle 10⁶) | idem | **680,33 ms** | 671,82 | 687,17 |
| `factorielles.rose` N=5000 | idem | **107,35 ms** | 99,64 | 121,64 |
| `fib(35)` sans JIT | `ROSE_SANS_JIT=1` | **11 899,36 ms** | — | — |

JIT vs interprète : 209,78 ms contre 11 899,36 ms, soit **~56,7×** (`BENCH.md:22-24`).
Deuxième salve : fib 222,53 → 210,25 ms, jardin 3,82 → 2,61 ms (bruit) ; les
valeurs calculées sont stables, seules les lignes de temps varient.

Comparaison compilateur wasmtime : `BENCH.md:30-33` donne 2,90 ms pour le runner
publié (wasmtime 50.0.1) et signale un **piège** : une première mesure « 0,71 ms,
3× plus rapide » était un échec rapide (rc=1, sortie vide). Ne pas la citer.

Autre banc daté, `rose/docs/BENCH_FINAL_VERDICT.md:10-23` **[C]** : ratio agrégé
0,131 sur 140 comparables (Rose ~7,6× plus rapide en somme), pire écart 1,19×
(`t91_prng`, bruit), Rose bat Rust sur 78 programmes sur 141 ; les 63 « pertes »
sont des écarts de 1,00 à 1,19×. Cas hors classement `t224_promotion_execution`
: Rose 1,125 ms, Rust TIMEOUT.

Audit du 18/11 (`AUDIT_FINAL.md:56-104`) **[C]** : jardin 20/20, `fib(25)=75025`,
factorielles N=5000 en 0,12 / 0,10 / 0,10 s (16 326 chiffres, md5 stable
`6ceab791…`), `bench_global.rose` rc=0 dernière ligne `680`, `cargo test --bin
rose` 144 passed / 0 failed en 30,16 s.

⚠ Ces chiffres sont **antérieurs au bump 0.1.98** et au dernier commit LLM ;
les rejouer avant toute publication.

## 3. PE Windows — validation statique et coûts de build

`rose/docs/WINDOWS_0.1.97.md` (30/11) **[C]** : cinq PE32+ x86-64 validés
(`magic MZ`, machine `0x8664`, PE32+ `0x20B`, sections `.text`/`.data`, imports
`KERNEL32.DLL`), `verifier-res.py` = 33 garde-fous, 17 ressources, 7 tailles
d'icône, manifeste `PerMonitorV2`, moteur intégré de 2 656 256 octets.

| Artefact | Taille | MD5 |
|---|---:|---|
| `Rose-win-Setup.exe` | 3 388 416 | `638422a04e4767ba5161c6afad563681` |
| `rose.exe` | 2 656 256 | `dc55f681c8c9983cebada717d1625ca8` |
| `rose-shell.exe` | 124 416 | `c955c6608b0913f7fa541d74cd9b457c` |
| `rose-tray.exe` | 125 952 | `1cbc358a85eb4a8b55c0b12e251782ce` |
| `payload/rose.exe` | 2 656 256 | `dc55f681c8c9983cebada717d1625ca8` |

**Limite explicite** (`WINDOWS_0.1.97.md:36-40`) : exécution GUI/tray non testée
(pas de Windows exploitable), validation **statique** seulement. Dans ce
worktree, aucun de ces cinq fichiers n'est présent **[R]** ; le seul `.exe`
est `docs/telechargements/Rose-win-Setup.exe` (8 846 336 o, md5 `48be8f0b…`),
d'une autre génération.

Coûts de compilation mesurés le 30/11 (`COMPILATION_GOULOTS.md`) **[C]** :

| Étape | Commande | Mesure |
|---|---|---|
| 4 petits ELF, séquentiel | `ROSE_PRECOMP_ONLY=1 ROSE_SEQ_PRECOMP=1 --reutiliser --sans-tests --windows` | 40,32 s, cpu 87 % |
| 4 petits ELF, parallèle (adopté) | défaut | **30,21 s**, cpu 116 %, −25,1 % ; md5 des 4 ELF identiques |
| RIR selfhost | `moteur.elf rir moteur_complet.rose` | ~24 min (1 572 505 o) puis, sur source plus récente, 1 685 s → `rc=1`, 0 o |
| Compilation C0 du composite optimisé | `C0_new.elf` sous verrou + garde-fou 8 Gio | 737,18 s, RSS 4 382 912 Ko, ELF 2 191 192 o |
| RIR par front optimisé | `rir_opt.elf rir moteur_complet.rose` | 1 329,65 s, RIR 1 579 980 o |
| PE C0 depuis ce RIR | `emetteur_pe_x64.elf` | 4 801,83 s, `rc=124`, **0 octet** → rejeté |

`WINDOWS_TENTATIVES.txt` est octet-pour-octet identique entre les deux modes de
précompilation ; `bash -n scripts/build-sans-cargo.sh` passe (`COMPILATION_GOULOTS.md:117-118`).

## 4. WASM — pont JS, terrain de jeu du site, modules

Rejoué le 01/12/2026 avec Node **v26.12.1** **[R]** :

```
node rose/web/test-wasm.mjs rose/web/rose.wasm
  -> version : Rose 0.1.6 — compilateur Rust + JIT Cranelift
     24 exports ; addition, flottants, rationnel exact, entier exact, boucle,
     fonction, sortie multiple, complexes, irrationnels, comparaisons,
     erreur runtime, erreur d'analyse, latex, analyse : 14 contrôles OK ; rc=0
     (parité native SAUTÉE : binaire absent)

node rose/web/test-site.mjs
  -> GET /rose.wasm 200, MIME correct, Rose.execute(">> 47") OK,
     terminal et 3 exemples = vraie sortie WASM, 3 blocs <script> valides,
     IDs uniques, aucun texte codé en dur, fallback WASM explicite,
     docs/rose.wasm = rose/web/rose.wasm : 24 contrôles OK ; rc=0
```

Le test sans argument (`node rose/web/test-wasm.mjs`) échoue avec rc=2 : le
script cherche `rose/target/wasm32-unknown-unknown/wasm-release/rose.wasm`,
qui n'existe pas ici. **Toujours passer le chemin du module livré.**

Trois modules distincts, versions lues le 01/12 via le glue
`rose/web/rose-wasm.js` (`Rose.configure({instance})` + `Rose.version()`) **[R]** :

| Fichier | Taille | SHA-256 / MD5 | Version lue | Rôle |
|---|---:|---|---|---|
| `rose/web/rose.wasm` = `docs/rose.wasm` | 962 115 | sha `9a4fd934…`, md5 `73050f2d…` | `Rose 0.1.6 — …` | terrain de jeu du site, **hors `SHA256SUMS`** |
| `docs/telechargements/rose-wasm.wasm` = asset APK | 8 347 | sha `96c16e29…`, md5 `5effea6d…` | `0.1.97` | module formel C0, checksummé et embarqué |
| `docs/telechargements/rose-wasm-selfhost.wasm` | 5 214 | sha `e54fe234…`, md5 `d38457ea…` | `0.1.93` | module selfhost (`WASM_SELFHOST.md:53`) |

Banc formel **[C 30/11]** (`FORMEL_MULTIVAR.md:165-166`) :
`rose rir compilateur/noyau_wasm.rose` → RIR 47 164 o ;
`rose compilateur/emetteur_wasm.rose … -o …wasm` → WASM 8 347 o, md5
`5effea6d…`, rc=0 ; `node /tmp/formel_multivar_wasm_test.mjs` (glue
`rose/web/rose-wasm.js`) → **30/30 cas OK**, rc=0. Le banc Rust et le banc ELF
C0 du même calcul formel donnent 38/38 chacun (`:163-164`). Non rejoué ici
(binaire natif et `/tmp/opencode/v25cmd1_build/C0_new.elf` absents du worktree).

Chronomètres rejoués (3 tirs chacun, `/usr/bin/time -f '%e s'`, 01/12) **[R]** :
`test-wasm.mjs` 0,03 / 0,05 / 0,03 s (médiane 0,03) ; `test-site.mjs` 0,23 /
0,11 / 0,20 s (médiane 0,20, inclut le serveur HTTP local). Ce sont des temps
de **harnais**, pas des temps d'exécution du moteur.

## 5. Android — pont JS et tests (rejoués)

Commandes exécutées le 01/12/2026, Node v26.12.1, toutes rc=0 **[R]** :

| Commande | Résultat | 3 tirs (si mesurés) |
|---|---|---|
| `node android-rose/tests/test-pont.js` | **16/16** cas validés | 0,03 / 0,03 / 0,03 s |
| `node android-rose/tests/test-regressions.js` | **5/5** régressions | — |
| `node android/test-pont.js` | **7/7** cas, reprise après erreur | — |
| `node android/test-pont-selfhost.js` | **7/7** cas conformes | — |
| `node android-rose/tests/test-nouveautes.js` | **50/50** cas (checksum, `input()`, multifichier, coloration, utilitaires) | 0,04 / 0,04 / 0,03 s |

Résultats du pont complet **[R]** : `c1 "3\n"`, `c2 "17\n"`, `c3 "6\n"`,
`c4 "815915283247897734345611269596115894272000000000\n"` (40!), `c5 "55\n"`,
`c6 "Rose : erreur : identifiant inconnu\n"`, `c7 "2\n"`. Le message de `c6`
diffère de celui cité dans `APP_ANDROID.md:115` (« Variable 'x' utilisée sans
valeur ») : le module formel embarqué n'est pas l'ancien WASM 0.1.7.

Artefact **[R]** : `android/dist/rose-android-0.1.0.apk`, 115 767 o, sha256
`fee4fb792846f8880c65d4e1150134b299bf7fa192a19657a21a862e756b22bf`
(`android/dist/build-info.txt`, genéré le 30/11/2026T12:45:33Z) ;
`versionName=0.1.97`, `versionCode=14` lus dans la string pool du manifeste.
Outils de build mesurés le 29/11 (`APP_ANDROID.md:18-32`) **[C]** : aapt2
2.19-debian, android.jar API 34, D8 8.2.2-dev ; build-tools 34 natifs
**inutilisables** ici (ELF x86_64 sans loader).

Contrôle visuel **[C 30/11]** (`android/README.md:159-172`) : Chromium headless
412×915, `.c-accent` = `rgb(255,107,107)` (sombre) et `rgb(183,28,28)` (clair),
0 erreur JavaScript de page. **Aucun test sur appareil ou émulateur** ; la mise
à jour réseau du WASM n'a pas été testée (seuls le parseur et l'empreinte le
sont, 9 cas de fixture) ; signature **debug jetable**.

## 6. Extension VS Code — chiffres de docs, artefacts non reconstruits

**[C 20/11]** `EXTENSION.md:72-94` : `python3 -m json.tool` OK, `node --check
extension.js` OK, `vsce ls` 13 fichiers, `vsce package` → `rose-language-0.1.7.vsix`
72 399 o, sha256 `44848415bd5f7e99407a37936236cc8fcddc0870619e2cbf1ac53235105c83a2` ;
`cargo test --release` 529 réussis / 0 échec / 6 ignorés, rc=0 ; point fixe
`b3ed9262dd54776a6dbd07bc12368d0e` ×2.

**[C 21/11]** `EXTENSION2.md:50-102` : `rose-langage-0.1.72.vsix`, 16 fichiers,
deux thèmes, publication marketplace vérifiée par téléchargement du VSIX.

**[R 01/12]** état réel : `vscode-rose/package.json:5` = 0.1.98 (bump), mais
`vscode-rose/rose-langage-0.1.97.vsix` et
`docs/telechargements/rose-langage-0.1.97.vsix` (74 726 o, sha256
`9d26b1dc712daee1e89b1f5bf1f9ce494447da94a1b97c512e001232fac744ba`,
`extension/package.json` interne = 0.1.97) sont inchangés. Aucun hôte VS Code
n'a été lancé ici : **aucune mesure d'exécution de l'extension** dans ce chantier.

## 7. Compilateur C0 / RIR

**[C 18/11]** `AUDIT_FINAL.md:29-54` : corpus 150 fichiers `.rose`, comparaison
octet pour octet `stdout+stderr` — lexeur 150/0, analyseur 150/0, vérificateur
150/0, émetteur RIR 150/0 ; point fixe `bdbef63681608a0b22a5637539e9d738`
identique des deux côtés. Le `43/46` du script historique est un artefact de
comptage (3 fichiers renvoyant une erreur sont `continue`), pas un écart réel
(`:166-174`). Commandes : `bash scripts/audit-final.sh`.

**[C 23/11]** `SELFHOST_EXTENSION.md` : point fixe C0 = C1 = C2 md5
`9fbd21d2b06efe7f1e86ac5b5730d2c8`, 166 sources conformes, AOT 75/75 ;
mais le binaire distribué reste produit par cargo (`:6-8`) et le vérifieur est
absent du composite (`:36`).

**[R 01/12]** empreintes après bump : `moteur_complet.rose` = `94518b6b…`,
`emetteur.rose` = `390335d29…`, `noyau_wasm.rose` = `a808d994…`,
`cli_rose.rose` = `882c8381…`. Elles divergent des md5 de référence
`5ca4d458…` (`WINDOWS_0.1.97.md:5`) et `ddc03bb0…`
(`COMPILATION_GOULOTS.md:80`) : le cache ELF/RIR par empreinte source est
invalidé. Le blocage ouvert reste : RIR selfhost `rc=1`, 0 octet sur la source
courante (`COMPILATION_GOULOTS.md:155-161,194`).

## 8. IA / LLM

**[C 30/11]** `LLM_CHAT_MODELE.md`, binaire `./rose/target/release/rose` →
`Rose 0.1.93`, toutes commandes avec `ROSE_SANS_JIT=1` :

- tests : **70/70** verts, 3 `verif` OK (`:146-175`) ;
- banc entrelacé 6 séries, `V=256, d=8, H=2` : médiane des 5 séries chaudes
  **157 ms / 5 sorties** et **606 ms / 5 pas**, soit **31,4 ms par inférence**
  et **121 ms par pas SGD** ; dispersion 0,6 % et 1,8 % (`:177-198`). À
  `d=16`, mesure non entrelacée : 79 ms/sortie, 304 ms/pas (trop lent) ;
- rétroprop : aucun bloc à gradient nul, perte 93 514 → 92 642 après 5 pas
  (`:200-219`) ; différences finies résolubles seulement sur `Bout` (1,6 %
  d'écart), les autres sont sous le quantum à `E=10⁵` (`:221-237`) ;
- entraînement : 149 mini-batchs, 1 192 positions, **132 146 ms** (< 180 s),
  exactitude **1/250 → 8/250** contre 65/250 attendus → **critère d'abandon
  déclenché, modèle non revendiqué** (`:239-265,335-338`) ;
- limites : pas de cache Q/K/V, pas d'Adam/warmup/dropout, pas de GPU,
  `novelty_val=0/1000`, génération `irrationnelles ?/e/?), au` (`:303-324`).

Autres modèles **[C 30/11]** (`FORMEL_MULTIVAR.md:167-168`) : `llm_mini`
57/57 ; `llm_mots` 76/76, perte 96 357 → 91 691, validation 10 → 48/250.
`LLM_CHAT_MODELE.md:273-281` rappelle que 65/250 venait d'une configuration
différente (`V=28` caractères, 25,6 s) et n'est **pas** directement comparable.
Le skill cite en outre 15 prédictions 23 → 4 ms pour la voie rapide `llm_mini`
(constat 16/11) **[C]**. Aucune mesure GPU : aucun noyau exposé par Rose.

## 9. Intégrité de la publication (rejoué)

**[R 01/12]**

```
python3 scripts/sync-site.py --verifier-local
  -> ÉCHEC : asset annoncé mais absent : …/docs/telechargements/Rose-0.1.95-full.nupkg
     rc=1
```

Contrôle JSON direct **[R]** : 33 versions, dernière `0.1.96` ; 4 versions sans
assets (0.1.0–0.1.3, documentées) ; **1 fichier annoncé absent** (0.1.95) ;
**1 empreinte divergente** (`rose-wasm.wasm` annoncé `140566e46139…`, fichier
servi `96c16e29a89d…`). Le document `SITE_SOURCE_UPDATE.md:90-100` annonçait
23 versions, 27 assets, `sha256sum -c` 28/28 OK et 141/141 conformes le
27/11 : **état périmé**, à re-mesurer après correction.

---

## 10. Comment rejouer rapidement (depuis ce worktree)

```bash
# Tests WASM / site (aucun binaire natif requis)
node rose/web/test-wasm.mjs rose/web/rose.wasm
node rose/web/test-site.mjs

# Ponts Android (Node uniquement)
node android-rose/tests/test-pont.js
node android-rose/tests/test-regressions.js
node android/test-pont.js
node android/test-pont-selfhost.js
node android-rose/tests/test-nouveautes.js

# Intégrité du site (doit rendre rc=0 avant publication)
python3 scripts/sync-site.py --verifier-local

# Empreintes à comparer aux documents
sha256sum docs/telechargements/rose-wasm.wasm android/dist/rose-android-0.1.0.apk \
          docs/telechargements/rose-langage-0.1.97.vsix rose/web/rose.wasm
git status --short
```

Tout banc ELF/PE/C0/IA nécessite d'abord la reconstruction du binaire natif
(`scripts/build-sans-cargo.sh --sortie <chemin absolu> …`, voir
`VERSION_0198.md` §4 de l'agent concurrent), puis une re-mesure complète :
les chiffres **[C]** ci-dessus ne doivent pas être présentés comme ceux de 0.1.98.

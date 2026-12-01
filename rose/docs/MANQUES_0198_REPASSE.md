# MANQUES_0198_REPASSE — repasse des 18 incohérences, état RÉEL au 01/12/2026 (soir)

**Constat daté : 01/12/2026, à partir de 18:45 (UTC+1).** Worktree isolé
`/home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release`,
branche `fork/rose-0198-release`, HEAD `479a87f` (`Doc : etat reel 0.1.98
(verifie/en cours/limites)`). `git status --short` = **une seule** ligne :
` M scripts/build-sans-cargo.sh` (modifié par un autre agent, non touché ici).

Ce document est la **repasse** de `ANALYSE_MANQUES_0198.md` : pour chaque point,
la commande exécutée, la sortie réelle, et le statut. Périmètre de ce chantier :
**3 documents** (`ANALYSE_MANQUES_0198.md`, `ETAT_REPO_0198.md`,
`PERFORMANCES_0198.md`) + ce fichier. **Aucun code, aucun artefact, aucun
commit, aucun push, aucune suppression.**

Légende : **[R]** rejoué dans ce worktree le 01/12/2026 ; **[C]** cité d'un
document daté ; **CORRIGÉ** / **TOUJOURS OUVERT** / **DEVENU CADUC**.

> ⚠ **Constat racine qui conditionne presque tout :** la branche
> `fork/rose-0198-release` **n'a pas d'upstream** (`git rev-parse
> --abbrev-ref @{u}` → `fatal: no upstream configured`). `origin/main` est
> encore à `03a92c9` (avant 0.1.98). Le site GitHub Pages
> (`stef302.github.io/Rose`) est construit depuis `main` : il sert donc
> **encore l'ancien contenu**, ce que `sync-site.py --verifier-site` prouve
> ci-dessous **[R]**. Le dépôt local est cohérent ; **le site public ne
> l'est pas**.

---

## 1. Matrice de versions — le bump texte est fait, les artefacts sont alignés

Mesures directes **[R]**, toutes le 01/12/2026 :

| Artefact / marqueur | Valeur mesurée | Commande |
|---|---|---|
| `README.md:9` badge | `version-0.1.98` | `grep -o 'version-0\.1\.[0-9]*' README.md` → `version-0.1.98` |
| `docs/telechargements/VERSION` | `0.1.98` | `cat` |
| `rose/Cargo.toml` | `version = "0.1.98"` | `grep '^version'` |
| `vscode-rose/package.json` | `"version": "0.1.98"` | `grep '"version"'` |
| `docs/index.html` occurrences 0.1.98 | **15** | `grep -c '0\.1\.98' docs/index.html` |
| `releases.json` version max | **0.1.98** (29 versions) | lecture JSON |
| APK `docs/telechargements/rose-android-0.1.98.apk` | versionCode **98**, versionName **0.1.98** | `aapt2 dump badging` |
| VSIX `docs/telechargements/rose-langage-0.1.98.vsix` | `extension/package.json` = **0.1.98**, 74 726 o, 16 fichiers | `unzip -p … extension/package.json` |
| WASM `docs/telechargements/rose-wasm.wasm` | 8 347 o, sha `c6a6f9e0…`, **0.1.98** | glue `Rose.version()` |
| WASM APK `android/app/src/main/assets/rose/rose.wasm` | 8 347 o, sha `c6a6f9e0…`, **0.1.98** (identique au précédent) | idem |
| Moteur natif ELF 0.1.98 | `Rose 0.1.98 …` (aarch64 statique, 3 763 500 o, sha `080893f4…`) | `/tmp/opencode/w98/rose-98-new.elf --version` |

**Conclusion :** le bump texte **et** la reconstruction WASM/APK/VSIX/ELF sont
faits. C'est ce qui a changé depuis l'analyse du matin.

---

## 2. Repasse point par point

### P0 — bloque une publication honnête

| # | Statut | Preuve [R] du 01/12 (soir) |
|---|---|---|
| **P0-1** « version unique 0.1.98 » faux | **CORRIGÉ (local)** | Badge README = 0.1.98, `VERSION` = 0.1.98, `Cargo.toml` = 0.1.98, `package.json` = 0.1.98, APK = 0.1.98/98, VSIX interne = 0.1.98, WASM téléchargeable = 0.1.98. **Reste faux pour deux canaux** : WASM du site (`rose/web/rose.wasm` = **0.1.6**) et WASM selfhost (`rose-wasm-selfhost.wasm` = **0.1.93**) — voir P1-12/P2-13. |
| **P0-2** `sync-site.py --verifier-local` rc=1 (nupkg 0.1.95 manquant) | **CORRIGÉ (local)** | `python3 scripts/sync-site.py --verifier-local` → `local OK : 29 versions, 40 assets, 27 paquets Velopack`, **rc=0**. L'entrée 0.1.95 a été retirée du manifeste ; le nupkg reste absent du disque mais n'est plus annoncé. **MAIS** `--verifier-parite` → **rc=1** (`releases GitHub ABSENTES du site : ['0.1.0','0.1.1','0.1.2','0.1.3','0.1.95']`) et `--verifier-site` → **rc=1** (voir P0-4). |
| **P0-3** empreinte WASM du manifeste fausse (`140566e4…` annoncé, `96c16e29…` servi) | **CORRIGÉ (local)** | `releases.json` : les entrées 0.1.98 **et** 0.1.76 annoncent désormais `c6a6f9e00036b8eb…`, 8 347 o — identique au disque (`sha256sum docs/telechargements/rose-wasm.wasm`). L'ancien `140566e4…` n'est plus référencé par le manifeste (il reste physiquement à `docs/assets/android-screens/rose.wasm`, 967 750 o, conservé). |
| **P0-4** aucune release 0.1.98 ; site public en retard | **TOUJOURS OUVERT** | GitHub API : dernière release publique = **v0.1.96** (6 assets) ; v0.1.95/0.1.94… idem. `curl https://stef302.github.io/Rose/telechargements/releases.json` → **max 0.1.96**. `curl …/index.html` → **aucune** occurrence de 0.1.9x. `sync-site.py --verifier-site` → **rc=1** : `rose-langage-0.1.98.vsix` et `rose-android-0.1.98.apk` en **HTTP 404** sur le site vivant ; `rose-wasm.wasm` servi `96c16e29…` ≠ local `c6a6f9e0…` ; `rose-skill.zip` servi `d98bd7e4…` ≠ local `1f483345…`. **Cause : branche non poussée ; `main` pas mis à jour.** |
| **P0-5** RIR selfhost cassé sur source bumpée | **TOUJOURS OUVERT (mais le PE 0.1.98 existe)** | Le binaire 0.1.98 **existe et fonctionne** : `/tmp/opencode/w98/rose-98-new.elf --version` → `Rose 0.1.98`, `rose version` → `rose 0.1.98`, `rose examples/arithmetique.rose` → `1267650600228229401496703205376 / 815915283247897734345611269596115894272000000000 / 0.5 / 1`, rc=0. Il a été produit par **C0_new** (`/tmp/opencode/v25cmd1_build/C0_new.elf`, 2 186 884 o, sha `97aa678d…`) — voir `scripts/build-sans-cargo.sh` modifié par l'autre agent. **Mais** : `rose rir compilateur/noyau_wasm.rose` sur ce moteur rend une sortie **quasi vide (63 octets sur stdout)**, et `moteur98_ref.rir` = `rc=143` (SIGTERM, 1 448,96 s, RSS 4 565 064 Ko) : la voie RIR selfhost n'est **pas** validée. Les PE Windows 0.1.98 ne sont **pas** reconstruits (`rose.exe`/`rose-shell.exe`/`rose-tray.exe` absents du worktree). |

### P1 — trompe l'utilisateur / l'agent qui lit les docs

| # | Statut | Preuve [R] du 01/12 (soir) |
|---|---|---|
| **P1-6** deux textes CLI divergents | **TOUJOURS OUVERT** | `compilateur/cli_rose.rose` (611 019 o, md5 `882c8381…`) : `grep -c 'comp-nu'` = **0**, pas de `rose install`. `compilateur/moteur_complet.rose` (985 210 o, md5 `94518b6b…`) : `grep -c 'comp-nu'` = **12**, `rose update [--dry-run]` + `rose install [--dry-run]` présents. Les **numéros** de version concordent (`cli_aide()` et `cli_info()` = 0.1.98 dans les deux), mais la **liste des commandes** diverge toujours. |
| **P1-7** docs Android périmées | **TOUJOURS OUVERT** | `rose/docs/APP_ANDROID.md:14` = APK 365 773 o, WASM 967 750 o, « 0.1.7 » ; `:104` versionCode=1 ; `rose/docs/APP_ANDROID_ROSE.md:70-73` = 357 122 o, sha `cc756917…`, versionCode=1, versionName=0.2.0. **Réel** : 115 767 o, sha `f542d0df…`, versionCode **98**, versionName **0.1.98**, WASM embarqué `c6a6f9e0…`/0.1.98. **Aucun bandeau « Obsolète » n'a été ajouté.** Note : `android/README.md:16` cite encore le nom `rose-android-0.1.0.apk` alors que le fichier 0.1.98 est `rose-android-0.1.98.apk`. |
| **P1-8** VS Code : 3 versions pour 1 extension | **PARTIELLEMENT CORRIGÉ** | `rose/docs/EXTENSION.md:4` = 0.1.7 et `rose/docs/EXTENSION2.md:16` = 0.1.72 restent périmés (pas de bandeau historique). **En revanche** : `vscode-rose/package.json` = 0.1.98, `vscode-rose/rose-langage-0.1.98.vsix` **et** `docs/telechargements/rose-langage-0.1.98.vsix` existent (74 726 o, sha `4e76c3e2…`), référencés dans `SHA256SUMS` et dans `releases.json` (0.1.98). Le VSIX 0.1.98 est **reconstruit** (repacké en /tmp : 16 fichiers, 72,97 Ko, ~0,33 s). La double convention `rose-langage-*`/`rose-language-*` subsiste (historique). |
| **P1-9** source de vérité du launcher | **TOUJOURS OUVERT** | `rose/docs/SELECTEUR_VERSIONS.md:1-10` (21/11) : « n'interroge qu'une source, l'API GitHub ». Aucun pointeur ajouté vers `SITE_SOURCE_UPDATE.md`/`UPDATE_BANNER.md`. |
| **P1-10** site : marqueurs bumpés, manifeste en retard | **CORRIGÉ (local) / OUVERT (public)** | Local : `docs/index.html` 15× 0.1.98, `releases.json` max 0.1.98, badge README 0.1.98. **Public** : voir P0-4 (site vivant en 0.1.96). `--verifier-site` rc=1. |
| **P1-11** skill : IA et binaires en retard | **PARTIELLEMENT CORRIGÉ** | `SKILL.md:26` mentionne désormais « 0.1.98 » et « Aucune mention de 0.1.73 ne doit subsister ». **MAIS** la section IA (`SKILL.md:43-44`) ne cite toujours que `llm_mini` (57 tests) et `llm_mots` — **pas** `llm_chat` 70/70 + échec 8/250. Et `SKILL.md:54` parle encore de `rose/rose` comme binaire de test alors que `rose/rose` et `rose-20` sont **absents** (`ls` → introuvable). |
| **P1-12** trois canaux WASM non distingués | **TOUJOURS OUVERT (skill)** | Les trois canaux restent distincts, re-mesurés : `rose/web/rose.wasm` = 962 115 o, sha `9a4fd934…`, **0.1.6** (site) ; `rose-wasm.wasm` = 8 347 o, sha `c6a6f9e0…`, **0.1.98** (téléchargement + APK) ; `rose-wasm-selfhost.wasm` = 5 214 o, sha `e54fe234…`, **0.1.93** (selfhost). Le skill ne les distingue toujours pas explicitement. |

### P2 — dette documentaire / hygiène

| # | Statut | Preuve [R] du 01/12 (soir) |
|---|---|---|
| **P2-13** `SITE_WASM.md:18` 736 683 o | **TOUJOURS OUVERT** | `stat -c%s rose/web/rose.wasm` = **962 115** o ; le doc annonce 736 683 o (md5 `73050f2d…`). Le doc n'a pas été corrigé. |
| **P2-14** `APP_ANDROID_ROSE.md:71` sha `cc756917…` | **TOUJOURS OUVERT** | `android/dist/build-info.txt` = `sha256 : f542d0df…`, taille 115 767, date 2026-12-01T06:16:37Z. Le doc Android-Rose cite encore `cc756917…` et 357 122 o. |
| **P2-15** `WINDOWS_0.1.97.md` 5 artefacts absents | **TOUJOURS OUVERT** | `rose.exe`, `rose-shell.exe`, `rose-tray.exe` : `ls` → introuvables. Seul `.exe` du worktree : `docs/telechargements/Rose-win-Setup.exe` (8 846 336 o). Aucun PE 0.1.98 produit. |
| **P2-16** `docs/telechargements/VERSION` bumpé en une fois | **CORRIGÉ (journalisé)** | `VERSION_0198.md` (autre agent) journalise avant/après. `VERSION` = 0.1.98. Rien à ajouter côté ce chantier. |
| **P2-17** `noyau_wasm.rose` commentaire « oracle 0.1.97 » | **TOUJOURS OUVERT (doc)** | `grep -n 'oracle' compilateur/noyau_wasm.rose` → `:321 # … (constat antérieur, oracle 0.1.97 :`. Le commentaire reste. `VERSION_0198.md` §2 n'a pas été précisé par ce chantier (hors périmètre). |
| **P2-18** `rose/src/setup.html` sous-chaîne « rug » | **DEVENU CADUC / documenté** | Point de méthode : garder les `grep` ciblés `--include='*.rs'`. Aucune action de code. |
| **Bonus (nouveau)** : `reference/rust-oracle/` | **CORRIGÉ** | `ls reference/` → seulement `asciiverse.py`, `bouquet3d.py` ; `git log -1 -- reference/rust-oracle` → commit `66b600e` (retiré). `rose/Cargo.toml:20` a un commentaire à jour (« retiré du dépôt 01/12/2026 »). Le plan §2 « ne pas supprimer » est **devenu caduc** (suppression faite et justifiée). |

---

## 3. Points connus à re-vérifier (demandés explicitement)

| Point | Réponse du 01/12 (soir) |
|---|---|
| README badge 0.1.73 → 0.1.98 | **OUI**, `version-0.1.98` **[R]**. Plus aucune occurrence `0.1.73` hors du rappel du skill (`SKILL.md:26` « ne doit pas subsister »). |
| `docs/index.html` bouton VSIX 0.1.98 | **OUI** : `href="telechargements/rose-langage-0.1.98.vsix"`, SHA `4e76c3e2…` (= disque) **[R]**. |
| `docs/index.html` bouton skill → `telechargements/rose-skill.zip` | **OUI** l'URL est correcte, **MAIS** le SHA affiché `3480d358…` est **périmé** : disque = `1f483345…` **[R]**. → **action restante**. |
| `docs/index.html` texte 0.1.98 | 15 occurrences ; l'événement V0.1.98 est marqué ACTUELLE **[R]**. |
| `docs/index.html` « moteur Rust » restant | **8 occurrences** de « moteur Rust » **[R]** (`grep -ci`). L'événement 0.1.98 (`:1160`) dit que « le moteur Rust … passe en 0.1.98 » : or le moteur distribué est désormais l'**ELF produit par Rose/C0** (pas Rust/cargo). Formulation à nuancer, mais les mentions historiques (0.1.0, V5.0…) sont légitimes. |
| `cli_rose.rose` vs `moteur_complet.rose` (comp-nu, update --dry-run, install) | **Le worktree n'a PAS les deux à jour** : `cli_rose` = 0 `comp-nu`, 0 `install` ; `moteur_complet` = 12 `comp-nu`, update/install présents **[R]**. P1-6 **ouvert**. |
| Trois WASM distincts (tailles/sha/version) | Re-mesurés **[R]** : site 962 115 o / `9a4fd934…` / **0.1.6** ; téléchargement+APK 8 347 o / `c6a6f9e0…` / **0.1.98** ; selfhost 5 214 o / `e54fe234…` / **0.1.93**. |
| `releases.json`/`releases.win.json`/`SHA256SUMS` vs disque | `--verifier-local` **rc=0** **[R]** (29 versions, 40 assets). `SHA256SUMS` : les 4 lignes 0.1.98 (`rose-android-0.1.98.apk` `f542d0df…`, `rose-langage-0.1.98.vsix` `4e76c3e2…`, `rose-wasm-selfhost.wasm` `e54fe234…`, `rose-wasm.wasm` `c6a6f9e0…`) **concordent** avec le disque **[R]**. `releases.win.json` : 27 entrées, **max 0.1.96** (pas de 0.1.97 ni 0.1.98 — normal, ce sont des paquets Velopack Windows, non reconstruits). |
| APK `android/dist/rose-android-0.1.0.apk` vs `docs/telechargements/rose-android-0.1.98.apk` | **Identiques** : sha `f542d0df…`, 115 767 o, versionCode **98**, versionName **0.1.98**, WASM embarqué `c6a6f9e0…`/0.1.98 **[R]**. `build-info.txt` = `f542d0df…` (cohérent). **Seul défaut** : le nom de fichier dans `android/dist/` reste `…0.1.0.apk`. |
| Docs Android / VS Code périmées | **OUI** encore périmées (P1-7, P1-8, P2-14) **[R]**. |
| Chat IA : 8/250 documenté comme échec | **OUI** **[R]** : `LLM_CHAT_MODELE.md:13,258,334` — `8/250 contre 65/250 attendus`, `APRES exactitude=8/250`, « critère d'abandon déclenché ». **Pas d'assistant fonctionnel** : pas de cache Q/K/V, pas d'Adam, pas de GPU, `novelty_val=0/1000`. Le skill ne le reprend pas encore (P1-11). |
| Self-host : ce qui EST et N'EST PAS | **EST self-hosté** : le moteur ELF distribué 0.1.98 est produit par **Rose/C0** (`C0_new.elf`) sans cargo **[R]** (binaire vérifié : `--version` = 0.1.98, exécute de vrais programmes). **N'EST PAS self-hosté** : le WASM livré (`rose-wasm.wasm`, RIR/émission) et la transpilation JS Android sont encore produits via le binaire de référence ; le bootstrap de C0 a nécessité un oracle ; la voie **RIR selfhost** de `moteur_complet.rose` n'est **pas** validée (sortie 63 o / `rc=143`) **[R]**. |

---

## 4. Ce qui bloque encore la publication 0.1.98 — liste priorisée

1. **[BLOQUANT] Site public non synchronisé.** `fork/rose-0198-release` n'a pas
   d'upstream ; `origin/main` = `03a92c9`. Le site vivant sert 0.1.96, les
   artefacts 0.1.98 sont en 404. Tant que la branche n'est pas poussée/mergée
   et Pages reconstruit, `--verifier-site` reste **rc=1**. → action : pousser
   la branche sur **Stef302** (jamais clausake), vérifier `gh api user -q
   .login` = `Stef302` avant, puis `sync-site.py --verifier-site` jusqu'à rc=0.
2. **[BLOQUANT] Release GitHub 0.1.98 inexistante.** Dernière publique =
   v0.1.96. `--verifier-parite` rc=1. → créer la release 0.1.98 (compte
   Stef302) **après** artefacts vérifiés.
3. **[BLOQUANT] SHA skill périmé dans `docs/index.html`.** Bouton
   `rose-skill.zip` affiche `3480d358…`, disque = `1f483345…`. → aligner le
   SHA affiché sur le disque (ou régénérer `releases.json` + site).
4. **[BLOQUANT] Parité WASM site ≠ natif.** `node rose/web/test-wasm.mjs
   rose/web/rose.wasm` → **6 échecs** de parité native (`flottants`,
   `rationnel exact`, `fonction`, `complexes`, `irrationnels`, `latex du
   programme`) contre le moteur natif 0.1.98 ; le module site est **0.1.6**.
   → reconstruire le WASM du site en 0.1.98 **ou** documenter explicitement
   que le terrain de jeu est figé en 0.1.6.
5. **[BLOQUANT publication honnête] PE Windows 0.1.98 absents.** Aucun
   `rose.exe`/`rose-shell.exe`/`rose-tray.exe` 0.1.98 ; la voie RIR selfhost
   n'est pas validée (sortie 63 o). → ne pas revendiquer « 5 PE 0.1.98 ».
6. **[À corriger avant publication] P1-6** : aligner `cli_rose.rose` sur
   `moteur_complet.rose` (comp-nu, update --dry-run, install) ou générer
   l'aide d'un seul source.
7. **[À corriger] Docs périmées** : `APP_ANDROID.md`, `APP_ANDROID_ROSE.md`,
   `EXTENSION.md`, `EXTENSION2.md`, `SITE_WASM.md`, `SELECTEUR_VERSIONS.md`,
   `android/README.md` (nom APK). Bandeaux « historique / obsolète » + un seul
   pointeur de vérité.
8. **[À corriger] Skill** : ajouter le paragraphe `llm_chat` (70/70, 8/250 →
   échec, pas un assistant) ; remplacer la référence `rose/rose` (absent) par
   `scripts/build-sans-cargo.sh` ; distinguer les trois canaux WASM.
9. **[Nuance de formulation] `docs/index.html:1160`** : « le moteur Rust …
   passe en 0.1.98 » — le moteur distribué est l'ELF Rose/C0, pas Rust/cargo.

**Ne bloquent PAS la publication** (corrigés localement) : P0-1 (local),
P0-2 (local), P0-3 (local), P2-16, `reference/rust-oracle` retiré.

---

## 5. Rappel de mesure (ELF 0.1.98, rejoué)

Voir `PERFORMANCES_0198.md` §2bis pour le détail. En bref **[R]** : `--version`
< 10 ms ; `fib(35)` < 10 ms / 4 Mo RSS ; boucle `pour 100000` **~1,1 s / 853 Mo
RSS en froid**, **0,00 s / 576 Ko en chaud** (cache RIR par contenu de source
dans `/tmp/opencode/rircache_v2front2_*.rir`). **Le JIT n'accélère pas la
boucle** ; la mémoire explose en froid. Toute mesure doit être faite **source
unique par tir** (sinon on mesure le cache, pas le moteur).

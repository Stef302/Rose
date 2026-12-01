# ANALYSE_MANQUES_0198 — contradictions de l'update, tri priorisé et plan de nettoyage

**Constat daté : 01/12/2026, 06:15–06:18 (UTC+1).** Même worktree isolé que
`ETAT_REPO_0198.md`. Lecture seule + ce document ; **aucune suppression, aucun
commit, aucun push**. L'agent concurrent a modifié des fichiers pendant la
mesure (voir `ETAT_REPO_0198.md` §3) : re-mesurer avant toute action.

Légende : **[R]** rejoué le 01/12/2026 ; **[C]** cité d'un document daté.

---

## 1. Liste priorisée des incohérences

### P0 — bloque une publication honnête

| # | Incohérence (preuve) | Correctif concret (non exécuté) |
|---|---|---|
| P0-1 | **« Version unique 0.1.98 » est faux.** Skill `SKILL.md:26` l'affirme ; or les artefacts mesurés sont : WASM site **0.1.6**, WASM selfhost **0.1.93**, WASM/APK/VSIX **0.1.97**, manifeste **0.1.96**, badge README **0.1.73** (`README.md:9`), historique `0.1.76` **[R]**. | Remplacer l'assertion par une **matrice version → artefact → date → empreinte** ; ou ne publier 0.1.98 qu'après reconstruction de tous les artefacts. Corriger `README.md:9` (`0.1.73` → version réelle). |
| P0-2 | **`sync-site.py --verifier-local` échoue (rc=1)** : `Rose-0.1.95-full.nupkg` annoncé dans `releases.json` mais absent **[R]**. Le doc `SITE_SOURCE_UPDATE.md:97` annonçait `sha256sum -c` 28/28 OK le 27/11 : état périmé. | Ne pas supprimer l'entrée à l'aveugle : ou restaurer le nupkg manquant depuis `installateur/velopack/Releases/`, ou régénérer le manifeste par `python3 scripts/sync-site.py --regenerer` puis rejouer `--verifier-local` jusqu'à rc=0. |
| P0-3 | **Empreinte WASM du manifeste fausse.** `releases.json` (entrée 0.1.76) annonce `140566e46139…` pour `rose-wasm.wasm` ; le fichier servi est `96c16e29…` (8 347 o, version 0.1.97). L'ancien module `140566e4…` existe encore, mais sous `docs/assets/android-screens/rose.wasm` **[R]**. | ne pas écraser l'historique : ou rétablir l'ancien asset pour l'entrée 0.1.76, ou créer une entrée 0.1.97 avec `96c16e29…` et sa taille. Puis `scripts/sync-site.py --regenerer --verifier-local`. Voir `WASM_ANDROID_SYNC.md` (agent concurrent). |
| P0-4 | **Aucune release 0.1.98** : GitHub publique = `v0.1.96` (6 assets) **[C]** `RELEASE_0198.md` §1 ; manifeste max `0.1.96` **[R]**. Pourtant skill et `VERSION_0198.md` parlent de 0.1.98 comme si livré. | Distinguer partout « source bumpée » / « release publiée » / « artefact reconstruit ». La note `RELEASE_0198.md` est un **brouillon** : ne pas la coller avant que les empreintes `À CALCULER` soient calculées. |
| P0-5 | **RIR selfhost cassé sur la source bumpée.** `COMPILATION_GOULOTS.md:79-82,155-161` : `rc=1`, 0 octet, cache qui masque. `moteur_complet.rose` est maintenant `94518b6b…`, différent de `5ca4d458…` (`WINDOWS_0.1.97.md:5`) et `ddc03bb0…` (`COMPILATION_GOULOTS.md:80`) **[R]**. | Ne pas revendiquer « 5 artefacts Windows produits par Rose/C0 sans cargo » pour 0.1.98 tant qu'un PE n'a pas été émis et validé depuis la source bumpée. Rejouer le build complet puis mesurer ; à défaut, marquer `WINDOWS_0.1.97.md` comme historique. |

### P1 — trompe l'utilisateur / l'agent qui lit les docs

| # | Incohérence (preuve) | Correctif concret |
|---|---|---|
| P1-6 | **Deux textes CLI divergents.** `compilateur/cli_rose.rose` (0 occurrence de `comp-nu`, `rose update` sans `--dry-run`, pas de `rose install`) vs `compilateur/moteur_complet.rose` (12 occurrences de `comp-nu`, `rose update [--dry-run]`, `rose install [--dry-run]`) **[R]**. Le bump n'a changé que les numéros de version. | Générer les textes d'aide d'un seul fichier source ; ajouter un test de parité `cli_aide()` / `cli_info()` entre les deux copies. |
| P1-7 | **Android : deux docs historiques contradictoires et tous deux périmés.** `APP_ANDROID.md:14,101,104` décrit un APK 365 773 o avec WASM 967 750 o (0.1.7) ; `APP_ANDROID_ROSE.md:69-75` décrit 357 122 o, sha `cc756917…`, `versionCode=1`, `versionName=0.2.0`. Réel : 115 767 o, sha `fee4fb79…`, code 14, `0.1.97`, WASM 8 347 o **[R]**. | Ajouter en tête des deux docs : « Obsolète — voir `android/README.md` ». Ne pas les supprimer (valeur historique). Renommer l'artefact `rose-android-0.1.97.apk` à la prochaine reconstruction. |
| P1-8 | **VS Code : 3 versions documentées pour 1 extension.** `EXTENSION.md:4` = 0.1.7, `EXTENSION2.md:16` = 0.1.72, `package.json:5` = 0.1.98 **[R]**, VSIX disque = 0.1.97 **[R]**. Deux conventions de nom coexistent (`rose-langage-*` et `rose-language-*`). | Recontruire `rose-langage-0.1.98.vsix`, l'ajouter à `SHA256SUMS`, clarifier `EXTENSION.md`/`EXTENSION2.md` comme historiques, choisir une seule convention de nom (le marketplace utilise `stef302.rose-langage`, `docs/index.html:680`). |
| P1-9 | **Source de vérité du launcher contradictoire.** `SELECTEUR_VERSIONS.md:15-22` : « n'interroge qu'une source, l'API GitHub ». `UPDATE_BANNER.md:23-26` et `SITE_SOURCE_UPDATE.md:21-34` : le **site** d'abord, GitHub en repli. | Marquer `SELECTEUR_VERSIONS.md` comme historique (21/11) et ajouter un pointeur vers `SITE_SOURCE_UPDATE.md` (27–28/11), qui décrit l'ordre réel. |
| P1-10 | **Site : marqueurs bumpés mais manifeste en retard.** `docs/index.html` contient 14 occurrences de 0.1.98 **[R]** ; `releases.json` s'arrête à 0.1.96 **[R]**. Le badge `README.md:9` reste à 0.1.73. | Régénérer le site **depuis** `releases.json` (ou publier d'abord la release), puis aligner le badge README. Contrôle final : `--verifier-local --verifier-parite --verifier-site`. |
| P1-11 | **Skill : IA et binaires en retard.** Section IA du skill ne cite que `llm_mini`/`llm_mots` (57/76 tests) et omet le chantier `llm_chat` 70/70 avec échec 8/250 ; le skill parle de `rose/rose` comme binaire de test alors qu'il est absent **[R]**. | Ajouter un paragraphe « chat : démo technique, critère d'abandon déclenché, pas un assistant » ; remplacer la référence au binaire par la commande de construction `scripts/build-sans-cargo.sh`. |
| P1-12 | **Trois canaux WASM non distingués par le skill.** Gros module site 962 115 o/0.1.6 (hors `SHA256SUMS`), module téléchargeable/APK 8 347 o/0.1.97 (`96c16e29…`), selfhost 5 214 o/0.1.93 **[R]**. | Documenter explicitement les trois canaux et leurs empreintes ; ne pas dire « le WASM livré est en 0.1.98 ». |

### P2 — dette documentaire / hygiène

| # | Incohérence | Correctif |
|---|---|---|
| P2-13 | `SITE_WASM.md:18` donne 736 683 o pour md5 `73050f2d…` ; fichier réel = 962 115 o **[R]**. | Corriger la taille (constat daté) ou la retirer si elle vient d'un ancien build. |
| P2-14 | `APP_ANDROID_ROSE.md:71` sha `cc756917…` vs `build-info.txt` `fee4fb79…` **[R]**. | Faire du `build-info.txt` la seule source d'empreinte de l'APK. |
| P2-15 | `WINDOWS_0.1.97.md:22-26` annonce 5 artefacts (setup 3 388 416 o, `rose.exe` 2 656 256 o) ; aucun n'est dans le worktree **[R]**. | Indiquer où ces artefacts sont produits/stockés, ou marquer le doc comme « validation externe, artefacts non versionnés ». |
| P2-16 | `docs/telechargements/VERSION` est passé de `0.1.7` à `0.1.98` en une seule modification **[R]** ; le site affichait `0.1.7` dans `WASM_ANDROID_SYNC.md` §1 le même jour. | Journaliser les bumps de marqueur dans `VERSION_0198.md` avec avant/après et date (commencé par l'agent concurrent). |
| P2-17 | `noyau_wasm.rose` porte un commentaire « oracle 0.1.97 » ; `VERSION_0198.md` §2 affirme que c'est le seul 0.1.97 du périmètre — vrai pour les fichiers **modifiés**, faux pour les artefacts (VSIX/APK/WASM) **[R]**. | Préciser « périmètre des fichiers texte modifiés » dans `VERSION_0198.md`. |
| P2-18 | `rose/src/setup.html` contient la sous-chaîne « rug » dans un base64, ce qui fait échouer un `grep -rn rug rose/src` naïf (`AUDIT_FINAL.md:107-114`). | Garder les contrôles ciblés `--include='*.rs'` ; documenté, pas à corriger. |

---

## 2. Plan de nettoyage proposé — RIEN N'EST SUPPRIMÉ

Toutes les commandes ci-dessous sont **proposées**, à exécuter seulement après
validation humaine et re-mesure des empreintes. Le chantier courant n'a rien
supprimé.

| Fichier | Taille | Raison | Risque | Commande proposée |
|---|---:|---|---|---|
| `rose/pn.err` | 12 o | résidu de test (`PANIC: test`) | quasi nul | `rm rose/pn.err` |
| `rose/pn.out` | 6 o | résidu de test (`avant`) | quasi nul | `rm rose/pn.out` |
| `rose/prog` | 4 532 o | ELF scratch généré (nom générique, non référencé) | faible ; vérifier `grep -rn '"prog"' scripts/` d'abord | `rm rose/prog` |
| `t09_flottant.wasm` | 59 o | module WASM de 59 o, une seule export `rose_main` ; artifact de test ponctuel | faible ; peut être une dorure de test | `git log -- t09_flottant.wasm` puis `rm t09_flottant.wasm` si confirmé |
| `vscode-rose/rose-language-0.1.5.vsix` | 70 990 o | **double divergent** de `docs/telechargements/rose-language-0.1.5.vsix` (69 392 o, sha référencé `3f17dd0d…` dans `SHA256SUMS`) ; la copie `vscode-rose` a un autre sha `2742bc21…` | moyen : ne jamais retirer la copie checksummée ; contrôler d'abord `grep rose-language-0.1.5 SHA256SUMS` | `rm vscode-rose/rose-language-0.1.5.vsix` **uniquement si** la copie `docs/` est confirmée comme source de vérité |
| `docs/telechargements/rose-language-0.1.5.vsix`, `rose-language-0.1.7.vsix`, `rose-language-0.1.72.vsix` | 69 392 / 72 399 / 73 623 o | ancienne convention `rose-language-*` (la nouvelle est `rose-langage-*`), tous référencés dans `SHA256SUMS` | **élevé** : suppression = rupture des releases historiques et échec `sha256sum -c` | **ne pas supprimer** ; archiver ou marquer « legacy » dans le manifeste |
| `docs/Rose-Setup-3.14.0.exe` | 854 198 o | setup d'une version `3.14.0` sans rapport avec la numérotation 0.1.x ; cité dans `archive/`, `docs/index.html`, `rose/src/setup.html` | moyen : peut être utilisé par une page historique | vérifier les références HTML avant toute suppression |
| `docs/assets/android-screens/rose.wasm` | 967 750 o | ancien WASM dupliqué, mais **porteur de l'empreinte `140566e4…` annoncée par `releases.json`** : indispensable au diagnostic P0-3 | **élevé** : le supprimer casserait la preuve de divergence | **conserver** jusqu'à correction du manifeste |
| `reference/rust-oracle/` | 2,7 Mio | candidat évoqué, mais `rose/Cargo.toml:20` le cite explicitement et `REFERENCE_RUST.md`/`VALEUR_ABSOLUE.md` le documentent | élevé : oracle historique des 5 artefacts | **ne pas supprimer** : non prouvé inutile |
| `briques/wasm/pilote_arena.wasm`, `pilote_profil.wasm` | 2 573 / 1 527 o | petits modules pilotes | inconnu ; usage possible dans des bancs | inventorier `grep -rn pilote_arena` avant toute action |
| Anciens `.nupkg` 0.1.4 → 0.1.96 (`docs/telechargements/`) | ~240 Mio au total | releases historiques, toutes référencées dans `releases.json` sauf le nupkg 0.1.95 **manquant** | **très élevé** | ne pas supprimer ; **compléter** 0.1.95 puis rejouer `--verifier-local` |

**Ordre recommandé (validation humaine) :** corriger P0-2/P0-3 (manifeste) →
rejouer `sync-site.py --verifier-local` → reconstruire les artefacts 0.1.98 ou
réécrire les revendications de version → seulement ensuite nettoyer les
résidus `pn.*` / `prog` / doublons VSIX. Aucune suppression ne doit précéder
un `sha256sum` de référence et un `git status` propres.

# Audit — Setup Windows Rose 0.1.98 : icônes et comportements

**Date de l'audit** : 16/12/2026 · **Dépôt** : `Stef302/Rose` · **Branche auditée** : `fork/rose-0198-release` (HEAD `c78f0dd`, base `6dea249`) · **Commit de référence icônes** : `f9d3818` (15/12/2026)

**Méthode** : audit en lecture seule (aucune modification, aucun build lourd). Outil d'analyse des ressources PE : `llvm-readobj --coff-resources` (parser fiable ; les parsers maison de la session ont produit des faux résultats et sont abandonnés). Comparaison des blobs RT_ICON extraits de chaque exe aux 4 sources d'icônes du dépôt, octet par octet.

---

## VERDICT GLOBAL : **NON PRÊT À TÉLÉCHARGER**

Les icônes **ne sont pas correctes** dans les artefacts publiés et commités. Le code source et le script de build sont corrects, mais **les exes commités et publiés datent d'avant le correctif d'icônes** (`f9d3818`, 15/12) : ils portent l'ensemble d'icônes du SETUP au lieu de la fleur pour rose.exe/rose-tray.exe, et rose.exe n'a **aucune icône** du tout.

---

## 1. Les 4 icônes sources — OUI, conformes à f9d3818

Les hashs SHA-256 des 4 fichiers sources sur disque correspondent exactement aux empreintes annoncées par le commit `f9d3818` :

| Icône | Fichier | SHA-256 | Attendu f9d3818 | Verdict |
|---|---|---|---|---|
| Fleur (LA ROSE) | `rose/rose.ico` | `70ddf6bdef2bc6be3810c2171a5870be7d08993cac792d7c6192440e46a6ecfc` | `70ddf6bd…` | ✅ |
| Wordmark | `installateur/assets/rose.ico` | `5ad063aebeb7ed1d597ffd89c9cfd4f86b620128ee7170b3955cf30649d15804` | `5ad063ae…` | ✅ |
| Shell | `rose/rose_shell.ico` | `4792d249ee181536b5ee259d7e08f4865ea0477c35252196099b55ccb4c52e4c` | `4792d249…` | ✅ |
| Setup | `installateur/assets/rose_setup.ico` | `0d8617942bf5aa6f41fb20ae8e5f65dd607ab6470edabea2fe11d416cedd50e3` | `0d861794…` | ✅ |

Ensembles d'images (tailles des blobs PNG dans le .ico) :
- fleur : 6 images `[1128, 4264, 9640, 16936, 36588, 67624]`
- wordmark : 6 images `[1128, 4264, 9640, 12816, 16936, 67624]`
- shell : 7 images `[1128, 2440, 4264, 9640, 11415, 16936, 67624]`
- setup : 7 images `[1128, 2440, 4264, 9640, 14278, 16936, 67624]`

⚠️ **Attention worktree** : `rose/setup.ico` est modifié non commité (136282 → 116428 o, hash `0d861794…` = setup). Ce n'est pas le fichier utilisé par le build (le build utilise `installateur/assets/rose_setup.ico`), mais cette modification non commité doit être tranchée avant tout rebuild.

## 2. Le script de build appelle bien `icone_pe.py` — OUI

`scripts/build-sans-cargo.sh` (commité, version f9d3818) :
- appelle `python3 scripts/icone_pe.py "$WIN/rose.exe" "$ROOT/rose/rose.ico"` (ligne ~545) ;
- prépare les assets : wordmark → RCDATA 6 (type .ROSE), fleur → RCDATA 7 (`rose_app.ico`), shell → RCDATA 8, tray = fleur, setup = `installateur/assets/rose_setup.ico` ;
- RCDATA 3 = rose.exe (moteur), RCDATA 9 = rose-tray.exe, RCDATA 10 = logo.dib, RCDATA 11 = version.txt, RCDATA 12 = versions.dat, RCDATA 20+ = jardins ;
- vérifie 5 artefacts + assertion md5 RCDATA 3 == payload == rose.exe.

`scripts/icone_pe.py` reconstruit la section .rsrc en place (RT_ICON ids 1..n + RT_GROUP_ICON id 1), refuse si .rsrc n'est pas la dernière section. Conforme au message de f9d3818.

## 3. Les icônes EMBARQUÉES dans les exes — **NON, FAUSSES**

Preuve `llvm-readobj --coff-resources` + comparaison octet-à-octet des blobs RT_ICON aux 4 sources :

| Exe | RT_ICON trouvés | Identité réelle | Attendu | Verdict |
|---|---|---|---|---|
| `docs/telechargements/rose.exe` | **AUCUN** (.rsrc vide, 512 o de zéros) | aucune icône | fleur (70ddf6bd) | ❌ **PAS D'ICÔNE** |
| `docs/telechargements/rose-tray.exe` | 7 images | **setup#1..#7** (dont la 14278 o propre à setup) | fleur | ❌ **MAUVAISE ICÔNE** |
| `docs/telechargements/rose-shell.exe` | 7 images | **setup#1..#7** | shell (4792d249) | ❌ **MAUVAISE ICÔNE** |
| `docs/telechargements/Rose-win-Setup.exe` | 7 images | **setup#1..#7** | setup (0d861794) | ✅ (seul correct) |

Détail des 7 blobs des 3 exes (tous identiques) : `52220cc3→setup#1`, `11eb2b73→setup#2`, `8b4c3210→setup#3`, `08748887→setup#4`, `f2f79015→setup#5`, `7a0a83a5→setup#6`, `bcc2d3ca→setup#7`. L'image 14278 o (id=7) n'existe que dans `rose_setup.ico` : c'est la signature qui prouve que c'est l'ensemble SETUP, pas la fleur (qui a 36588 o en 256 px) ni la shell (11415 o).

**Cause racine** : les exes commités (`1e2cff2`, 12/12/2026) et la release publiée (`v0.1.98-fix6`, 06/12/2026) **précèdent le commit f9d3818 (15/12/2026)** qui a posé la bonne identité. Aucun exe n'a été reconstruit depuis.

## 4. Artefacts commités et release publiée — identiques, tous pré-f9d3818

`docs/telechargements/SHA256SUMS` (commité) contient bien les 4 exes :
- `Rose-win-Setup.exe` = `d8209a40…` ✅ présent
- `rose.exe` = `25de418f…` ✅ présent
- `rose-tray.exe` = `58566136…` ✅ présent
- `rose-shell.exe` = `57ed8318…` ✅ présent

Release GitHub **v0.1.98-fix6** (publiée 06/12/2026, tag unique) : les hashs des assets `rose.exe` (`25de418f`), `rose-tray.exe` (`58566136`), `rose-shell.exe` (`57ed8318`), `Rose-win-Setup.exe` (`d8209a40`) sont **strictement égaux** aux exes commités. La release publiée = les exes commités = **pré-f9d3818**.

La seule release plus récente, `setup-diag-20261213` (13/12), est un **brouillon non publié** (`draft: true`, `published_at: null`, pas de tag) — elle ne change rien.

**Payload du setup** : RCDATA 3 (moteur embarqué, 2 858 496 o, `0bae0866…`) ≠ rose.exe commité (2 775 040 o, `25de418f…`) — le setup embarque un rose.exe différent de celui publié à côté. RCDATA 6 = wordmark (`5ad063ae…` ✅), RCDATA 7 = 64700 o = **ancienne fleur** (pas la 136282 o de f9d3818), RCDATA 8 = shell (`4792d249…` ✅), RCDATA 9 = rose-tray commité (`58566136…` ✅).

## 5. Comportements du setup — OUI dans le code, mais PAS dans les exes publiés

Le code commité (`compilateur/pe_stub_ressources.rose`, version f9d3818) contient **déjà** tous les correctifs du chantier setup_ui7 documentés dans `rose/docs/SETUP_UI.md` §11 :
- `cmovstkz()` (arguments 64 bits sur pile 8 octets) — lignes 342, 876, 1168, 1230…
- espace d'ombre 56 octets (`sub rsp,56`) ;
- extraction embarquée d'abord, URLMON en repli ;
- fenêtre déplaçable : `ScreenToClient` (ligne 2935) + `emit_pdrag()` avec `WM_NCLBUTTONDOWN`/`HTCAPTION` (lignes 3050-3057) ;
- menu des versions : RCDATA 11 (version.txt) + RCDATA 12 (versions.dat), lignes 3394-3419 ;
- 5 vues navigables (commit `098e9f9`), aucune version statique (commit `e4aea15`, badge = `Windows x64`, vérifié `strings -el` sans occurrence de version).

**MAIS** : ces correctifs sont dans le **code source**, pas dans les **exes publiés**. Les exes de la release v0.1.98-fix6 (06/12) ont été construits **avant** les correctifs setup_ui7 (12/12) et avant f9d3818 (15/12). Le §11 de SETUP_UI.md (non commité) confirme que le plantage à l'installation a été **reproduit sur l'exe PUBLIÉ** (« avec l'exe PUBLIÉ ET avec un exe reconstruit depuis la source ; la fenêtre meurt au clic INSTALLER »).

**Bugs connus documentés** (APP_CALCULATRICE.md, hors périmètre setup Windows mais à connaître) : appel à arguments dans une liste d'arguments (`f(1, g(2))`) faux (bug Mini Rose préexistant), collision de noms hachés sur 128 emplacements, validation matérielle calculatrice impossible ici.

## 6. Vérificateur officiel — structure OK, mais il ne vérifie pas l'identité

`python3 installateur/velopack/verifier-res.py docs/telechargements/Rose-win-Setup.exe` → **« RESSOURCES VALIDES »** : RT_RCDATA 1 (PNG), RT_FONT 2 (Kare), RT_ICON 1..7 + RT_GROUP_ICON 1 (7 tailles), RT_RCDATA 3 (moteur), RCDATA 6/7/8/9, RCDATA 11/12, jardins 20..42, manifeste PerMonitorV2. **Mais** le vérificateur contrôle la PRÉSENCE et la STRUCTURE, pas l'IDENTITÉ de l'icône : il ne compare pas les blobs RT_ICON aux sources. C'est pourquoi il passe alors que l'icône est fausse.

---

## Récapitulatif des questions

| Question | Réponse | Preuve |
|---|---|---|
| Setup prêt à télécharger ? | **NON** | exes publiés = pré-f9d3818, icônes fausses, plantage installation sur exe publié |
| 4 icônes sources correctes ? | **OUI** | hashs = f9d3818 (tableau §1) |
| Build appelle icone_pe.py ? | **OUI** | build-sans-cargo.sh ligne ~545 |
| rose.exe = fleur ? | **NON** | .rsrc vide, aucune icône |
| rose-tray.exe = fleur ? | **NON** | porte l'ensemble setup (7 blobs = setup#1..#7) |
| .rose files = wordmark ? | **OUI** | RCDATA 6 = `5ad063ae…` |
| shell = shell ? | **NON** | porte l'ensemble setup |
| setup = setup ? | **OUI** | 7 blobs = setup#1..#7 |
| 5 vues navigables ? | **OUI dans le code**, pas dans les exes publiés | commit 098e9f9 + SETUP_UI.md §6 |
| Fenêtre déplaçable ? | **OUI dans le code**, pas dans les exes publiés | emit_pdrag + ScreenToClient commités |
| Pas de version statique ? | **OUI dans le code**, pas dans les exes publiés | commit e4aea15, badge `Windows x64` |
| Bugs bloquants ? | **OUI** : plantage à l'installation sur l'exe publié (SETUP_UI.md §11.1) | reproduit sous Wine sur exe publié |

## Ce qu'il faut faire pour un setup téléchargeable propre

1. **Trancher la modification non commitée de `rose/setup.ico`** (136282 → 116428 o) avant tout rebuild — soit la committer, soit la rejeter.
2. **Rebuilder via `scripts/build-sans-cargo.sh`** (interdit ici : pas de build lourd dans cet audit) — le script appelle déjà `icone_pe.py` et pose la bonne identité.
3. **Re-vérifier chaque exe** avec `llvm-readobj --coff-resources` + comparaison aux sources (le vérificateur `verifier-res.py` ne suffit pas : il ne contrôle pas l'identité).
4. **Mettre à jour `docs/telechargements/SHA256SUMS`** avec les nouveaux hashs.
5. **Publier une nouvelle release** (ex. v0.1.98-fix7) sur `Stef302/Rose` — vérifier le compte AVANT (`gh api user -q .login` = Stef302 via PAT `~/.config/opencode/.gh_token` ; le CLI `gh` = clausake).
6. **Tester l'installation sous Wine** avant publication (le §11.1 documente la procédure et le correctif déjà dans le code).

---

*Audit en lecture seule. Aucun fichier du dépôt modifié. Preuves : sorties `llvm-readobj`, `gh api`, `git show`, `verifier-res.py` dans la session du 16/12/2026.*
# ETAT_REPO_0198 — inventaire honnête de l'update 0.1.98

**Constat daté : 01/12/2026, 06:15–06:18 (UTC+1).** Worktree isolé
`/home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release`,
HEAD `03a92c9` (`LLM chat : transformeur minimal Rose, 70 tests, gradients
reels mais validation 8/250 -> echec documente`).

---

## 0. ÉTAT RÉEL du 01/12/2026 (soir, dès 18:45) — repasse

**HEAD `479a87f`**, branche `fork/rose-0198-release` (sans upstream ;
`origin/main` = `03a92c9`). `git status --short` = une seule ligne
` M scripts/build-sans-cargo.sh` (autre agent, non touché).

| Domaine | État réel [R] | Preuve |
|---|---|---|
| Marqueur source | **0.1.98 partout** | `README.md` badge `version-0.1.98` ; `docs/telechargements/VERSION` 0.1.98 ; `rose/Cargo.toml` 0.1.98 ; `vscode-rose/package.json` 0.1.98 |
| **Binaire natif 0.1.98** | **PRÉSENT et exécutable** : `rose/target/release/moteur.elf` (3 763 500 o, sha `080893f4…`) + lanceur `rose/target/release/rose` (450 o) ; identique à `/tmp/opencode/w98/rose-98-new.elf` | `./rose/target/release/rose --version` → `Rose 0.1.98 …` ; `rose examples/arithmetique.rose` → 4 lignes exactes, rc=0. Produit par **Rose/C0** (`C0_new.elf`), **pas** cargo. ⚠ `rose/target/` est **git-ignoré** (non versionné) |
| WASM téléchargeable / APK | **0.1.98** : `docs/telechargements/rose-wasm.wasm` = `android/…/rose.wasm` = 8 347 o, sha `c6a6f9e0…` | glue `Rose.version()` → `0.1.98` |
| WASM site | **0.1.6** inchangé : `rose/web/rose.wasm` = `docs/rose.wasm` = 962 115 o, sha `9a4fd934…` | `Rose.version()` → `Rose 0.1.6 …` |
| WASM selfhost | **0.1.93** inchangé : `rose-wasm-selfhost.wasm` = 5 214 o, sha `e54fe234…` | idem |
| Android | `docs/telechargements/rose-android-0.1.98.apk` = `android/dist/rose-android-0.1.0.apk` (même sha `f542d0df…`), 115 767 o, versionCode **98**, versionName **0.1.98**, WASM embarqué `c6a6f9e0…`/0.1.98 | `aapt2 dump badging` ; `android/dist/build-info.txt` (2026-12-01T06:16:37Z) |
| Extension VS Code | `vscode-rose/rose-langage-0.1.98.vsix` = `docs/telechargements/rose-langage-0.1.98.vsix` (74 726 o, sha `4e76c3e2…`, interne 0.1.98, 16 fichiers) | `unzip -p … extension/package.json` |
| Manifeste local | `releases.json` max **0.1.98** (29 versions) ; entrée 0.1.98 = vsix + wasm + skill + apk, empreintes = disque | `--verifier-local` **rc=0** (29 versions, 40 assets) |
| **Site PUBLIC** | **PAS synchronisé** : `stef302.github.io` sert 0.1.96 ; VSIX/APK 0.1.98 en **404** ; wasm servi `96c16e29…` ; skill servi `d98bd7e4…` | `sync-site.py --verifier-site` **rc=1** ; `curl …/releases.json` max 0.1.96 ; `curl …/index.html` 0 occurrence 0.1.9x |
| Release GitHub | **v0.1.96** (6 assets), dernière publique | GitHub API |
| Parité WASM site | **6 échecs** de parité native contre le moteur 0.1.98 (`flottants`, `rationnel exact`, `fonction`, `complexes`, `irrationnels`, `latex du programme`) | `node rose/web/test-wasm.mjs rose/web/rose.wasm` |
| Ponts Android (Node) | 16/16 + 5/5 + 7/7 + 7/7 + 50/50, rc=0 | voir `PERFORMANCES_0198.md` §5 |
| Site (harnais) | `node rose/web/test-site.mjs` → 24 contrôles OK, rc=0 | idem |
| IA / LLM | `llm_chat` 70/70 mais validation **8/250 → échec documenté**, pas un assistant | `LLM_CHAT_MODELE.md:13,258,334` |
| Self-host | **ELF/PE produit par Rose/C0 sans cargo** (moteur 0.1.98 vérifié) ; **WASM livré + transpilation JS Android encore via binaire de référence** ; bootstrap C0 via oracle ; voie **RIR selfhost NON validée** (sortie 63 o / `rc=143`) | binaire 0.1.98 + `SELFHOST_EXTENSION.md:6-8` ; `COMPILATION_GOULOTS.md` |
| PE Windows 0.1.98 | **absents** | `rose.exe`/`rose-shell.exe`/`rose-tray.exe` introuvables |
| `reference/rust-oracle/` | **retiré** (commit `66b600e`) | `ls reference/` = seulement 2 `.py` |
| `cli_rose.rose` vs `moteur_complet.rose` | **divergents** : 0 vs 12 `comp-nu` ; pas de `install` dans `cli_rose` | `grep -c` |

**Conclusion factuelle (soir) :** le bump **et** la reconstruction des
artefacts principaux (WASM téléchargeable, APK, VSIX, **ELF 0.1.98**) sont
faits en local et cohérents (`--verifier-local` rc=0, `SHA256SUMS` = disque).
**Le blocage restant est la PUBLICATION** (branche non poussée → site vivant
en 0.1.96 → `--verifier-site` rc=1) et la **parité WASM site** (module site
figé en 0.1.6 → 6 échecs de parité native). Voir `MANQUES_0198_REPASSE.md`.

---

## (sections ci-dessous = constat historique du matin, 06:15–06:18)

⚠ **Dépôt partagé, agent concurrent actif pendant la mesure.** À l'ouverture
de ce chantier, `rose/Cargo.toml` était en `0.1.97`, `docs/telechargements/VERSION`
en `0.1.7` et le skill en `0.1.97`. Un autre agent a appliqué le bump 0.1.98
pendant l'analyse (fichiers modifiés listés plus bas). Les faits ci-dessous sont
donc des constats datés, pas des consignes ; re-mesurer après la fin du bump.

**Périmètre de ce chantier : lecture seule + 3 documents dans `rose/docs/`.**
Aucun code, aucun artefact, aucun commit, aucun push, aucune publication.

Légende : **[R]** = rejoué le 01/12/2026 dans ce worktree ; **[C]** = chiffre
cité d'un document daté, non rejoué ici.

---

## 1. Ce qui est réellement livré / vérifié

| Domaine | État réel | Preuve | Nature |
|---|---|---|---|
| Marqueur de version source | 0.1.98 | `rose/Cargo.toml:3`, `rose/Cargo.lock`, `compilateur/cli_rose.rose`, `compilateur/moteur_complet.rose`, `compilateur/repl_rose.rose`, `vscode-rose/package.json:5`, `docs/telechargements/VERSION`, skill `SKILL.md:3,23,26` **[R]** | texte seulement |
| Binaire Rust `rose` | **absent du worktree** (`rose/rose`, `rose/target/release/rose`, `rose-20` : `ls` → introuvable) **[R]** | — | le skill parle pourtant de `rose/rose` comme binaire de test |
| Calcul formel multi-variables | 38/38 moteur Rust, 38/38 ELF C0, 30/30 WASM (banc 8 347 o) | `rose/docs/FORMEL_MULTIVAR.md:156-170` **[C]** | prouvé le 30/11, **non rejoué ici** (binaire natif absent) |
| Réversibilité | documentée (portée, limites, inverses), aucun banc rejoué ici | `rose/docs/RELEASE_0198.md` §2 (brouillon de note, non publié) **[C]** | annoncée, pas mesurée dans ce chantier |
| Oracles compilateur (lexeur/ast/verif/rir) | 150 match / 0 écart sur 4 familles ; point fixe `bdbef636…` | `rose/docs/AUDIT_FINAL.md:29-54` (18/11) **[C]** | mesure historique, non rejouée ici |
| Self-hosting | **partiel** : le compilateur Rose/C0 se recompile (point fixe), mais le binaire distribué reste produit par cargo | `rose/docs/SELFHOST_EXTENSION.md:6-8,34-44` **[C]** ; skill `SKILL.md:33-36` le reconnaît | partiel, pas "autonome total" |
| Chaîne Windows 0.1.97 | 5 PE32+ validés **statiquement** (MZ, 0x8664, PE32+ 0x20B, imports, 33 garde-fous `verifier-res.py`) | `rose/docs/WINDOWS_0.1.97.md:18-34` **[C]** | statique uniquement ; GUI non testée (`:36-40`) |
| Exes Windows dans ce worktree | **aucun des 5 artifacts décrits** ; seul `docs/telechargements/Rose-win-Setup.exe` (8 846 336 o, md5 `48be8f0b…`), different du setup 3 388 416 o / md5 `638422a0…` du document **[R]** | `find . -iname '*.exe'` | les artefacts 0.1.97 ne sont pas versionnés ici |
| Site (terrain de jeu) | `rose/web/rose.wasm` = `docs/rose.wasm` (962 115 o, md5 `73050f2d…`), version lue **0.1.6** | rejoué : `node rose/web/test-wasm.mjs rose/web/rose.wasm` → 14 contrôles OK ; `node rose/web/test-site.mjs` → 24 contrôles OK **[R]** | site fonctionnel, **parité native sautée** (binaire absent, `test-wasm.mjs:19-24`) |
| WASM téléchargeable / APK | `docs/telechargements/rose-wasm.wasm` = asset APK (8 347 o, sha256 `96c16e29…`), version lue **0.1.97** **[R]** | glue `rose/web/rose-wasm.js` + `rose_version()` | module formel C0, pas le gros module du site |
| WASM auto-hébergé | `docs/telechargements/rose-wasm-selfhost.wasm` (5 214 o, md5 `d38457ea…`), version lue **0.1.93** **[R]** | `rose/docs/WASM_SELFHOST.md:53`, `DEMO_FORMEL_REVERSIBLE.md:61` **[C]** | troisième canal, distinct |
| Android | APK `android/dist/rose-android-0.1.0.apk` (115 767 o, sha256 `fee4fb79…`, build-info 30/11 12:45 UTC), manifeste `versionName=0.1.97`, `versionCode=14` (lecture de la string pool) **[R]** | `android/dist/build-info.txt`, `android/README.md:1-9,73-100` | **nom de fichier 0.1.0**, signature debug jetable |
| Pont Android (tests) | 16/16 + 5/5 + 7/7 + 7/7 + 50/50, tous rc=0 **[R]** | commandes dans `PERFORMANCES_0198.md` §5 | Node, pas d'appareil/émulateur ; réseau non testé |
| Extension VS Code | `package.json` 0.1.98 **[R]** ; VSIX sur disque `rose-langage-0.1.97.vsix` (74 726 o, sha256 `9d26b1dc…`, `extension/package.json` = 0.1.97) **[R]** | `docs/telechargements/SHA256SUMS` | **jamais reconstruite en 0.1.98** |
| Manifeste de releases | `releases.json` : 33 versions, dernière **0.1.96** ; 4 anciennes sans assets **[R]** | lecture JSON | aucune entrée 0.1.97 ni 0.1.98 |
| Intégrité du site | **`python3 scripts/sync-site.py --verifier-local` → rc=1** : `Rose-0.1.95-full.nupkg` annoncé mais absent **[R]** | sortie exacte : `ÉCHEC : asset annoncé mais absent : …/Rose-0.1.95-full.nupkg` | contrôle rouge, non masqué |
| IA / LLM | `llm_mini` 57/57 ; `llm_mots` 76/76, val 48/250 **[C]** (`FORMEL_MULTIVAR.md:167-168`) ; nouveau `llm_chat` 70/70 mais **validation 8/250 → critère d'abandon** **[C]** (`LLM_CHAT_MODELE.md:10-17,239-265,303-338`) | documentation honnête | explorations, **pas un assistant** |

## 2. Ce qui est encore documenté comme stub / non mesuré / rejeté

| Sujet | Ce que le dépôt dit explicitement | Référence |
|---|---|---|
| Self-host total | « le binaire distribué reste produit par `cargo build` » ; vérifieur **ABSENT** du composite C0 ; exécution PARTIELLE (divergences documentées) | `SELFHOST_EXTENSION.md:6-8`, tableau `:34-44` |
| RIR selfhost | sur la source courante, `moteur.elf rir moteur_complet.rose` rend `rc=1`, 0 octet (1 685 s) ; le cache masque le blocage | `COMPILATION_GOULOTS.md:79-82,155-161,194` |
| Voie RIR rapide / optimisée | RIR hôte 0,08–0,11 s mais PE hôte échoue et PE C0 timeout (4 801 s, `rc=124`, 0 octet) → **rejetée** | `COMPILATION_GOULOTS.md:48-59,172-183,187-194` |
| Windows GUI / tray | « pas de Windows exploitable ici » ; validation statique seulement ; test utilisateur nécessaire avant publication | `WINDOWS_0.1.97.md:36-40` |
| Android sur écran | « aucun test sur appareil ou émulateur » ; rendu vérifié en Chromium headless, pas en WebView Android ; mise à jour réseau **non testée** (parseur + empreinte seulement) | `android/README.md:99-100,174-179` |
| Site ↔ manifeste | `releases.json` annonce `140566e4…` pour `rose-wasm.wasm` alors que le fichier servi est `96c16e29…` (l'ancien module est encore à `docs/assets/android-screens/rose.wasm`, sha `140566e4…`) | `WASM_ANDROID_SYNC.md` §1 ; mesuré ici **[R]** |
| Aucun test de parité native pour le WASM site | `test-wasm.mjs` saute explicitement la parité si le binaire natif est absent | `rose/web/test-wasm.mjs:19-24` **[R]** |
| LLM conversationnel | pas de conversation cohérente, `novelty_val=0/1000`, pas de cache Q/K/V, pas d'Adam, pas de GPU, virgule fixe sous le quantum | `LLM_CHAT_MODELE.md:303-338` |
| Méthode de mesure IA | la perte imprimée pendant l'entraînement porte sur **une position**, pas une courbe moyenne ; les deux modèle ne sont pas comparables (V et corpus différents) | `LLM_CHAT_MODELE.md:269-281` |
| Historique 0.1.0–0.1.3 | annoncées `installable: false`, aucun binaire present ; aucune URL fabriquée | `SITE_SOURCE_UPDATE.md:110-113` |
| Divergence 0.1.5 | site sert 8 103 198 o (`99b0c22d…`) alors que `releases.win.json` décrit 8 740 427 o (`ad418be2…`) | `SITE_SOURCE_UPDATE.md:104-109` |

## 3. État du worktree au moment de la mesure

Modifiés par l'agent concurrent (pas par ce chantier) :
`.opencode/skills/rose-dev/{SKILL.md,references/syntaxe.md}`,
`android/app/src/main/res/values/strings.xml`, `compilateur/{cli_rose,moteur_complet,noyau_wasm,repl_rose}.rose`,
`docs/index.html`, `docs/telechargements/VERSION`, `rose/Cargo.{toml,lock}`,
`vscode-rose/{README.md,package.json}`.
Non suivis (agent concurrent) : `rose/docs/{RELEASE_0198,VERSION_0198,WASM_ANDROID_SYNC}.md`.

Empreintes sources re-mesurées **[R]** après le bump :
`moteur_complet.rose` = `94518b6b073827ed9162cb04865af028` (985 210 o),
`emetteur.rose` = `390335d29fb9cee368b3456dd892e377`,
`noyau_wasm.rose` = `a808d9945ada0b3043718353947734d7`,
`cli_rose.rose` = `882c8381c6b98354a775b9ee53a2c844`.
Elles ne correspondent **ni** au md5 `5ca4d458…` de `WINDOWS_0.1.97.md:5`,
**ni** au md5 `ddc03bb0…` de `COMPILATION_GOULOTS.md:80` : le cache ELF/RIR
est invalidé et la voie selfhost reste bloquée sur cette source.

**Conclusion factuelle (matin, 06:15) :** le bump 0.1.98 était un bump de
**marqueurs texte**. Les artefacts binaires (WASM, APK, VSIX, PE, nupkg) étaient
restés aux versions 0.1.6 / 0.1.93 / 0.1.97 ; aucune release 0.1.98 n'existait ;
le contrôle d'intégrité du site échouait.

> **⚠ Dépassé par la repasse du soir (§0)** : depuis, WASM téléchargeable, APK
> et VSIX ont été reconstruits en **0.1.98**, un **ELF 0.1.98** a été produit
> par Rose/C0, `--verifier-local` est **rc=0**. Restent : site public non
> synchronisé (`--verifier-site` rc=1), release GitHub v0.1.96, WASM site en
> 0.1.6 (6 échecs de parité), PE Windows 0.1.98 absents.

Voir `ANALYSE_MANQUES_0198.md` (priorisation et correctifs),
`MANQUES_0198_REPASSE.md` (repasse du soir) et `PERFORMANCES_0198.md`
(constats multiplateformes).

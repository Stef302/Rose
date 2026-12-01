# Version 0.1.98 — bump systémique du marqueur courant

> **Constat du 01/12/2026**, worktree isolé
> `/home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release`.
> Aucun commit, aucun tag, aucune publication, aucun artefact livré écrasé.

## 1. Règle appliquée

- **État courant → 0.1.98** : version Cargo, binaire CLI et ses trois textes
  (`--version` / `version`, `help`, `info`), bannière du REPL, bannière de la
  console du moteur composé, `docs/telechargements/VERSION`, marqueurs courants
  du site, extension VS Code, skill `rose-dev` et chaîne « À propos » d'Android.
- **Historique conservé** : les versions antérieures (0.1.76, 0.1.73, 0.1.7,
  0.1.5, …) restent telles quelles dans le sélecteur, le changelog et les comptes
  rendus datés. Le seul `0.1.97` encore présent dans le périmètre est un
  commentaire explicitement marqué « constat antérieur » dans `noyau_wasm.rose`.

## 2. Fichiers modifiés

| Fichier | Marqueur |
|---|---|
| `rose/Cargo.toml` | `version = "0.1.98"` |
| `rose/Cargo.lock` | bloc `[[package]] name = "rose"` → `0.1.98` |
| `compilateur/cli_rose.rose` | commentaire d'origine + `cli_banniere()` + `cli_aide()` + `cli_info()` |
| `compilateur/moteur_complet.rose` | bannière console + `cli_banniere()` + `cli_aide()` + `cli_info()` |
| `compilateur/repl_rose.rose` | bannière `Rose 0.1.98` |
| `compilateur/noyau_wasm.rose` | mention historique explicitement marquée |
| `docs/telechargements/VERSION` | `0.1.98` |
| `docs/index.html` | bandeau, badge, statistique, lien de release, sélecteur (`value="19"`), note `setDocVer()`, descriptions du moteur, nouvelle entrée de changelog `V0.1.98` |
| `.opencode/skills/rose-dev/SKILL.md` | description, état courant, version unique |
| `.opencode/skills/rose-dev/references/syntaxe.md` | titre « Calcul formel (0.1.98) » |
| `vscode-rose/package.json` | `"version": "0.1.98"` |
| `vscode-rose/README.md` | titre « Calcul formel (0.1.98) » |
| `android/app/src/main/res/values/strings.xml` | chaîne « À propos » : CLI Rose 0.1.98 |
| `rose/docs/VERSION_0198.md` | présent document (nouveau) |

## 3. Cohérence fonctionnelle

- **Calcul formel** : aucune modification de grammaire ni d'évaluateur.
  `>>~ 3x + 2y - x` → `2x + 2y`, `>>~ y 3y - 7y` → `-4y`, repli strict
  `>>~*` et `simplifier()` / `formel_canoniser()` restent inchangés : seul le
  marqueur de version des documentation et bannières a bougé.
- **Réversibilité / WASM / APK / VS Code / skill** : aucun changement de
  comportement ; seules les chaînes de version autorisées ont été réécrites.
  Les artefacts binaires livrés, `AndroidManifest.xml`, `emetteur_wasm.rose`,
  `android-rose/**`, `scripts/**` et `SHA256SUMS` sont **hors périmètre** et
  n'ont pas été touchés : leur marqueur de version reste donc à traiter par
  l'orchestrateur avant toute publication.

## 4. Preuve de construction

- `cargo metadata --no-deps --offline` rend le paquet `rose` en **0.1.98**.
  Le crate ne déclare **aucune cible binaire `rose`** (seules `rose-setup`,
  `rose-shell`, `rose-tray`) : le binaire `rose` est produit par la chaîne
  auto-hébergée Rose/C0, pas par `cargo build --release`.
- `scripts/build-sans-cargo.sh --sortie <absolu>/rose/target/release
  --sans-tests` recompile `compilateur/moteur_complet.rose` par C0 et produit
  `rose/target/release/rose` (lanceur) + `rose/target/release/moteur.elf`.
  Le chemin de sortie doit être **absolu** : le script fait `cd "$OUT"` avant
  d'écrire `moteur.elf.tmp`.

## 5. Vérifications

Voir le rapport final du sous-agent pour les sorties réelles des commandes
`--version`, `version`, `info`, `verif moteur_complet.rose`,
`verif noyau_wasm.rose` et le test de calcul formel `>>~`.

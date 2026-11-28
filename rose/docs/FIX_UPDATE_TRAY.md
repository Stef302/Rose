# Correctifs « `rose --version` bloqué à 0.1.73 » et « tray absent après le setup »

Constat utilisateur après l'installation de v0.1.91. Worktree exclusif
`/tmp/opencode/v24update`, HEAD de départ `cfd986d`. **Aucun commit, aucun push,
aucune release, aucun build C0** — seulement `cargo check` / `cargo test` et des
fichiers sources. Les `compilateur/*.rose` (parité 141/141) ne sont pas touchés.

⚠ **Aucune machine Windows n'a été utilisée.** La détection des versions
(`lister_versions_site()`, API GitHub, manifestes) n'a PAS été modifiée : le setup
GUI affichait déjà 0.1.91, donc elle fonctionnait. Le défaut est en aval, sur le
**binaire réellement exécuté** et sur le **lancement du helper**.

## 1. Cause exacte du bug 1 — pourquoi `rose --version` disait 0.1.73

`rose --version` imprime `interp::version()`, c'est-à-dire
`env!("CARGO_PKG_VERSION")` **compilé dans le `rose.exe` qui est lancé**. Trois
maillons étaient cassés, dans cet ordre :

1. **Le paquet n'était jamais appliqué.** `velopack.rs::launcher_present()`
   renvoyait vrai dès que `Update.exe` ou `sq.version` existait à la racine ;
   `appliquer_paquets()` renvoyait alors immédiatement `Ok(None)` au motif que
   « le launcher Velopack fera le travail au prochain démarrage ». Or le launcher
   hérité de l'ancien setup ne rejoue **rien** : le `.nupkg` restait dans
   `packages\` et `current` restait `app-0.1.73`.
2. **Même avec `current` à jour, la commande `rose` executait un autre binaire.**
   Le PATH écrit par le setup pointe vers le dossier stable `<prefixe>\bin`
   (`%USERPROFILE%\Rose\bin\rose.exe`), que Velopack ne touche jamais. Sur les
   installations plus anciennes, le PATH pouvait même contenir un chemin figé
   `...\app-0.1.73\rose.exe`. `current` n'est qu'un **fichier texte** qui nomme
   `app-<version>` — ce n'est pas un dossier exécutable — et le setup relançait
   `current\rose.exe`, un chemin qui n'existe pas.
3. Résultat : un nouveau terminal trouvait l'ancien `rose.exe` (0.1.73) via le
   PATH, alors même que le setup affichait la liste jusqu'à 0.1.91.

## 2. Correctifs

### Bug 1 — `rose/src/velopack.rs`, `rose/src/main.rs`

- `appliquer_paquets()` **n'abandonne plus** quand un launcher est présent :
  `launcher_present()` ne sert plus qu'au diagnostic journalisé.
- Le paquet COMPLET le plus récent de `packages\` est choisi par comparaison
  sémantique (`comparer_versions`), pas par ordre de lecture du dossier. Un
  paquet déjà appliqué ou plus ancien ne rétrograde pas (`Ok(None)`).
- Extraction dans `app-<version>.stage-<pid>\` puis renommage en
  `app-<version>\` : aucun fichier en cours d'utilisation n'est écrasé avant la
  bascule. L'ancien `app-<version>` reste sur disque (rollback manuel = réécrire
  `current`).
- Après la bascule de `current`, `synchroniser_path_apres_maj()` copie le
  **nouveau** binaire dans le dossier stable du PATH et, si le PATH contenait
  un `app-<version>` figé, insère le dossier stable en tête. Les autres segments
  du PATH sont conservés. Chaque étape est journalisée dans `%TEMP%\rose-tray.log`.
- `binaire_a_lancer()` / `binaire_dans_path()` / `dossier_stable_pour_path()`
  rendent le choix du binaire explicite et testable. `relancer_apres_setup()` ne
  lance plus l'inexistant `current\rose.exe`, mais exactement le binaire que
  l'utilisateur obtient en tapant `rose`.
- `reparer_binaire_path()` auto-répare un état partiel (`current` à jour, binaire
  du PATH encore ancien) au clic suivant sur le setup, même quand
  `check_and_update()` répond « déjà à jour ».
- L'association `.rose` pointe le binaire stable du PATH, pas `current\rose.exe`.

### Bug 2 — `rose/src/demarrage.rs`, `rose/src/setup_gui.rs`, `rose/src/setup_core.rs`

- `demarrage::lancer_helper_maintenant()` vérifie la présence du binaire, spawn
  le helper en `DETACHED_PROCESS | CREATE_NO_WINDOW` **sans `wait()`**, et
  journalise le résultat (succès, échec de `spawn`, binaire absent).
- `setup_gui::chemin_helper_tray_ou_installer()` cherche `rose-tray.exe` puis,
  s'il manque, le tire de `RT_RCDATA 9` de l'installeur « un seul fichier » et
  le pose dans `bin\`, sans droits admin. Il est utilisé au « Continuer », au
  réglage des Options **et** en fin d'installation.
- `TRAY_DEJA_LANCE` empêche toujours les doublons d'icônes dans un même
  processus. Aucun service Windows, aucune tâche planifiée, aucune clé HKLM.
- `MESSAGE_HELPER_PROCHAIN_DEMARRAGE` reste mais devient un **message de repli**
  : il ne doit plus être affiché quand le helper a été lancé immédiatement.

## 3. Tests avant / après (Linux, hors réseau)

| Filtre | Avant | Après |
| --- | --- | --- |
| `cargo test --release --bin rose … velopack` | aucun test du scénario 0.1.73 → 0.1.91 | **33 passed, 0 failed, 4 ignored** |
| `cargo test --release --bin rose … demarrage` | aucun test du lancement immédiat | **13 passed, 0 failed** |

Nouveaux tests :

- `velopack::tests::launcher_present_paquet_091_version_rapportee_091` :
  installation 0.1.73 + `Update.exe` présent + paquet `Rose-0.1.91-full.nupkg`
  → `appliquer_paquets()` = `Some("0.1.91")`, `current` = `app-0.1.91`,
  ancien `app-0.1.73` conservé, binaire du PATH remplacé, et le **vrai binaire
  exécuté avec `--version`** imprime `Rose 0.1.91`. Vérifie aussi
  `binaire_a_lancer()` et l'idempotence.
- `velopack::tests::dossiers_versionnes_detectes_comme_chemins_figes`.
- `demarrage::tests::commande_helper_cible_exactement_le_binaire_demande`,
  `lancer_helper_sans_binaire_ne_ment_pas`,
  `lancer_helper_ne_bloque_pas_le_setup` (spawn mesuré < 700 ms),
  `lancement_immediat_sans_service_ni_tache_planifiee`.

Validation de compilation :

```
cargo check --release --bin rose --manifest-path rose/Cargo.toml                         # OK
cargo check --release --bin rose --target x86_64-pc-windows-gnu --manifest-path rose/Cargo.toml   # OK
cargo check --release --tests --bin rose --target x86_64-pc-windows-gnu --manifest-path rose/Cargo.toml # OK
```

Le `cargo check` Windows a utilisé un `windows.h` **factice hors du dépôt**
(`/tmp/opencode/win-h-stub/`) uniquement parce que `build.rs` compile
`src/windows_compat.c` : c'est une validation de typage, pas une exécution
Windows.

## 4. Comment vérifier sur Windows (après une release publiée, PAS ici)

```bat
rem 1. Déclencher le téléchargement/installation depuis le setup (clic = consentement)
rose update --setup

rem 2. Quel binaire la commande `rose` exécute-t-elle ?
where rose
rem    attendu : ...\bin\rose.exe  (STABLE : aucun app-0.1.73\ dans le chemin)

rem 3. Version réellement rapportée par un NOUVEAU terminal
rose --version
rem    attendu : Rose 0.1.91

rem 4. État de l'installation Velopack
type "%LOCALAPPDATA%\Rose\current"
rem    attendu : app-0.1.91
dir  "%LOCALAPPDATA%\Rose\packages"
rem    attendu : plus de Rose-0.1.91-full.nupkg (paquet consommé)

rem 5. Helper immédiat (mode « Automatique (discret) »)
type "%TEMP%\rose-tray.log"
rem    attendu : "helper : lancement immédiat ...", "spawn OK", "démarrage : lanceur RELU conforme"
```

Si `where rose` montre encore un `app-<version>\rose.exe`, le PATH utilisateur
contient un chemin figé : le correctif l'insère en tête du PATH stable au
prochain `rose update --setup` ; rouvrir le terminal pour voir la valeur
diffusée. Le rollback manuel reste : écrire `app-0.1.73` dans
`%LOCALAPPDATA%\Rose\current`.

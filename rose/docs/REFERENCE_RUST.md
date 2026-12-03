# Les sources Rust : référence oracle, plus chaîne de production

**Constat daté du 2026-11-29 (UTC 10:03), worktree `v27ref`, HEAD `b8e57ab`.**
À re-mesurer après tout changement de topologie ou de chaîne de build.

> « Les références Rust tu dois bien les mettre à part comme référence mais
> ils ne servent plus. »

## 1. Décision

Les anciennes sources du **moteur** et des **outils** Rust ont été déplacées de
`rose/src/` vers `reference/rust-oracle (retiré du dépôt 01/12/2026)/` à la racine du dépôt. Elles restent
lisibles pour comparaison/inspiration (oracle historique), **elles ne sont plus
compilées et ne produisent plus aucun artefact livré**.

La chaîne Rust résiduelle ne contient plus que le **setup Velopack**
(`rose/src/lib.rs`, `setup_gui.rs`, `setup_core.rs`, `velopack.rs`, …) : elle
reste buildable et est vérifiée par `cargo check --release --bin rose-setup`.

Le produit livré (v0.1.96) est produit par **Rose/C0**, pas par Rust :

| Artefact livré | Origine réelle |
|---|---|
| moteur `moteur.elf` (ELF64 aarch64) | C0 lit `compilateur/moteur_complet.rose` |
| `rose.exe`, `payload/rose.exe`, RCDATA 3 du setup | le même moteur complet, RIR C0 → PE C0 |
| `Rose-win-Setup.exe` | générateur de ressources Win32 écrit en Rose (`compilateur/pe_stub_ressources.rose`) |
| `rose-shell.exe`, `rose-tray.exe` | lanceurs Win32 réels écrits en Rose |

Preuve d'identité du payload dans la chaîne :
`scripts/build-sans-cargo.sh` étape 6b (`PAYLOAD_ORIGINE.txt` :
`payload/rose.exe = RCDATA 3 = rose.exe = moteur complet C0`).

## 2. Tableau des fichiers

Légende : **ORACLE** = déplacé dans `reference/rust-oracle (retiré du dépôt 01/12/2026)/`, référence seule,
jamais compilé ; **SETUP** = conservé dans `rose/src/`, encore utilisé par la
crate Rust résiduelle (setup / mise à jour).

### 2.1 Déplacés — référence oracle (30 fichiers `.rs`)

| Fichier (`reference/rust-oracle (retiré du dépôt 01/12/2026)/`) | Rôle historique — référence uniquement |
|---|---|
| `main.rs` | point d'entrée CLI Rust (toutes les sous-commandes) |
| `front.rs` | lexeur, parseur, vérificateur de l'AST Rose |
| `interp.rs` | interpréteur AST (moteur d'exécution) |
| `rir.rs` | représentation intermédiaire RIR |
| `run.rs` | valeurs, bibliothèque standard, erreurs runtime |
| `jit.rs` | JIT Cranelift |
| `i128x.rs` | arithmétique exacte BigInt maison |
| `mul_rapide.rs` | Karatsuba → Toom-3 → NTT |
| `irrationnel.rs` | constantes symboliques exactes (π, e, φ, √n) |
| `latex.rs` | rendu LaTeX de l'AST |
| `apercu_latex.rs` | aperçu Unicode du rendu LaTeX (`rose latex --apercu`) |
| `repl.rs` | console interactive / REPL |
| `debug_lenteur.rs` | diagnostic des temps de lancement/analyse/exécution |
| `transpile.rs` | transpilation Rose → JS / Python / C / WASM / bytecode |
| `rosevm.rs` | JVM Rose : bytecode `.rosebc`, classes, sandbox |
| `wasm.rs` | interface C ABI du module WebAssembly |
| `wasm_runtime.rs` | runtime WebAssembly officiel (cache + SHA-256) |
| `wasm_lecteur.rs` | lecteur de modules WASM (`@dll("wasm", …)`) |
| `link_natif.rs` | écrivains ELF64 / PE64 sans linker externe |
| `elf_linker.rs` | éditeur de liens ELF expérimental |
| `macho_writer.rs` | écrivain Mach-O expérimental |
| `natif_emetteur.rs` | émetteur machine natif M3.1 (code machine, shim `jit`) |
| `runtime_natif.rs` | runtime natif des exécutables AOT |
| `aot_llvm_orc.rs` | compilation AOT via LLVM ORC |
| `auto_llvm.rs` | détection automatique de LLVM |
| `cmd_llvm.rs` | sous-commandes `llvm` / objdump |
| `gui_native.rs` | GUI native Win32/X11 du moteur (pas l'installeur) |
| `gz_pool.rs` | pool de `Gz` réutilisables (optimisation interpréteur) |
| `mem_modele.rs` | prototype de mémoire explicite « style Zig » |
| `sys_io.rs` | E/S et mémoire `no_std` (jalon M5.3) |

Les archives non déclarées de `rose/src/bin/` (`rose-aot.rs`,
`rose-autonome.rs`, `rose_nostd.rs`) sont également de la référence :
`autobins = false` les exclut de Cargo, elles ne sont pas compilées.

### 2.2 Conservés dans `rose/src/` — encore utilisés pour le setup (12 fichiers)

| Fichier | Pourquoi il reste |
|---|---|
| `lib.rs` | racine de la crate `rose` : ne déclare plus QUE les modules du setup |
| `setup_gui.rs` | assistant graphique GDI+ (fenêtre Win32 de l'installeur) |
| `setup_core.rs` | logique d'installation partagée (copie, PATH, `.rose`, désinstallation) |
| `velopack.rs` | manifeste, téléchargement et application des paquets de mise à jour |
| `demarrage.rs` | auto-démarrage discret (utilisé par `rose-tray`) |
| `console_win.rs` | préparation/attente de la console (`--console`) |
| `paint.rs` | calculs de tracé (découpe de texte, progression, échelle) |
| `assoc_windows.rs` | association des fichiers `.rose` sur Windows |
| `inflate.rs` | décompression DEFLATE/zlib (setup + Velopack) |
| `png.rs` | décodeur PNG minimal RGBA 8 bits |
| `sha256.rs` | empreinte SHA-256 (setup + Velopack) |
| `assets_installeur.rs` | ressources générées pour l'installeur ; non compilé mais gardé au contact du setup (ce n'est PAS un module du moteur) |

Fichiers non-Rust laissés en place : `setup.html`, `sum.ptx`,
`windows_compat.c` (shim Windows du build Rust résiduel).

### 2.3 Ce qui a été adapté pour que le setup reste buildable

- `rose/src/lib.rs` : réécrit, ne déclare plus que les 11 modules ci-dessus
  (plus `setup_gui` sous `#[cfg(windows)]`) ; tous les `mod` du moteur et les
  shims `jit` WASM/autonome ont été retirés avec les fichiers déplacés.
- `rose/Cargo.toml` : le `[[bin]] name = "rose"` (`src/main.rs`, déplacé) est
  **commenté** ; le champ `required-features = ["binaire"]` correspondant est
  commenté avec lui. Les bins `rose-setup`, `rose-shell`, `rose-tray` restent
  déclarés.
- `rose/build.rs` : les trois directives `cargo:rustc-link-arg-bin=rose=…`
  (`/DEF:exports.def`, icône `rose.res`, `-rdynamic`) sont commentées. Cargo
  rejette en effet toute directive ciblant un bin inexistant
  (« does not have a bin target with the name `rose` »), ce qui cassait
  `cargo check --bin rose-setup`.

## 3. Preuve : la chaîne moteur + PE n'appelle ni `cargo`, ni `rustc`

Périmètre de l'affirmation : la production du **moteur** (ELF) et des **5
artefacts PE32+** livrés, c'est-à-dire
`scripts/build-windows-rebuild.sh` en mode `--selfhost` (défaut) →
`scripts/build-sans-cargo.sh --windows`, et
`scripts/validation_sans_cargo.sh`. Le compilateur utilisé est C0
(`$ROSE_C0`), un ELF64 aarch64 déjà construit : il lit
`compilateur/moteur_complet.rose` et écrit l'ELF/le PE sur stdout.

Commandes exécutées le 2026-11-29 dans `/tmp/opencode/v27ref` :

```
$ grep -nE 'rose/src/[A-Za-z0-9_]+\.rs' \
    scripts/build-sans-cargo.sh scripts/build-sans-rust.sh \
    scripts/verifier_parite_selfhost.sh
# aucune ligne, rc=1

$ grep -nE '(^|[;&|][[:space:]]*)(cargo|rustc)[[:space:]]' \
    scripts/build-sans-cargo.sh scripts/build-sans-rust.sh
# aucune ligne, rc=1

$ bash -n scripts/build-sans-cargo.sh && bash -n scripts/build-sans-rust.sh \
  && bash -n scripts/verifier_parite_selfhost.sh
# bash -n : 3/3 OK

$ grep -n 'MODE = selfhost' scripts/build-windows-rebuild.sh
59:if [ "$MODE" = selfhost ]; then
...
$ sed -n '61,67p' scripts/build-windows-rebuild.sh
  echo "=== MODE SELFHOST : compilation par C0, AUCUNE commande cargo ==="
  ARGS="--c0 ${ROSE_C0:-/tmp/opencode/C0_h.elf} --sortie $SOURCE_OUT --windows --timeout $SELFHOST_TIMEOUT"
  ...
  bash "$RACINE/scripts/build-sans-cargo.sh" $ARGS
```

Garde-fou dynamique : `scripts/validation_sans_cargo.sh` (lignes 44-53) place
un **binaire `cargo` factice** en tête du `PATH` qui journalise tout appel et
sort avec `rc=99` (« INTERDIT : cargo a ete appele pendant validation
--sans-cargo »). Toute dérive de la chaîne vers cargo est donc détectée.

Nuance vérifiable (hors périmètre moteur/PE, à ne pas confondre) : des chemins
**legacy / optionnels** appellent encore cargo — `scripts/build-windows-rebuild.sh
--cargo` (lignes 174, 177, 183), `scripts/validation_finale.sh` sans
`--sans-cargo`, `scripts/build-runtime-runner.sh`, `scripts/rose-wasm-lib.sh`,
et l'étape facultative de build de la lib WASM dans `scripts/publier-release.py`.
Ils ne produisent ni le moteur C0 ni les 5 PE livrés. De même,
`scripts/verifier_parite_selfhost.sh` peut utiliser un **binaire Rust déjà
construit** comme oracle (`--rose-bin`, `--reference`) : c'est une comparaison
optionnelle, pas un appel à `cargo`/`rustc`.

## 4. Preuve : le setup reste buildable

```
$ export PATH="$HOME/.cargo/bin:$PATH"
$ cd /tmp/opencode/v27ref/rose
$ cargo check --release --bin rose-setup 2>&1 | tail -n 1
    Finished `release` profile [optimized] target(s) in 0.88s
$ echo ${PIPESTATUS[0]}
0
```

Aucune erreur ; seulement 5 avertissements `dead_code` / `unused_assignments`
préexistants dans `setup_core.rs`. Vérifié ensuite :

```
$ cargo check --release --bin rose-shell --bin rose-tray
    Finished `release` profile [optimized] target(s) in 0.06s   (rc=0)
```

Le binaire `rose` (moteur Rust) n'est plus une cible Cargo : c'est attendu,
sa source est désormais `reference/rust-oracle (retiré du dépôt 01/12/2026)/main.rs`.

## 5. État final

- 30 fichiers `.rs` déplacés vers `reference/rust-oracle (retiré du dépôt 01/12/2026)/` ; 12 conservés dans
  `rose/src/` (`lib.rs` + `assets_installeur.rs` + 10 modules déclarés par
  `lib.rs`).
- Les 3 scripts demandés ne référencent aucun fichier déplacé : aucun
  correctif de chemin n'était nécessaire ; le commentaire de
  `scripts/build-sans-cargo.sh` (« ne modifie ni `compilateur/**`, ni
  `rose/src/**`, ni `Cargo.toml` ») reste vrai.
- `cargo check --release --bin rose-setup` : **OK (rc=0)**.
- Aucun commit, aucun push, aucun worktree tiers touché.

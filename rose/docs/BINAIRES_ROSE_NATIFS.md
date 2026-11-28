# Binaires Windows natifs : ce qui vient de Rose/C0, ce qui reste cargo

**Constat daté : 28/11/2026.** Worktree exclusif `/tmp/opencode/v24bin`, HEAD
`0e53335` (étiquette site « v0.1.94 », version binaire `0.1.93` — voir §5).
Aucun commit, aucun push. Toutes les commandes ci-dessous ont été exécutées
sous garde-fou `bash scripts/garde_fou_mem.sh 12000000 …`.

## 1. Chaîne de production SANS cargo

Le seul compilateur appelé est **C0** (`/tmp/opencode/C0_h.elf`, md5
`2db168b907b4a874712857d3957fd078`), un ELF64 aarch64 auto-hébergé déjà
construit. Aucun appel à `cargo`, `rustc`, `clang`, `lld-link`, `llvm-rc`,
ni au binaire Rust pour *produire* un artefact.

| Étape | Commande | Sortie |
|---|---|---|
| Moteur | `C0 compilateur/moteur_complet.rose` | `moteur.elf` (ELF64 aarch64) |
| RIR | `moteur.elf rir compilateur/moteur_complet.rose` | `moteur_complet.rir` |
| Émetteur PE | `C0 compilateur/emetteur_pe_x64.rose` | `emetteur_pe_x64.elf` |
| `rose.exe` | `emetteur_pe_x64.elf moteur_complet.rir` | PE32+ console x86-64 |
| `rose-shell.exe` | `C0 compilateur/rose_shell_win.rose` pilotant `rose_shell_win.elf` | PE32+ console |
| `rose-tray.exe` | `C0 compilateur/rose_tray_win.rose` pilotant `rose_tray_win.elf` | PE32+ GUI |
| setup / payload | `C0 compilateur/pe_stub_ressources.rose` pilotant `pe_stub_ressources.elf` | `rose-setup.exe`, `payload/rose.exe` |

Orchestration complète :

```sh
cd /tmp/opencode/v24bin
bash scripts/garde_fou_mem.sh 12000000 timeout 10800 \
  bash scripts/build-sans-cargo.sh \
    --c0 /tmp/opencode/C0_h.elf \
    --sortie /tmp/opencode/v24bin_out \
    --windows --sans-tests --timeout 1800
```

Variante passant par le script de release Windows (mêmes artefacts, copiés
dans `installateur/velopack/stage/`) :
`sh scripts/build-windows-rebuild.sh --selfhost` avec `ROSE_SELFHOST_OUT`.

### Ce que fait réellement chaque lanceur Rose/C0

* `rose.exe` : le **moteur complet** (`moteur_complet.rose`) émis en machine
  x86-64 — pas un stub. L'émetteur couvre entiers, chaînes, listes, tables,
  appels de primitives, tas étiqueté via `GetProcessHeap`/`HeapAlloc`, et
  12 imports `KERNEL32.DLL` (dont `WriteFile`, `CreateFileA`, `ReadFile`,
  `GetTickCount64`).
* `rose-shell.exe` : `SearchPathW`/`GetCommandLineW`/`CreateProcessW`/
  `WaitForSingleObject`/`GetExitCodeProcess`/`ExitProcess` — délègue à
  `rose.exe console`.
* `rose-tray.exe` : `RegisterClassExW`, `NOTIFYICONDATAW`,
  `Shell_NotifyIconW`, `SetTimer` (6 h), lecture du manifeste, boucle
  `GetMessageW` ; sous-système GUI (2).
* `rose-setup.exe` / `payload/rose.exe` : fenêtre Win32 réelle, 17 ressources
  dont `RT_RCDATA 3` = le moteur C0 ci-dessus (octet pour octet identique à
  `rose.exe`).

## 2. Ce qui reste cargo

* **`Rose-win-Setup.exe` de release** : la chaîne officielle
  `installateur/velopack/build.ps1` / `build-linux.sh` (`cargo tauri build`
  → `vpk pack` → `vpk local/push`) produit l'installeur GUI complet
  (`setup_gui.rs`, ~4 648 lignes) avec assistant GDI+, polices Kare,
  manifeste `PerMonitorV2`, icônes et paquet Velopack. Le setup généré par
  C0 ci-dessus ouvre une vraie fenêtre et installe, mais ne rejoue **pas**
  cet assistant GDI+ : il ne remplace donc pas encore le setup de release.
* **`rose-aot.exe` (helper LLVM ORC)** : binaire cargo/LLVM téléchargé à la
  demande ; hors périmètre de ce chantier.

## 3. Régénération et validation

```sh
# artefacts + rapports dans /tmp/opencode/v24bin_out
cat /tmp/opencode/v24bin_out/WINDOWS_ARTIFACTS.tsv
cat /tmp/opencode/v24bin_out/WINDOWS_TENTATIVES.txt
python3 installateur/velopack/verifier-res.py \
  /tmp/opencode/v24bin_out/rose-setup.exe

# parité 141/141 du moteur C0 contre l'oracle Rust (lecture seule)
bash scripts/garde_fou_mem.sh 12000000 \
  bash scripts/verifier_parite_selfhost.sh \
    --moteur /tmp/opencode/v24bin_out/moteur.elf \
    --rose-bin /home/clausake/Stefan/ROSE/rose/target/release/rose \
    --workdir /tmp/opencode/v24bin_parite

# point fixe du front-end
/home/clausake/Stefan/ROSE/rose/target/release/rose rir \
  compilateur/emetteur.rose | md5sum
# -> b3ed9262dd54776a6dbd07bc12368d0e (263 520 octets)
```

`verifier-res.py` ne s'applique qu'aux artefacts pourvus d'une section
`.rsrc` ; `rose.exe` n'en a pas (sections `.text`, `.data`, `.pdata`).

## 4. Diff CLI : Rust vs moteur Rose/C0

Commandes présentes dans `rose/src/main.rs` (binaire Rust) **absentes** du
moteur C0 (comparaison des `cli_aide()` et des tables de dispatch) :

`rvm`, `assoc`, `console`, `repl`, `update`, `install`, `debug-lenteur`,
`lenteur`, `--methode`, `interprété`, `interpreté`, `--veloapp-updated`,
`--veloapp-obsolete`, `aide` (alias de `--help`).

Le moteur C0 a en plus `-V`, `-?`, `bud` et `comp-nu`. Différences de
couverture : `transpile --cible js|py|c` est refusé (seul `wasm` est émis) ;
`rose rvm`, `rose console` etc. sont traités comme un nom de fichier (rc=1).
La bannière, `version`, `help`, `info`, `verif`, `rir`, `tokens`, `ast`,
`latex`, `wasm`, `bc`, `transpile wasm`, `comp`, `comp-nu`, `aot`/`orc`/
`link`/`llvm`, `run`/`jit`/`interprete`/`methode` sont, eux, présents.

## 5. Version affichée

Le commit `0e53335` est une **synchronisation du site** (« v0.1.94 », paquet
nupkg et manifestes) : `rose/Cargo.toml` porte toujours `version = "0.1.93"`
et `compilateur/moteur_complet.rose` écrit `Rose 0.1.93` dans `cli_banniere()`
et `cli_aide()`. La bannière `Rose 0.1.93` du PE Rose est donc la version
courante du binaire ; toute montée de version doit modifier les deux sources
Rose en même temps que `Cargo.toml`.

## 6. Limites

* L'hôte est `aarch64` et le Wine installé n'a pas de WoW64 : **aucun PE
  x86-64 n'est exécuté ici**. La validation est structurelle (en-têtes,
  imports, ressources) et, pour la bannière, une **décodage statique** des
  littéraux chaîne émis en code machine (`C6 80 <disp32> <octet>`).
* Tant que C0 est un ELF aarch64, la chaîne « sans cargo » reste un
  **cross-build** : elle ne peut pas être lancée telle quelle sur Windows.
  Les PE produits, eux, sont autonomes (statiques, `KERNEL32.DLL`).
* `compilateur/moteur_complet.rose` n'est **pas** régénérable par
  `scripts/build_moteur_sans_rust.sh --source-only` sans perte : la version
  commitée (804 849 o) contient les patchs de performance appliqués après la
  composition des modules (448 007 o). Ne jamais `--regen-source` sur ce
  chantier.

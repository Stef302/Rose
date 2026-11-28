# v25cmd3 — `transpile js|py|c`, JIT Cranelift, AOT LLVM ORC : couverture exacte du moteur Rose/C0

**Constat daté : 28/11/2026.** Worktree exclusif `/tmp/opencode/v25cmd3`, HEAD
`9b96812`. Aucun commit, aucun push. **Aucun build C0, aucun `cargo build`,
aucun `rustc`** : les builds C0 parallèles appartiennent aux agents v25cmd1 et
v25cmd2. Toutes les validations ci-dessous utilisent le binaire Rust existant
en lecture seule `/home/clausake/Stefan/ROSE/rose/target/release/rose`
(`rose verif`, `rose rir`).

## 1. Ce qui a été comparé

* `cli_aide()` / `cli_aide_pour()` / table de dispatch :
  `rose/src/main.rs` (l. 240-430, 1450-1690, 2160-2190),
  `rose/src/cmd_llvm.rs`, `rose/src/transpile.rs`,
  `compilateur/cli_rose.rose`, `compilateur/moteur_complet.rose`
  (point d'entrée unique, l. ~19 500-21 950).
* Émetteurs présents dans `compilateur/` : `ser_wasm.rose` (`sw_module`,
  module `.wasm` binaire), `emetteur_cpp.rose` et `emetteur_rust.rose`
  (traduction **RIR → C++**, avec `#include "rose_runtime.h"`),
  `emetteur_elf.rose` / `emetteur_pe*.rose` / `emetteur_x64.rose` (code machine),
  `emetteur.rose` (front-end RIR). Les fonctions `js_*` de
  `moteur_complet.rose` (l. ~17 250-17 860) sont un **émetteur machine
  aarch64 pour le JIT** (`js_emit`, `movz`/`movk`, `svc`, `js_elf`), pas un
  émetteur de texte JavaScript malgré leur préfixe.

## 2. `rose transpile --cible …`

| Cible | Binaire Rust (`rose/src/transpile.rs`) | Moteur C0 avant | Moteur C0 maintenant |
|---|---|---|---|
| `wasm` | module binaire (magic + sections LEB128), `rose_main() -> i64` | `sw_module(RIR)` écrit sur disque | inchangé : même octet, même message, même nom par défaut |
| `js` | `Emetteur<Js>` : JavaScript ES2020, BigInt, préambule runtime | refus générique `rc=1` « cible inconnue » | **refus explicite `rc=3`**, cause nommée |
| `py` | `Emetteur<Py>` : Python 3, `fractions.Fraction` | idem | **refus explicite `rc=3`**, cause nommée |
| `c` | `Emetteur<C>` : C99 (`int64_t`, `struct RQ`), listes/tables refusées | idem | **refus explicite `rc=3`**, cause nommée |

Causes exactes émises sur stderr (texte ASCII volontaire : `ecrire_bytes()`
tronque chaque point de code à un octet dans l'interpréteur Rust —
`interp.rs:6417`) :

* `js` : « aucun emetteur JavaScript source en Rose/C0 - les fonctions js_*
  du moteur emettent du code machine aarch64 (JIT), pas du texte JavaScript » ;
* `py` : « aucun emetteur Python source en Rose/C0 - aucun
  compilateur/emetteur_py.rose » ;
* `c` : « aucun emetteur C99 en Rose/C0 - compilateur/emetteur_cpp.rose emet
  du C++ depuis le RIR (rose_runtime.h), pas le C99 de rose/src/transpile.rs ».

Comportement de parsing rapproché du Rust : `--cible`, `-t`, `--cible=VALUE`,
`-o` / `--sortie`, source acceptée à n'importe quelle position. Canonisation
des alias du Rust (`javascript`, `node`, `python`, `python3`, `c99`, `wasm32`,
`webassembly`) ; **pas de repli de casse** (Rose pur n'a pas de primitive de
mise en minuscules) : `JS` reste une cible inconnue (`rc=1`). Cible inconnue
ou programme absent : `rc=1`, message inchangé. Le refus `js`/`py`/`c`
intervient **avant** la lecture du source : aucun fichier n'est créé, aucun
repli silencieux, aucun stub.

Les textes oracle `cli_aide()` et `cli_aide_transpile()` ne sont **pas**
modifiés : ils sont figés à 0.1.73 et participent à la parité. Leur mention
« traduit en JavaScript, Python, C ou WASM » décrit le binaire Rust ; le
comportement C0 est documenté ici.

## 3. Modes JIT / AOT / ORC / link / llvm

### Binaire Rust (référence)

* `jit` utilise le vrai JIT **Cranelift** (`feature jit`, activée par défaut
  via `native`) ; la configuration `autonome` le remplace par le shim
  `jit_ne` (émetteur M3.1 + repli interprété). Les alias `interprete`,
  `interprété`, `interpreté` et les variables `ROSE_SANS_JIT` / `ROSE_AOT`
  pilotent le choix.
* `aot` / `orc` (`cmd_llvm::orc`) produisent un exécutable natif via les
  modules **intégrés** `natif_emetteur` + `link_natif` : ELF64 ou PE64
  selon `--target`, sans feature `llvm`, sans sous-processus C et sans
  téléchargement. Repli `orc_runtime` puis `orc_snapshot` (évaluation
  anticipée totale) quand l'émission machine échoue.
* `llvm` (`cmd_llvm::llvm_codegen`) est un **nom historique** : il émet du
  texte **C99** par le même `transpile::Cible::C`, sans LLVM. `--exe`
  invoque seulement, si disponible, un compilateur C local (`cc`/`gcc`/
  `clang`) — dépendance externe optionnelle.
* `link` vérifie qu'un fichier est déjà un exécutable natif (magic ELF/PE)
  et le copie éventuellement sous un autre nom.
* `rose/src/aot_llvm_orc.rs` (inkwell, IR LLVM + optimisation O1/O2/O3)
  existe mais est derrière `feature = "llvm"`, **non activée par défaut**,
  et n'est pas branchée sur la CLI (`run_orc` n'a aucun appelant). Ce n'est
  donc pas ce que fait `rose orc` dans le binaire courant.

### Moteur Rose/C0

* `jit` : `js_run(RIR)` → `js_compiler()` émet un ELF aarch64 dans
  `/tmp/rose_jit_self.elf` puis `execve`. Ce chemin n'est pris que si aucune
  fonction pure n'est mémoïsable ; sinon le moteur reste sur le chemin
  interprété/mémoïsé, ce qui préserve la parité 141/141. **Aucun Cranelift**,
  aucun JIT de boucles « à chaud » au sens Rust, aucun code x86-64 : ajouter
  Cranelift exigerait une bibliothèque externe, impossible en Rose pur —
  aucun fallback factice n'est introduit.
* `aot`, `orc`, `link`, `llvm` : **quatre alias du même chemin** dans la table
  de dispatch (`mc_aot_soutenable` → `ea_rir_vers_elf` → `ecrire_bytes` +
  `chmod 0755`). Couverts : lecture source, RIR, sous-ensemble machine,
  écriture d'un ELF64 **aarch64**, message de réussite. Non couverts :
  ORC/inkwell, LLVM IR, niveaux `-O1/-O2/-O3`, PGO, `--target` réel (l'option
  est consommée mais ignorée), sortie PE, évaluation anticipée avec repli,
  vérification d'un objet par `link` (ici `link prog.rose` recompile la
  source), et la sortie C99 de `rose llvm`. Hors sous-ensemble : refus
  explicite `rc=1`, aucun fichier écrit.
* Ce que C0 fait déjà et que le Rust n'a pas : `-V`, `-?`, `bud`, `comp-nu`.
  `rose wasm lib.wasm` est un diagnostic C0, pas l'inspection des fonctions
  exportées du Rust.

## 4. Autres écarts CLI hors périmètre v25cmd1 / v25cmd2

* **Implémenté ici** : `aide` est accepté comme alias de `help` (Rust :
  `"--help" | "-h" | "aide"`), dans `compilateur/cli_rose.rose` et dans les
  deux blocs de dispatch de `compilateur/moteur_complet.rose`.
* **Non implémenté, avec cause** :
  * `interprété` / `interpreté`, `--methode` : choix de méthode/console —
    périmètre v25cmd1 (VM/console/REPL) ; non touché pour éviter une collision
    d'intégration.
  * `install` : téléchargement/registre/Velopack — périmètre v25cmd2 ;
    dépendance réseau externe, impossible en Rose pur.
  * `debug-lenteur` / `lenteur` : le module Rust `debug_lenteur` mesure les
    phases lancement/analyse/exécution ; Rose pur a la primitive
    `millisecondes`, mais le câblage des phases et le format de sortie ne sont
    pas portés. Refusé plutôt que simulé (aucune mesure factice).
  * `rvm`, `console`, `repl` : v25cmd1 ; `update`, `assoc`,
    `--veloapp-updated`, `--veloapp-obsolete` : v25cmd2.

## 5. Preuves obtenues (sans build C0)

```
$ rose verif compilateur/moteur_complet.rose      -> vérifié (rc=0)
$ rose verif compilateur/cli_rose.rose            -> vérifié (rc=0)
$ rose rir compilateur/emetteur.rose | md5sum
b3ed9262dd54776a6dbd07bc12368d0e  -
```

Exécution des sources .rose par le binaire Rust en lecture seule (test du
dispatch, pas un build C0) :

```
rose moteur_complet.rose transpile p.rose --cible js     -> rc=3, message js
rose moteur_complet.rose transpile --cible=py p.rose     -> rc=3, message py
rose moteur_complet.rose transpile -t c99 p.rose         -> rc=3, message c
rose moteur_complet.rose transpile p.rose --cible Foo    -> rc=1, cible inconnue
```

**La parité 141/141 et le build C0 ne sont PAS mesurés ici.** Ils restent à
faire par le coordinateur après intégration séquentielle des worktrees
v25cmd1, v25cmd2 et v25cmd3.

## 6. Fichiers modifiés et précaution d'intégration

* `compilateur/cli_rose.rose` : `cli_cible_transpile()`,
  `cli_refus_cible_transpile()`, alias `aide`.
* `compilateur/moteur_complet.rose` : les mêmes helpers (copie locale, le
  composite est assemblé), alias `aide` (2 blocs), dispatch `transpile`
  réécrit (parseur d'arguments + refus `rc=3`).
* `rose/docs/CMD_TRANSPILE_JIT_AOT_C0.md` : ce document.

⚠ `moteur_complet.rose` porte un en-tête « GÉNÉRÉ, ne pas éditer à la main »,
mais `rose/docs/BINAIRES_ROSE_NATIFS.md` §6 interdit `--regen-source` : la
version commitée contient des patchs de performance appliqués après la
composition. Les deux fichiers doivent donc rester synchronisés **à la main**
et l'intégration doit reporter les deux blocs de helpers à l'identique.

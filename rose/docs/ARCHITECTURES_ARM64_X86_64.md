# Architectures : ce qui est livré en arm64 et en x86_64

**Constat daté : 05/12/2026.** Mesuré sur cette machine (ASUS GX10,
`uname -m` = `aarch64`). Ce document dit exactement ce qui existe, ce qui
n'existe pas, et pourquoi — sans promettre plus que le dépôt ne contient.

## 1. Tableau de vérité

| Cible | Moteur complet (self-host) | Émetteur disponible | Livré dans les releases ? |
|---|---|---|---|
| **Linux aarch64** (ARM64) | **OUI** — `moteur.elf` produit par Rose/C0 | `emetteur_elf.rose` (ELF64 AArch64, complet) | **OUI** : `rose-aarch64-linux-fix3` |
| **Windows x86-64** | NON (pas de moteur complet x64) | `emetteur_x64.rose` (PE32+, sous-ensemble) | partiellement (PE simple) |
| **Windows aarch64** | NON | `emetteur_pe.rose` (PE32+ AArch64, sous-ensemble) | partiel |
| **Linux x86_64** (ELF) | NON (pas de moteur complet x64) | `rose_natif.rose` `--cible x86_64` (**minimal** : print + op +/-) | **NON** |
| **Mach-O (macOS)** | — | `MACHO_UNIVERSEL.md` (écrivain Mach-O 64-bit) | — |
| **WASM** | interpréteur | `rose.wasm` + `rose-wasm.js` | OUI (site) |

## 2. Le cas x86_64 Linux — honnêteté

Il EXISTE un émetteur ELF x86_64 dans `compilateur/rose_natif.rose`
(section « Cible x86_64 », `e_machine = 62`). Mais il est **minimal** :
il produit un programme qui `write()` un texte et sort avec un code calculé
à partir d'une opération `+`/`-` sur deux entiers. Il ne gère PAS les
chaînes construites, les listes, les boucles, les fonctions ni la
bibliothèque : ce n'est donc PAS un moteur complet.

**Conséquence :** il n'existe pas, dans ce dépôt, de binaire x86_64 Linux
capable de compiler et d'exécuter du Rose général. En produire un exige
l'un de :
- (a) un **backend ELF x86_64 complet** (toutes les instructions, chaînes,
  listes, appels système, bibliothèque) — chantier de plusieurs semaines ;
- (b) **cross-compiler C0** vers x86_64 depuis une machine x86_64 — mais la
  machine disponible est aarch64, et le C0 est lui-même un ELF aarch64.

Aucune des deux voies n'est faite ici. On le dit clairement plutôt que de
livrer un binaire x86_64 trompeur (qui planterait sur un vrai programme).

## 3. Ce qui est RÉELLEMENT multi-architecture

- **L'émetteur de FORMAT** est multi-cible : `emetteur_elf.rose` (AArch64),
  `emetteur_x64.rose` (PE x86-64), `emetteur_pe.rose` (PE AArch64),
  `emetteur_dmg_pkg.rose` (macOS DMG/PKG) — tous en Rose pur.
- **Le transpileur** couvre JS / Python / C99 / WASM (`rose transpile`),
  donc du code portable vers toute plateforme.
- **La bibliothèque standard** et les jardins sont indépendants de l'archi.

## 4. Recommandation

- **Linux ARM64** : le binaire complet est livré et testé (fix4).
- **Windows** : les émetteurs PE existent (x64 et AArch64) mais sur un
  sous-ensemble RIR ; un programme complet Windows passe par `rose comp`
  sur une machine Windows, ou par la transpilation C99.
- **Linux x86_64** : pas de moteur complet natif. **Deux voies pragmatiques**
  (toutes deux mesurées le 06/12/2026) :
  1. **Transpilation C99** (`rose transpile PROG.rose --cible c`) : produit
     un `.c` C99 autonome avec sa mini-runtime (`#include <stdio.h>`, une
     seule `struct RV`). `gcc -O2 p1.c -o p1` puis `./p1` fonctionne (testé
     : `>> 42` → `42`).
  2. **Backend `rose_natif.rose --cible x86_64`** (minimal : print + op
     `+`/`-` sur deux entiers) pour un ELF natif x86_64 directement.
- **Aucune des deux n'est un « vrai » moteur complet x86_64** : elles
  couvrent un sous-ensemble du langage. Pour un programme complet, rester
  sur le ARM64.

## 5. Mesures (06/12/2026)

- C0 : `moteur_complet.rose` → ELF aarch64, **37 min 33 s**, pic RSS
  **3 808 132 o** (~3.8 GiB), `file` = `ELF 64-bit LSB executable, ARM
  aarch64`.
- Re-mesures des moteurs successifs (C0, garde `MemoryMax=3800M`,
  `/usr/bin/time -v`, un seul build à la fois) :

  | Moteur | Source | Temps | Pic RSS | Sortie |
  |---|---|---:|---:|---:|
  | fix5 (`opt2.elf`) | fix5 | 37 min 13,6 s | 3 801 312 Kio | 3 811 176 o |
  | fix8 (`opt.elf`) | HEAD+slot_gidx | 36 min 34,9 s | 3 823 396 Kio | 3 814 416 o |
  | fix8c (`opt.elf`) | HEAD+CORR6 | 36 min 32,4 s | 3 837 708 Kio | 3 815 296 o |

- Parité self-host (fix8c, CORR6) : **143 tests = 141 conformes / 0 divergents
  / 2 bloqués** — les 2 bloqués sont refusés par les DEUX moteurs
  (`t107_hof_var`, `t55_liste_imbriquee`). La collision global/paramètre
  (`t_portee_collision`) passe désormais : elle était un DIVERGENT sur fix5.
- 3 gaps de langage comblés (`<<` chaîne, `[]`, codes de type `lire`) :
  voir `MANQUES_LANGAGE_0198.md`.
- Corrections fix6 (collision par nom CORR6, longueur octets de `comp`
  CORR11) : voir `CORRECTIONS_FIX6.md`.
- Transpilation C99/JS/Python : `>> 1+2` transpilé puis exécuté
  (`gcc -O2`, `node`, `python3`) rend `3` dans les trois cibles.

### 5b. Chaîne x86_64 complète (re-mesurée le 06/12/2026, après fix des émetteurs)

| Étape | Commande | Preuve |
|---|---|---|
| Émission C99 | `rose transpile p.rose --cible c` | `main` contient `rPrint(rvInt(42));`, `rPrint(rvInt(3));`, `rPrint(v_carre(rvInt(5)));` — plus de `v_cher` |
| Cross-compile | `zig cc -target x86_64-linux-musl -O2 p.c -o p_x64` | `e_machine` = `3e00` (0x3e) |
| Exécution | `qemu-x86_64-static ./p_x64` | `42`, `3`, `25` — identiques à l'interprète |
| Récursivité | `fib(15)` | `610` en C99 x86_64 comme sous l'oracle |

**Limite honnête du transpileur C99** (mesurée le 06/12/2026) : la chaîne
C99 ne couvre pas encore `chaine(...)`/concaténation. Un programme contenant
`>> "fib=" + chaine(fib(15))` produit un `.c` qui **ne compile pas**
(`v_chaine` non déclarée, `rAdd` attend un `RV`) — et l'oracle 0.1.93 refuse
explicitement ce cas (`transpile — primitive 'chaine' non couverte`). Un
programme purement entier (`fn fib` + `>> fib(15)` + `>> 3 + 4`) passe en
revanche les deux : `610` puis `7`, identiques en x86_64 (zig cc + qemu) et
en aarch64 (gcc). Donc « transpile C99 → x86_64 » est prouvé **pour le
sous-ensemble entier** ; les chaînes restent un manque connu.

Pièges mesurés : `clang --target=x86_64-linux-gnu` échoue (pas de headers
`x86_64-linux-gnu` installés ici) ; `zig cc -target x86_64-linux-gnu` échoue
aussi (le sysroot musl est le seul complet). La voie fiable sur cette machine
est `zig cc -target x86_64-linux-musl`.

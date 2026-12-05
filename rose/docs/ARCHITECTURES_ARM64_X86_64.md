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

- **Linux ARM64** : le binaire complet est livré et testé (fix3).
- **Windows** : les émetteurs PE existent (x64 et AArch64) mais sur un
  sous-ensemble RIR ; un programme complet Windows passe par `rose comp`
  sur une machine Windows, ou par la transpilation C99.
- **Linux x86_64** : pas de moteur complet. Ne pas promettre un binaire
  x86_64 tant que le backend complet n'existe pas. Une voie pragmatique
  future : transpiler en C99 puis compiler avec `cc` sur la machine cible.

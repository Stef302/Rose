# Auto-compilation : combien de temps et de RAM pour qu'un langage se compile lui-même ?

**Constat daté : 06/12/2026** (section 1 conservée telle quelle, mesure du 05/12/2026).
Question posée : « d'autres langages mettent combien de temps et combien de RAM pour
s'auto-compiler complètement ? »

Ce document contient DEUX types de chiffres, et ils ne sont jamais mélangés :

1. **Mesures réelles prises sur cette machine** (Rose C0, GCC local — section 1) :
   `/usr/bin/time -v`, machine et version nommées.
2. **Chiffres SOURCÉS** (section 2) : chaque ligne porte l'**URL exacte** du rapport
   qui la publie, sa date, la machine et la version. Quand une valeur (pic RAM,
   nombre de cœurs…) n'est pas publiée par la source, elle est écrite **« non
   publié »** — jamais devinée. Quand aucune source fiable n'a été trouvée,
   c'est écrit **« non trouvé »**.

⚠ **Avertissement de méthode** : ces chiffres ne sont PAS comparables entre eux au
sens strict. Les rapports publics mesurent des choses différentes (compilateur seul
vs toolchain complète, avec ou sans LLVM/Cargo/tests, 1 cœur vs 64, swap vs RAM,
Debug vs Release), avec des outils différents (souvent `time` du shell, qui ne donne
PAS le pic RSS). Un temps de 3 h 30 avec LLVM n'a pas la même signification qu'un
temps de 40 s de `make.bash`. Ils servent d'**échelle**, pas de verdict.

## 1. Mesures réelles prises ici

### 1.1 Rose 0.1.98 — auto-compilation complète (C0)

| Étape | Temps | Pic RAM |
|---|---:|---:|
| Front-end + vérification (C0, moteur complet) | ~22 min | ~3,2 GiB |
| Émission ELF (C0) | ~14 min | ~3,8 GiB |
| **Total recompilation complète (fix5)** | **37 min 13,6 s** | **3 801 312 Kio ≈ 3,63 GiB** |
| **Total recompilation complète (fix8c)** | **36 min 32,4 s** | **3 837 708 Kio ≈ 3,66 GiB** |
| **Total recompilation complète (fix10, CORR12)** | **36 min 32,7 s** | **3 866 144 Kio ≈ 3,69 GiB** |
| `rir` sur 2 000 / 4 000 / 8 000 lignes (après opt.) | 0,97 / 4,09 / 19,1 s | — |

Machine : ASUS GX10 (ARM64 Cortex-X925, `nproc` = 20, mémoire unifiée 121 Go,
121 Go « total » vus par `free`). Mesures prises avec `taskset`/`/usr/bin/time -v`,
`earlyoom` actif. Après les optimisations `chunked-scan` + `$topb→$topg`, le
front-end est passé de 90 min à 36:37 ; la mesure de référence `opt2.elf` du
06/12/2026 (fichier `opt2.err` de la chaîne de build) donne **37 min 13,59 s,
pic 3 801 312 Kio, exit 0** pour `C0-0198-rir-to-elf.elf compilateur/moteur_complet.rose`.

Trois builds successifs sous le MÊME garde `MemoryMax=3800M` confirment la
stabilité : fix5 = 37:13,6 (3 801 312 Kio) ; fix8 = 36:34,9 (3 823 396 Kio) ;
fix8c = 36:32,4 (3 837 708 Kio). Aucun OOM, aucun dépassement du garde.
Un quatrième build (fix10, avec CORR12) mesure 36:32,69 et 3 866 144 Kio
(3 958 931 456 o < 3 800 Mio = 3 984 588 800 o). Ce build a été lancé SANS la
garde systemd (fds séparés stdout→ELF / stderr→log) : son pic reste toutefois
sous la limite de la garde, et l'ELF produit est validé (8 OK / 0 KO, parité
144 = 142 conformes / 0 divergents / 2 bloqués).

⚠ Rose n'utilise **ni JIT, ni LLVM, ni Cargo** pour se compiler : le moteur C0 est
un binaire auto-hébergé qui lit `compilateur/moteur_complet.rose` et émet un ELF
directement. Les comparaisons avec rustc/zig/clang portent donc sur le travail
*équivalent* (compiler un compilateur complet), pas sur la même chaîne technique.

### 1.2 GCC 13.3.0 local — compilation d'un fichier C de 10 000 lignes

Mesure faite ici le 06/12/2026, pour avoir un ordre de grandeur **local** d'un
compilateur C mature sur cette machine (pas une auto-compilation de GCC : GCC
n'a pas été compilé ici, voir section 4).

| Mesure | Valeur |
|---|---|
| Fichier généré | `gros.c` : 10 000 lignes exactes (150 fonctions `uint64_t` + `main`, 9 000 lignes de calculs 64 bits enchaînés, md5 `51416059de933686aefd36aaa9689701`) |
| Commande | `gcc -O2 -o gros2 gros.c` (GCC 13.3.0, Ubuntu 24.04, x86_64 émulé/ARM64 hôte) |
| Temps (3 runs) | **0,51 s / 0,52 s / 0,53 s** |
| Pic RSS (3 runs) | **49 904 / 49 716 / 49 620 Kio** (≈ 48,7 Mio) |
| Sortie identique | `./gros` et `./gros2` impriment `14795795376177849853` |
| Référence minuscule | `moyen.c` (30 lignes) : 0,01 s, 15 872 Kio |

Lecture honnête : GCC compile 10 000 lignes de C à **≈ 19 000 lignes/s** pour
48 Mio de RSS. Pour un moteur de la taille de Rose (~37 min pour son propre code),
le rapport est de plusieurs ordres de grandeur — mais ce n'est PAS une
auto-compilation de GCC, seulement un point de comparaison local de débit.

### 1.3 CPython — **non mesuré ici**

Aucune source CPython n'est présente sur cette machine (`ls /usr/src` = en-têtes
noyau et `python3.12` sans `.c` ; `find / -maxdepth 6 -name 'python.c'` vide).
Le paquet source n'a **pas** été téléchargé (règle RAM). Voir section 2 pour la
ligne CPython : **non trouvé**.

## 2. Chiffres sourcés des autres langages

Chaque ligne = ce que la source PUBLIE. Les colonnes vides sont volontairement
écrites « non publié ».

| Langage / projet | Version | Temps | Pic RAM | Machine | Date | URL exacte |
|---|---|---:|---:|---|---|---|
| **Rust** (rustc, bootstrap stage1+stage2 + LLVM + cargo) | 1.81 | **3 h 30 (12 563 s)** | non publié | DragonFly BSD, machine non détaillée par la source | 01/02/2026 (article) | https://www.ntecs.de/blog/2026-02-01-bootstrapping-rust-considered-harmful/ |
| **Rust** (recommandation officielle) | rustc-dev-guide | « plus d'une demi-heure » sur portable correct ; **8 Go+ RAM, 2+ cœurs** ; si > 45 min–1 h, « vous swapvez » | 8 Go+ (recommandé) | portable « modérément puissant » | page courante (lue 06/12/2026) | https://rustc-dev-guide.rust-lang.org/building/prerequisites.html |
| **Go** (`make.bash`, toolchain1→3 + stdlib) | Go 1.26.10 source, bootstrap Go 1.27.3 | **≈ 40 s** par build | non publié | darwin/arm64 (Mac Apple Silicon) | « Go: Under the Hood », ch. 3.3 (lue 06/12/2026) | https://golang.design/under-the-hood/en/part1overview/ch03life/bootstrap/ |
| **Go** (`make.bash`, arrêté à « Building Go toolchain3 ») | Go (2021) | **41 s** (1,82 M lignes → 44 k lignes/s) | non publié | Ryzen 2400G, `-j1` | avril–mai 2021 | https://wiki.alopex.li/LanguageCompilationSpeed |
| **OCaml** (`./configure && make && make install`) | OCaml 5.x | **197 s (3 min 17)** | non publié | même machine que la ligne Rust ci-dessus | 01/02/2026 | https://www.ntecs.de/blog/2026-02-01-bootstrapping-rust-considered-harmful/ |
| **GCC** (`make bootstrap`, 3 stages, C+C++) | GCC 7.3.0 | **7 h 53 min 30 s** (user 25 h 29 min) | non publié (MemTotal 973 924 kB ≈ 950 Mio) | Raspberry Pi 3, aarch64 Cortex-A53 | 18/03/2018 | https://gcc.gnu.org/pipermail/gcc/2018-March/225724.html |
| **GCC** (`make bootstrap`) | GCC 15.2.0 → 16 (2025-12-14) | **319 min** (15.2.0) → **375 min** (16) | non publié | rx2800 i2, 1× Itanium 2 9320 (4 cœurs / 8 threads), tout en `/dev/shm` | janvier 2026 | https://gcc.gnu.org/pipermail/gcc/2026-January/247303.html |
| **GCC** (bootstrap + tests) | buildbot RISC-V | bootstrap `make -j64` **≈ 2,5 h** puis `make -j64 check` **≈ 1,5 h** (total 4–5 h) ; régression 2024 : bootstrap ≈ 7,5 h | non publié | « pioneer box » 64 cœurs / 128 Go RAM | décembre 2024 | https://gcc.gnu.org/pipermail/gcc-bugs/2024-December/892665.html |
| **GCC** (`make -j2n profiledbootstrap`) | GCC (2018) | **≈ 15 min** sur c5.18xlarge ; **4 h+** sur m5.large | non publié | 72 vCPU / 144 Go vs 2 vCPU / 8 Go | 29/03/2018 | https://infinitecoder.github.io/posts/2018-03-29-building-gcc-docker-image/ |
| **Clang/LLVM** (Debug, LLVM+clang+lld, X86;ARM) | LLVM 2024 | 8 min 30 s (M2 Pro) / 11 min 56 s (14900KF) / 8 min 12 s (Xeon 5320) ; avec clang 18.1.3 : 6 min 33 s, **< 70 Go** ; avec lld+clang : 5 min 54 s, **< 20 Go** (pic au link) | **jusqu'à 130 Go** avec le 14900KF (128 Go de swap nécessaire) | M2 Pro 16 Go / 14900KF 64 Go / Xeon 5320 512 Go | 27/06/2024 | https://discourse.llvm.org/t/build-speed-on-different-platforms/79846 |
| **Clang/LLVM** (estimations d'un livre) | — | Ninja ~15 min / Make ~25 min (`RelWithDebInfo`, 16 cœurs) ; ~8 min Release sur 16 cœurs NVMe | 8–12 Go (Release) ; link `libclang-cpp.so` debug 12–16 Go **par job** | 16 cœurs, NVMe | livre LLVM-MLIR (estimations déclarées « rough ») | https://github.com/zhikunhuo/LLVM-MLIR-Book/blob/main/chapters/part-01-foundations/ch02-building-llvm-from-source.md |
| **Zig** (compilateur lui-même, backend x86_64 auto-hébergé, hors link LLVM) | master 2025 | **≤ 10 s** (13,8 s → 10,0 s, −27 % sur un bench de 32 runs) ; « 75 s → 20 s » avec le backend LLVM | non publié | machine de Andrew Kelley (non détaillée) | 14/06/2025 | https://ziglang.org/devlog/2025/ |
| **Zig** (compilateur, x86 backend par défaut en Debug) | 0.15.x | « quelques secondes plutôt que 1–2 minutes » (vs LLVM) | non publié | non publié | notes 0.15.1 (lues 06/12/2026) | https://ziglang.org/download/0.15.1/release-notes.html |
| **Nim** (`./koch boot -d:release`) | Nim (forum, 2022) | **21,60 s** (et 22,04 s avec ccache) ; `build_all.sh` : 1 min 37 s ; second build 28,67 s | **616 468 Kio ≈ 602 Mio** (`/usr/bin/time -f '%M'`) | non détaillée par le message | fil du forum (lue 06/12/2026) | https://forum.nim-lang.org/t/9759 |
| **Crystal** (`time make release=1`, compilateur complet) | master 2b0b50602 | **4 min 31,8 s** | non publié | AMD Ryzen 7 7840HS, 63 Go RAM, Arch, LLVM 17.0.6 | 13/03/2024 | https://forum.crystal-lang.org/t/cpu-compile-speed-benchmarks/6690 |
| **Crystal** (`time make`, debug) | 0.34–0.x | 30,7 s / 34,5 s / 33,6 s ; une fois 3 min 38 s (cache froid) ; `make crystal release=1` : 6 min 09 s | non publié | i5 3,2 GHz / i7-8700 (WSL) | fil du forum (lue 06/12/2026) | https://forum.crystal-lang.org/t/share-your-compile-times/1898 |
| **Free Pascal** (`make all`, compilateur + RTL + IDE) | snapshot SVN | « ~3 min sur XP 2000+, 10–15 min sur 500 MHz » | « au moins 32 Mio (64 mieux) » pour rester < 30 min | 200 MHz, 100 Mio disque | doc buildfaq (lue 06/12/2026) | https://github.com/fpc/fpcdocumentation/blob/main/buildfaq/buildfaq.tex (extrait : https://context7.com/fpc/fpcdocumentation) |
| **Free Pascal** (`make rtl` seulement) | 3.2.0 | **3,70 s** (99 264 lignes Pascal) | non publié | Ryzen 2400G, `-j1` | avril–mai 2021 | https://wiki.alopex.li/LanguageCompilationSpeed |
| **CPython** (configure + make) | — | **non trouvé** | **non trouvé** | — | — | aucune source avec temps/pic RSS chiffrés n'a été trouvée ; la doc officielle (https://devguide.python.org/contrib/workflows/get-source/) ne donne que `make -s -j $(nproc)` sans durée |
| **Chez Scheme**, **V**, **tcc**, **chibicc** | — | **non trouvé** dans cette recherche (les chiffres de la version précédente de ce doc n'avaient pas d'URL) | non trouvé | — | — | — |

Notes de lecture :

- **Rust** : les 3 h 30 incluent la compilation de **LLVM**, de `cargo` et d'autres
  outils, et Rust est compilé au moins deux fois (stage1 avec le binaire 1.80, puis
  stage2 avec stage1). La source dit aussi que la *même* machine compile OCaml en
  197 s — c'est un couple de mesures **sur une même machine**, donc le plus
  comparable de cette table.
- **GCC 7.3.0 sur Raspberry Pi 3** : 7 h 53 pour un SoC de 2018 à 1,2 GHz et 4
  cœurs Cortex-A53 : utile pour montrer que le temps GCC dépend surtout de la
  machine (le même GCC 13.x, sur un 14900KF, prendrait des minutes).
- **LLVM** : le pic RAM publié (130 Go sur 14900KF) est le chiffre le plus élevé
  de cette table ; il dépend du parallélisme des linkers
  (`LLVM_PARALLEL_LINK_JOBS`), pas seulement du code.
- **Zig** : les 10 s concernent le compilateur Zig compilé par **Zig lui-même**
  avec son backend x86_64 ; la première construction depuis les sources dépend de
  CMake + un compilateur C/C++ hôte (pas de temps chiffré publié dans la source
  consultée). Le « 75 s → 20 s » vient du même devlog.
- **Nim** : le 616 468 Kio est un vrai pic RSS (option `%M` de `time`), pas une
  impression.
- **Crystal** : 4 min 31 en `release=1`, ~30–60 s en debug sur des machines
  différentes ; ce n'est PAS la même mesure selon la ligne.

## 3. Positionnement honnête de Rose

| Classe | Temps | RAM | Langages (chiffres sourcés) |
|---|---|---|---|
| **Éclair** | < 1 min | ≤ 1 Go | Zig (≤ 10 s, backend propre), Go (~40 s), Nim (21,6 s / 602 Mio), FPC (~3–15 min sur vieux PC), Crystal debug (~30–60 s) |
| **Intermédiaire** | quelques min à ~1 h | 1–8 Go | OCaml (197 s), Clang/LLVM (6–12 min mais 20–70 Go), Crystal release (4 min 31) |
| **Lourd** | heures | ≥ 8 Go (ou swap) | GCC bootstrap (2,5 h → 8 h selon machine), Rust stage2 + LLVM (3 h 30) |
| **Rose 0.1.98 (C0)** | **37 min 13 s** | **3,63 GiB** | mesuré ici — classe « intermédiaire », côté lent |

Rose se situe **dans la classe intermédiaire**, au-dessus d'OCaml (3 min) et de
Clang en temps (6–12 min), mais **nettement sous** GCC et Rust (heures). En RAM,
Rose (3,6 GiB) est plus gourmand qu'OCaml/Nim/Crystal (≤ 1 Go), et bien plus
sobre que Clang/LLVM (20–70 Go) et Rust (recommandation 8 Go+).

Ce que cela ne dit PAS : Rose ne se compare pas à Zig (10 s) sur le même axe,
parce que Zig s'appuie sur des années de travail sur son backend x86_64 et sur
une compilation incrémentale ; et les 37 min de Rose incluent la lecture du
**moteur complet** (~1 Mo de Rose), pas un petit projet.

## 4. Pourquoi Rose n'est pas encore « éclair »

Le goulot mesuré (`COMPILATION_GOULOTS.md`) est **l'indexation de liste en
O(i)** : sous C0, `$list[i]`, `$s[i]` et `sous_chaine($s,$j,$j+1)` coûtent
O(j), ce qui rend les passes du front-end quadratiques. Les optimisations
`chunked-scan` (lecture par blocs) et `$topb→$topg` (mutation en place)
ont réduit le temps de ~16 % sans changer la complexité.

**Atteindre la classe « éclair » exige un changement de REPRÉSENTATION des
listes/chaînes** (accès O(1)), pas une micro-optimisation : c'est un
chantier de plusieurs jours sur le moteur `compilateur/moteur_complet.rose`,
à mener avec revalidation complète (parité 127/13/2, RIR identiques). Ce
n'est PAS fait ici : on le documente comme le seul vrai levier restant.

## 5. Ce que « éclair » voudrait dire, chiffré

Cible honnête, si l'on veut rejoindre V/Nim : **≤ 3 min et ≤ 1 GiB**. Cela
suppose un accès O(1) aux listes ET une réduction de ~10× du travail par
passe. Tant que la représentation reste O(i), aucun réglage ne peut y
arriver ; c'est pour cela qu'on ne promet pas de chiffre « éclair » ici.

## 6. Limites de ce document

1. **Pas de pic RSS pour la plupart des sources.** La plupart des rapports
   publics utilisent `time` du shell (temps seulement) ou donnent une
   recommandation (« 8 Go+ ») au lieu d'un pic mesuré. Seuls Nim (616 468 Kio),
   Rust (8 Go recommandés) et LLVM (130 Go / 20–70 Go) donnent une vraie
   indication de RAM. Les autres lignes sont marquées « non publié ».
2. **Machines différentes** : Ryzen 2400G, M2 Pro, 14900KF, Raspberry Pi 3,
   Itanium rx2800, DragonFly BSD. Aucun de ces chiffres ne vient de cette
   machine (GX10, Cortex-X925) — sauf les sections 1.1 et 1.2.
3. **Ce qui a été cherché sans résultat** : CPython (temps + RSS), Chez
   Scheme, V, tcc, chibicc (temps sourcé). Aucune valeur n'a été inventée
   pour les remplir.
4. **GCC n'a pas été auto-compilé ici** (ni Rust) : ce serait des heures de
   build et plusieurs Go, hors budget RAM de la machine. La section 1.2 est un
   point de comparaison de débit, pas une auto-compilation.

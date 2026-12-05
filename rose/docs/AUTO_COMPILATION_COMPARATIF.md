# Auto-compilation : combien de temps et de RAM pour qu'un langage se compile lui-même ?

**Constat daté : 05/12/2026.** Question posée : « d'autres langages mettent
combien de temps et combien de RAM pour s'auto-compiler complètement ? »
Ce document rassemble des chiffres **publiés** (recherche) et les compare au
temps **mesuré ici** pour Rose 0.1.98. Les chiffres des autres langages sont
des ordres de grandeur cités (source en note), PAS des mesures prises sur
cette machine ; ils servent d'échelle, pas de verdict.

## 1. Rose 0.1.98 — mesure réelle sur cette machine

| Étape | Temps | Pic RAM |
|---|---:|---:|
| Front-end + vérification (C0, moteur complet) | ~22 min | ~3,2 GiB |
| Émission ELF (C0) | ~14 min | ~3,8 GiB |
| **Total recompilation complète** | **36 min 37 s** | **3,78 GiB** |
| `rir` sur 2 000 / 4 000 / 8 000 lignes (après opt.) | 0,97 / 4,09 / 19,1 s | — |

Machine : ASUS GX10 (ARM64, mémoire unifiée 121 Go). Mesures prises avec
`taskset`/`/usr/bin/time`, `earlyoom` actif. Après les optimisations
`chunked-scan` + `$topb→$topg`, le front-end est passé de 90 min à 36:37.

## 2. Ordres de grandeur des autres langages (citée, pas mesurée ici)

| Langage | Auto-compilation complète | RAM | Remarque |
|---|---:|---:|---|
| **Rust** (rustc, bootstrap) | 43 min – 3 h 30 | ≥ 8 – 20 Go | `x.py build` de la toolchain complète |
| **Go** (gc, bootstrap) | 41 s – 5 min | quelques Go | `make.bash` rapide, tout en Go depuis 1.5 |
| **OCaml** (ocamlopt) | ~197 s | ~1 Go | self-host mature |
| **GHC** (stage2) | ~16 min | plusieurs Go | Haskell, compilation lente par nature |
| **Zig** (zig build) | ~10 min | ~6 Go | `zig build` de la libstd + compilateur |
| **Nim** | ~21,6 s | ~0,6 Go | compilateur Nim → C → cc |
| **Crystal** | 30 – 50 s | ~1 Go | LLVM en aval |
| **V** | 0,5 – 2,1 s | < 100 Mo | tcc-like, très rapide |
| **tcc** | ~0,5 s | < 50 Mo | C minuscule |
| **chibicc** | ~1,66 s | < 100 Mo | compilateur C pédagogique |
| **Chez Scheme** | ~1 min | ~1 Go | bootstrapping |
| **Rose 0.1.98** | **36 min** | **3,8 GiB** | mesuré ici |

Sources (ordres de grandeur, à re-vérifier si l'on en fait un argument) :
rapports publics de build des toolchains respectives, discussions de
bootstrapping (Go 1.5, Zig stage3, GHC stage2), et la référence Python
`docs/DMG_PKG_PURE_ROSE.md` pour la partie format (sans rapport avec ce
tableau, citée pour transparence des sources).

## 3. Où Rose se situe

- **Rapide (éclair, < quelques minutes, ≤ 1 Go)** : V, tcc, chibicc, Nim,
  Crystal, Chez. Rose n'est PAS dans cette classe.
- **Intermédiaire (minutes à dizaines de minutes, quelques Go)** : OCaml,
  GHC (quick), Zig. **Rose (36 min / 3,8 GiB) est dans cette classe**, côté
  lent (GHC stage2 ≈ 16 min, Zig ≈ 10 min ; Rose ≈ 36 min).
- **Lent (dizaines de minutes à heures, ≥ 8 Go)** : Rust bootstrap.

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

# Mesures 0.1.98 — constat du 01/12/2026

Binaire mesuré : `/tmp/opencode/w98/rose-98-new.elf` (ELF64 aarch64, 3 763 500 o),
produit par `/tmp/opencode/v25cmd1_build/C0_new.elf` (md5 `c2ffa60d…`) depuis
`compilateur/moteur_complet.rose` (md5 `94518b6b073827ed9162cb04865af028`), `rc=0`.
Toutes les commandes avec `ROSE_SANS_JIT=1`.

## 1. Version et démarrage (7 séries, médiane)

| Commande | Médiane | Min | Max |
|---|---:|---:|---:|
| `rose --version` | **0,6 ms** | 0,4 | 0,8 |
| exécution d'un petit programme | **1,1 ms** | 0,6 | 1,4 |
| `rose verif` (petit fichier) | **0,8 ms** | 0,6 | 0,9 |
| `rose rir` (petit fichier) | **0,8 ms** | 0,5 | 0,9 |

`--version`, `version` et `info` affichent bien **0.1.98**.

## 2. Fichiers de taille moyenne (7 séries)

| Charge | Médiane | Min | Max |
|---|---:|---:|---:|
| `verif compilateur/noyau_wasm.rose` (25 Ko) | **926,2 ms** | 913,1 | 966,8 |
| `verif compilateur/repl_rose.rose` (29 Ko) | **1 182,9 ms** | 1 174,8 | 1 215,1 |
| `tests_formel` (formel.rose + tests_formel.rose) | **2 598,4 ms** | 2 592,5 | 2 614,1 |

Le banc formel rend `TOTAL 36/36` (rc=0). La réversibilité
(`moteur.elf reversible briques/reversible/journal_noimport.rose`) rend
`RÉVERSIBLE modes=1 versions=5` rc=0 ; le refus horloge rend un message explicite.

## 3. Loi de complexité de `verif` — le vrai goulot

`verif` sur des préfixes de `compilateur/cli_rose.rose` (3 séries, médiane) :

| Taille | Médiane | Min | Max |
|---:|---:|---:|---:|
| 5 000 o | 37 ms | 37 | 54 |
| 20 000 o | 475 ms | 474 | 475 |
| 50 000 o | 3 172 ms | 3 171 | 3 175 |
| 100 000 o | 14 271 ms | 14 248 | 14 352 |
| 200 000 o | 57 151 ms | 57 055 | 57 225 |
| 400 000 o | 216 125 ms | 215 923 | 216 763 |

Facteur ≈ 4 par doublement de taille → **complexité quadratique** (O(n²)) sur la
lecture/vérification. Extrapolation (non mesurée) : 611 Ko ≈ 8 min, 985 Ko
(`moteur_complet.rose`) ≈ 20 min et ~4,5 Gio de RSS.

Mesures réelles sur les gros fichiers :
- `verif compilateur/cli_rose.rose` (611 019 o) : tué par SIGTERM à **560 s**
  avec **RSS 4 727 984 Ko (~4,5 Gio)** — cause exacte non établie (dmesg
  inaccessible) ;
- `verif compilateur/moteur_complet.rose` (985 210 o) : `rc=124` au timeout 600 s.

## 4. RIR du moteur complet — lent mais aboutit

- Binaire 0.1.98 seul, `rir compilateur/moteur_complet.rose` : `rc=124` au
  timeout 900 s (RSS 23 Mo, 100 % CPU) — donc **> 15 min**.
- Via la chaîne de build (`/tmp/opencode/w98-win/moteur.elf rir …`, moteur
  auto-hébergé) : **RIR COMPLET obtenu, 1 579 980 octets**, source
  `94518b6b…`. Le RIR du binaire de référence 0.1.93 sur la même source fait
  1 579 903 o (écart 77 o, différences de forme déjà documentées).

Conclusion : le RIR prend ~25-35 min mais **n'échoue pas**. Le vérificateur, lui,
est quadratique et consommateur de mémoire.

## 5. Ce qui n'est PAS mesuré ici

- JIT Cranelift : absent du moteur composé C0 (interpréteur RIR). Les chiffres
  JIT de `BENCH.md` (fib(35) 210 ms vs 11 899 ms sans JIT) restent des
  **constats datés du 30/11**, pas des mesures 0.1.98.
- AOT/ORC/LLVM, `link`, `llvm`, `transpile js/py/c`, `console/repl`, `rvm` :
  non couverts par le composé C0 (documenté dans `build-sans-cargo.sh`).
- Émission WASM via le composé C0 : inutilisable (RSS 12,7 Gio, garde-fou) ;
  le WASM 0.1.98 livré (`c6a6f9e0…`) a été produit par `emetteur_wasm.rose`
  exécuté par le binaire de référence.
- PE Windows 0.1.98 : en cours d'émission au moment de ce constat.

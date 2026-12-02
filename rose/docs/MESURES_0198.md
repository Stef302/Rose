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

## Addendum bootstrap C0 — 02/12/2026

Le C0 source→ELF temporaire perdu au reboot a été reconstruit en deux étapes
sous cgroup :

1. Le binaire de référence 0.1.93 a généré le RIR de
   `compilateur/rose_natif.rose` : **925 198 o**, SHA-256
   `871e8b0efa73cb1c695d850fcd8ce64ca8b0d1eda0ba5b1a9769bc8629c7db50`,
   rc=0, **0,06 s**, RSS **24 100 Ko**, `MemoryMax=1G`, `CPUQuota=50%`.
2. Le même binaire a exécuté `emetteur_elf.rose` sur ce RIR et produit
   `C0-0198-rir-to-elf.elf` : ELF64 AArch64, **2 191 192 o**, SHA-256
   `b4ff6199a7a13c51033136c4ec3844101ea052b7d544c21a6221499ba72f3ffe`,
   rc=0, wall **48,73 s**, RSS **586 152 Ko**, swap 0,
   `MemoryMax=2G`, `CPUQuota=50%`.
3. Smoke `>> 7` compilé par ce C0 : ELF AArch64 **10 120 o**, exécution
   `stdout=7`, rc=0, RSS max **3 356 Ko**, sous `MemoryMax=1G`, `CPUQuota=25%`.
   Un témoin séparé `afficher("C0 0198 OK")` a donné un ELF valide mais n'a
   pas affiché de texte ; il n'est pas compté comme réussite fonctionnelle.

Ce bootstrap est **partiel** : le frontend RIR provient du binaire de référence
et l'émetteur Rose a été exécuté par cette référence. Le C0 émis est autonome
pour la compilation source→ELF, mais la propriété C1=C2 n'a pas encore été
rejouée avec ce C0.

### Compilation du moteur complet par le C0 reconstruit

Quatre essais plafonnés du moteur complet ont timeout sans sortie (stderr vide) :

| CPUQuota | Timeout mur | CPU effectif mesuré | RSS maximal | ELF sorti | Verdict |
|---:|---:|---:|---:|---:|---|
| 25 % | 90 min | 1 349,59 s | 245 088 Ko | 0 o | rc=124 |
| 50 % | 90 min | 2 118,27 s | 1 146 848 Ko | 0 o | rc=124 |
| 75 % | 90 min | 2 111,88 s | 1 720 652 Ko | 0 o | rc=124 |
| 100 % | 60 min | non consigné dans le rapport terminal | 2 032 204 Ko | 0 o | rc=124 |

Ces chiffres indiquent un coût CPU/temps important ; ils ne prouvent pas à eux
seuls une complexité précise ni une cause algorithmique unique. Aucun essai n'a
atteint le plafond dur de 2 Gio.

Pour avancer Windows sans refaire le moteur, la précompilation séquentielle des
quatre petits ELF a réussi en réutilisant le moteur 0.1.98 déjà validé : rc=0,
2 min 22 s, RSS 226 048 Ko, MemoryMax=2G, CPUQuota=25%. Les quatre ELF sont
valides AArch64 ; leurs tailles et md5 figurent dans `rose/docs/WINDOWS_0198.md`.

RIR du moteur via cet ELF 0.1.98 :
- MemoryHigh=768M, MemoryMax=1G, CPUQuota=50%, timeout 60 min → `rc=124`, RIR
  0 o, stderr 0 o, RSS max 893 660 Ko, CPU 1 266,70 s ;
- MemoryHigh=950M, MemoryMax=1G, CPUQuota=75%, timeout 75 min → SIGTERM
  `rc=143` après 28:59, sortie vide ; le kernel confirme un OOM **dans le
  cgroup**, RSS anonyme 1 045 760 Ko ;
- troisième essai MemoryHigh=1536M, MemoryMax=2G, CPUQuota=50%, timeout 90 min :
  `rc=124`, RIR 0 o, stderr 0 o, RSS max 1 794 620 Ko, 1 269,27 s CPU, 23 % CPU réel.

RIR du même moteur par le binaire de référence 0.1.93 : rc=0, wall 0,07 s, RSS
36 896 Ko, 1 579 903 o, SHA-256
`9707c94d43fe200750585388e5387e2282c378e447d571f205202e1ce4fea99c`.

PE C0 depuis ce RIR hôte : timeout 80 min, rc=124, sortie 0 o, RSS max
1 669 248 Ko, 672,84 s CPU (14 % CPU réel). Voie rejetée dans cet état.

Quatrième essai RIR par l’ELF 0.1.98 : un cœur entier, MemoryHigh=1800M,
MemoryMax=2G, swap interdit, nice=5, timeout 60 min → rc=124, RIR 0 o,
stderr 0 o, RSS max 2 090 316 Ko, 1 262,18 s CPU, 35 % CPU réel.

Bilan : aucun des essais RIR par le moteur auto-hébergé ne produit de RIR
complet. Le RIR par le binaire de référence est disponible mais le PE C0
échoue à en produire un binaire valide. La chaîne Windows 0.1.98 reste
bloquée sur la génération RIR/PE ; les artefacts non-Windows sont validés.

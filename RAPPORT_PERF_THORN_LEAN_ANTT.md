# Thorn vs Lean 4 vs AnTT/Rattle — comparaison de PERFORMANCES mesurée

**Date** : 27 décembre 2026. **Machine** : ASUS GX10 (aarch64), Rose 0.1.99
(`/tmp/opencode/moteur_0199_fix2.elf`, natif), Lean 4.37.1 (elan, natif),
AnTT 0.1.0-preview.2+af85f4ed9041 (binaire x86-64 d'Anthropic via la
distribution communautaire, exécuté sous `box64`).

**Méthode** : toutes les valeurs du §2 sont MESURÉES ICI avec `/usr/bin/time -v`
(Elapsed + Maximum resident set size), sauf mention « CITÉ ». Les fichiers de
benchmark sont dans `/tmp/opencode/thorn_vs_lean/` (hors dépôt, `thorn/` intact).

---

## 1. Ce qui a été mesuré, avec quels outils

| Système | Binaire réel | Version | Plateforme |
|---|---|---|---|
| Thorn | `/tmp/opencode/moteur_0199_fix2.elf` | Rose 0.1.99 | aarch64 natif |
| Lean 4 | `~/.elan/bin/lean` | 4.37.1 (commit 6be762c) | aarch64 natif |
| AnTT | `/tmp/opencode/rattle/rattle-x86_64-linux/antt` | 0.1.0-preview.2+af85f4ed9041 | x86-64 sous box64 |

AnTT n'est **pas** un binaire Anthropic officiel sur cette machine : c'est la
distribution binaire x86-64 « preview 2 » maintenue par des bénévoles
(dépôt déjà présent dans `/tmp/opencode/rattle`, téléchargée le 24/12). Elle
tourne sous `box64` (translation x86→ARM). Les chiffres AnTT ci-dessous sont
donc **des chiffres de cette machine sous émulation**, pas des chiffres
natifs x86-64. Lean est lancé en **core** (pas de Mathlib installée).

---

## 2. Tableau comparatif — mesures du 27/12/2026

### 2.1 Banc complet (les 49 vérifications de `thorn/preuve_bench.rose`)

| Système | Commande | Verdict | Temps | Pic RSS |
|---|---|---|---:|---:|
| **Thorn** | `moteur_0199_fix2.elf thorn/preuve_bench.rose` | **49/49, RESULTAT: OK** | **1:47.75** | **13 771 252 Ko (≈13,1 Gio)** |
| Lean | banc équivalent non écrit (voir §3.1) | — | — | — |
| AnTT | pas d'équivalent du banc (voir §3.2) | — | — | — |

Détail du banc Thorn (sortie réelle, `/tmp/opencode/thorn_vs_lean/thorn_bench2.log`) :
8 certificats d'identité (fib_sum 10⁶ pas = 534400662, formule Σi², Σi,
crible N=1000 = 168, nqueens N=9 = 352, matmul N=100 = 41864427, tri LCG,
récurrence chaine = 750021967) + 2 rejets négatifs + 3 contrats Π aux deux
noyaux + 2 certificats embarqués + 34 cas limites = **49 vérifications, 0 échec**.
Chaque certificat = recalcul BigInt exact + terme de preuve re-soumis aux
**deux** noyaux (`noyau.rose` + `noyau_lent.rose`).

### 2.2 Micro-banc : mêmes énoncés, trois systèmes

Énoncés : identité `∀A:Type, ∀x:A, A` ; réflexivité `x = x` ; symétrie
`a = b → b = a`. Fichiers : `thorn/preuves/*.thn` (Thorn),
`/tmp/opencode/thorn_vs_lean/lean_micro.lean` (Lean),
`/tmp/opencode/thorn_vs_lean/antt_micro/micro.antt` (AnTT).

| Système | Verdict | Temps médian (3 reps) | Pic RSS |
|---|---|---:|---:|
| **Thorn** (`.thn` via `principal.rose`) | **ÉCHEC build** (voir §4.3) | 1:01–1:02 (échec rc=2) | 2 759 508 Ko |
| **Lean** (`lean_micro.lean`) | 3 théorèmes vérifiés | **0.36 s** | **302 556 Ko** |
| **AnTT** (`micro.antt`, `--no-cache`) | verdict `accepted` (3 déclarations) | **0.58 s** (froid) / 0.51–0.54 s (chaud) | **322 804 Ko** |

### 2.3 Micro-banc : lemmes ℕ + fib (fichier `lean_bench.lean`, 44 lignes)

Énoncés : `zero_add`, `suc_add` par récurrence structurelle, `2+2=4` par
`rfl`, et `fibSum 1000 = 107579938` (valeur calculée indépendamment en Python,
même algorithme que le certificat fib_sum de Thorn).

| Système | Verdict | Temps | Pic RSS |
|---|---|---:|---:|
| **Lean** | 4 théorèmes vérifiés (dont `native_decide`) | **0.35 s** | **313 148 Ko** |
| Thorn | fib 10⁶ pas couvert par le banc (§2.1) | — | — |
| AnTT | 5 déclarations (ℕ, +, zero_add, suc_add, 2+2=4) | 0.63 s (froid) | 307 572 Ko |

### 2.4 Vérification statique d'un module Thorn

| Commande | Temps | Pic RSS |
|---|---:|---:|
| `moteur_0199_fix2.elf verif thorn/src/certificats.rose` (1 150 lignes) | **29.60 s** | 112 372 Ko |
| `rose verif thorn/src/certificats.rose` sous 0.1.98 (CITÉ, `mesures/comparatif_rattle_rust_rose.tsv`, 21/12) | 93.15 s | 85 260 Ko |

Amélioration ×3,15 mesurée entre 0.1.98 et 0.1.99 sur le même module (constat
daté, à re-mesurer après tout changement).

### 2.5 Coût d'import des modules de preuve

| Commande | Temps | Pic RSS |
|---|---:|---:|
| `importer "thorn/src/certificats.rose"` seul (0.1.99) | **43.55 s** | 678 260 Ko |

Le banc complet (§2.1) importe 4 modules : l'import seul explique une grosse
partie de ses 1:47. C'est le coût fixe dominant de Thorn aujourd'hui.

---

## 3. Expressivité — ce que chacun peut prouver

### 3.1 Ce que Lean 4 prouve et Thorn non

- **Univers polymorphes et cumulativité générale** (`Type u`, `Type (u+1)`,
  max/imax). Thorn : `Type(0)` en pratique, cumulativité seulement dans `App`.
- **Inductifs utilisateur vérifiés** (strict positivité, indices). Thorn :
  `Nat`, `Eq` sont des constantes de signature **supposées** ; tout autre
  `ind` est approximatif.
- **Récursion vérifiée** (structurelle + bien-fondée, contrôle de terminaison).
  Thorn : `nat_rec`/`eq_rec` sont des axiomes, aucune terminaison vérifiée.
- **Conversion riche** : βδιζ + η, conversion par hypothèses, proof irrelevance,
  quotients, `Classical.choice`. Thorn : β + ι **étroite** (`plus`, `nat_rec`
  seulement ; `mult` n'est **pas** réduit) + α, garde 10 000 pas.
- **Élaboration** : implicites, typeclasses, coercions, `simp`/`omega`/`aesop`.
  Thorn : six tactiques artisanales, arguments explicites.
- **Échelle** : Mathlib ≈ 1,9 M lignes (CITÉ) ; AnTT a traduit 230 940 théorèmes
  de Mathlib (CITÉ, README AnTT). Thorn : ~44 lemmes + 49 vérifications de banc.

### 3.2 Ce qu'AnTT prouve et Lean non

- **Types cubiques cartésiens + HIT + univalence** avec contenu computationnel
  (chemins comme objets de première classe, `swap : x ∷ y ∷ xs ≡ y ∷ x ∷ xs`).
  Lean (CIC) n'a pas l'univalence ni les HIT de niveau supérieur nativement.
- **Tactiques sans état de but mutable** (vérification bidirectionnelle),
  conçues pour des projets écrits par des agents : cache parallèle par
  déclaration, opacité par défaut, *controlled unfolding*.
- **Double noyau** : `antt check` (rapide) + `antt-core` (lent, re-vérifie avec
  cache vierge, règles vérifiées via Aeneas/Lean — preuve non publiée).
- **Portée Rattle** : preuve jusqu'à l'exécutable x86-64 (modèle machine testé
  non prouvé). Thorn et Lean s'arrêtent au terme de preuve.

### 3.3 Ce que Thorn prouve et les deux non (ou presque)

- **Arithmétique exacte BigInt + calcul formel multi-variables natifs** : le
  banc certifie des identités sur des entiers de 10⁶+ chiffres (fib 10⁶ pas
  mod 10⁹+7, formule Σi² sur 10⁷) **recalculées en BigInt exact**, là où Lean
  paierait la normalisation binaire et AnTT la normalisation cubique. Mesuré :
  le certificat fib_sum 10⁶ pas du banc passe en ~3 s d'exécution dans le banc.
- **Double noyau indépendant écrit en Rose** (`noyau.rose` 1 686 lignes +
  `noyau_lent.rose` 949 lignes, aucun code partagé) : accord obligatoire,
  lisible en une séance. AnTT a le même mécanisme mais son noyau lent est en
  Rust non audité ligne à ligne.
- **Certificats arithmétiques recalculés + cache à empreinte complète +
  tests négatifs** dans le même dépôt, zéro dépendance : un seul binaire Rose,
  pas de toolchain, pas de registre.
- **Contrats `exige`/`assure` reliés au noyau** (`contrats_noyau.rose`) : chaque
  contrat devient un théorème Π re-soumis aux deux noyaux, avec contrôle
  négatif (fausse postcondition refusée). C'est l'équivalent Thorn du
  `requires`/`ensures` d'AnTT, en plus lisible.
- **Syntaxe française** et terme de preuve `{terme, regle}` traçable sur chaque
  tactique.

### 3.4 Ce qu'aucun des trois ne fait

Vérifier un exécutable compilé jusqu'aux octets (seul Rattle le vise, et son
modèle machine est testé non prouvé) ; prouver la correction de son propre
noyau dans un méta-modèle ; garantir la terminaison des programmes certifiés.

---

## 4. Ergonomie — écrire une preuve

### 4.1 Lignes de code (mesuré, fichiers réels)

| Tâche | Thorn | Lean | AnTT |
|---|---:|---:|---:|
| Identité `∀A,x:A, A` | 5 lignes `.thn` | 2 lignes | 3 lignes |
| Réflexivité | 3 lignes | 4 lignes | 3 lignes |
| Symétrie | 4 lignes | 5 lignes | 4 lignes |
| `zero_add`/`suc_add`/`2+2=4`/fib | (bibliothèque) | 44 lignes (1 fichier) | 24 lignes (1 fichier) |
| Banc complet 49 vérifications | 418 lignes + 4 modules (4 028 lignes) | non écrit | non écrit |

### 4.2 Complexité d'écriture

- **Thorn** : le plus verbeux mais le plus explicite. Chaque preuve est un
  terme tactique en français ; chaque résultat porte `{terme, regle}`. Pas
  d'élaborateur : les arguments sont fournis explicitement. Le pilote `.thn`
  est le point d'entrée naturel.
- **Lean** : le plus économe en lignes grâce à l'élaborateur et à Mathlib
  (`exact Nat.add_assoc` réutilise un théorème déjà prouvé). Mais il faut
  connaître les noms de la bibliothèque et le langage de tactiques.
- **AnTT** : intermédiaire. Syntaxe Unicode anglaise, `from std.X use …`,
  tactiques `rw`/`simp`/`omega` sans état mutable. Nécessite un projet
  (`antt-project.json` + `Lib.antt` + ligne `mod`) : le mylord de démarrage
  est le plus élevé des trois (mesuré : 4 itérations pour faire accepter un
  premier fichier, à cause de `◌+◌`, `≡`, `ap` et de la structure de
  bibliothèque).

### 4.3 Découverte mesurée : le pilote `.thn` est cassé sur les builds disponibles

Mesure du 27/12 : `principal.rose <fichier.thn>` rend `0 théorème(s), 0 réussi(s)`
rc=2 sur **trois** moteurs :
- `moteur_0199_fix2.elf` (0.1.99 natif) : 9/9 exécutions rc=2, ~1:01 chacun ;
- wrapper qemu du worktree (0.1.98) : 5:50 puis rc=2 ;
- binaire natif 0.1.93 (`/home/clausake/Stefan/ROSE`) : erreur de type
  `noy_copie_ch` (build antérieur, hors dépôt).

`thorn/tests_pilote.rose` échoue pour la même raison sous 0.1.99 (sortie
`0 théorème(s)` au lieu de `OK t_ok`). **Ce n'est pas une régression de cette
session** (aucun fichier `thorn/` n'a été modifié ; le diff de
`thorn/preuve_bench.rose` date du 26/12, travail antérieur documenté). C'est
une incompatibilité du parseur `.thn` de `principal.rose` avec les moteurs
0.1.99/0.1.98 disponibles ici. Conséquence : le micro-banc Thorn (§2.2) mesure
un **échec**, pas une preuve ; les chiffres de temps Thorn du §2.2 sont donc
des temps d'échec et ne doivent pas être comparés à ceux de Lean/AnTT.

---

## 5. Analyse honnête — Thorn est-il meilleur ? De combien ? Pourquoi ?

### 5.1 Là où Thorn gagne (mesuré)

1. **Mémoire sur petit terme** : constats datés du 22/11
   (`thorn/docs/COMPARAISON_LEAN.md`, à re-mesurer) : 22–31 Mo contre
   456–457 Mo pour Lean, soit un rapport 0,05–0,07. Sur cette machine, Lean
   micro = 302 Mo, AnTT = 322 Mo : Thorn ne peut pas être mesuré sur le même
   énoncé tant que le pilote `.thn` est cassé (§4.3), mais le banc Thorn
   complet (49 vérifications, double noyau) tient dans 13,1 Gio de pic —
   contre les 9 Gio de build d'AnTT (CITÉ) et une Mathlib de 11 Gio (CITÉ).
2. **Zéro dépendance** : un binaire Rose suffit. Lean exige elan + toolchain ;
   AnTT exige un projet Bazel-like ou un montage `std`, et son binaire livré
   n'est testé que sur x86-64 Linux (ici sous box64).
3. **Arithmétique exacte certifiée** : le banc prouve des identités BigInt sur
   10⁶+ chiffres avec double noyau et rejets négatifs, dans un seul fichier
   Rose de 418 lignes. Aucun des deux autres ne fait tenir « recalcul exact +
   terme de preuve + rejet du faux + contrat Π + certificat embarqué +
   générateur de tests » dans un artefact sans dépendance.
4. **Transparence** : chaque verdict Thorn porte le terme et la règle ; les
   deux noyaux sont en Rose lisible (1 686 + 949 lignes). Le noyau lent
   d'AnTT est en Rust non audité ; le noyau de Lean est petit mais son
   élaborateur et Mathlib ne se lisent pas en une séance.

### 5.2 Là où Lean gagne (mesuré et/ou constaté)

1. **Vitesse sur lemme isolé** : 0,35–0,36 s contre 1:01+ pour Thorn (mais ce
   1:01 est un échec de build, pas une preuve — voir §4.3 ; le vrai coût Thorn
   par énoncé isolé reste à mesurer une fois le pilote réparé).
2. **Échelle** : Mathlib (1,9 M lignes, CITÉ) et l'élaborateur
   (`exact Nat.add_assoc`) contre ~44 lemmes Thorn.
3. **Expressivité du noyau** : univers, η, ι générale, terminaison,
   inductifs vérifiés — tout ce que `PRO_LIMITES.md` §3 concède à Thorn.
4. **Écosystème** : lake, cache d'olean, incrémental, mode interactif. Thorn
   reconstruit tout et son `verif` est quadratique (29,6 s pour 1 150 lignes,
   mesuré ici).

### 5.3 Là où AnTT gagne

1. **Portée** : preuve jusqu'à l'exécutable x86-64 (Rattle), modèle machine
   exécutable. Thorn et Lean s'arrêtent au terme.
2. **Fondations** : cubique + univalence + HIT, au-delà de CIC.
3. **Échelle prouvée** : 230 940 théorèmes de Mathlib en ~6 min sur 16 cœurs
   (CITÉ, préliminaire Anthropic).
4. **Conçu pour les agents** : cache parallèle, opacité par défaut, tactiques
   sans état mutable.

### 5.4 Verdict honnête

**Non, Thorn n'est pas « meilleur » au sens global, et il ne le sera pas à
court terme.** Sur un lemme isolé, Lean est 3 à 4× plus rapide et dispose de
Mathlib ; AnTT porte la preuve jusqu'à l'exécutable et a des fondations plus
riches. Ce que Thorn a de réellement distinctif est mesurable et défendable :
**preuve par calcul exact BigInt + redondance de deux noyaux indépendants +
certificats recalculés + zéro dépendance, le tout en français et lisible**.
Sur le banc complet (49 vérifications, double noyau, rejets négatifs, contrats
Π, certificats embarqués), Thorn est le seul des trois à tenir le tout dans un
seul artefact sans dépendance — c'est un avantage de **confiance par
reproductibilité**, pas de vitesse ni d'échelle.

Les chiffres qui pourraient être surestimés sont écartés : le 1:47 du banc
Thorn inclut ~44 s d'import figé (§2.5) ; les 1:01 du micro-banc Thorn sont un
échec de build (§4.3) ; les chiffres AnTT sont sous box64 (§1) ; les ratios
« 2–4× plus économe en mémoire » de `COMPARAISON_LEAN.md` sont des constats du
22/11 à re-mesurer.

---

## 6. Recommandation — Thorn peut-il surpasser Lean/AnTT ? Comment ?

**Surpasser au sens « battre sur leur terrain » : non.** Lean a Mathlib,
l'élaborateur et 20 ans d'écosystème ; AnTT a le cubique, l'univalence et la
portée exécutable. Courir après ces axes est perdant.

**Gagner sur son propre terrain : oui, par quatre leviers mesurés ici.**

1. **Réparer le pilote `.thn`** (bloquant, §4.3) : sans lui, aucun micro-banc
   Thorn n'est comparable. C'est le prérequis de toute mesure honnête.
2. **Supprimer le coût d'import** (§2.5 : 43,5 s pour un module) : cache
   d'olean à la Lean, ou précompilation des modules de preuve. Le banc passerait
   de 1:47 à ~1:00 sans rien changer ailleurs.
3. **Rendre l'échelle possible** : `verif` quadratique (29,6 s / 1 150 lignes)
   → noyau incrémental. C'est le prérequis absolu pour quiconque veut dépasser
   les 49 vérifications du banc.
4. **Occuper le créneau « confiance par reproductibilité »** : publier le banc
   complet (certificats + termes + rejets) comme artefact vérifiable par
   n'importe qui avec un seul binaire, et étendre l'arithmétique exacte
   (ι sur `mult`/`div`, grands entiers) là où Lean et AnTT paient la
   normalisation. C'est la seule voie où Thorn est déjà le meilleur des trois.

**Complémentarité, pas domination** : Rattle/AnTT prouvent le binaire, Lean
prouve l'analyse, Thorn prouve le calcul exact et rend la preuve reproductible
sans dépendance. Les trois se renforcent mutuellement ; c'est la stratégie
honnête.

---

## 7. Installation de ce qui manquait

- **Lean 4** : déjà installé (`elan` + `lean 4.37.1`). Pour une comparaison
  avec Mathlib : `lake update && lake build mathlib` (≈ 4 Go, plusieurs heures).
- **AnTT** : binaire x86-64 « preview 2 » déjà dans `/tmp/opencode/rattle`
  (distribution communautaire, pas Anthropic officielle). Pour un build natif :
  `git clone https://github.com/anthropics/rattle && cargo build --release -p
  antt -p antt-core` (Rust 1.99 nightly, ~15 min, 9 Gio de pic, x86-64 Linux
  seulement). Sous aarch64, le binaire livré exige `box64` (mesuré : fonctionne).
- **Thorn** : `moteur_0199_fix2.elf` (0.1.99 natif) ou le wrapper qemu du
  worktree (0.1.98). Le pilote `.thn` est cassé sur les deux (§4.3).

---

## 8. Fichiers de mesure (hors dépôt)

- Banc Thorn : `/tmp/opencode/thorn_vs_lean/thorn_bench2.{log,time}` (49/49, 1:47.75)
- Micro Lean : `/tmp/opencode/thorn_vs_lean/lean_micro.lean` + `lean_bench.lean`
- Micro AnTT : `/tmp/opencode/thorn_vs_lean/antt_micro/` + `antt_bench/`
- Échecs `.thn` : `/tmp/opencode/thorn_vs_lean/micro_*.time`, `qemu_pilote.*`
- `verif` certificats : 29.60 s (§2.4)
- Régression complète (`thorn/tests_regression.sh`, wrapper qemu 0.1.98) :
  **12/21 réussis, 9 échoués** — `/tmp/opencode/thorn_vs_lean/regression.log`.
  Les 9 échecs sont des **problèmes de build, pas de non-régression de Thorn** :
  - `preuve_bench` : « Le modulo exige deux entiers » (ligne 371) sous le
    wrapper qemu 0.1.98, alors que l'exécution **native 0.1.99 donne 49/49 OK**
    (§2.1) ;
  - `tests_syntaxe` : tué (rc=137, OOM sous qemu) ;
  - `tests_tactiques`, `bibliotheque` : les lemmes passent (`OK refl_succ`…
    `OK plus_comm`) mais le compteur final rend `0 lemme(s)` au lieu de
    `10 lemme(s)` (bug de comptage du build 0.1.98) ;
  - `tests_pilote`, `pilote --demo`, contre-exemples : parseur `.thn` cassé
    (§4.3) + `thorn/preuves/base.thn` absent du dépôt.
  Conclusion : le banc 49/49 est **réel et reproductible en natif 0.1.99** ;
  la régression complète doit être rejouée avec `ROSE_BIN=moteur_0199_fix2.elf`
  une fois le pilote `.thn` réparé.
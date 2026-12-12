# Jardins — bibliothèques Rose écrites en Rose

## 1. Qu'est-ce qu'un jardin ?

Un **jardin** est un module de bibliothèque écrit en **Rose pur** : un fichier
`.rose` qui ne contient que des définitions de fonctions (`fn`), sans
instruction programme (`>>`), sans code Rust, sans bibliothèque C, sans wasm et
sans runtime externe. Il ne s'exécute pas seul : un programme le charge avec
`importer "jardins/<nom>.rose"` et appelle ses fonctions comme s'il les avait
écrites lui-même.

Un jardin n'est **pas** un morceau du compilateur : il ne touche ni au lexer,
ni au vérificateur de types, ni à la mémoire (`Gz`, `Gq`, `Rc`, `Box`), ni aux
opérateurs. C'est de l'algorithmique exprimée dans le langage, avec les
symboles et le calcul entier exact de Rose.

## 2. Catalogue des jardins (état au 19/11/2026)

| Jardin | Contenu | Fonctions exportées | Import |
|---|---|---|---|
| [`premiers.rose`](premiers.rose) | nombres premiers, facteurs, pgcd, sommes | `est_premier`, `nb_premiers_inferieurs`, `prochain_premier`, `facteurs_premiers`, `pgcd_jardin`, `somme_premiers` | `importer "jardins/premiers.rose"` |
| [`hachage.rose`](hachage.rose) | codes de caractères, checksum, hachage djb2 exact et modéré | `codes_caracteres`, `somme_caracteres`, `hachage_djb2`, `hachage_djb2_mod` | `importer "jardins/hachage.rose"` |
| [`texte.rose`](texte.rose) | rendu texte inspiré de Rich, en Rose pur (panneau, tableau, règle) — **sans Python** | `panneau`, `tableau_simple`, `barre`, `motif_repetit`, `ajuster` | `importer "jardins/texte.rose"` |
| [`gui.rose`](gui.rose) | fenêtres et widgets « comme tkinter », en Rose pur : `rendre` produit un HTML autonome (le navigateur est l'hôte du rendu, **aucune fenêtre Os n'est ouverte**) | `fenetre`, `bouton`, `champ`, `etiquette`, `case`, `liste`, `ajouter`, `rendre`, `evenement`, `lier_evenement`, `grille`, `empiler`, `cadrer`, `compter_widgets`, `compter_actions` | `importer "jardins/gui.rose"` |
| [`gui_native.rose`](gui_native.rose) | **vraie fenêtre OS** : toute l'interface est écrite en Rose. Deux chemins : `generer_*` (pontier **100 % Rose**, code machine généré) en priorité ; `ouvrir`/`attendre` (raccourcis du moteur) pour compatibilité. Aucun HTML, aucun navigateur | `fenetre`, `bouton`, `champ`, `etiquette`, `case_a_cocher`, `liste_deroulante`, `ajouter`, `lier_evenement`, `evenement`, `grille`, `empiler`, `cadrer`, `decrire`, `generer_fenetre`, `generer_message`, `generer_ecran`, `ouvrir`, `attendre`, `dire`, `fermer` | `importer "jardins/gui_native.rose"` |
| [`os_syscalls.rose`](os_syscalls.rose) | pontier OS **en Rose pur** : construit octet par octet des ELF64 aarch64 (MOVZ/ADR/SVC) — `write`, `exit`, `socket`, `connect`, `read`, handshake X11 | `u32le`, `u64le`, `elf64`, `svc`, `syscall_numero`, `requete_x11`, ... (37 `fn`) | `importer "jardins/os_syscalls.rose"` |
| [`os_natif.rose`](os_natif.rose) | les 5 opérations OS générées en Rose, sans primitive GUI dans le moteur | `ecrire_ecran`, `ouvrir_fenetre`, `boucle_evenements`, `fermer_fenetre`, `boite_message`, `table_pontier`, `decrire_pontier` | `importer "jardins/os_natif.rose"` |
| [`math.rose`](math.rose) | délocalisation de 37 primitives numériques de la stdlib (arithmétique, suites, abs/min/max, plancher, fraction, durée, `est_premier`, `nombre_pi`, `hasard` déterministe) | 43 `fn` (dont 6 helpers) — voir `rose/docs/DELOCALISATION_40.md` | `importer "jardins/math.rose"` |
| [`chaines.rose`](chaines.rose) | délocalisation de 6 primitives chaîne (`longueur`, `len`, `ordre`, `caractere`, `concatener`, `sous_chaine`) — `ordre`/`caractere` sur l'ASCII imprimable uniquement | 7 `fn` (dont 1 helper) | `importer "jardins/chaines.rose"` |
| [`casse.rose`](casse.rose) | casse et espaces (`majuscule`, `minuscule`, `supprimer_espaces`, `capitaliser`, `remplacer`, `commence_par`, `finit_par`) — comble le manque de la référence 0.1.97 | 12 `fn` | `importer "jardins/casse.rose"` |
| [`base.rose`](base.rose) | conversion de bases 2..36 et fractions (`vers_base`, `depuis_base`, `fraction_en_base`, `nombre_en_base`) — comble le manque « bases > 36 / virgule » | 8 `fn` | `importer "jardins/base.rose"` |
| [`conversion.rose`](conversion.rose) | convertisseur générique source→cible, démontrant un vrai programme malgré les manques du langage | 5 `fn` | `importer "jardins/conversion.rose"` |
| [`listes.rose`](listes.rose) | utilitaires de listes (tri, filtres, replis, aplatissement) — **hors STDLIB**, ne comptent PAS dans la délocalisation | 11 `fn` | `importer "jardins/listes.rose"` |

> **Hors `jardins/` mais en Rose pur** : `compilateur/emetteur_dmg_pkg.rose`
> produit des artefacts macOS `.dmg` (UDIF) et `.pkg` (xar) sans aucune
> dépendance — voir `rose/docs/MACOS_DMG_PKG.md` et son test
> `jardins/tests/emetteur_dmg_pkg.rose` (22 vérifications, 0 échec).

Les tests vivent dans `jardins/tests/` et importent le jardin au lieu d'en
copier le corps : `jardins/tests/premiers.rose` est passé de 121 à 72 lignes
quand `importer` a été introduit. Le catalogue est générable à tout moment :

```sh
scripts/rose-jardin.sh liste
```

Sortie réelle au 19/11/2026 : **7 jardins, 95 fonctions exportées**. Le jardin
`texte.rose` est documenté dans
[`rose/docs/RICH_SANS_PYTHON.md`](../rose/docs/RICH_SANS_PYTHON.md), et la
délocalisation de la stdlib dans
[`rose/docs/DELOCALISATION_40.md`](../rose/docs/DELOCALISATION_40.md).

Les tests d'équivalence des jardins se lancent ainsi (tous passent, re-mesuré
le 05/12/2026, constat ci-dessous) :

```sh
taskset -c 10 ./rose/target/release/rose jardins/tests/math.rose        # 38 primitives, 52 vérifications, 0 échec
taskset -c 10 ./rose/target/release/rose jardins/tests/chaines.rose     # 6 fonctions, 0 échec
taskset -c 10 ./rose/target/release/rose jardins/tests/casse.rose       # 26 vérifications, 0 échec
taskset -c 10 ./rose/target/release/rose jardins/tests/base.rose        # 22 vérifications, 0 échec
taskset -c 10 ./rose/target/release/rose jardins/tests/conversion.rose  # 10 vérifications, 0 échec
taskset -c 10 ./rose/target/release/rose jardins/tests/emetteur_dmg_pkg.rose  # 22 vérifications, 0 échec
taskset -c 10 ./rose/target/release/rose jardins/tests/listes.rose      # 19 tests hors STDLIB, 0 échec
taskset -c 10 ./rose/target/release/rose jardins/tests/premiers.rose    # 20 tests existants, 0 échec
```

⚠ Le binaire de test canonique est `rose/target/release/rose` (lanceur →
`moteur.elf`, produit par Rose/C0) ; `rose/rose` n'existe plus (ancien nom
`rose-20` retiré). L'oracle de référence externe est
`~/Stefan/ROSE/rose/target/release/rose` (Rust, hors dépôt).

Performance (constat daté du 19/11/2026) : deux jardins ont été accélérés
sans changer leur API ni leur sortie — `compter_premiers_jardin` (× 2,024)
et `longueur_jardin` (× 2,364), médianes de 9 échantillons pinés c8. Les
décomposition, variantes rejetées et garde-fous de délocalisation sont
décrits dans [`rose/docs/JARDINS_RAPIDES.md`](../rose/docs/JARDINS_RAPIDES.md).
Les jardins restent **plus lents que les primitives** sur ces deux fonctions :
le gain visé est la réduction de la surface du noyau, pas la vitesse brute.

## 2 bis. Menu « info factorielle » et affichage des grands nombres

`math.rose` contient en plus une petite algèbre de présentation autour de
`n!`, sans délocaliser aucune primitive et sans runtime externe :

| Fonction | Rôle |
|---|---|
| `info_factorielle(n)` | menu complet façon Wolfram : valeur, nombre de chiffres, `log10(n!)`, écriture scientifique, factorisation en premiers, produit, nombre de diviseurs, `v2`, `v5`, zéros finaux, dernier chiffre non nul |
| `valuation_factorielle(n, p)` | exposant de `p` dans `n!` (formule de Legendre) |
| `nb_diviseurs_factorielle(n)` | `τ(n!) = ∏ (e_p + 1)` |
| `factorisation_factorielle(n)` | `10!` → `2^8 · 3^4 · 5^2 · 7` |
| `produit_factorielle(n)` | `n!` écrit `1 · 2 · … · n` |
| `dernier_chiffre_non_nul(n)` | dernier chiffre de `n!` après retrait des zéros |
| `log10_factorielle(n)` | `log10(n!)` en virgule fixe entière (pas de primitive `log`) |
| `notation_scientifique(n)` | `9.3326215 × 10^157` |
| `grouper_3(s)` | groupes de 3 chiffres séparés par une espace fine `U+2009` |
| `trancher_grand(valeur, taille)` | tranches de `taille` chiffres, une par ligne |
| `afficher_grand(n)` / `afficher_par_tranches(n, t)` | tranches de 30 chiffres / taille libre |
| `factorielle_notation(n)` | `n!` sous la notation habituelle |

Exemple (sortie réelle de `jardins/tests/info_factorielle.rose`) :

```rose
importer "jardins/math.rose"
>> info_factorielle(10)
>> afficher_grand(factorielle_jardin(100))
```

```text
── Info factorielle(10) ──
valeur        : 3628800
chiffres      : 7
log10(n!)     : 6.559763
scientifique  : 3.6288 × 10^6
factorisation : 2^8 · 3^4 · 5^2 · 7
produit       : 1 · 2 · 3 · 4 · 5 · 6 · 7 · 8 · 9 · 10
diviseurs     : 270
v2, v5        : 8, 2
zéros finaux  : 2
dernier non-0 : 8

933 262 154 439 441 526 816 992 388 562
667 004 907 159 682 643 816 214 685 929
638 952 175 999 932 299 156 089 414 639
761 565 182 862 536 979 208 272 237 582
511 852 109 168 640 000 000 000 000 000
00 000 000
```

Le test `jardins/tests/info_factorielle.rose` affiche les menus de 10, 20 et
100, les tranches de 30 chiffres de `100!`, puis vérifie 21 égalités
(chiffres de `100!` = 158, `v5` = 24, `v2` = 97, `τ(100!)` =
39001250856960000, dernier chiffre non nul = 4, `100!` recomposé depuis les
tranches, etc.).

## 3. Comment importer un jardin

```rose
importer "jardins/hachage.rose"

>> chaine(hachage_djb2("hello"))          # 210714636441
>> chaine(hachage_djb2_mod("hello", 1000)) # 441
```

Règles de résolution (vérifiées dans `rose/src/front.rs::analyser_fichier`) :

- le chemin est pris **tel quel** (relatif au répertoire courant), puis
  **à côté du fichier importateur** ;
- les imports sont résolus **récursivement** — un jardin peut importer un
  autre jardin — et chaque fichier n'est lu **qu'une fois** ;
- la vérification a lieu **après la fusion** des signatures : le programme
  qui importe voit les fonctions du jardin sans recopier leur corps ;
- deux définitions du même nom sont une erreur explicite.

Lancez le programme depuis la racine du dépôt :

```sh
./rose/rose /tmp/opencode/test_hachage.rose
```

## 4. Comment créer un jardin

L'utilitaire `scripts/rose-jardin.sh` fait le travail (bash seul, aucune
dépendance) :

```sh
scripts/rose-jardin.sh init fibonacci    # crée jardins/fibonacci.rose documenté
scripts/rose-jardin.sh verif fibonacci   # contrôle Rose pur + rose verif
scripts/rose-jardin.sh liste             # catalogue + signatures extraites du AST
scripts/rose-jardin.sh verif-tous        # vérifie tous les jardins
scripts/rose-jardin.sh aide
```

`verif` contrôle cinq choses : présence du fichier, absence de marqueurs
Rust/FFI (`extern crate`, `use std::`, `@dll`, `charger(`, …), absence
d'instruction `>>` (un jardin est une bibliothèque), imports limités aux
fichiers `.rose`, et `rose verif` dont la sortie doit être exactement
`vérifié`. Un jardin interdit est refusé avec un code non nul.

Le squelette généré par `init` contient déjà un `fn` d'exemple et les règles
en commentaire ; il passe `rose verif` dès la création.

## 5. Conventions de nommage

- **fichier** : `jardins/<sujet>.rose`, en minuscules, `snake_case`, sans
  tiret (ex. `premiers.rose`, `hachage.rose`) ; pas de chemin relatif dans le
  nom passé à `init` ;
- **fonctions** : noms français en `snake_case` (`est_premier`,
  `codes_caracteres`). Les noms natifs sont réservés au cœur : on les suffixe
  (`pgcd_jardin`) quand un jardin reprend un algorithme déjà natif, pour
  rendre la comparaison explicite ;
- **paramètres** : noms simples (`n`, `s`, `m`), pas de préfixe `$` ;
  **variables locales** : préfixe `$` (`$h`, `$i`), comme dans le cœur ;
- **en-tête** : chaque jardin commence par un commentaire indiquant qu'il est
  une bibliothèque, comment l'importer, et pourquoi il est en Rose pur ;
- **tests** : `jardins/tests/<sujet>.rose`, avec `verifier(nom, obtenu,
  attendu)` et, quand c'est possible, un cross-check contre la primitive
  native ;
- liste vide typée : Rose n'a pas (encore) de littéral `[]` typé ; on écrit
  `[0 : entier]` (le `0` donne le type d'élément, ce n'est **pas** un élément).

## 6. Jardin Rose vs bibliothèque C appelée via wasm

Les deux voies existent dans Rose, elles ne se confondent pas :

| | Jardin Rose | Bibliothèque C via wasm |
|---|---|---|
| Livrable | un fichier `.rose` | un module `.wasm` compilé (ex. `libxxhash.wasm`, 6 901 octets) |
| Appel | `importer "jardins/x.rose"` puis `x(...)` | `@dll("wasm", …)` / `@sym(…)` + `rose wasm` |
| Chaîne d'outils | aucune | clang/wasi-sdk, glue d'ABI, shims `memcpy`/`memset`, `-nostdlib` |
| Langage d'écriture | Rose | C (ou Rust→wasm) |
| Vérification | `rose verif` | parseur de sections wasme + exécution dans `wasm_lecteur.rs` |
| Calcul | entier exact illimité | types machine (`i32`, `i64`), débordement possible |
| Dépendance au runtime | aucune | interpréteur de pile wasm du moteur |

La voie C/wasm est documentée et mesurée dans
[`rose/docs/INTEROP_BIBLIOTHEQUE.md`](../rose/docs/INTEROP_BIBLIOTHEQUE.md) :
elle apporte du code C **existant** (xxHash v0.8.2, BSD-2-Clause) au prix d'un
artefact binaire, d'une glue d'ABI et d'un chargeur. Le jardin Rose apporte
l'algorithme **écrit en Rose**, sans artefact ni chargeur. Aucune des deux
voies n'est revendiquée « plus rapide que C » ici : voir les mesures datées
ci-dessous.

## 7. Avantages du jardin Rose

- **calcul exact** : les entiers sont des BigInt natifs (zéro GMP). Le djb2
  de `hachage.rose` sur `"hello"` vaut `210714636441` en exact, alors que le
  même algorithme en C tronque à `261238937` sur 32 bits ;
- **symboles Rose** : les fonctions sont des noms du langage, visibles dans
  `rose ast`, vérifiées par `rose verif`, composables par `importer` — pas des
  adresses dans une table d'import wasm ;
- **aucun runtime externe** : ni libc, ni wasmtime, ni DLL, ni GMP. Le seul
  prérequis est le binaire `rose/rose` du dépôt ;
- **portabilité du source** : un jardin est un fichier texte lisible et
  modifiable avec un éditeur, sans compilateur C ni SDK ;
- **évolutivité** : le langage peut porter de nouveaux noms de fonctions sans
  toucher au cœur Rust.

## 8. Mesures datées : pourquoi un jardin n'est pas une primitive chaude

Mesuré sur cette machine le **16/11/2026** (même algorithme : test de division
jusqu'à √n, N = 50 000, nombres premiers < N) :

| Voie | Temps |
|---|---|
| boucle nue (aucun appel) | 26 ms |
| boucle + appel **natif** `est_premier` | 51 ms |
| boucle + appel **fonction Rose triviale** | 32 ms |
| boucle + **jardin Rose** `est_premier` | 102 ms |
| **C** `-O2` (même algorithme) | 4 ms |
| **C** `-O0` (sans optimisation) | 3 ms |
| **moteur C++ Rose** (interpréteur) | 3 212 ms |

Trois faits établis par ces mesures :

1. **Le jardin Rose est ~2× plus lent que la primitive native** (102 vs 51 ms)
   — pas 50×. Le coût d'une fonction Rose est modeste parce que le JIT
   compile le corps principal (boucle) et que l'appel retombe sur
   l'interpréteur, qui cherche chaque variable PAR NOM dans une table
   (`HashMap<String, Valeur>`) à **chaque** accès.
2. **Le coût réel est dans l'interpréteur, pas dans l'appel** : la fonction
   triviale (`n % 2 == 0`) coûte à peine plus que la boucle nue (32 vs 26 ms).
3. **Rose est plus lent que le C optimisé** sur cette boucle, et plus rapide
   que son propre moteur C++ — l'écart vient de la lecture/évaluation, pas de
   l'algorithme.

**Conséquence** : un jardin Rose est fait pour l'algorithmique que le natif ne
porte pas, pas pour remplacer une primitive chaude. Ces chiffres sont un
**constat daté**, pas une garantie de performance ; les re-mesurer après tout
changement de moteur.

## 9. La règle de répartition (validée le 16/11)

| Ce qui reste dans le **cœur** (natif Rust) | Ce qui peut devenir un **jardin** |
|---|---|
| lexer, parseur, vérificateur de types | `est_premier`, `compter_premiers` |
| interpréteur et **mémoire** (`Gz`, `Gq`, `Rc`, `Box`) | `pgcd`, `ppcm`, `fibonacci` |
| **opérateurs** `!`, `!!`, `#`, `?`, `$`, préfixe `!` | `nombre_pi`, `nombre_e`, `phi`, `racine` |
| **types** : entier exact, rationnel, complexe, liste, table, chaîne | algorithmique : tri, graphes, statistiques, arithmétique modulaire |
| E/S (`afficher`, `lire_texte`, `ecrire_texte`) | générateurs aléatoires dérivés |

⚠ **Les opérateurs factoriels ne peuvent PAS être un jardin** : `n!` est une
primitive du langage, comme `+` ou `^`. En revanche, les **noms de
fonctions** (`factorielle(n)`, `primorielle(n)`, `terminal(n)`) sont des
candidats naturels : rien n'oblige le langage à porter ces noms.

## 10. Checklist pour ajouter un jardin

1. `scripts/rose-jardin.sh init mon_sujet` ;
2. remplacer le `fn` d'exemple par les vraies fonctions, documenter chaque
   fonction et sa complexité, garder l'en-tête « bibliothèque » ;
3. `scripts/rose-jardin.sh verif mon_sujet` (doit afficher `✓ JARDIN VALIDE`) ;
4. créer `jardins/tests/mon_sujet.rose` avec `verifier(...)` et un cross-check
   natif quand c'est possible ; le lancer : `./rose/rose jardins/tests/mon_sujet.rose`
   (aucun `✗`) ;
5. ajouter la ligne du jardin au tableau du catalogue (§2).

## 11. État du langage vis-à-vis des jardins

1. ~~**`importer`**~~ — **RÉSOLU le 17/11**. Un fichier commence par
   `importer "jardins/premiers.rose"` et les fonctions du jardin sont
   disponibles SANS recopier leur corps. Les imports sont résolus
   récursivement, chaque fichier n'étant lu qu'une fois, et la vérification a
   lieu APRÈS la fusion.
2. **Liste vide typée** — Rose refuse `[]` (« le type d'élément est
   introuvable » ) ; le jardin utilise `[0 : entier]`. Une annotation
   `[0 : entier]` dédiée réglerait le problème une fois pour toutes.
3. ~~**Accès par nom**~~ — **RÉSOLU le 16 et 17/11** : les corps de fonction
   ET le corps principal sont abaissés en **RIR** (`rose/src/rir.rs`) : un
   tableau plat d'opérations, des sauts numériques et des variables en
   **slots indexés**. Mesures sans JIT : le jardin des premiers passe de
   3,65 s à **0,57 s** (6×) ; une boucle nue de 2 M tours de 1 660 ms à
   **826 ms** ; `it(30000)` de 44-62 ms à **31 ms** ; le jardin avec JIT de
   50 ms à **47 ms**.

`exemples/asciiverse_rose.rose` : port complet de `asciiverse.py` avec le
jardin `ascii` — 10 scènes (DONUT, PLANETE, ADN, NOEUD, COEUR, GALAXIE,
HYPERSPACE, CRISTAL, MORPHING, CHAOS), HUD, bannière, auto-cycle 15 s,
touches d'origine (TAB, 1-0, W, B, X, S, espace, Q), capture `.ans`.

## 3. Grands nombres (`bigint.rose`)

`jardins/bigint.rose` : grands entiers en Rose pur, limbs base 10000
(compatibles entier 32 bits). Fonctions : `big_depuis_entier`,
`big_vers_chaine`, `big_add`, `big_mul`, `big_factorielle`, `big_puissance`.
Vérifié contre `fact_big` du moteur : `20!`, `30!`, `100!` identiques
(md5 du fichier `d8b6b0…`), plus `2^100`, `7^13` et `100!*101 = 101!`.

Les jardins sont livrés avec l'installation : le Setup Windows les embarque
(RCDATA 20..41, 174 686 o, vérifié dans le PE) et crée `<dossier>/jardins/`
en extrayant chaque jardin.

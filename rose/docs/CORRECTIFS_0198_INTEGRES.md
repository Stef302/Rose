# Correctifs intégrés au moteur 0.1.98 (04/12/2026)

## État

`compilateur/moteur_complet.rose` contient désormais les quatre correctifs
SH15/SH16/SH17/SH18, prepares hors depot puis integres le 04/12/2026.
La release publiee `v0.1.98` (9 assets, tag `758ade3a`) reste **intacte** :
aucun asset n'a ete ecrase. Une reconstruction complete est necessaire
avant toute republication.

## Les quatre correctifs

| # | Defaut | Cause | Correctif |
|---|---|---|---|
| SH15 | marqueur `bloc` refuse par `aot-rir` | `bloc` (= N instructions) est un marqueur sans effet : l'emetteur l'ignore deja | accepter `bloc` comme no-op |
| SH16 | branches decalees de 4 octets | `g5_mark` rendait `$p - 1` (mot **deja** emis) alors que `g5_emit` rend `longueur - 1` (mot **qui vient** d'etre emis) | `g5_mark` rend `$p` |
| SH17 | SIGSEGV sur somme de flottants decimalx | le pli de constante du front-end utilisait l'arithmetique flottante **native**, qui corrompt la pile sous l'ELF C0 | `lsrc_replier_expr` retourne `"0"` (pas de pli) des qu'un binaire porte un drapeau flottant ; le RIR replie en rationnel exact a l'execution |
| SH18 | tous les `BL` visent `0x4000ac` | en Rose 0.1.98, la mutation d'une globale faite **dans une fonction** ne persiste pas : `g5_next()` rendait toujours 1, toutes les etiquettes valaient 1, seul le dernier `g5_mark` survivait | compteur d'etiquettes pur et disjoint ; compteur local dans `g5_parse`; etiquettes runtime persiste es dans une liste **litterale top-level** `$g5_RL` lue par index |

## Mesures de validation (moteur C0 corrige `m6.elf`)

- `--version` : `Rose 0.1.98` — OK
- emetteur : **BL=58 060, broken=0** (avant : 47 988 `BL` casses vers `0x4000ac`)
- programme minimal `g4.rose` : ELF produit, **BL=18, broken=0**, affiche `l=0`, rc=0
- parite self-host : **142 tests, 140 conformes, 0 divergents, 2 bloques**
  (les 2 bloques sont refuses par les deux moteurs : t107 fonction inconnue,
  t55 listes imbriquees non supportees) — **0 erreur self-host**, verdict RC=0

## Auto-hebergement

`m6.elf` (C0) a recompilé sa propre source sans Rust :

| Etape | Temps | RSS max | Resultat |
|---|---|---|---|
| `rir moteur-fix6-compact.rose` | 18 min 07 | 1 114 Mo | 1 584 735 octets de RIR |
| `aot-rir self6.rir` | 11 min 38 | 2 940 Mo | `self6.elf`, 3 782 177 octets |
| `self6.elf --version` | — | — | OK |
| `blcheck.py self6.elf` | — | — | BL=58 060, broken=0 |

`self6.elf` compile et execute correctement `g4.rose` (`l=0`, rc=0).

### Preuve finale : auto-recompilation bit-identique

`self6.elf` a recompile **sa propre source** (`moteur-fix6-compact.rose`) en
`self7.elf`, sans Rust ni C0 dans la chaine :

| Etape | Temps | RSS max | Resultat |
|---|---|---|---|
| `self6.elf rir moteur-fix6-compact.rose` | 18 min 07 | 1 114 Mo | 1 584 735 octets de RIR |
| `self6.elf aot-rir self7.rir -o self7.elf` | 11 min 38 | 2 940 Mo | `self7.elf` |
| `md5sum self6.elf self7.elf` | — | — | **`7b925e59d4d03cc483f77910e1e82f19` pour les deux** |
| `blcheck.py self7.elf` | — | — | BL=58 060, broken=0 |
| `self7.elf --version` | — | — | OK |

Le moteur auto-emis est donc **identique au bit pres** a son pere : le
self-hosting est complet et reproductible.

## Goulot restant : front-end quadratique

Mesures du 04/12 (N fonctions triviales, `rir` vers `/dev/null`) :

| N | temps (s) | RSS (Mo) |
|---|---|---|
| 800 | 2,49 | 47,8 |
| 1 600 | 14,90 | 165,6 |
| 3 200 | 98,63 | 601,8 |
| source compacte reelle | 1 022 | 1 114 |

Croissance ≈ O(N²) sur les deux moteurs (C0 et Rust, ecart 2-6 %) : le goulot
est **algorithmique** (recherche lineaire de symboles), pas le backend.
Cause identifiee : listes serialisees + `lst_get` lineaire. Un travail
d'indexation est en cours.

### Correction du tri O(N³) — 04/12, mesuree

Le vrai goulot n'etait pas `lst_get` mais le **tri des fonctions par nom**
(`lsrc_lire_programme_reg`, l. 4577-4599) : pour chacun des N tours de
selection, on rescannait les N indices et, pour chacun, on rescanait `$ordre`
(longueur croissante) pour savoir si l'index etait deja pris → ~N³/2 tests.
Les autres boucles ne sont que O(N²) : les neutraliser ne change que 0,3 s
a N=1600, alors que supprimer ce tri fait passer 226 s a 10 s.

Patch : remplacer le scan de `$ordre` par une table `cle_existe($pris_ordre,
chaine($j))` + `inserer($pris_ordre, chaine($best), 1)`.

Mesures (front-end extrait, 154 fonctions, moteur 0.1.98) :

| N | AVANT | APRES | Gain |
|---|---|---|---|
| 800 | 30,82 s / 28 Mo | 4,88 s / 28 Mo | **6,3x** |
| 1 600 | 226,52 s / 39 Mo | 19,04 s / 39 Mo | **11,9x** |

Identite du RIR prouvee (md5 avant/apres) : N=800 `6d0302c2…`,
N=1600 `939b863b…`, programme reel `exemple_fonctions.rose` `dbe1a0ed…`.

Reste O(N²) : le tri par selection lui-meme (N²/2 comparaisons), les passes
sur les tableaux de noeuds et la recopie des listes passees en parametre.
Une variante « sans tri » donne 2,73 s / 10,28 s (encore ~3,8x par
doublement). Un tri fusion O(N log N) et des indexations globales restent
a faire.

## Rectificatif (04/12, 13 h 50) — deux diagnostics corriges

Deux « defauts » annonces plus tot dans la journee etaient des **erreurs de
mesure**, pas des defauts du moteur :

1. **`aot` sur la source complete rc=0 sans message** : le pipeline
   `./m6.elf aot ... 2>&1 | head -3` rendait le code de `head`, pas celui de
   `m6.elf`. Le chemin `cli_err` + `quitter(1)` fonctionne correctement
   (prouve : `>> 1.5` -> rc=1 avec le message exact). La vraie raison de
   l'absence de sortie est que le front-end met **> 25 min** sur la source de
   771 Ko. Aucun patch necessaire.
2. **`rvm` silencieux** : la VM elle-meme fonctionne (un bytecode ecrit a la
   main avec le tag 9 + appel `ecrire_bytes` affiche bien `hello`). Le defaut
   est dans le **serialiseur** `rose bc` : `sb_instrs`/`sb_compte` ignoraient
   l'op RIR `expr` et `sb_expr` ignoraient les littéraux `(s "...")` — le
   snapshot de 22 octets etait donc valide mais **vide**. Patch prepare
   (`patch-defaut1.diff`, 4 hunks). Valide de bout en bout avec un ELF
   reconstruit par C0 (`test2.elf`, 3 789 372 o) : `bc` ecrit **87 octets**
   (`nins=1`) et `rvm` affiche **`hello`**, rc=0. Non-regression : un BC
   existant (`z3-new.rosebc`) rend toujours `5`. **INTEGRE** dans
   `compilateur/moteur_complet.rose` (commit suivant).

Le patch ajoute `fn sb_lit_chaine` (decodage des echappements), le cas
`$head == "s"` dans `sb_expr`, le cas `$kind == "expr"` dans `sb_instrs`
(tag VM 9), et compte `expr` dans `sb_compte`.

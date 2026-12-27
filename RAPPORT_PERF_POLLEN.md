# RAPPORT PERFORMANCES — Pollen vs compilateur actuel

**Date :** 27/12/2026 · **MACHINE :** ASUS GX10 (aarch64, 20 cœurs, 121 Go RAM)
**Moteur :** `/tmp/opencode/release_fix86/moteur.elf` (Rose 0.1.98-fix86, md5 `e846f37968e0b6b9bc84dd06bb76f2ee`)
**Objet :** `pollen/parse.rose` (1 889 lignes, front-end auto-hébergé en Rose) vs le compilateur
actuel (`compilateur/moteur_complet.rose`, compilé nativement dans `moteur.elf`).

---

## 0. Résumé exécutif (la phrase honnête)

> **Non. Pollen n'est pas plus rapide — il est ~5 000 à 7 500× plus lent en temps et ~8 900× plus
> lourd en mémoire que le compilateur actuel sur un petit source, et il ne peut pas être compilé
> en AOT avec le moteur actuel.** Interprété, un front-end écrit en Rose ne peut pas battre le
> front-end natif compilé : c'est structurel. Le vrai levier de vitesse reste le compilateur natif
> actuel (corriger ses goulots quadratiques), pas Pollen interprété.

---

## 1. Méthode

Trois configurations comparées **bout-en-bout** (temps mural, `date +%s%N`, médiane de N tirages,
machine au repos) sur `bench/competition/src/int_loop.rose` (10 lignes) :

| # | Configuration | Commande |
|---|---|---|
| A | **Pollen interprété** | `moteur.elf interprete pollen/parse.rose <src>` |
| B | **Pollen AOT** | `moteur.elf aot pollen/parse.rose -o pollen.elf` puis `pollen.elf <src>` |
| C | **Compilateur actuel** | `moteur.elf rir <src>` (front-end natif compilé) |
| 0 | Baseline démarrage moteur | `moteur.elf version` |

Mémoire : `/usr/bin/time -v` (RSS maximal, `ru_maxrss` noyau). Équivalence RIR : `diff` octet pour
octet Pollen vs natif sur les 8 programmes du banc.

---

## 2. Mesures de vitesse (tableau comparatif)

### 2.1 Temps mural — `int_loop.rose`, médianes (deux bancs indépendants)

| Configuration | Banc 1 (N=9) méd | Banc 2 (N=7) méd | min | max |
|---|---:|---:|---:|---:|
| **A. Pollen interprété** | **9 766,6 ms** | **14 504,5 ms** | 9 584 ms | 15 853 ms |
| **C. Compilateur actuel (natif)** | **2,044 ms** | **1,930 ms** | 1,556 ms | 2,658 ms |
| 0. Baseline démarrage (`version`) | 1,482 ms | 1,366 ms | 0,933 ms | 2,058 ms |

- **Rapport A/C ≈ 4 800× (banc 1) à 7 500× (banc 2).** La variance de A est élevée (9,6–15,9 s) :
  le coût est dominé par l'interprétation de parse.rose lui-même, pas par le source d'entrée.
- Le démarrage moteur (~1,4 ms) est négligeable devant A ; pour C il représente l'essentiel des
  ~2 ms (le front-end natif sur 10 lignes est **sub-milliseconde**).

### 2.2 Mémoire pic (RSS) — `int_loop.rose`

| Configuration | RSS maximal |
|---|---:|
| **A. Pollen interprété** | **14,4 Go** (14 387 244 Ko) |
| **C. Compilateur actuel (natif)** | **1,6 Mo** (1 612 Ko) |

- **Rapport mémoire ≈ 8 900×.** 14,4 Go pour analyser un fichier de 10 lignes : pathologique.

### 2.3 Le coût de A est FIXE, pas dépendant du source

| Source d'entrée | Temps A (wall) | RSS A |
|---|---:|---:|
| `min.rose` (2 lignes : `$x=1 ; >> $x`) | 18,0 s | 14,8 Go |
| `int_loop.rose` (10 lignes) | 11,2 s | 14,4 Go |

→ 2 lignes et 10 lignes coûtent **le même** (~10–18 s, ~14,5 Go). Le coût est l'**interprétation de
parse.rose (1 889 lignes, ~190 fonctions, RIR de 2 484 lignes)**, pas le traitement du source.

### 2.4 Contexte de mise à l'échelle (front-end natif sur gros source)

| Mesure | Temps | RSS |
|---|---:|---:|
| `moteur.elf rir pollen/parse.rose` (natif parse 1 889 l.) | **6,97 s** | 85 Mo |
| `moteur.elf interprete min.rose` (baseline interpréteur) | 0,00 s | 1,2 Mo |

→ Le front-end **natif** met déjà ~7 s à *analyser* parse.rose (il est quadratique sur les gros
sources, cf. `RAPPORT_FRONT_QUADRATIQUE.md`). L'interpréteur de base est lui très léger (1,2 Mo) :
les 14,4 Go viennent spécifiquement de l'interprétation de parse.rose.

---

## 3. Pollen AOT : IMPOSSIBLE avec le moteur actuel

```
$ moteur.elf aot pollen/parse.rose -o /tmp/opencode/pollen.elf
rose aot : programme hors sous-ensemble natif (RIR non émettable)   (rc=1, aucun fichier produit)
```

**Cause racine** (fonction `mc_aot_soutenable`, `compilateur/moteur_complet.rose:29771`) : le RIR de
parse.rose contient deux motifs qui la font rejeter —

1. **`lire_texte` — VRAI appel, bloquant légitime.** Ligne 1976 du RIR :
   `0001 affect_ast slot 1 = (app lire_texte (v chemin))`. parse.rose lit son source sur disque
   (`$src = lire_texte($chemin)`, ligne 258). Or le sous-ensemble natif AOT **exclut l'E/S fichier**
   (seules têtes d'op permises : `afficher`, `affect`, `saut`, `expr`, … — `moteur_complet.rose:29826`).
   Un compilateur *doit* lire son entrée : ce blocage est **fondamental**, pas contournable sans
   modifier le moteur.
2. **`flottant` — FAUX POSITIF.** Le contrôle fait une correspondance de **sous-chaîne** de 8 octets
   (`sous_chaine($rir,$i,$i+8)=="flottant"`, ligne 29775). Or parse.rose ne fait **aucune arithmétique
   flottante** : le mot « flottant » n'apparaît que dans des **littéraux de chaîne** de son propre
   source (`retour "flottant " + $txt`, ligne 1335 — c'est le nom du type de jeton flottant que le
   parseur émet). Le RIR de parse.rose contient donc `(s "flottant")` ×6, déclenchés à tort.

→ Même en corrigeant le faux positif « flottant », **`lire_texte` bloque toujours l'AOT**. Et la voie
`comp` (exécutable autonome) concatène un **moteur de référence Rust plus ancien (0.1.93)** avec la
source : le binaire obtenu (`/tmp/opencode/pollen_comp`) n'a **pas exécuté parse.rose embarqué** (il a
exécuté le source passé en argument → sortie `RESULT:` au lieu du RIR), donc ce n'est **pas** une
mesure valide de « Pollen compilé ». **La seule vraie compilation native (AOT) refuse parse.rose.**

---

## 4. Équivalence RIR (correctness) — « 6/6 banc identique » confirmé

`diff` octet pour octet, Pollen interprété vs `rir` natif, sur les 8 programmes du banc :

| Programme | Résultat |
|---|---|
| chaine, fib_sum, int_loop, matmul, nqueens, primes | **IDENTIQUE** (6/6) |
| stack | **natif ÉCHOUE** (rc=1, vérification) — Pollen réussit |
| tri | **natif ÉCHOUE** (rc=1, vérification) — Pollen réussit |

→ **Identique au bit près sur les 6 programmes où le compilateur actuel aboutit** ; sur les 2 autres
(tri, stack) c'est le **natif qui casse** (échec de vérification) et **Pollen est plus robuste**.
C'est la valeur réelle de Pollen : **oracle d'équivalence indépendant**, pas une vitesse.

---

## 5. Analyse honnête

**Pollen est-il plus rapide ? NON.** De combien ? **~5 000–7 500× plus lent en temps, ~8 900× plus
lourd en mémoire** que le compilateur actuel sur un petit source. Pourquoi ?

1. **Pollen est interprété, le compilateur actuel est natif.** `interprete pollen/parse.rose` oblige
   le moteur à (a) analyser parse.rose nativement (~7 s pour 1 889 lignes) puis (b) **interpréter** son
   RIR de 2 484 lignes. Interpréter du Rose est intrinsèquement lent ; le compilateur actuel est déjà
   compilé dans `moteur.elf` (~2 ms).
2. **L'interpréteur est pathologique sur parse.rose : 14,4 Go de RSS** pour un source de 10 lignes,
   coût **fixe** (identique sur 2 lignes). La cause exacte exigerait un profilage de l'interpréteur,
   mais l'effet mesuré est décisif et **independent de la charge** : Pollen interprété est inutilisable
   comme compilateur rapide.
3. **Pollen ne peut pas devenir natif (AOT refusé)** : `lire_texte` (E/S fichier, hors sous-ensemble)
   + faux positif « flottant ». Donc on ne peut pas au moins donner à Pollen la vitesse du natif.
4. **Le compilateur actuel n'est pas si lent que ça sur petit source** (~2 ms). Sa faiblesse mesurée
   ailleurs est la **quadrature de la vérification sur gros source** (~27 min pour 30 369 lignes,
   `RAPPORT_FRONT_QUADRATIQUE.md`). Mais cela ne rattrape pas Pollen interprété, lent sur *toutes*
   les entrées.

**Nuance échelle :** sur un *très* gros source **dans le sous-ensemble de Pollen**, un front-end
non quadratique pourrait thermiquement battre le natif quadratique (10–16 s fixes vs 27 min). Mais
(a) parse.rose ne couvre qu'un « sous-ensemble simple » et ne sait pas analyser `moteur_complet.rose`,
(b) les 14,4 Go sont un bloqueur, et (c) la voie native (AOT) est fermée. Donc théorique, pas
exploitable aujourd'hui.

---

## 6. Recommandation

**Pollen interprété ne peut pas être « le compilateur Rose le plus rapide ».** C'est structurel.
Pistes, par ordre de réalisme :

1. **Corriger les goulots quadratiques du compilateur natif actuel** (la conclusion du
   `pollen/README.md` et de `RAPPORT_FRONT_QUADRATIQUE.md` est la bonne) : tri fusion au lieu du tri
   par sélection O(F³), tables `nom→indices` pour `check_appel`, table `indice→vue` pour `entree`,
   tables dédupliquées pour `env_get/env_put`, fusion une passe pour `fusionner_imports_prof`. Le
   compilateur est **déjà natif** (~2 ms sur petit source) ; supprimer sa quadrature le rendrait
   rapide sur gros source **sans** l'impasse « front-end en Rose interprété ». **C'est la voie du
   compilateur le plus rapide.**
2. **Si un Pollen natif est voulu quand même** : (a) étendre le sous-ensemble AOT pour supporter
   l'E/S fichier (`lire_texte`) — changement moteur substantiel ; (b) corriger le contrôle « flottant »
   pour détecter de vraies opérations flottantes et pas des littéraux de chaîne ; (c) réduire la
   dépendance de parse.rose aux motifs refusés. Même alors, Pollen AOT ne battrait le natif que sur
   gros source (les deux étant natifs ailleurs).
3. **Garder Pollen pour sa vraie valeur : oracle de correctness.** Il produit un RIR **identique au
   bit près** sur 6/6 programmes où le natif aboutit, et **survit là où le natif casse** (tri, stack).
   C'est un outil de validation d'équivalence précieux — pas un accélérateur.

**En una phrase :** pour la vitesse, investissez dans le compilateur natif existant (corrigez sa
quadrature) ; Pollen interprété est ~3,5 ordres de grandeur derrière et ne peut pas être compilé ;
réservez Pollen à la vérification d'équivalence.

---

## 7. Reproduire

```bash
M=/tmp/opencode/release_fix86/moteur.elf
cd /home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release

# Temps (médiane N tirages) — banc externe
bash /tmp/opencode/bench_externe.sh bench/competition/src/int_loop.rose 7

# Mémoire pic
/usr/bin/time -v $M interprete pollen/parse.rose bench/competition/src/int_loop.rose 2>&1 >/dev/null | grep -E "Elapsed|Maximum resident"
/usr/bin/time -v $M rir bench/competition/src/int_loop.rose 2>&1 >/dev/null | grep -E "Elapsed|Maximum resident"

# AOT (refus)
$M aot pollen/parse.rose -o /tmp/opencode/pollen.elf        # -> "hors sous-ensemble natif", rc=1

# Équivalence RIR (banc 6/6)
bash /tmp/opencode/banc66.sh                                 # -> 6 IDENTIQUE + 2 NATIF_ECHEC

# Front-end natif sur gros source
/usr/bin/time -v $M rir pollen/parse.rose 2>&1 >/dev/null | grep -E "Elapsed|Maximum resident"
```

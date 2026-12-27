# Correctif — « SEGFAULT du forward-ref » du compilateur Rose 0.1.98

**Date** : 27 décembre 2026
**Fichier** : `compilateur/moteur_complet.rose`
**Binaire de test** : `/tmp/opencode/release_fix86/moteur.elf` (C0, 22/12)
**Test** : `moteur.elf rir compilateur/moteur_complet.rose` → doit produire un RIR sans segfault.

## Résumé

Le « segfault au-delà de 200 fonctions en forward-ref » n'était PAS une limite
du forward-ref. Deux bugs distincts produisaient les symptômes observés :

| # | Symptôme | Cause racine | Correctif |
|---|----------|--------------|-----------|
| A | « dumped core » / processus tué sur les gros sources | Résolution des noms en O(n²) **temps ET mémoire** : `sc_index` concaténait `"@structure:"`+nom **à chaque itération** d'un balayage linéaire de `$fnoms`, appelé pour CHAQUE opération binaire et CHAQUE argument ; + 2 balayages complets par site d'appel → des milliards d'allocations retenues par le GC → RSS 43-63 Gio → **OOM-kill noyau/earlyoom** | Tables globales natives O(1) (pattern `$g5_fnmap`), construites une fois par compilation, 5 sites de scan remplacés |
| B | `Fonction 'g5_load' inconnue` (et `g5_framesize` dans shard 0) sur le source complet | Un **typo `and`/`or`** (opérateurs anglais au lieu de `et`/`ou`, patch réciproque non commité du 26-27/12, ligne ~21 050 dans `g5_eval`) désynchronise le parseur : `and` est pris pour un identifiant, la récupération d'erreur **avale les définitions `fn` suivantes** (dont `fn g5_load`, ligne 21 693) → jamais enregistrées dans `$fnoms` → « inconnue » au premier site d'appel vérifié | `and`/`or` → `et`/`ou` (1 ligne) |

Le bug B explique l'échec reproductible du source complet (mesure : 40 min de
compilation puis `Rose : erreur — [Ligne 17489] Fonction 'g5_load' inconnue`,
rc=1 — PAS de segfault). Le bug A explique les « dumped core » : le journal du
noyau montre des OOM-kills de `moteur.elf`/`moteur_0199_fix` à 43-63 Gio RSS
(26/12 18:20-20:07, 27/12 01:34, 27/12 09:55:50 — `Out of memory: Killed
process ... total-vm:134222536kB, anon-rss:63017176kB`). Un processus tué par
l'OOM-killer ressemble à un segfault pour un observateur.

## Preuves mesurées (27/12/2026)

### Bug A — O(n²) temps + mémoire (binaire C0 du 22/12, fichiers synthétiques)

Chaînes de forward-ref `f0 → f1 → … → fN` (définies APRÈS usage) :

| N fonctions | lignes | temps | RSS max |
|------------:|-------:|------:|--------:|
| 100 | 400 | < 1 s | ~11 Mo |
| 200 | 800 | 0,47 s | 21 Mo |
| 500 | 2 000 | 2,83 s | 77 Mo |
| 2 000 | 8 000 | 46,2 s | 785 Mo |
| 8 000 | 32 000 | 804 s | 10,7 Gio |

× 4 de taille → × 16 de temps et de mémoire = **O(n²)** confirmé. 2 000
fonctions en forward-ref compilent donc TRÈS BIEN : la « limite à 200
fonctions » était un artefact (mesures faites sous charge parallèle → OOM-kill).

Décomposition du coût (t_fwd_2000 : 47 s de vérification pour 4 000 binops) :
chaque binop appelle `sc_est` → `sc_index` qui balaye `$fnoms` (2 000 entrées)
en concaténant `"@structure:" + nom` À CHAQUE ITÉRATION ≈ 2-3 µs/itération
→ 4 000 × 2 × 2 000 ≈ 1,6 × 10⁷ concaténations ≈ 40 s + ~0,8 Gio de churn GC.
Extrapolation source complet (1,35 Mo, ~1 900 fonctions, dizaines de milliers
de binops + sites d'appels) : des milliards d'itérations, plusieurs Gio retenus
→ OOM-kill sous charge (journal noyau : 43-63 Gio).

Tables natives O(1) (mesuré, binaire AOT) : 20 000 lookups sur 5 000 clés =
**0,10 s** (vs 282 s + 18,7 Gio pour la table interprétée à scan linéaire).

### Bug B — le typo `and`/`or` avale les définitions

Reproduction minimale (binaire C0) :

```rose
fn alpha() -> entier { retour beta(1) }        # forward-ref vers beta
fn gamma() -> entier {
  $x = 2
  si ($x >= 1 and $x <= 5) { retour 1 }        # <-- "and" anglais : TYPO
  retour 0
}
fn beta($y: entier) -> entier { retour $y + 1 } # DÉFINITION AVALÉE
>> chaine(alpha())
```

→ `Rose : erreur — [Ligne 2] Fonction 'beta' inconnue` (beta est définie plus
bas, mais le parseur désynchronisé par `and` n'a pas enregistré sa définition).
Avec `et`/`ou` : compile (RIR produit).

Sur le source complet : le typo (ligne 21 254, dans `g5_eval`, ajouté par le
patch « réciproque Granlund-Montgomery » non commité) avale `fn g5_load`
(ligne 21 693) → `Fonction 'g5_load' inconnue` au premier appel vérifié
(ligne 17 489, dans `g5_alloc_inline`). Le RIR du 22/12 (dernier build réussi)
contient bien `fonction g5_load` : la régression est bien le typo du 26-27/12.

## Correctif (dans `compilateur/moteur_complet.rose`)

### 1. Bug A — tables globales nom → index (O(1))

Même pattern que `$g5_fnmap` (commit 8529eec1) : tables natives du runtime
(`table()` / `inserer` / `cle_existe` / `$t[$k]`), **globales**, mutées en
place, construites UNE fois par compilation après le parse
(`lsrc_lire_programme_reg`), avant tri/repli/vérification.

- `$lsrc_fnmap` : `nom@generation` → index de la PREMIÈRE occurrence
  (sémantique identique au balayage d'origine).
- `$lsrc_fnmap2` : `nom#k@generation` → index du k-ième homonyme (surcharges,
  chaînées dans l'ordre de `$fnoms`).
- `$lsrc_strmap` : `@structure:Nom@generation` → index (structures).
- `$lsrc_fngen` : `g` → génération courante (incrémentée à chaque
  compilation : les clés périmées des compilations précédentes — REPL,
  debug-lenteur — ne sont jamais relues).

Helpers : `lsrc_gen()`, `lsrc_fn_pos($nom)`, `lsrc_fn_cands($nom, $cands)`
(liste de sortie PASSÉE EN PARAMÈTRE, règle G5), `lsrc_str_pos($nom)`.

5 sites de scan linéaire remplacés par des lookups O(1) :
1. `sc_index` (structures) — appelé par `sc_est` pour CHAQUE binop et par
   `sc_compat` pour chaque argument : le site le plus chaud. Repli
   balayage (concaténation sortie de la boucle) si tables jamais construites.
2. Scan « est-ce une fonction ? » (`estfn`, identifiant Employé comme valeur).
3. + 4. Les deux scans `$sel` (appel d'une VALEUR fonction / HOF).
5. Scan des candidats (surcharges) + scan « première occurrence » (`$pos`)
   de la résolution d'appel — deux balayages complets de `$fnoms` PAR APPEL.

Contraintes du runtime respectées (mesurées, voir `g5_next`) :
- **Jamais de réaffectation d'une globale dans une fonction** : le front-end
  allouerait un slot LOCAL qui ombre le global → décombres de pile → SIGSEGV
  rc=139. Les tables sont créées en top-level et MUTÉES en place
  (`inserer`/`supprimer`).
- **Lecture de valeur : `entier(chaine($t[$k]))` JAMAIS `entier($t[$k])`** :
  l'indexation directe d'une valeur de table segfaulte le code AOT
  (mesuré : `tv_a`/`tv_c` rc=139 « Segmentation fault (core dumped) » ;
  `tv_i`/`tv_j`/`tv_k` rc=0). C'est le pattern déjà utilisé par `$g5_fnmap`
  (`chaine($g5_fnmap[$nom])`) et `$tas` (`chaine($tas[$tas_ad])`).

### 2. Bug B — le typo

```rose
# AVANT (désynchronise le parseur, avale fn g5_load) :
} sinon si ($p >= 2 and ($t[$p - 2] == "entier" or $t[$p - 2] == "n" or ...)) {
# APRÈS :
} sinon si ($p >= 2 et ($t[$p - 2] == "entier" ou $t[$p - 2] == "n" ou ...)) {
```

Seule occurrence réelle dans le source (les autres ` and `/` or ` sont dans
des chaînes littérales). Scan anti-opérateurs-anglais : plus aucun `if`/`then`/
`else`/`while`/`not`/`xor` hors chaînes/commentaires.

## Validation

1. **Reproduction mini bug B** : `and` avale la définition suivante →
   « Fonction 'beta' inconnue » ; avec `et`/`ou` → RIR OK.
2. **Sémantique des tables (run mode)** : valeurs exactes (42+7=49),
   `supprimer` effectif, génération effective (clé périmée non relue :
   `lsrc_fn_pos("alpha")` = 0 après changement de génération), chaînage des
   surcharges (`alpha#2` → 3ᵉ index).
3. **Performance tables natives (AOT)** : 20 000 lookups / 5 000 clés = 0,10 s.
4. **Non-régression forward-ref** : `t_fwd_100.rose` (100 fonctions en
   forward-ref) compile avec le binaire C0 (rc=0) — le binaire compile le
   source comme donnée ; le correctif des tables s'appliquera au moteur
   reconstruit depuis le source corrigé.
5. **Source complet** : `moteur.elf rir compilateur/moteur_complet.rose`
   (source corrigé) — voir preuve ci-dessous.

## Ce qui reste (hors périmètre segfault)

- **Lexer O(n²) en TEMPS** (pas mémoire) : `$src[$i]` par caractère, chaque
  accès recopie le préfixe (backend G5). ~20-40 min pour 1,35 Mo. Correctif
  possible par tranches de 64 caractères (pattern SH-OPT / `mc_hashes`) :
  × 64 plus rapide. Non inclus : le segfault (OOM) vient du bug A, pas du lexer.
- **Shard 0 du build shardé** : échec « `g5_framesize` inconnue » — même
  classe de symptôme (définition présente, non enregistrée) ; `shard_0.rose`
  est équilibré en accolades (l'« déséquilibre » initial était un artefact de
  mon scanner). Cause non identifiée — outillage de shards du parent
  (`decouper_shards.py`), hors périmètre du test monolithique.
- **`entier($t[$k])` segfaulte le code AOT** (bug runtime G5 distinct,
  `g5_emit_idx`) : contourné partout par `entier(chaine($t[$k]))`. À
  corriger dans `g5_emit_idx` si quelqu'un lit des valeurs de table en natif.

## Preuve de compilation du source complet

(rempli après exécution du test — voir `/tmp/opencode/segfault_fix/fixed2.log`)
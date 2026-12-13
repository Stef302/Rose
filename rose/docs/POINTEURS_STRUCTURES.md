# Pointeurs, adresses mémoire et structures en Rose

**Constat daté : 13/12/2026.** État de la conception et de l'implémentation
dans le moteur auto-hébergé (`compilateur/moteur_complet.rose`).

## 1. Pourquoi

Les couches basses de l'appareil (UI de la calculatrice, pilotes, tampons
binaires) sont écrites en C précisément parce que Rose n'offre ni pointeurs ni
structures : une structure immutable coûte O(N²) à modifier (cf.
`MANQUES_LANGAGE_0198.md` § 4b). Ces primitives manquent aussi à la refonte
des cadres et à l'émission binaire.

Le but n'est pas de changer le modèle exact de Rose (entiers illimités,
rationnels, flottants, irrationnels, complexes restent intacts) : c'est
d'ajouter une **zone bas niveau, explicite et unsafe**, pour manipuler de la
mémoire.

## 2. Syntaxe retenue

```
structure Point {
  x: entier,
  y: entier
}
```

| Forme | Sens |
|---|---|
| `structure Nom { champ: type, ... }` | déclare une structure (niveau supérieur) |
| `pointeur<T>` | type pointeur vers `T` |
| `Nom { champ: expr, ... }` | littéral de structure : alloue et initialise |
| `$p.champ` | lecture d'un champ (auto-déréférencement d'un pointeur) |
| `$p.champ = $v` | affectation d'un champ |
| `@$x` | adresse de `$x` |
| `@$p.champ` | adresse d'un champ |
| `*$p` | déréférencement (lit la cellule pointée) |
| `*$p = $v` | affectation par déréférencement |
| `$p + $n`, `$p - $n` | arithmétique de pointeur, en éléments |
| `$p - $q` | distance entre deux pointeurs, en éléments (entier) |
| `$p == $q`, `$p != $q` | comparaison d'adresses |

`$p + $n` avance de `$n` **éléments** du type pointé : `sizeof(Point)` = nombre
de champs pour `pointeur<Point>`, 1 pour `pointeur<entier>`. La multiplication
a lieu à la compilation quand la taille du type est connue.

`@` et `*` en position préfixe n'existaient pas dans les expressions : `@` ne
servait qu'à la boucle `@ (cond) { }` en position d'instruction, `*` qu'à la
multiplication binaire. Le `.` existait déjà comme jeton (il ne servait qu'aux
flottants, qui sont lexés d'un bloc).

## 3. Modèle mémoire

- **Tas** (« arena ») plat de cellules, une valeur Rose par cellule.
- **Adresse** = entier non négatif, opaque. `0` = adresse nulle.
- Allocation par **bosse** (bump) : `tas_allouer(n)` rend l'adresse de `n`
  cellules consécutives ; **aucune libération en v1** (le tas ne réutilise
  pas les cellules).
- Une **structure** occupe une cellule par champ, dans l'ordre de
  déclaration : le champ d'ordinal `i` est à `adresse + i`.
- Une **valeur de structure** EST l'adresse de sa première cellule :
  l'affectation copie l'adresse (sémantique de référence, alias documenté,
  comme un `T *` en C).
- `pointeur<T>` = adresse d'un `T`.

Primitives (explicitement unsafe, préfixe réservé) :

| Primitive | Sens |
|---|---|
| `tas_allouer(n)` | réserve `n` cellules, rend l'adresse de la première |
| `tas_lire(a)` | lit la cellule d'adresse `a` |
| `tas_ecrire(a, v)` | écrit `v` dans la cellule d'adresse `a` |
| `tas_case_lire(a, i)` | lit la cellule `a + i` |
| `tas_case_ecrire(a, i, v)` | écrit `v` dans `a + i`, rend `a` |

Sous G5, ces primitives sont des routines AArch64 réelles : `tas_allouer`
alloue dans le tas natif (même allocateur que les listes), `tas_lire` et
`tas_ecrire` font un `ldr`/`str` 64 bits. Une adresse est alors un entier G5
ordinaire dont la valeur est `adresse_native / 8` : `+1` avance d'une cellule
de 8 octets, exactement comme l'arithmétique de pointeur en source. Sous
l'interpréteur RIR, le tas est une table globale adresse → valeur, et les
adresses sont des indices de cellules. Les valeurs numériques d'adresses ne
sont donc **pas** comparables entre deux moteurs ni entre deux exécutions :
elles sont opaques (voir § 7).

## 4. Types et exactitude

- `pointeur<T>` et les structures sont des **types nominaux** : jamais
  acceptés par les opérations numériques ordinaires (`+ - * / % ^`), sauf
  `+`/`-` de pointeur explicitement définis ; seule la conversion
  entier ↔ pointeur est tolérée (adresse brute, zone unsafe).
- `Point` (nom de structure) et `pointeur<Point>` sont compatibles à
  l'affectation, au passage d'argument et au retour ; `pointeur<entier>` et
  `entier` sont compatibles aussi (une adresse EST un entier) mais c'est la
  **zone unsafe** : `0` = adresse nulle, tout entier forgé peut planter.
- Les opérations refusées le sont **explicitement** par le vérificateur :
  `*` `/` `%` `^` sur un pointeur, ordre `< <= > >=` entre pointeurs,
  arithmétique sur une valeur de structure.
- Les maths exactes ne passent jamais par le tas : `1/3 + 1/6` reste
  `1/2` exact, les pointeurs ne sont pas des nombres.
- `@$x` sur une **variable scalaire** est refusé en v1 : un scalaire Rose est
  une liaison immuable, pas une cellule adressable. Les cibles adressables
  sont les structures, les pointeurs et les champs.

## 5. Représentation en RIR

Aucun nouvel opcode : les primitives sont des `call` ordinaires, donc tous
les backends qui savent déjà émettre `call`, `add`, `mul`, `sub`, `divf` et
`cst` les exécutent.

```
$p = Point { x: 1, y: 2 }
```
se dégrade en une seule expression imbriquée (l'écriture d'un champ rend le
bloc, d'où l'imbrication) :
```
(app tas_case_ecrire
  (app tas_case_ecrire
    (app tas_allouer (n 2))
    (n 0) (n 1))
  (n 1) (n 2))
```

- lecture de champ `$p.x` → `(app tas_case_lire <p> (n <décalage>))`
- écriture de champ `$p.x = v` → `expr (app tas_case_ecrire <p> (n <décalage>) <v>)`
- adresse de champ `@$p.x` → `(bin + <p> (n <décalage>))`
- `@$s` (structure) → la variable elle-même (elle porte déjà l'adresse)
- `*$p` → `(app tas_lire <p>)` ; `*$p = v` → `expr (app tas_ecrire <p> <v>)`
- `$p + n` → `(bin + <p> (bin * <n> (n <taille>)))` (`<taille>` omis si 1)
- `$p - n` → idem avec `-`
- `$p - $q` → `(bin div (bin - <p> <q>) (n <taille>))`
- `$p == $q` → `(bin == <p> <q>)` (les adresses sont des entiers)

L'abstraction RIR (forme optimisée `slot`) n'est **jamais** employée pour une
opération de pointeur : la mise à l'échelle par la taille de l'élément vit
dans l'émetteur AST, donc `$p ± n` est toujours émise sous sa forme AST
complète (`affect_ast`), jamais sous la forme abrégée `(bin + slot entier N)`.

## 6. Backends

| Backend | État |
|---|---|
| Interpréteur RIR (self-host) | primitives `tas_*` implémentées (table d'arène) |
| G5 (ELF AArch64 self-host) | routines `tas_*` émises (`ldr`/`str`/bump) |
| ARM Thumb (calculatrice) | non couvert en v1 : les primitives mémoire n'ont pas de routine Thumb |

## 7. Limites de la v1

- Pas de libération (pas de `libérer`), donc fuite assumée du tas.
- `@$x` sur un scalaire refusé (voir § 4).
- Pas de déclaration locale typée `$x: T = …` (règle Rose existante) : pour
  fixer un type, annotez un paramètre ou un retour de fonction.
- `*` sur un `pointeur<Structure>` refusé : une structure EST déjà une
  référence ; `@` d'un champ de type structure ou pointeur refusé aussi.
- Pas de pointeur vers un élément de liste.
- Pas de structures génériques, ni d'imbrication de listes de structures.
- Les adresses sont opaques : les afficher ou les comparer entre deux
  exécutions n'a pas de sens.
- Les primitives `tas_*` sont incompatibles avec l'exécution réversible
  (l'état du tas n'est pas journalisé) : refus explicite sous `rev_actif`.
- Une adresse forgée (entier quelconque) peut faire planter le binaire G5 :
  c'est une zone unsafe.

## 8. Exemples

```
structure Point { x: entier, y: entier }

$p = Point { x: 3, y: 4 }
>> $p.x                 # 3
$p.x = 10
>> $p.x                 # 10

$q = $p                  # même adresse (pointeur<Point>)
>> $q.x                 # 10 (même bloc)
$q.y = 20
>> $p.y                 # 20

$n = @$p.x              # pointeur<entier> vers la cellule du champ
>> *$n                  # 10
*$n = 7                 # écrit la cellule pointée
>> $p.x                 # 7

$m = $n + 1             # champ suivant (cellules contiguës)
>> *$m                  # 20
```

## 9. Codes d'erreur (vérificateur)

- `Structure 'X' inconnue` : littéral ou type de structure non déclaré.
- `Champ 'c' absent de la structure X`.
- `Champ 'c' fourni deux fois`.
- `Champ 'c' manquant dans le littéral X`.
- `Opération ... interdite sur un pointeur`.
- `Adresse d'une valeur non adressable` / `adresse d'un scalaire non supportée`.
- `Déréférencement d'un X, pointeur attendu`.

## 10. État de l'implémentation (13/12/2026, moteur auto-hébergé)

| Couche | Où | État |
|---|---|---|
| Lexeur | `lsrc_car`/jetons | **aucun jeton nouveau** : `@`, `*`, `.`, `{`, `}`, `:`, `;` existaient déjà |
| Analyseur | `lsrc_typex`, `lsrc_unai`, `lsrc_post`, `lsrc_instruction`, `lsrc_def_structure` | `structure`, `pointeur<T>`, littéraux, champs, `@`, `*`, écritures par champ/déréf |
| Registre | `sc_index`, `sc_champ_*`, `sc_taille`, `sc_compat` | structure = pseudo-fonction `@structure:Nom` dans `$fnoms`/`$fparams` |
| Vérifieur | `lsrc_ce_raw`, `lsrc_check_bin`, `lsrc_check_instr` | types nominaux, compatibilité structure ↔ pointeur, refus explicites |
| RIR | `lsrc_em_ast_expr`, `lsrc_rir_instr`, `lsrc_em_abstrait` | dégradation en primitives `tas_*` (aucun opcode nouveau), formes documentées § 5 |
| Interpréteur | `call_prim` | `tas_*` sur table d'arène globale ; refus en mode réversible |
| G5 (ELF AArch64) | routines 990011..990019 | `ldr`/`str`/allocation native ; dispatch `$g5_RL[49..53]` |
| ARM Thumb | `emetteur_thumb_arm.rose` | non couvert : aucun runtime mémoire Thumb |

Tests : `tests_pointeurs/` (17 programmes + `lancer.sh` interpréteur +
`lancer_aot.sh` natif), plus la non-régression `tests_pointeurs/corpus.sh`
sur `tests_selfhost/` et `jardins/tests/` (TSV comparables).

## 11. Limites connues et travail restant

- ARM Thumb : les primitives `tas_*` n'ont pas de routine Thumb (la
  calculatrice ne peut pas encore s'en servir).
- `comp-nu` (`abaisser_nu.rose`) : un appel `tas_*` est signalé
  `appel_non_resolu` et vaut 0.
- JIT de boucles chaudes et REPL : ne connaissent pas les nouvelles formes.
- Pas de libération, pas de pointeur vers un élément de liste, pas de
  `@` sur un scalaire.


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
- **Adresse** = entier non négatif, index de cellule. `0` = adresse nulle.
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

Sous G5, ces primitives sont des routines AArch64 réelles : `tas_allouer`
fait une allocation dans le tas natif (même allocateur que les listes),
`tas_lire`/`tas_ecrire` font un `ldr`/`str` 64 bits. Les adresses sont des
entiers G5 ordinaires dont la valeur est `octet/8` : `+1` avance donc d'une
cellule de 8 octets, exactement comme l'arithmétique de pointeur en source.
Sous l'interpréteur RIR, le tas est une table globale indexée par l'adresse.

## 4. Types et exactitude

- `pointeur<T>` et les structures sont des **types nominaux** : jamais
  convertis implicitement en nombres, jamais acceptés par `+ - * / % ^`
  ordinaires (sauf `+`/`-` de pointeur explicitement définis).
- `Point` (nom de structure) et `pointeur<Point>` sont compatibles à
  l'affectation, au passage d'argument et au retour ; `pointeur<entier>` et
  `entier` ne le sont pas.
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
se dégrade en :
```
  %t0 = call $tas_allouer @c2        # 2 champs
  %t1 = call $tas_ecrire %t0 @c1     # x (décalage 0)
  %t2 = call $tas_ecrire (%t0 + 1) @c2   # y (décalage 1)
```

- lecture de champ `$p.x` → `add.z` (base + décalage) puis `call $tas_lire`
- écriture de champ `$p.x = v` → `add.z` puis `call $tas_ecrire`
- adresse de champ `@$p.x` → `add.z` seul
- `@$s` (structure) → la variable elle-même (elle porte déjà l'adresse)
- `*$p` → `call $tas_lire`
- `$p + n` → `mul.z` par la taille de l'élément puis `add.z`
- `$p - $q` → `sub.z` puis `divf.z` par la taille de l'élément
- `$p == $q` → `cmp.eq.z` (les adresses sont des entiers)

## 6. Backends

| Backend | État |
|---|---|
| Interpréteur RIR (self-host) | primitives `tas_*` implémentées (table d'arène) |
| G5 (ELF AArch64 self-host) | routines `tas_*` émises (`ldr`/`str`/bump) |
| ARM Thumb (calculatrice) | non couvert en v1 : les primitives mémoire n'ont pas de routine Thumb |

## 7. Limites de la v1

- Pas de libération (pas de `libérer`), donc fuite assumée du tas.
- `@$x` sur un scalaire refusé (voir § 4).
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

$q: pointeur<Point> = $p
>> (*$q).x              # 10
$q.y = 20
>> $p.y                 # 20 (même bloc)

$n: pointeur<entier> = @$p.x
$n = 7                  # écrit la cellule pointée
>> $p.x                 # 7

$r = @$p
$s = *$r
>> $s.x                 # 7
```

## 9. Codes d'erreur (vérificateur)

- `Structure 'X' inconnue` : littéral ou type de structure non déclaré.
- `Champ 'c' absent de la structure X`.
- `Champ 'c' fourni deux fois`.
- `Champ 'c' manquant dans le littéral X`.
- `Opération ... interdite sur un pointeur`.
- `Adresse d'une valeur non adressable` / `adresse d'un scalaire non supportée`.
- `Déréférencement d'un X, pointeur attendu`.

# Transformateur `->` et fonction `cvto`

* Constat daté (29/11/2026). Toutes les syntaxes annoncées ici ont été
  **mesurées** avec le moteur Rose reconstruit depuis
  `compilateur/moteur_complet.rose`. Aucune affirmation sans sortie réelle.

## Les deux formes, un seul mécanisme

```rose
# 1. La FONCTION de conversion — le noyau réel
$nombre = cvto($saisie, "entier")     # ou cvto($saisie, entier), mot-clé nu

# 2. Le TRANSFORMATEUR `->` — syntaxe d'utilisation courante
$x = "45"
$x = $x -> entier                     # conversion « à tout moment »
>> "3/7" -> rationnel                 # rationnel EXACT
```

`->` n'est pas un cast de plus : c'est un **transformateur**, applicable à
toute valeur, à tout endroit d'une expression. Il délègue aux mêmes primitives
que le noyau `cvto(element, type)` décrit dans `briques/io/cvto.rose`. Le type
cible s'écrit en mot-clé nu : `entier`, `flottant`, `rationnel`, `chaine`,
`liste`, `table`.

Le résultat du transformateur a un type **statique dynamique** (`?`) : c'est
ce qui rend possible l'affectation `$x = $x -> entier` alors que `$x` avait été
déclaré chaîne (le typage fort de Rose fige normalement la variable à sa
première affectation). Le tag réel est posé à l'exécution par la primitive
déléguée.

## `::` réservé

`::` est **réservé** à un concept futur distinct. Il n'est **pas implémenté**
ici, n'a aucune sémantique de conversion et ne doit pas servir d'alias de `->`.

## Remplace `saisir_entier` / `saisir_flottant` / `entier()` / `flottant()` / `chaine()`

L'entrée est **toujours une chaîne**. La conversion se fait ensuite avec le
transformateur ou la fonction :

```rose
$s = lire_texte("/dev/stdin")     # redirection < fichier
$n = cvto($s, "entier")           # voie fonction
$n = $s -> entier                 # voie transformateur — identique
```

Les anciennes primitives restent disponibles pour compatibilité, mais la voie
canonique est `-> type` / `cvto(valeur, type)`.

### Constat sur l'entrée standard

* `lire_texte("/dev/stdin")` **fonctionne avec une redirection** (`< fichier`)
  mais rend `""` sur un **vrai tube** (`printf … | rose …`) : la primitive lit
  `metadata.len()` = 0 sur un pipe.
* `lire_octets("/dev/stdin")` lit correctement un tube jusqu'à EOF. Le noyau
  fournit donc `cvto_lire_stdin()` qui reconstruit la chaîne en Rose pur et
  retire les fins de ligne. Voir `briques/tests_cvto_stdin.rose`.

## Types couverts

| Cible | Depuis | Résultat mesuré |
|---|---|---|
| `entier` | `chaine` | `cvto("42","entier")` → 42 |
| `entier` | `flottant`/`rationnel` | **troncature vers zéro** : `3.9 -> entier` → 3, `(3/7) -> entier` → 0 (via `partie_entiere`, car `entier(3.9)` est un piège du moteur) |
| `flottant` | `chaine`, `entier`, `rationnel`, `flottant` | valeur exacte (les flottants du moteur self-hosté sont des rationnels internes) |
| `rationnel` | `chaine` | analyse `a/b` en entiers exacts + `pgcd`, **jamais de flottant binaire** : `"3/7" -> rationnel` → 3/7, `"6/14"` → 3/7 |
| `rationnel` | `entier` | `n/1` (rationnel exact) |
| `chaine` | tout type supporté | `chaine(42)` → "42" |
| `liste` | `chaine` | découpage sur la virgule : `"a,b,c" -> liste` → `["a","b","c"]` |
| `table` | — | **refusé**, cause nommée |

`chaine()` d'un flottant rend sa forme rationnelle interne (ex. `chaine(3.5)`
→ "7/2" dans le moteur self-hosté) : les tests comparent donc le TYPE ou la
valeur, pas cette sérialisation.

## Refus explicites — jamais de faux succès

* Forme fonction : `cvto` rend `"ERREUR cvto: <cause>"`, détectable par
  `cvto_est_refus(v)` ; `cvto_cause(v)` renvoie la cause.
* Forme `->` : refus **statique** au vérificateur, erreur nommée.

Causes nommées : type cible inconnu ; `table` ; flottant → rationnel
(reconstruction binaire = faux succès) ; rationnel mal formé (numérateur ou
dénominateur vide, barres multiples, caractère non numérique, dénominateur
nul) ; `-> rationnel`/`-> liste` depuis une chaîne NON littérale (l'analyse est
faite à la compilation — voir la limite ci-dessous).

## Limites techniques mesurées (transparence)

1. `fraction(n,d)` a une signature dans le moteur self-hosté mais **aucune
   primitive d'exécution** (rend vide). Le noyau construit donc le rationnel
   exact avec `flottant("n/d")` **après réduction par pgcd** — aucun flottant
   binaire n'intervient.
2. L'analyse `"a/b"` du transformateur est faite à la **compilation** : elle
   couvre les littéraux (`"6/14" -> rationnel`). Depuis une variable, utiliser
   la forme fonction `cvto($s, "rationnel")`.
3. Le moteur self-hosté perd la payload des locales dans un même fichier au
   delà d'environ 35 appels de `cvto` de types variés : la batterie est donc
   divisée en `briques/tests_cvto.rose` (35 cas) et
   `briques/tests_cvto_stdin.rose` (3 cas d'entrée réelle).
4. Le backend G5 n'a pas été modifié : le nœud `cvto` est traduit en RIR
   **avant** l'émission, en primitives déjà couvertes (`app entier`,
   `app flottant`, `app chaine`, `app partie_entiere`) ou en littéraux
   `(f n/d)` / `(lst …)`. Aucun nouveau signe ni aucune nouvelle routine
   machine n'a été introduit.

## Fichiers et commandes

```bash
# Vérification (moteur self-hosté modifié)
rose compilateur/moteur_complet.rose verif compilateur/moteur_complet.rose
rose compilateur/moteur_complet.rose verif briques/tests_cvto.rose

# Batterie (35 cas) — entrée sur tube
printf '45\n' | rose compilateur/moteur_complet.rose briques/tests_cvto.rose

# Entrée réelle (3 cas, tube)
printf '45\n' | rose compilateur/moteur_complet.rose briques/tests_cvto_stdin.rose

# Exemple canonique lire_texte (redirection)
rose compilateur/moteur_complet.rose briques/tests_cvto_lire_texte.rose < entree.txt
```

* `briques/io/cvto.rose` — noyau Rose pur.
* `briques/tests_cvto.rose`, `tests_cvto_stdin.rose`,
  `tests_cvto_lire_texte.rose` — démonstrations.
* `compilateur/moteur_complet.rose` — greffe du transformateur (parseur,
  vérificateur, émission RIR) et tolérance des valeurs dynamiques dans les
  appels/casts.

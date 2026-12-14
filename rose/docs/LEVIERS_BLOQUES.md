# Leviers structurels de vitesse : ce qui est possible, ce qui est bloqué (preuves)

Constat daté du 14/12/2026, moteur auto-hébergé de ce dépôt. Chaque affirmation
ci-dessous est une MESURE rejouée sur cette machine, pas une supposition.

## 1. Registre d'objets natifs (levier 2) : BLOQUÉ par le langage

L'idée : une liste-valeur devient un identifiant « l:<id> » vers une vraie
liste native mutée en place (joindre O(1) amorti, lecture O(1)) ; idem pour les
tables. Elle exige de ranger des listes DANS un conteneur global.

Mesures (oracle Rust 0.1.93, `rose run`) :

| Forme essayée | Résultat mesuré |
|---|---|
| `$x = [[""]]` puis `$x[0]` dans une fonction | `Rose : erreur — Variable 'x' utilisée sans valeur` |
| `$x = [fait_liste()]` (fonction rendant `liste<chaine>`) | même erreur |
| `$x = [lire_octets("/dev/null")]` | même erreur |
| `$x = [table()]` | **accepté** (seul conteneur d'objets admis) |
| `fn f() { $x = [[""]] … }` (local) | `Listes de listes non supportées pour l'instant` |
| `joindre($x[1][0], "a")` où `$x[1][0]` vient d'une table | `joindre: une liste est attendue, reçu ?` |
| `fn g($x: chaine)` appelé avec `$t[0]` | `Argument de g: ? reçu, chaine attendu` |

Conclusion : `liste<liste<T>>` n'existe pas dans le langage, et une valeur
sortie d'une table est typée `?`, qu'aucune opération de liste n'accepte
(seule `chaine()` convertit `?`). Aucun registre d'objets listes n'est donc
exprimable sans ÉTENDRE le langage et le vérificateur : ce serait une
divergence de parité avec l'oracle Rust, qui reste la référence. Le levier 2
tel que conçu est impossible sous cette contrainte ; il faudrait d'abord
étendre `liste<liste<T>>` (front-end, vérificateur, backend G5, oracle).

## 2. Chaînes par morceaux (rope, levier 4) : même blocage

Une rope est un arbre de morceaux : il faut ranger les morceaux et leurs
enfants dans des listes de listes (ou des tables de listes) -> même limite que
le registre. Approximation implémentable : arène PLATE de morceaux + valeur
« s:<n>:<id> » portant la longueur, reconstruite à la demande. Elle garde un
O(n) par concaténation sur l'en-tête et exige de modifier TOUTES les
opérations de chaîne (indexation, comparaison, impression) ; non mesurée ici.

## 3. Ce qui a été mesuré sur Levenshtein (banc strict)

Même source Rose (DP deux lignes, chaînes de 300/280 caractères, 6 répétitions),
taskset, 6 échantillons entrelacés, sources salées :

| moteur | temps | rapport à Rust | RSS |
|---|---:|---:|---:|
| Rust oracle | 0,4195 s | 1,00 | 10,6 Mio |
| Rose auto-hébergé (interpréteur) | 428,58 s | ×1022 | **49 550 Mio** |
| ELF natif direct du même source | 0,0977 s | **×0,24** | 48 Mio |

Le RSS de l'interpréteur (49,5 Gio) s'explique par la représentation des listes :
une liste-valeur est une CHAÎNE (« l:<n>#id|<len>:<élément>|… ») ; chaque ajout
recopie la liste entière et les anciennes copies restent partagées par
l'internement des littéraux. 4000 ajouts dans une liste = 317 Mio mesurés.

## 4. Exactitude du chemin natif (corrigée / restante)

Le natif G5 porte +, −, comparaison et affichage des grands entiers, mais :

* `*` n'a pas de multiplication multi-limbes (le produit i64 est enveloppé) ;
* `chaine(<grand entier>)` n'est pas couvert par la routine de conversion ;
* `%` n'a pas de modulo grand entier / petit diviseur.

Le mode `run` AOT se REPLIE donc sur l'interpréteur dans ces cas (résultat
exact, lent) : c'est le plafond mesuré du domaine `exact` et de Levenshtein
tant que ces trois routines natives n'existent pas.

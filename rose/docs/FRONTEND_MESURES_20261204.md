# Front-end : mesures du 04/12/2026 (moteur 0.1.98)

## Ce qui a été fait et mesuré

Remplacement de l'accumulateur `$topb = $topb + morceau` (une concaténation
par instruction, O(n²) car le `+` du runtime GPL copie les deux chaînes) par
une liste de morceaux jointe en O(n log n) via `lsrc_rnat_join`, qui existait
déjà dans le fichier mais n'était pas utilisée ici.

| Instructions | Avant | Après |
|---|---|---|
| 1 100 | 346 ms | 310 ms |
| 2 200 | 1 554 ms | 1 396 ms |
| 4 400 | 6 197 ms | 5 946 ms |
| 8 800 | 28 929 ms | 26 317 ms |

**Gain mesuré : ~10 %. Le facteur reste quadratique** (×4,5 / ×4,0 / ×4,7 par
doublement). Ce n'était donc PAS le goulot principal.

## Ce qui a été éliminé par la mesure

Chaque opération candidate a été mesurée isolément sur 10 000 à 80 000
itérations, et **aucune n'est quadratique** :

| Opération | 10 000 | 40 000 | Verdict |
|---|---|---|---|
| `joindre` sur une liste | 4 ms | 2 ms | O(1) amorti |
| liste passée en paramètre et rendue | 5 ms | 3 ms | O(1) |
| `sous_chaine` courte | 4 ms | 4 ms | O(1) |
| `inserer`/`cle_existe` sur table | 5 ms | 3 ms | O(1) |
| tri des fonctions par nom (sélection) | 21 ms | 10 ms | négligeable |

## Ce qui a été identifié comme quadratique

- **Une instruction très longue** (`$v = 1 + 1 + … ` 8 000 fois) : 2 842 ms,
  et débordement de pile.
- **Beaucoup d'instructions courtes** (8 800) : 10 460 ms — le même coût que
  les mêmes instructions sur une seule ligne (10 114 ms), donc le coût suit
  le **nombre d'instructions × taille totale**, pas la mise en lignes.

Le coût est donc dans une **relecture du programme entier par instruction**,
pas dans les primitives. Deux boucles en O(d²) sur la longueur d'un index sont
visibles dans `lsrc_replier_chaine` et `lsrc_parcourir` :
`$cur = $cur + $cs[$j]` construit l'index caractère par caractère.

## État honnête

- Le correctif de jointure est **conservé** (10 % de gain réel, sortie RIR
  **octet pour octet identique** : md5 `fe1c8d35…` avant et après).
- Le front-end reste quadratique : **non résolu**. Il faudrait instrumenter la
  boucle principale (un build C0 de 30 min par essai) pour localiser la
  relecture exacte.
- Parité inchangée : 142 tests, 140 conformes, 0 divergents, 2 bloqués, RC=0.

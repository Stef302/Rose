# Cause racine des O(n²) : listes sérialisées en chaînes (03/12/2026)

> Constat daté, re-mesurable. Binaire `rose/target/release/moteur.elf`,
> Rose 0.1.98, sha256 `080893f4…`. Aucun chiffre n'est extrapolé.

## 1. Représentation réelle

`compilateur/moteur_complet.rose:5296-5340` :

```rose
fn item_enc($v: chaine) -> chaine { retour chaine(longueur($v)) + ":" + $v + "|" }
fn lst_empty() -> chaine { retour "l:0|" }
fn lst_len($l: chaine) -> entier {
  $p = vpay($l)
  $i = body_off($p)
  retour entier(sous_chaine($p, 0, $i))
}
fn lst_body($l: chaine) -> chaine {
  $p = vpay($l)
  $i = body_off($p)
  retour sous_chaine($p, $i + 1, longueur($p))
}
fn lst_append($l: chaine, $v: chaine) -> chaine {
  $p = vpay($l)
  $i = body_off($p)
  retour "l:" + chaine(entier(sous_chaine($p, 0, $i)) + 1) + "|" +
         sous_chaine($p, $i + 1, longueur($p)) + item_enc($v)
}
fn lst_get($l: chaine, $ix: entier) -> chaine {
  $b = lst_body($l)          # copie TOUTE la liste
  $p = 0
  $k = 0
  tant_que ($p < longueur($b) et $k <= $ix) {
    ...                      # avance élément par élément depuis l'index 0
    $p = $j + 1 + $ln + 1
    $k = $k + 1
  }
}
```

Une `liste<chaine>` du moteur n'est donc **pas** un tableau : c'est une
chaîne `l:<compte>|<len>:<valeur>|…`. Conséquences :

- `lst_append` **recopie tout le corps** à chaque ajout : construire N éléments
  coûte O(N²) octets alloués (les ancres ne sont pas libérées) ;
- `lst_get(l, i)` **recopie tout le corps puis balaie les i premiers éléments** :
  O(longueur(l) + i) par lecture ;
- `lst_len` et `body_off` balaient le préfixe à chaque appel.

`eval_expr` (ligne 6130) lit `$tok[$p]` à chaque nœud : avec un RIR de ~30 000
tokens, chaque lecture est un balayage. `lset` (`GOULOT_LSET_0198.md`) et la
boucle d'assemblage RIR ne sont que des manifestations de ce choix de
représentation.

Le moteur le dit lui-même (commentaire ligne ~19290 du même fichier) :
« sous le backend G5, `s[$i]` et `sous_chaine(s, i, j)` REBALAYENT la chaîne
depuis son début (les index sont des points de code, le descripteur stocke
des octets UTF-8) ». Un encodage à offsets de taille fixe ne suffirait donc
pas : l'extraction à un offset élevé resterait linéaire. **Aucune optimisation
de la seule source Rose ne peut rendre l'indexation O(1)** ; il faut changer
la représentation dans le runtime lui-même.

## 2. Mesure directe (protocole A/B, même machine, 100 000 itérations)

Deux programmes identiques sauf l'accès à la liste :

```
$g = [0]                      # 1000 éléments
$i = 0; $s = 0
tant_que ($i < 100000) {
  $s = $s + $g[$i % 1000 + 1]  # A : lecture indexée
  # ou $s = $s + ($i % 1000)   # B : sans lecture
  $i = $i + 1
}
```

| Variante | Durée mur | CPU | RSS | Somme vérifiée |
|---|---:|---:|---:|---:|
| B — sans indexation | **0,37 s** | 0,23 s | 526 672 Ko | 49 950 000 |
| A — 100 000 `lst_get` sur 1 000 éléments | **> 60 s** (`rc=124`, `timeout 60`) | 59,85 s | 503 312 Ko | non affiché (tué) |

Ordre de grandeur : **≥ 160×** entre les deux, pour la même arithmétique.
La lecture indexée est le goulot, pas l'addition ni le modulo.

Conséquence indirecte mesurée : un tri par sélection de 200 noms,
extrait tel quel du front-end (l. 4586), ne termine pas en 300 s **aussi bien**
avec le scan `pris` d'origine qu'avec une table de marquage — parce que les
deux versions font des milliers de lectures `$ordre[$u]` et `$fnoms[$j]` sur
des listes sérialisées. Remplacer l'algorithme ne suffit pas.

## 3. Ce qui en découle pour la voie native

Les optimisations locales déjà mesurées ne peuvent pas atteindre l'égalité
avec C :

| Correctif | Effet mesuré | Pourquoi insuffisant |
|---|---|---|
| jointure équilibrée (mirror de `PATCH_RIR_JOIN_0198`) | mémoire 918 Mo au lieu de 1 224 Mo à 2 000×20 caractères ; temps toujours > 300 s | les appels récursifs relisent la liste sérialisée |
| `lset` sans `si` | aucune amélioration à 200 slots | la copie du corps domine |
| tri à table au lieu du scan `pris` | non concluant | l'indexation sérialisée domine |

La voie native décrite dans `PERF_C_NATIVE_0198.md` §4 est donc la seule
cohérente : représenter la mémoire d'exécution sous forme de **slots
directement indexables** (tableau indexé / registres 64 bits) au lieu d'une
`liste<chaine>` sérialisée, au moins pour les fonctions entièrement entières.
Cela reste **une piste, pas une mesure** : aucun ELF publié n'intègre ce
changement.

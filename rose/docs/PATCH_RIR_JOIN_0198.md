# Correctif RIR 0.1.98 — jointure équilibrée (non appliqué)

> Constat daté : **03/12/2026**. Toutes les vérifications ci-dessous ont été
> faites avec `rose/target/release/moteur.elf` (0.1.98, `080893f4…`) comme
> hôte d'exécution. **Le source versionné `compilateur/moteur_complet.rose`
> n'est PAS modifié** : le patch est livré sous forme de
> `rose/docs/moteur-complet-join-0198.patch` et la copie corrigée a été
> construite hors dépôt dans `/tmp/opencode/rose-0198-fix/`.
> Ce document ne prétend **pas** que le ELF publié change : il ne change pas.

## 1. Deux défauts distincts

### 1.1 `div` sur variables : milieu de jointure faux

`lsrc_rnat_join` (ligne 256 du source) calcule `$m = ($d + $f) div 2`.
`div` sur des variables rend un **rationnel** (`$j div 2` = `1.5` mesuré),
alors que les indices de listes sont tronqués. Mesuré sur 2 000 morceaux de
10 caractères : `longueur(lsrc_rnat_join($p, 1, longueur($p)))` = **0**.

Correctif mesuré (déjà décrit dans `AUDIT_QUADRATIQUE_0198.md` §2) :

```rose
$m = $d + (($f - $d) - (($f - $d) % 2)) div 2
```

Avec ce correctif, la même jointure rend **20 000** caractères, début et fin
`0123456789` — mais en **207 s** sous l'interpréteur (voir §3).

### 1.2 Assemblage RIR : boucle O(n²), et un piège

`moteur_complet.rose:4758-4763` assemble le RIR avec :

```rose
$ls_rir = $outl[1]
$ls_u = 2
tant_que ($ls_u < longueur($outl)) {
  $ls_rir = $ls_rir + "\n" + $outl[$ls_u]
  $ls_u = $ls_u + 1
}
```

**Le remplacement proposé dans l'audit (`lsrc_rnat_join($outl, 1, …)`) est
ERRONÉ** : les morceaux de `$outl` n'ont PAS de `"\n"` initial. Vérifié sur
`fn a… / fn b…` : la sortie RIR est

```
rir
fonction a
  param x entier
...
```

où les retours à la ligne sont **insérés par la boucle**, pas portés par les
morceaux. Une jointure sans séparateur produirait `rirfonction a…` et casserait
le format.

Le patch livre donc une fonction dédiée, avec le milieu corrigé et exactement
n−1 séparateurs :

```rose
fn lsrc_rnat_join_nl($p: liste<chaine>, $d: entier, $f: entier) -> chaine {
  si ($f - $d <= 1) {
    si ($f - $d == 1) { retour $p[$d] }
    retour ""
  }
  $m = $d + (($f - $d) - (($f - $d) % 2)) div 2
  retour lsrc_rnat_join_nl($p, $d, $m) + "\n" + lsrc_rnat_join_nl($p, $m, $f)
}
```

puis, à la place de la boucle :

```rose
retour "OK|" + lsrc_rnat_join_nl($outl, 1, longueur($outl))
```

## 2. Vérifications réelles

| Vérification | Résultat |
|---|---|
| `diff -u` source versionné / copie corrigée | exactement 2 blocs : ajout de `lsrc_rnat_join_nl` + correctif `div`, et remplacement de la boucle (6 lignes → 1) |
| Jointure sur 22 vrais morceaux RIR (sortie de `moteur.elf rir deux.rose`) | `identique=vrai`, `longueurs=354/354` vs la boucle d'origine |
| Jointure sur 100 / 200 / 400 morceaux synthétiques | `egale=vrai` à chaque taille |
| `lsrc_rnat_join` après correctif `div`, 2 000 morceaux | `longueur=20000`, début/fin `0123456789` |

## 3. Ce que le patch n'apporte PAS (mesuré)

- Sous l'interpréteur 0.1.98, une jointure de **2 000 morceaux de 20
  caractères** dépasse 300 s dans **les deux** versions : boucle d'origine
  (`rc=124`, RSS 1 224 592 Ko) et jointure équilibrée (`rc=124`, RSS 918 352 Ko).
  La jointure équilibrée consomme moins de mémoire mais n'est **pas** plus
  rapide ici : les appels récursifs passent la liste par valeur, donc le coût
  d'argument copie annule le gain d'allocation des chaînes.
- Le vrai coût du front-end est ailleurs : nombre de fonctions 100 → 800
  donne 0,05 → 3,77 s et RSS 13 564 → 610 300 Ko, soit ×4 par doublement
  (`GOULOT_LSET_0198.md` et `AUDIT_QUADRATIQUE_0198.md`).
- **Mesure A/B du patch sur le front-end complet** (03/12, `rir` de sources
  générées, mêmes fichiers des deux côtés) :

  | fonctions | moteur publié | moteur corrigé | RSS publié | RSS corrigé |
  |---:|---:|---:|---:|---:|
  | 400 | 0,75 s | 0,69 s | 159 868 Ko | **22 720 Ko** |
  | 800 | 3,56 s | 3,28 s | 609 788 Ko | **60 000 Ko** |
  | 1 600 | 20,12 s | 18,05 s | 2 404 668 Ko | **191 840 Ko** |

  Le correctif divise la mémoire du front-end par **7 à 12,5** et gagne
  ~10 % de temps. Il ne supprime pas la superlinéarité : le tri et les scans
  sur `$fnoms` restent à traiter. C'est un résultat de mémoire, pas une
  accélération « vitesse de la lumière ».
- La compilation C0 de la copie corrigée a été lancée sous
  `MemoryMax=4G CPUQuota=100% timeout 3600` ; résultat à consigner quand elle
  se termine. **Aucun ELF n'est publié à partir de ce patch.**

## 4. Décision

Patch **corrêt pour la justesse** du format RIR et du calcul du milieu, mais
**insuffisant** pour améliorer les performances annoncées. Il ne doit pas être
appliqué au binaire publié sans re-mesure A/B complète et nouvelle publication.

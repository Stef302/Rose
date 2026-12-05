# Pourquoi la compilation lourde self-host est lente — diagnostic mesuré (05/12/2026)

> Constat daté, re-mesurable. Machine GB10, moteur self-host C0 `patched.elf`
> (3 803 300 o) et oracle Rust `/home/clausake/Stefan/ROSE/rose/target/release/rose`.
> Aucun chiffre extrapolé : chaque ligne vient d'une commande exécutée.

## 1. Le fait brut

| Tâche | C0 self-host | Rust (oracle) | Rapport |
|---|---:|---:|---:|
| itérer une liste de 5 000 éléments | **124 128 ms** | 13 ms | ×9 500 |
| itérer une liste de 1 250 éléments | 6 156 ms | — | ×4 pour ×4 → **O(n²)** |
| front-end `rir` de `moteur_complet.rose` (26 764 lignes) | **> 15 min** (tué) | **178 ms** | > ×5 000 |
| compilation C0 COMPLÈTE de `moteur_complet.rose` → ELF | **90 min (timeout, rc=124)** ; autre essai **60 min, 2,0 Gio RSS** | — | — |
| émission C0 d'un RIR de 20 Ko (400 instructions) | 11 844 ms | — | ×4 par doublement → O(n²) |
| émission C0 d'un RIR de 5 Ko (100 instructions) | 658 ms | — | — |
| émission via `emetteur.rose` par le binaire Rust, sur le RIR moteur (1,6 Mo) | — | **> 600 s (timeout)** | — |
| `rir` sur 800 instructions | 192 ms | — | ×4 par doublement |
| `rir` sur 4 000 instructions | 4 945 ms | — | ×4 par doublement |
| boucle d'indexation caractère par caractère, n=10 000 | 398 ms | — | — |
| boucle d'indexation, n=20 000 | 1 464–1 475 ms | — | ×4 → **O(n²)** |

## 2. La cause racine : les primitives `$list[i]` et `$s[i]` sont O(i) sous C0

Sous l'ELF produit par C0, **l'accès indexé est linéaire** :
`$liste[$i]` et `$chaine[$i]` et `sous_chaine($s, $i, $j)` **rebalayent la
structure depuis le début** (listes sérialisées en chaînes `l:<n>|…`,
chaînes recopiées). Sous le moteur Rust, ces accès sont O(1).

Conséquence : **toute boucle qui parcourt un index croissant est O(n²)**.
Le front-end construit des listes parallèles de ~26 000 nœuds
(`$k/$tx/$a/$b/$lg/$ik/$ino/$ie…`) puis les indexe en boucle : chaque passe est
quadratique. Multiplié par le nombre de passes (repli, vérification, émission),
on obtient les dizaines de minutes observées.

Ce n'est PAS la source Rose qui est mal écrite : le même fichier, confié au
moteur Rust (listes O(1)), donne le front-end en **178 ms**.

## 3. Où va le temps (points quadratiques identifiés)

Chacun est un balayage caractère-par-caractère ou index-par-index sur une
structure longue :

- `lsrc_replier_chaine` (`moteur_complet.rose:1878-1895`) : découpe la chaîne
  d'instructions (`$cs`, longueur O(n)) **caractère par caractère**
  (`$cs[$j]` O(j)) **et** accumule `$cur = $cur + $cs[$j]` (copie O(n)) → O(n²)
  par corps de fonction **et** pour le niveau supérieur.
- Boucle `$topb` → `$topg` (4626-4641) : même motif `$topb[$gp]` + `$gcur = $gcur + …`.
- `lsrc_piece` / `lsrc_nb_pieces` (520-547) : `$s[$j]` en boucle ; quadratique
  dès qu'on les appelle sur une longue chaîne.
- Boucles de vérification `lsrc_parcourir` et d'émission : itèrent les pools
  de nœuds par index → O(n²) par passe.
- 235 sites `$x = $x + …` dans le fichier, dont 123 dans la zone d'émission
  (13000-26000) : le `+` du runtime G5 **recopie les deux chaînes** (pas de rope).

## 4. Les leviers d'optimisation (par ordre de gain)

### A. Éliminer les balayages caractère-par-caractère (gain le plus direct)

Toute boucle `tant_que ($j < longueur($s)) { … $s[$j] … }` est quadratique.
À remplacer par :
- une **liste de morceaux** construite par `joindre` (O(1) amorti sous Rust,
  mais sous C0 `joindre` recopie aussi → voir B) ; ou
- une extraction par **plages** `sous_chaine($s, $a, $b)` (O(b) une fois), en
  collectant les frontières dans une première passe.

### B. Réduire le nombre de passes sur les pools

Aujourd'hui les pools `$k/$tx/$a/$b/$lg/…` sont parcourus par **plusieurs**
boucles (repli, vérif, émission), chacune indexant par `$i`. Fusionner les
passes, ou ne parcourir que les nœuds réellement atteints.

### C. Le vrai correctif : primitives O(1) dans le runtime émis par C0

La racine est dans le runtime que C0 émet (liste/chaîne indexées linéairement).
Tant que C0 produit des accès O(i), la source Rose ne peut pas descendre sous
O(n²). Deux voies :
1. **Rope / AVL** (`compilateur/chaine_rose.rose` existe déjà) : chaîne =
   arbre équilibré immuable, `longueur` O(1), `sous_chaine` O(log n). À brancher
   dans `moteur_ops.rose`/`moteur_valeurs.rose` et dans le runtime émis.
2. **Liste indexable O(1)** : vecteur en arène append-only (comme le rope),
   au lieu de la chaîne sérialisée `l:<n>|…`.

### D. Compilation par le moteur Rust quand c'est possible

Le moteur Rust fait le front-end de 26 764 lignes en **178 ms** et la liste
5 000 en **13 ms**. Mais `emetteur.rose` (l'émetteur RIR→ELF) exécuté par le
binaire Rust sur le RIR moteur (1,6 Mo) **dépasse 600 s** : c'est l'émetteur
lui-même qui est quadratique, pas seulement le front-end. Le chemin « éclair »
passe donc par :
1. `rose rir moteur_complet.rose` via le binaire Rust : **64 ms** ;
2. un émetteur RIR→ELF **non quadratique** (à écrire : lire le RIR par lignes
   en une passe, pas caractère par caractère) ;
3. OU garder C0 mais remplacer les boucles `$cur = $cur + $cs[$j]` de
   `emetteur.rose` (lignes 1405, 2243, 3091, 3262) et `moteur_complet.rose`
   (1878-1895, 4626-4641) par des `sous_chaine` de plages.

## 7. Les 4 boucles à corriger en premier (même motif)

Le motif `tant_que (… longueur($cs) …) { … $cs[$j] … ; $cur = $cur + $cs[$j] }`
est la signature du O(n²). On le retrouve à l'identique dans :

- `compilateur/moteur_complet.rose` : 1878-1895 (`lsrc_replier_chaine`),
  4626-4641 (`$topb`→`$topg`).
- `compilateur/emetteur.rose` : 1405, 2243, 3091, 3262 (découpe des corps).
- `compilateur/interpreteur_rir.rose` : découpe des corps d'instructions.

Corriger ces 4-6 boucles pour **extraire les morceaux par `sous_chaine($s, $a, $b)`
en une seule passe** (collecter les frontières de `,` puis une extraction par
morceau) retire le balayage caractère-par-caractère. Reste la copie `$cur = $cur + …`
à supprimer (accumuler dans une liste de morceaux + `lsrc_rnat_join`).

## 8. Cible

Objectif annoncé : compilation « éclair, peu de RAM ». Atteignable seulement si
les primitives d'accès deviennent O(1) (voie C, rope/AVL — `chaine_rose.rose`
existe déjà) **ou** si on supprime les balayages caractère-par-caractère dans
les 4-6 boucles identifiées (§7). Les voies A/B seules donnent un facteur
constant (×2-×5 mesurés sur les aides sérialisées), pas la disparition du terme
quadratique. Le chiffre avant/après est à re-mesurer après chaque étape, jamais
à extrapoler.

## 9. Ce qui a été fait et mesuré (05/12/2026)

Les 4 boucles de découpe caractère-par-caractère ont été remplacées par une
lecture par tranches de 64 caractères (`sous_chaine` O(64)) : **O(n)** au lieu
de O(n²). Non-régression prouvée : 136/136 `tests_selfhost` rendent un RIR
**identique** au baseline, et la parité reste 127 CONFORMES / 13 DIVERGENTS /
2 BLOQUÉS (les 13 sont le défaut d'affichage `>>` antérieur, pas une régression).

Gains mesurés (échantillons entrelacés) : `rir` N=2 000 1 154→970 ms (~16 %),
N=4 000 4 877→4 093 ms (~16 %), N=8 000 21 445→19 124 ms (~11 %), front-end du
moteur complet ≈ inchangé (21,6 vs 21,5 min), rebuild C0 complet 90 min
(timeout) → **36:37**, pic 3,78 Gio.

Deux familles de boucles ont été corrigées : (1) les 4 découpes de corps
d'instructions (`lsrc_replier_chaine`, `lsrc_parcourir`, `lsrc_em_corps`,
`lsrc_rir_corps`) ; (2) la boucle `$topb`→`$topg` du niveau supérieur (accès
`$topb[$gp]` + concat `$topg = $topg + $gcur`, O(n²)), réécrite par tranches +
`lsrc_rnat_join`. C'est la (2) qui fait passer le gain de ~8 % à ~16 % sur les
programmes à beaucoup d'instructions de niveau supérieur. Non-régression :
136/136 RIR identiques + parité 127/13/2 identique.

**Le terme quadratique restant n'est pas la découpe** : c'est l'accès indexé
O(i) des listes parallèles (`$k[$i]`, `$tx[$i]`…, ~26 000 nœuds). La découpe
linéaire ne fait gagner que ~10 %. Pour viser réellement « éclair » il faut
rendre l'accès indexé O(1) — c'est-à-dire changer la **représentation** du
runtime émis (rope/AVL, ou vecteur en arène avec cache d'offset), ce qui touche
le runtime C0 et l'émetteur G5 (`g5_emit_idx`, qui balaie les points de code
depuis le début à chaque `$s[$i]`). Ce chantier n'a pas été lancé ici : il
dépasse une session et doit être mesuré pas à pas.

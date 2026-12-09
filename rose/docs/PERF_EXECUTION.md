# PERF_EXECUTION — vitesse d'exécution et mémoire des programmes Rose

Constat daté du 09/12/2026. Aucun commit. Scripts et binaires de mesure dans
`/tmp/opencode/perf_exec/` (dossier volatile) ; le moteur optimisé mesuré est
`/tmp/opencode/perf_exec/opt.elf`.

## 0. Résumé

| | |
|---|---|
| Hotspot principal | croissance QUADRATIQUE de la mémoire du cadre d'appel à chaque appel de fonction (`call_fn_direct`) : 132 Kio par appel à N=3000 |
| Correctif | une ligne : détacher le cadre (`$m = lset($m, 0, "")`) avant d'ajouter les slots |
| Gain mesuré | 6,1× à 4 000 appels, 12,3× à 8 000, **32× à 16 000** ; mémoire **20× à 88× moins** |
| Non-régression | 144/144 sorties identiques à fix23 sur `tests_selfhost/` (153 fichiers) |
| Rejeté (mesuré) | chemin rapide entier natif pour `+`, `-`, `<`, `div`, `%` : **plus lent** que le code décimal actuel |

## 1. Méthode, et trois pièges à neutraliser

Deux moteurs comparés, même source, mêmes arguments :

- **Rust** (`oracle`) : moteur de référence du dépôt, `rose/target/release/rose`,
  commande `rose run prog.rose`.
- **Rose** (`fix23`) : moteur écrit en Rose et compilé en ELF natif aarch64,
  `…/rose-release-0198-build/fix23.elf run prog.rose`.
- **Rose optimisé** (`opt`) : `fix23` + le correctif du §4, compilé par la même
  chaîne (`C0-0198-rir-to-elf.elf`, 40 min 40 s, pic 3,98 Gio, sortie vérifiée).

« × » = Rose ÷ Rust (un × de 10 = le moteur Rose est 10 fois plus lent).

Harnais `run.py` : `fork`/`exec`, `wait4` pour le pic RSS (`ru_maxrss`) et le CPU
(`ru_utime+ru_stime`), CPU épinglé (`taskset -c 15`), un processus à la fois,
médiane de 2 à 5 tirages. Sans neutraliser les trois mécanismes suivants, les
mesures sont fausses :

1. **Cache de résultat** : la sortie est mémorisée sous la clé (source +
   arguments) ; un second lancement du même fichier rend la main en 0,00 s.
   Chaque tirage utilise donc une **source unique** (commentaire `# rep <uuid>` ;
   le hash couvre tous les points de code).
2. **Repli à valeurs constantes** : un programme pur sans entrée est évalué à la
   COMPILATION (`mcce_fold_source`, `mcf_programme`, `mc_const_programme`), pas à
   l'exécution. Une ligne `$dummy = lire_texte("/dev/null")` en tête rend le
   programme non constant (vérifié : deux lancements successifs donnent les
   mêmes temps, non nuls).
3. **Spécialisation de formes** : `fib(n)` est réécrit en boucle et
   `f(n) = base + f(n-1)` en récurrence à accumulateur (`call_fn`,
   `moteur_complet.rose:8055`) ; ces programmes ne mesurent pas l'interpréteur.

Les deux moteurs exécutent la MÊME source : elle n'utilise pas `argument()` (le
moteur Rose compte le chemin du script dans les arguments, l'oracle non) et N est
une constante du source.

## 2. Ratios Rose / Rust

8 domaines, N commun aux trois moteurs, mêmes sources (`final.py`).

| domaine | N | Rust s | Rust Mio | fix23 s | fix23 Mio | ×temps | ×RSS | opt s | opt Mio |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| boucle (somme i×3) | 20 000 | 0,0048 | 9,94 | 0,0801 | 135,39 | 16,7 | 13,6 | 0,0784 | 136,73 |
| appel de fonction | 4 000 | 0,0068 | 9,94 | 0,2552 | 485,86 | 37,5 | 48,9 | **0,0493** | **24,23** |
| liste (joindre + index) | 500 | 0,0047 | 9,95 | 0,4153 | 36,18 | 88,4 | 3,6 | 0,4515 | 37,36 |
| chaîne (concaténation) | 10 000 | 0,0037 | 9,95 | 0,1612 | 214,07 | 43,6 | 21,5 | 0,1510 | 215,56 |
| table (insertion + clé) | 300 | 0,0048 | 9,95 | 0,8623 | 86,41 | 179,6 | 8,7 | 0,7325 | 87,82 |
| récursion (profondeur 100) | 100 | 0,0030 | 9,95 | 0,0301 | 57,43 | 10,0 | 5,8 | 0,0293 | 59,07 |
| calcul exact (1500!) | 1 500 | 0,0057 | 9,95 | 0,7465 | 709,14 | 131,0 | 71,3 | 0,7341 | 710,48 |
| fib itératif mod 1e9+7 | 50 000 | 0,0025 | 9,95 | 0,2052 | 326,02 | 82,1 | 32,8 | 0,1996 | 327,36 |

Lecture : à ces N, l'oracle Rust reste à ~10 Mio de RSS quel que soit N (coût de
démarrage) alors que le moteur Rose alloue proportionnellement au travail. Les
ratios de TEMPS croissent avec N : ils mesurent l'écart par opération. Seul
`appel` bénéficie du correctif ; les écarts des autres lignes (±15 %) sont des
effets de disposition du code (le correctif n'est pas sur leur chemin) :
`liste` ≈ +8 %, `table` ≈ −15 %, reproductibles.

Les pires cas par opération (§3.2) sont les listes et tables sérialisées : un
`$l[k]` coûte 10 ms, une insertion de table 80 ms.

## 3. Attribution

### 3.1 Par lecture du code (`compilateur/moteur_complet.rose`)

Les valeurs sont des chaînes étiquetées (`i:<décimal>`, `s:…`, `l:<n>|…`,
`t:<n>|…`) et les listes/tables des chaînes SÉRIALISÉES.

| Zone | Ligne | Ce qui coûte |
|---|---|---|
| `eval_expr` | 6283 | pour CHAQUE nœud : `$res = [""]` puis 2 `joindre` (croissance 1→2→4) + `chaine($p + 2)` |
| `val_add` → `badd` → `badd_pos` | 5640, 5090, 5059 | boucle chiffre par chiffre ; `digit_at` = `sous_chaine` (O(n) sous G5) ; concaténation à GAUCHE `chiffre + $r` (O(n) par chiffre) ; puis `bnorm` |
| `val_mul` → `bmul` | 5656, 5130 | produits partiels en chaînes, O(chiffres²) |
| `val_cmp` → `bcmp` | 5612, 5025 | blocs de 8 chiffres + `sous_chaine` |
| `write_slot` → `lset` | 5983, 4987 | RECOPIE toute la mémoire `$m` à CHAQUE affectation |
| `call_fn_direct` | 7944 | ajoute `n_slots` éléments à `$m` (`joindre` mute la liste PARTAGÉE) : la mémoire de l'appelant grandit à chaque appel et n'est jamais rendue |
| `pack_ret` | 6549 | recopie toute la mémoire à CHAQUE retour de fonction |
| `lst_append` / `lst_get` | 5430 / 5435 | recopie / parcourt la chaîne sérialisée : O(taille) par opération |
| `tab_set` / `tab_has` | 5491 / 5473 | reconstruit toute la table à chaque insertion |

Le tour de boucle RIR mesuré est minimal :
`affect slot 1 = (bin + slot 1 entier 1)` + `saut_si_faux (bin < slot 1 entier N)`.

### 3.2 Par micro-programmes (fix23, pente entre deux N)

| opération | µs/op | Kio/op |
|---|---:|---:|
| boucle seule (`$x = 1`), par tour | 1,61 | 2,37 |
| + une addition entière | +0,68 | +1,0 |
| + une seconde addition | +0,68 | +1,1 |
| + une multiplication | +1,24 | +2,3 |
| + une comparaison | +0,49 | +0,66 |
| addition d'un nombre de 10 chiffres | +1,15 | +1,6 |
| addition d'un nombre de 21 chiffres | +2,24 | +2,8 |
| appel de fonction en boucle (N=3000) | 69 | 132 |
| `joindre` d'une liste (taille ~2000) | 88 | 78 |
| `$l[k]` (k ~ 1500) | 10 029 | 209 |
| insertion de table (N=1500) | 79 719 | 7 574 |

Une comparaison de boucle + une addition = 1,17 µs des 1,61 µs d'un tour de
boucle simple : ~70 % du temps ET des octets d'une boucle.

## 4. Hotspot principal et correctif

### 4.1 Essai REJETÉ : chemin rapide arithmétique natif

Idée : court-circuiter l'arithmétique décimale par l'entier natif
(`entier(payload)` + opérateur natif + `chaine()`), avec repli exact si le
payload n'est pas canonique ou dépasse 16 chiffres. Implémenté sur copie dans
`val_add`/`val_sub`/`val_mul`/`val_cmp`/`val_div_ent`/`val_mod`, et la logique du
garde-fou validée sur 63 cas (petits, négatifs, 16/17 chiffres, zéros de tête,
rationnel replié `i:1/2`, vide, très grands) : conforme.

Mesure des ingrédients sous fix23 (N=8000, 3 tirages) :

| corps de boucle | temps | pic RSS |
|---|---:|---:|
| `$x = $x + $o` (badd actuel) | 22,5 ms | 33,5 Mio |
| `$x = entier($s) + entier($s)` | 28,4 ms | 41,0 Mio |
| `$x = "i:" + chaine(entier($s) + entier($s))` | 34,2 ms | 49,3 Mio |

→ pour l'ADDITION le chemin natif est PLUS LENT : sous G5, `entier()` et
`chaine()` coûtent plus cher que la boucle décimale sur de petits nombres.
**Rejeté** pour `+`, `-`, `<`, `div`, `%`.

Pour la MULTIPLICATION le rapport s'inverse quand les opérandes grandissent :

| corps de boucle | temps | pic RSS |
|---|---:|---:|
| `$x = $x * 3` depuis 10^8 (bmul) | 296,6 ms | 341,8 Mio |
| `$x = entier($s) * entier($s)`, 9 chiffres | 19,2 ms | 27,9 Mio |

→ ×15 en temps, ×12 en mémoire, mais seulement pour 5 à 9 chiffres ; en dessous
le garde-fou coûte plus qu'il ne rapporte. Non retenu comme correctif principal
(fenêtre trop étroite).

### 4.2 Le correctif RETENU : détachement du cadre d'appel

Chaque appel de fonction fait `joindre($m, …)` sur la mémoire de l'appelant
(liste PARTAGÉE, mutée en place) ; les `n_slots` du cadre restent dans `$m` après
le retour, pour toujours. Au k-ième appel d'une boucle, `lset`/`pack_ret`
recopient une mémoire de taille O(k) : coût et allocations QUADRATIQUES.

Ce que la mesure isole (N=3000 appels) :

| variante | temps | pic RSS |
|---|---:|---:|
| corps `$a + 1` | 156 ms | 298 Mio |
| corps identité IMPUR (aucune arithmétique) | 151 ms | 298 Mio |
| corps identité PUR (`$a`) : hit du cache de fonctions pures | 9 ms | 13,5 Mio |
| deux arguments | 281 ms | 556 Mio |

→ ni l'arithmétique ni la mémoïsation : c'est le cadre, et son coût double avec
le nombre d'arguments (`pack_ret`/`lset` recopient la liste agrandie).

Correctif, une ligne utile (`call_fn_direct`, copie
`/tmp/opencode/perf_exec/moteur_opt.rose`, identique dans `interpreteur_rir.rose`
fonction `call_fn` ligne 1562) :

```diff
 fn call_fn_direct($m: liste<chaine>, $fi: entier, $args: liste<chaine>) -> liste<chaine> {
+  # DÉTACHEMENT DU CADRE (perf) : joindre() mute la liste PARTAGÉE ; chaque
+  # appel laissait donc dans la mémoire de l'appelant $fn_nslots[$fi] éléments
+  # morts, jamais rendus. Au k-ième appel d'une boucle, lset/pack_ret
+  # recopiaient une mémoire de taille O(k) : temps et allocations
+  # QUADRATIQUES (mesuré 132 Kio et 69 us par appel à N=3000). lset construit
+  # une liste NEUVE : cette copie donne au cadre une liste privée de même
+  # longueur, et la mémoire de l'appelant ne grandit plus.
+  $m = lset($m, 0, "")
   $base = longueur($m)
```

`lset` construit une liste neuve : le cadre travaille sur une liste privée de
même longueur et la mémoire de l'appelant ne grandit plus. Aucun changement de
sémantique observable : le callee ne peut pas modifier les cases existantes de
l'appelant (il ne fait qu'ajouter des cases, mortes au retour ; les valeurs
interprétées sont des chaînes remplacées par `lset`). `lset($m, 0, "")` est une
copie complète (l'index 0 est le « dummy » toujours vide et n'est jamais copié).

### 4.3 Preuve

**Sortie identique à l'oracle** : `tests_selfhost/` (153 fichiers, 144 exécutables
par les deux moteurs de façon stable) :

| moteur | sorties | rc=0 | divergences vs oracle |
|---|---:|---:|---:|
| oracle | 144 | 134 | — |
| fix23 | 144 | 138 | 6 (t80/t81/t82 arguments, t64, t999, t72 où l'oracle segfault) |
| opt | 144 | 138 | **les mêmes 6** |

`opt` vs `fix23` : **144/144 sorties identiques**, 0 divergence.

**Gain de temps et de mémoire** (même source, plusieurs N) :

| appels | fix23 | opt | gain temps | gain RSS |
|---|---:|---:|---:|---:|
| 4 000 | 0,249 s / 486 Mio | 0,041 s / 24 Mio | 6,1× | 20× |
| 8 000 | 0,925 s / 1 839 Mio | 0,076 s / 43 Mio | 12,3× | 43× |
| 16 000 | 4,614 s / 7 128 Mio | 0,145 s / 81 Mio | 32× | 88× |
| 800 appels avec corps (boucle de 20) | 0,609 s / 914 Mio | 0,053 s / 57 Mio | 11,4× | 16× |
| récursion mutuelle (profondeur 90) | 0,0102 s / 12,4 Mio | 0,0088 s / 14,0 Mio | 1,16× | ~1× |

Le gain CROÎT avec N (6× → 12× → 32×) et la mémoire redevient linéaire : c'est
la signature du passage de O(N²) à O(N). Série mesurée : `call/appel_N.rose` ;
le domaine `appel` du §2 (même forme avec la ligne `$dummy`) donne 5,2× à
N=4000. Soit 4 benchmarks avec un gain ≥ 6× (plus la récursion mutuelle à
1,16×) et une non-régression mesurée sur 144 programmes.

## 5. Mémoire : où partent les octets

L'ELF G5 alloue par **bump allocator qui ne libère JAMAIS** (`g5_alloc_inline`,
`cli_rose.rose:5892`, pointeur à `0x60000000`, documenté `rose/docs/G5_MEMOIRE.md`
§1 et `G5_ABI_VALEURS.md` §5). La mémoire d'un programme Rose = la somme de
TOUTES les allocations de sa vie, pas son pic d'objets vivants.

Répartition mesurée (Kio par opération, §3.2) :

1. **Cadre d'appel** : 132 Kio par appel à N=3000, croissant avec le nombre
   d'appels déjà faits (`joindre` sur la mémoire partagée + `pack_ret`). La plus
   grosse fuite par opération ; **supprimée par le §4.2** (24 Mio à 4 000 appels
   contre 486 Mio, 81 Mio à 16 000 contre 7 128 Mio).
2. **Listes et tables sérialisées** : `joindre` coûte O(taille) octets
   (78 Kio à ~2000 éléments) ; `inserer` reconstruit la table entière
   (7,6 Mio par insertion à N=1500) ; `$l[k]` ne coûte que 209 Kio mais parcourt
   la chaîne (10 ms). Structurel : c'est la représentation en chaîne.
3. **Arithmétique** : 1 à 2,5 Kio par opération (`badd`/`bmul` allouent chaque
   chiffre intermédiaire).
4. **Machinerie d'évaluation** : ~0,4 Kio par tour de boucle hors opérations
   (listes de résultat de `eval_expr`).

Pistes restantes (non appliquées) : le reste ne baisse pas sans changer la
représentation des valeurs (listes/tables en chaînes) ou sans un vrai GC ;
l'allocateur bump rend la récupération impossible par construction.

## 6. Limites et constats annexes

- **Récursion** : `somme(200)` SEGFAULT par débordement de pile natif
  (profondeur 100 : OK). Et la récursion pure est souvent repliée à la
  compilation ou spécialisée : difficile à mesurer isolément.
- **`tampon()`** : divergence de résultat (crible N=20000 : `RESULT:19998` sous
  fix23 et opt contre `2262` sous l'oracle) : bug de correction, pas de perf.
- **Mutation globale** : `joindre($l, v)` sur une globale depuis une fonction NE
  SE PROPAGE PAS sous fix23 (`B:1`) alors que l'oracle rend `B:2` : divergence de
  sémantique (antérieure à ce travail, non modifiée par le correctif).
- **Arguments** : sous le moteur Rose, `argument(0)` est le chemin du script
  (`nb_arguments()` compte ce chemin) ; sous l'oracle c'est le premier argument.
  D'où t80/t81/t82.
- Les mesures `appel_16000` de fix23 (7,1 Gio) ont été faites hors plafond
  systemd : la machine avait la mémoire libre ; les runs `opt` et les runs
  bornés ont été faits sous `systemd-run -p MemoryMax=4G -p MemorySwapMax=0`.

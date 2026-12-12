# VITESSE_EXECUTION — optimisations d'exécution du moteur self-host (listes, tables, bigint)

Constat daté du 11/12/2026. Aucun commit. Copies de travail et harnais dans
`/tmp/opencode/vitesse_exec/` (dossier volatile).

## 0. Résumé

| | |
|---|---|
| Méthode de mesure | A/B sur ELF natifs : chaque micro-programme est compilé par C0 (`C0-0198-rir-to-elf.elf`, le MÊME compilateur que fix23) puis exécuté épinglé ; seule mesure qui reproduit les coûts réels du runtime G5 |
| Correctif retenu | `tab_set` : analyse des champs en fenêtre de 8 caractères + assemblage équilibré (`tv_join`) au lieu d'une reconstruction à gauche |
| Gain mesuré (micro-benchmark natif) | `tab_set` ×1,94 / ×2,13 / ×2,11 à N = 150 / 300 / 500 |
| Gain de bout en bout (domaine `table`, N=300) | ×1,35 (0,869 s → 0,642 s), pic mémoire 86,5 → 50,5 Mio |
| Non-régression | 144/144 sorties identiques à fix23 sur `tests_selfhost/` |
| Rejetés (mesurés) | `lst_get`/`tab_get`/`tab_has` réécrits en fenêtre (×0,80 à ×1,00) ; `lst_append` en fenêtre (×1,3 isolé mais −10 % sur le domaine `liste` complet) |
| Non mesurable proprement | variantes bigint (`bi_texte`, `bi_normalise`, conversion par dichotomie) : voir §5.2 |

## 1. Piège de mesure : ne PAS mesurer les helpers sous l'interpréteur

Les helpers du moteur (`lst_get`, `tab_set`, `badd_pos`…) sont des fonctions Rose
exécutées NATIVEMENT par fix23 (ELF compilé). Les mesurer en les recopiant dans
un programme exécuté PAR fix23 mesure un appel interprété par la RVM
(`rvm_call_fn`), pas le coût de la fonction : sur `lst_get`, l'appel interprété
coûte ~14 ms contre ~1,4 ms pour le même code natif (mesuré, N=500). Tout le
corps de la fonction disparaît dans le bruit.

Deux autres pièges neutralisés :

1. **Runtime différent** : l'oracle Rust découpe les chaînes en O(1) ; G5
   (`sous_chaine`, `$s[$i]`) repart du début de la chaîne à chaque appel, en
   comptant les points de code UTF-8. Un A/B sous l'oracle classe donc les
   variantes à l'inverse du moteur réel.
2. **Primitives absentes en natif** : `concatener`, `abs`, `min`, `max`,
   `cles` sont des stubs dans le G5 natif (commentaire G5-ABI de
   `moteur_complet.rose` : « absents/stubs en G5 »). Une optimisation qui les
   utilise marche sous l'interpréteur et CASSE dans le moteur compilé
   (mesuré : `tab_set` avec `concatener` rendait des tables vides une fois
   compilé nativement).

Harnais : `mesure_native.py` (compile avec C0, exécute `taskset -c 15`, médiane
de 3). Chaque source contient `$dummy = lire_texte("/dev/null")` pour couper le
repli à valeurs constantes.

## 2. Micro-benchmarks natifs des variantes

Sous chaque variante, le corps de boucle est identique ; seule la fonction
testée change (copie extraite de `moteur_complet.rose` par nom, pour ne pas
dériver du source réel).

### 2.1 `tab_set` (N insertions de clés neuves) — RETENU

| N | origine | optimisée | gain |
|---:|---:|---:|---:|
| 150 | 0,0567 s | 0,0292 s | ×1,94 |
| 300 | 0,4810 s | 0,2257 s | ×2,13 |
| 500 | 2,2104 s | 1,0471 s | ×2,11 |

Cause : à chaque insertion, `tab_set` reconstruisait le corps de la table par
`$out = $out + morceau` (O(n²) octets copiés) et relisait les champs caractère
par caractère (`sous_chaine($body,$j,$j+1)`, O(offset) par caractère).
La version optimisée analyse les longueurs par fenêtre de 8 caractères
(`num_at`) et assemble les morceaux par concaténation ÉQUILIBRÉE
(`tv_join`, O(total·log k)).

### 2.2 `lst_append` (construction d'une liste de N éléments) — REJETÉ

| N | origine | optimisée | gain isolé |
|---:|---:|---:|---:|
| 300 | 0,0031 s | 0,0025 s | ×1,21 |
| 700 | 0,0129 s | 0,0084 s | ×1,54 |
| 1 200 | 0,0371 s | 0,0239 s | ×1,55 |

Le gain isolé est réel, mais sur le domaine `liste` complet (construction + N
accès) le moteur avec ce correctif était plus lent de ~10 % que le même moteur
sans lui (0,549 s contre 0,497 s à N=500, deux builds distincts). Cause probable :
la mémoïsation des fonctions pures (`cache_key_of` fabrique une clé contenant
TOUT l'argument, c'est-à-dire la liste sérialisée entière, et `cache_get` balaie
linéairement) ; un appel pur de plus par `joindre` remplit le cache borné de
clés de plusieurs Kio que chaque accès suivant repaye. Correctif écarté.

### 2.3 Rejetés

| opération | N=150 | N=300 | N=500 |
|---|---:|---:|---:|
| `tab_get` en fenêtre | ×0,97 | ×1,00 | ×0,95 |
| `tab_has` en fenêtre | ×0,92 | ×0,92 | ×0,92 |
| `lst_get` en fenêtre (`num_at`) | ×0,80 (N=300) | | ×0,80 (N=1 200) |

`lst_get`/`tab_*` en lecture passent leur temps dans le BALAYAGE
(`sous_chaine` à chaque entrée, O(position) par entrée) : réduire le coût
d'analyse des longueurs ne change rien, et l'appel à `num_at` coûte même
davantage que les 1-3 accès d'index qu'il remplace.

## 3. Correctif appliqué au moteur

Fichier `compilateur/moteur_complet.rose` (mêmes noms de fonctions : aucun site
d'appel ne change) :

- `tab_set` : réécrit avec `num_at` ;
- `num_at` et `tv_join` : deux helpers ajoutés après `item_enc`.

```diff
--- a/compilateur/moteur_complet.rose
+++ b/compilateur/moteur_complet.rose
@@ -5407,6 +5407,45 @@
 }
 
 # ── Listes / tables sérialisées ───────────────────────────────────────
+fn num_at($s: chaine, $q: entier) -> entier {
+  $n = longueur($s)
+  $fin = $q + 8
+  si ($fin > $n) { $fin = $n }
+  $x = sous_chaine($s, $q, $fin)
+  $m = longueur($x)
+  $d = 0
+  $encore = vrai
+  tant_que ($d < $m et $encore) {
+    $c = ordre($x[$d])
+    si ($c < 48 ou $c > 57) { $encore = faux } sinon { $d = $d + 1 }
+  }
+  si ($d == 0) { retour -1 }
+  si ($d == $m et $fin < $n) {
+    # champ de 8 chiffres ou plus : repli sur le balayage lent
+    $j = $q + $d
+    tant_que ($j < $n et ordre($s[$j]) >= 48 et ordre($s[$j]) <= 57) { $j = $j + 1 }
+    retour entier(sous_chaine($s, $q, $j))
+  }
+  retour entier(sous_chaine($x, 0, $d))
+}
+
+fn tv_join($mor: liste<chaine>) -> chaine {
+  $n = longueur($mor)
+  tant_que ($n > 2) {
+    $suiv = [""]
+    $k = 1
+    tant_que ($k + 1 < $n) {
+      joindre($suiv, $mor[$k] + $mor[$k + 1])
+      $k = $k + 2
+    }
+    si ($k < $n) { joindre($suiv, $mor[$k]) }
+    $mor = $suiv
+    $n = longueur($mor)
+  }
+  si ($n == 2) { retour $mor[1] }
+  retour ""
+}
+
 fn item_enc($v: chaine) -> chaine { retour chaine(longueur($v)) + ":" + $v + "|" }
 fn lst_empty() -> chaine { retour "l:0|" }
 fn body_off($p: chaine) -> entier {
@@ -5489,27 +5528,27 @@
   retour faux
 }
 fn tab_set($t: chaine, $k: chaine, $v: chaine) -> chaine {
-  $p = vpay($t)
-  $i = body_off($p)
-  $n = entier(sous_chaine($p, 0, $i))
-  $body = sous_chaine($p, $i + 1, longueur($p))
-  $out = ""
+  $N = longueur($t)
+  $n = num_at($t, 2)
+  si ($n < 0) { retour $t }
+  $q = 2 + longueur(chaine($n)) + 1
+  $mor = [""]
   $cnt = 0
-  $q = 0
-  tant_que ($q < longueur($body)) {
-    $j = $q
-    tant_que ($j < longueur($body) et sous_chaine($body, $j, $j + 1) != ":") { $j = $j + 1 }
-    $ln = entier(sous_chaine($body, $q, $j))
-    $key = sous_chaine($body, $j + 1, $j + 1 + $ln)
-    $r = $j + 2 + $ln
-    $j2 = $r
-    tant_que ($j2 < longueur($body) et sous_chaine($body, $j2, $j2 + 1) != ":") { $j2 = $j2 + 1 }
-    $lv = entier(sous_chaine($body, $r, $j2))
-    $fin = $j2 + 2 + $lv
-    si ($key != $k) { $out = $out + sous_chaine($body, $q, $fin); $cnt = $cnt + 1 }
-    $q = $fin
+  tant_que ($q < $N) {
+    $lk = num_at($t, $q)
+    si ($lk < 0) { $q = $N } sinon {
+      $qk = $q + longueur(chaine($lk)) + 1
+      $key = sous_chaine($t, $qk, $qk + $lk)
+      $qv = $qk + $lk + 1
+      $lv = num_at($t, $qv)
+      $fin = $qv + longueur(chaine($lv)) + 1 + $lv + 1
+      si ($key != $k) { joindre($mor, sous_chaine($t, $q, $fin)); $cnt = $cnt + 1 }
+      $q = $fin
+    }
   }
-  retour "t:" + chaine($cnt + 1) + "|" + $out + item_enc($k) + item_enc($v)
+  joindre($mor, item_enc($k))
+  joindre($mor, item_enc($v))
+  retour "t:" + chaine($cnt + 1) + "|" + tv_join($mor)
 }
 
 # ── Valeurs ───────────────────────────────────────────────────────────
```

## 4. Ratios Rose/Rust avant/après (8 domaines)

Moteurs : **Rust** = oracle ; **fix23** = moteur de référence des mesures du
09/12 ; **opt** = source ACTUELLE du dépôt (qui porte déjà les correctifs
`fix24` du cadre détaché / `pack_ret` O(1) / `sous_chaine` bornée) + le
correctif `tab_set` ci-dessus, reconstruit par C0 le 11/12 (39 min, ELF
3 944 588 octets).

| domaine | N | Rust s | fix23 s | ×temps | opt s | ×temps | opt/fix23 |
|---|---:|---:|---:|---:|---:|---:|---:|
| boucle | 20 000 | 0,0046 | 0,0868 | 18,9 | 0,0874 | 19,0 | 1,01 |
| appel de fonction | 4 000 | 0,0059 | 0,2771 | 47,0 | **0,0476** | **8,1** | **0,17** |
| liste | 500 | 0,0052 | 0,4016 | 77,2 | 0,4969 | 95,6 | 1,24 |
| chaîne | 10 000 | 0,0035 | 0,1735 | 49,6 | 0,1850 | 52,9 | 1,07 |
| table | 300 | 0,0056 | 0,8689 | 155,2 | **0,6423** | **114,7** | **0,74** |
| récursion | 100 | 0,0023 | 0,0319 | 13,9 | 0,0314 | 13,7 | 0,98 |
| calcul exact | 1 500 | 0,0055 | 0,7537 | 137,0 | 0,8717 | 158,5 | 1,16 |
| fib itératif | 50 000 | 0,0025 | 0,2170 | 86,8 | 0,2161 | 86,4 | 1,00 |

Mémoire (Mio) :

| domaine | fix23 | opt |
|---|---:|---:|
| appel | 485,9 | **23,8** |
| table | 86,5 | **50,5** |
| liste | 36,2 | 37,4 |
| exact | 709,2 | 710,5 |
| les autres | ≤ 656,7 | inchangé |

Lecture :

- **table** : le correctif `tab_set` donne ×1,35 de bout en bout (155 → 115) et
  −42 % de pic mémoire.
- **appel** : ×5,8 vient de `fix24` (cadre détaché, `pack_ret` O(1)), pas de ce
  travail.
- **liste** (×0,81) et **exact** (×0,86) : régression vs fix23 PORTÉE PAR LA
  SOURCE ACTUELLE, pas par ce correctif. Preuve : `liste` est à 0,55 s avec le
  correctif `lst_append` et 0,50 s sans lui, contre 0,40 s pour fix23 ; `exact`
  ne touche aucune fonction modifiée ici. Les suspects de `fix24` sont le
  détachement du cadre (`lset($m,0,"")` recopie la mémoire à CHAQUE appel) et
  la mémoïsation des fonctions pures, mais leur attribution exacte demande un
  build A/B de fix24 seul, non fait ici.
- Les temps de l'oracle mesurés le 11/12 sont plus bas que ceux du 09/12
  (machine moins chargée) : les × absolus ne se comparent pas d'un document à
  l'autre ; seul l'avant/après de ce tableau se compare.
- `crible` garde sa divergence connue (`tampon` : 19 998 sous G5 contre 2 262
  sous l'oracle), antérieure et inchangée.

## 5. Pistes non abouties, et pourquoi

### 5.1 Chemin rapide ASCII dans `sous_chaine`/`index` (runtime)

`sous_chaine($s,a,b)` et `$s[$i]` coûtent O(b) MÊME pour de l'ASCII : la boucle
compte les points de code UTF-8 un par un. Un chemin rapide 8 octets à la fois
(charge 8 octets, teste `& 0x80808080…`, avance de 8 si tout est ASCII) plus une
copie par mots ramènerait l'analyse et la copie à ~8× moins d'itérations. C'est
le seul levier qui agit sur TOUTES les opérations à la fois (listes, tables,
bigint, chaînes).

Coût : c'est une modification du runtime G5 dans le compilateur C0 lui-même
(`g5_emit_sous`, `g5_emit_idx`) : il faut reconstruire C0 (≈ 40 min) PUIS le
moteur. Non mesuré faute de budget ; l'ébauche de patch (non compilée,
non appliquée au dépôt) est dans `/tmp/opencode/vitesse_exec/c0src/`
(`patcher_runtime.py`, `nouveau_sous.rose.txt`).

### 5.2 Variantes bigint

`bi_texte` (`$s = $s + bloc` par limb, O(limbs²)), `bi_normalise` (3 copies) et
`bi_depuis_chaine` (découpage depuis la fin, O(n²) de `sous_chaine`) ont des
variantes écrites et correctes, mais leur A/B n'a pas pu être mesuré proprement :
- sous l'interpréteur, le temps de compilation du programme (~4,5 s) masque
  tout le travail (factorielle N=300 → 0,007 s en natif) ;
- en natif, l'émetteur C0 produit un ELF qui plante (SIGILL) dès que la source
  grossit d'une variante (le même source de base se compile et tourne) : la
  fragilité est dans la chaîne d'émission, pas dans les variantes.

Une addition décimale par blocs de 8 chiffres (`badd_pos`) a été écrite et
validée (1 521 cas contre l'original, 0 écart) mais pas chronométrée : les
domaines mesurés ne la sollicitent pas.

## 6. Limites connues

- Le gain des listes/tables reste borné par la représentation SÉRIALISÉE :
  chaque accès rescanne la chaîne depuis le début. Seul un changement de
  représentation (liste native) ou un runtime à index O(1) lèverait le O(N).
- L'allocateur bump de G5 ne libère rien : les copies intermédiaires se paient
  en mémoire autant qu'en temps.

# 8. Deuxième passe (11/12/2026) : cadre d'appel, `badd_pos`, `bi_texte`

Méthode inchangée (§1) : A/B sur ELF natifs compilés par le même C0, CPU
épinglé (19), médiane de 3 tirages. Copies, harnais et moteurs reconstruits :
`/tmp/opencode/vitesse2/` (dossier volatile). Aucun fichier du dépôt modifié ;
les diffs prêts à appliquer sont en §8.7. Trois moteurs publiés servent de
jalons : `fix23` (avant détachement du cadre), `fix24` (cadre détaché,
`pack_ret` O(1)), `fix25` (+ `tab_set`).

## 8.1 Le détachement de cadre n'est PAS la cause de la régression `liste`/`exact`

Mêmes sources que `final.py`, mêmes arguments, 2 à 5 tirages.

| domaine | N | fix23 s | fix24 s | fix25 s | fix24/fix23 | fix25/fix24 |
|---|---:|---:|---:|---:|---:|---:|
| boucle | 20 000 | 0,1062 | 0,1027 | 0,1012 | 0,97 | 0,99 |
| appel | 4 000 | 0,2620 | 0,0536 | 0,0484 | 0,20 | 0,90 |
| liste | 500 | 0,4105 | 0,4051 | 0,4898 | **0,99** | **1,21** |
| chaine | 10 000 | 0,1939 | 0,1702 | 0,1975 | 0,88 | 1,16 |
| table | 300 | 0,8628 | 0,6980 | 0,6317 | 0,81 | 0,91 |
| recursif | 100 | 0,0502 | 0,0501 | 0,0499 | 1,00 | 1,00 |
| exact | 1 500 | 0,7340 | 0,6782 | 0,8456 | **0,92** | **1,25** |
| fibiter | 50 000 | 0,2366 | 0,2187 | 0,2240 | 0,92 | 1,02 |
| crible | 20 000 | 0,4675 | 0,4503 | 0,4526 | 0,96 | 1,01 |

`fix24` ne perd RIEN sur `liste` (0,99) et gagne 8 % sur `exact` : le
détachement de cadre n'explique pas la régression. Celle attribuée à « fix24 »
apparaît en réalité entre `fix24` et `fix25`, à la publication de
`tab_set`/`num_at`/`tv_join`.

## 8.2 La régression fix24 → fix25 est un effet d'ADRESSE, pas d'algorithme

Désassemblage des deux ELF (`objdump -D -b binary -m aarch64` sur le segment
RX), cibles de branchement normalisées, puis recherche de chaque fenêtre de 16
instructions de l'un dans l'autre :

| contrôle | résultat |
|---|---|
| fenêtres de 16 instructions de fix24 retrouvées dans fix25 | **985 271 / 985 293 = 99,998 %** |
| fenêtres de 16 instructions de fix25 retrouvées dans fix24 | **985 979 / 986 088 = 99,989 %** |

Le code est identique instruction pour instruction ; seule son ADRESSE change
(insertion de `num_at`/`tv_join` avant `tab_set`, décalant tout ce qui suit).
Ce n'est pas un algorithme plus lent mais un effet de disposition/alignement :
±10 à 25 % sur certains domaines pour un delta de 3 180 octets.

Expérience de confirmation : un moteur `moteur3` reconstruit avec la MÊME source
que fix25 mais `num_at`/`tv_join` déplacés à la fin du fichier. Mesuré : sa
disposition ÉMISE est identique à fix25 (mêmes comptages de correspondance
instruction par instruction contre fix24), et ses temps aussi (`liste` 0,4869,
`exact` 0,8692). Conclusion : l'émetteur ne place pas les fonctions dans l'ordre
du source, donc déplacer le code dans le source ne change rien ; la disposition
se règle au niveau de l'émetteur G5 (alignement des fonctions), pas d'un diff
d'agent. `moteur3` n'est pas retenu.

## 8.3 Fenêtre de détachement : mesurée, REJETÉE

Modèle natif fidèle de `call_fn_direct` (mémoire de B éléments, 4 slots ajoutés,
3 écritures de slots, N = 5 000) :

| variante | B=10 | B=50 | B=200 |
|---|---:|---:|---:|
| sans détachement (fix23) | 1,5888 | 1,5769 | 1,6569 |
| copie complète (fix25) | **0,0032** | **0,0104** | 0,0392 |
| fenêtre K=64 | 0,0074 | 0,0133 | 0,0350 |
| fenêtre K=256 | 0,0213 | 0,0284 | 0,0503 |

La copie complète garde un coût linéaire en B, ~5 à 500× sous le
non-détachement ; la fenêtre ne gagne que 11 % à B=200 et perd ×2,3 à B=10.
**Rejetée** : garder la copie complète.

## 8.4 `badd_pos` par blocs de 8 chiffres : RETENU

Cause : la boucle d'origine fait `digit_at` (`sous_chaine` coûte O(position) :
elle compte les points de code depuis le début) et `chiffre + $r`
(concaténation à GAUCHE, O(n) par chiffre) : O(n²) par addition.
Variante : blocs de 8 chiffres lus en entiers natifs, du moins significatif au
plus significatif, assemblage par liste + `tv_join` + `bnorm` ; garde-fou
`longueur < 17` qui rend la boucle d'origine aux petits nombres.

Validation : 238 cas (longueurs 1..120 dans les deux ordres, 900 chiffres) =
**0 écart**. Micro A/B natif (opérandes de taille fixe, K additions, même
driver) :

| n chiffres | K | origine s | blocs s | gain |
|---:|---:|---:|---:|---:|
| 50 | 400 | 0,0037 | 0,0014 | ×2,70 |
| 200 | 150 | 0,0141 | 0,0021 | ×6,83 |
| 800 | 50 | 0,0639 | 0,0056 | ×11,42 |

Bout en bout sous le moteur (`$x + $y` sur deux entiers exacts de n chiffres,
K fois) :

| n | K | fix25 s | moteur2 s | gain | RSS fix25 | RSS moteur2 |
|---:|---:|---:|---:|---:|---:|---:|
| 400 | 1 000 | 0,5430 | 0,1862 | ×2,92 | 145,6 Mio | 50,3 Mio |
| 1 600 | 200 | 1,6315 | 0,5380 | ×3,03 | 302,2 Mio | 43,5 Mio |
| 3 200 | 100 | 3,2834 | 1,1156 | ×2,94 | 569,5 Mio | 70,3 Mio |

Non-régression `tests_selfhost/` contre fix25 : **144/144 identiques**.

## 8.5 `bi_texte` linéaire : RETENU

Cause : `bi_texte` construit le texte du bigint par `$s = $s + bloc` (O(n²)
octets copiés pour n limbs). Variante : les mêmes morceaux accumulés dans une
liste puis joints par `tv_join` (déjà présent dans le moteur depuis fix25).

Validation : 120 cas + grand nombre + zéro signé + négatif = **0 écart**.
Micro A/B natif isolé (`bi_texte` seul, L limbs, 2 000 appels) :

| L limbs | origine s | linéaire s | gain |
|---:|---:|---:|---:|
| 100 | 0,0552 | 0,0237 | ×2,33 |
| 300 | 0,3788 | 0,0727 | ×5,21 |
| 500 | 1,0033 | 0,1149 | ×8,74 |

Factorielle complète (jeu de helpers bigint extrait du moteur) :

| N | origine s | linéaire s | gain |
|---:|---:|---:|---:|
| 300 | 0,0079 | 0,0065 | ×1,21 |
| 800 | 0,1205 | 0,0807 | ×1,49 |
| 1 500 | 0,7906 | 0,4705 | ×1,68 |

Domaine `exact` (1 500!) sous le moteur reconstruit : fix25 **0,8787 s /
709,2 Mio** → moteur **0,5866 s / 294,2 Mio**, soit **×1,50** en temps et
**−58 %** de pic mémoire. Non-régression `tests_selfhost/` contre fix25 :
**144/144 identiques**.

## 8.6 Ratios Rose/Rust des moteurs reconstruits

Rust = oracle du dépôt ; moteur = fix25 + `bi_texte` linéaire ; moteur2 = fix25
+ `badd_pos` blocs. Même harnais, même session ; l'oracle inclut ~5-10 ms de
démarrage, donc les × absolus restent indicatifs (règle du §4 : seul
l'avant/après se compare).

| domaine | N | Rust s | fix25 s | moteur s | moteur2 s | ×Rust fix25 | ×Rust moteur | ×Rust moteur2 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| boucle | 20 000 | 0,0318 | 0,1053 | 0,1054 | 0,1009 | 3,3 | 3,3 | 3,2 |
| appel | 4 000 | 0,0074 | 0,0500 | 0,0548 | 0,0540 | 6,8 | 7,4 | 7,3 |
| liste | 500 | 0,0054 | 0,4872 | 0,4477 | 0,4083 | 90,2 | 82,9 | 75,6 |
| chaine | 10 000 | 0,0073 | 0,2034 | 0,1899 | 0,1831 | 27,9 | 26,0 | 25,1 |
| table | 300 | 0,0055 | 0,6393 | 0,5655 | 0,5374 | 116,2 | 102,8 | 97,7 |
| recursif | 100 | 0,0056 | 0,0479 | 0,0518 | 0,0459 | 8,6 | 9,3 | 8,2 |
| exact | 1 500 | 0,0056 | 0,8787 | **0,5866** | 0,7606 | 156,9 | **104,8** | 135,8 |
| fibiter | 50 000 | 0,0052 | 0,2297 | 0,2223 | 0,2278 | 44,2 | 42,8 | 43,8 |
| crible | 20 000 | 0,0206 | 0,4707 | 0,4639 | 0,4639 | 22,9 | 22,5 | 22,5 |

Lecture : seules les lignes `exact` (bi_texte) et le banc d'additions de §8.4
(badd_pos) sont ATTRIBUABLES aux correctifs. Les écarts de ±5 à 16 % des autres
domaines sont des effets d'ADRESSE (§8.2), pas des gains d'algorithme : ils
changent de signe d'un build à l'autre.

## 8.7 Diffs prêts à appliquer

`bi_texte` (moteur) :

```diff
--- a/compilateur/moteur_complet.rose
+++ b/compilateur/moteur_complet.rose
@@ -9898,14 +9898,18 @@
   retour $z + $s
 }
 
-fn bi_texte(v: liste<entier>) -> chaine {
+fn bi_texte($v: liste<entier>) -> chaine {
+  # Assemblage LINÉAIRE : mêmes morceaux que l'original, mais accumulés dans
+  # une liste puis joints par tv_join (O(total·log k)) au lieu de
+  # $s = $s + morceau (O(n²) octets copiés pour n limbs).
   $cnt = v[1]
-  $s = chaine(v[2 + $cnt - 1])
+  $mor = [""]
   $k = $cnt - 2
   tant_que ($k >= 0) {
-    $s = $s + bi_huit_chiffres(v[2 + $k])
+    joindre($mor, bi_huit_chiffres(v[2 + $k]))
     $k = $k - 1
   }
+  $s = chaine(v[2 + $cnt - 1]) + tv_join($mor)
   si (v[0] < 0 et $cnt == 1 et v[2] == 0) {
     # zéro signé :: jamais produit par l'API, garde-fou déterministe
     retour "0"
```

`badd_pos` (moteur2) :

```diff
--- a/compilateur/moteur_complet.rose
+++ b/compilateur/moteur_complet.rose
@@ -5056,21 +5056,60 @@
   si ($sa == 1) { $c = 0 - $c }
   retour $c
 }
+fn brib_huit($x: entier) -> chaine {
+  # bloc de 8 chiffres, zéros de tête compris (sous_chaine court = O(8))
+  $s = chaine($x)
+  retour sous_chaine("00000000", 0, 8 - longueur($s)) + $s
+}
 fn badd_pos($a: chaine, $b: chaine) -> chaine {
-  $i = longueur($a) - 1
-  $j = longueur($b) - 1
+  $la = longueur($a)
+  $lb = longueur($b)
+  si ($la < 17 ou $lb < 17) {
+    # petits nombres : boucle chiffre d'origine
+    $i = $la - 1
+    $j = $lb - 1
+    $carry = 0
+    $r = ""
+    tant_que ($i >= 0 ou $j >= 0 ou $carry > 0) {
+      $s = $carry
+      si ($i >= 0) { $s = $s + digit_at($a, $i) }
+      si ($j >= 0) { $s = $s + digit_at($b, $j) }
+      $r = chaine($s % 10) + $r
+      $carry = $s ÷ 10
+      $i = $i - 1
+      $j = $j - 1
+    }
+    retour $r
+  }
+  # blocs de 8 chiffres lus en entiers natifs, du moins significatif au plus
+  # significatif ; assemblage par liste (O(k)) au lieu de concat à gauche.
+  $ia = $la
+  $ib = $lb
   $carry = 0
-  $r = ""
-  tant_que ($i >= 0 ou $j >= 0 ou $carry > 0) {
-    $s = $carry
-    si ($i >= 0) { $s = $s + digit_at($a, $i) }
-    si ($j >= 0) { $s = $s + digit_at($b, $j) }
-    $r = chaine($s % 10) + $r
-    $carry = $s ÷ 10
-    $i = $i - 1
-    $j = $j - 1
+  $mor = [""]
+  tant_que ($ia > 0 ou $ib > 0 ou $carry > 0) {
+    $da = 0
+    si ($ia > 0) {
+      $d = $ia - 8
+      si ($d < 0) { $d = 0 }
+      $da = entier(sous_chaine($a, $d, $ia))
+      $ia = $d
+    }
+    $db = 0
+    si ($ib > 0) {
+      $d = $ib - 8
+      si ($d < 0) { $d = 0 }
+      $db = entier(sous_chaine($b, $d, $ib))
+      $ib = $d
+    }
+    $s = $da + $db + $carry
+    $carry = $s ÷ 100000000
+    joindre($mor, brib_huit($s % 100000000))
   }
-  retour $r
+  $rev = [""]
+  $k = longueur($mor) - 1
+  tant_que ($k >= 1) { joindre($rev, $mor[$k]); $k = $k - 1 }
+  retour bnorm(tv_join($rev))
 }
 fn bsub_pos($a: chaine, $b: chaine) -> chaine {
   $i = longueur($a) - 1
```

Les deux correctifs touchent des fonctions disjointes (`badd_pos`/`brib_huit`
d'un côté, `bi_texte` de l'autre) : ils se composent sans interaction. Les deux
sources patchées passent `rose verif` sous l'oracle (« vérifié »).

## 8.8 Constat annexe : deux `pour` du même nom de variable dans la même portée

Trouvé en écrivant les micro-benchmarks : deux boucles `pour k …` successives
dans la même portée produisent un ELF natif qui meurt en **SIGILL** (C0
`C0-0198-rir-to-elf.elf`). Reproducteur minimal :

```
$dummy = lire_texte("/dev/null")
$a = "1"
pour k de 0 vers 9 { $a = $a + chaine(k) }
$b = "9"
pour k de 0 vers 9 { $b = $b + chaine(k) }
>> "RESULT:" + chaine(longueur($a) + longueur($b))
```

SIGILL. Avec `pour j` à la seconde boucle : `RESULT:20`, correct. Contournement :
noms de variables distincts. Ce n'est pas un problème de vitesse, mais il piège
tout harnais de mesure qui réutilise un compteur.
# 9. Troisième passe (11/12/2026) : fenêtres de balayage pour `lst_get` et `tab_has`

Méthode inchangée (§1) : A/B sur ELF natifs produits par le même C0, CPU
épinglé, médiane de tirages, jamais de mesure sous l'interpréteur ni sous
l'oracle. C0 de cette passe : `fix25.elf` (pipeline `rir` puis `aot-rir`).
Copies, harnais et moteurs reconstruits : `/tmp/opencode/vitesse3/` (dossier
volatile). Aucun fichier de code du dépôt modifié ; les diffs sont en §9.5.

## 9.1 Le principe : plusieurs éléments par accès O(position)

Toute lecture de chaîne G5 (`sous_chaine`, `$s[$i]`) coûte O(position) : le
runtime compte les points de code depuis le début de la chaîne. Les balayages
de `lst_get`/`tab_has` enchaînaient un accès par caractère de longueur, donc
O(longueur) accès chacun O(position), et de proche en proche O(n³) pour n
éléments.

Les variantes retenues lisent une FENÊTRE de 64 points de code en UN accès
O(position), puis analysent plusieurs éléments ENTIÈREMENT dans la fenêtre
(`$x[$e]` sur 64 caractères coûte O(e) ≤ 64, négligeable devant O(position)).
Le nombre d'accès O(position) est divisé par le nombre d'éléments qui tiennent
dans la fenêtre (~6 à 8 pour des entrées de 8 à 10 caractères). W=64 a été
choisi par criblage à N=300 (`tab_has` : W=32 ×5,74, **W=64 ×7,12**,
W=128 ×6,43 ; au-delà, le coût local O(W²) par fenêtre reprend).

Garde-fous de la fenêtre :
- un élément qui ne tient pas dans la fenêtre n'est jamais coupé : on avance
  jusqu'à son début et on refait une fenêtre ; si le PREMIER élément ne tient
  toujours pas (valeur très longue, bigint…), repli sur le chemin scalaire
  d'origine (`num_at` + `sous_chaine`), qui avance d'un élément ;
- aucun élément n'est copié tant qu'il n'est pas celui qu'on cherche ;
- aucune allocation par élément analysé : la fenêtre est réutilisée.

## 9.2 Micro A/B natif (3 tailles)

Banc : construction DIRECTE de la valeur sérialisée (hors chrono), puis 8
tours de N accès. A = source actuelle, B = variante en fenêtre (W=64),
A2/B2 = répétitions entrelacées pour contrôler l'effet d'adresse (§8.2).

### `tab_has` (N clés présentes, N recherches par tour)

| N | A s | B s | A/A | B/B | gain |
|---:|---:|---:|---:|---:|---:|
| 150 | 0,2388 | 0,0543 | 0,14 % | 0,48 % | **×4,39** |
| 300 | 1,9306 | 0,2738 | 0,02 % | 0,71 % | **×7,05** |
| 500 | 9,1586 | 0,9487 | 0,09 % | 1,62 % | **×9,64** |

### `lst_get` (N éléments, N accès par tour)

| N | A s | B s | A/A | B/B | gain |
|---:|---:|---:|---:|---:|---:|
| 150 | 0,0660 | 0,0203 | 0,96 % | 0,74 % | **×3,22** |
| 300 | 0,4870 | 0,0918 | 0,08 % | 1,39 % | **×5,30** |
| 500 | 2,2428 | 0,2954 | 0,01 % | 0,74 % | **×7,65** |

Le gain CROÎT avec N : c'est la signature d'un gain asymptotique (moins de
fenêtres par recherche), pas d'un effet d'adresse (qui ne dépend pas de N).

`tab_get` a été criblé séparément : sa variante « longueurs par `num_at`, sans
`vpay` » (sans fenêtre) donne ×1,47 aux trois tailles, mais elle n'est pas
retenue ici (2 cibles sur 3 autorisées ; le même principe de fenêtre s'y
appliquerait tel quel).

## 9.3 Validation

1. Programme de validation aléatoire (80 cas, n = 3 à 25 éléments) comparant
   l'original renommé et la variante sur les MÊMES valeurs, sous fix25 :
   clés et valeurs hostiles (vides, `:`, `|`, chiffres, unicode, longueurs
   > 64 et champs de 8 chiffres), indices −2 … n+2 pour `lst_get`, clés
   présentes et inventées pour `tab_has`, listes et tables vides.
   Résultat : **0 écart**.
2. Non-régression `tests_selfhost/` (144 tests) sur les moteurs reconstruits
   par le MÊME C0 (`rir` + `aot-rir`, 1498 s / 1521 s en parallèle) :

| paire | identiques | divergents |
|---|---:|---:|
| fix25 vs A (source du dépôt inchangée) | **144** | 0 |
| fix25 vs B (source + fenêtres) | **144** | 0 |
| A vs B | **144** | 0 |

## 9.4 Bout en bout (8 domaines)

Même harnais que §8.6, même session. Rust = oracle du dépôt ; fix25 = moteur
publié ; A = source actuelle reconstruite ; B = A + fenêtres. Médiane de 3
tirages, CPU épinglé. L'oracle inclut ~10 ms de démarrage : les × absolus
restent indicatifs, seul l'avant/après se compare.

| domaine | N | Rust s | fix25 s | A s | B s | ×Rust A | ×Rust B | B/A |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| boucle | 20 000 | 0,0055 | 0,1055 | 0,1603 | 0,0881 | 29,1 | 16,0 | 0,55 |
| appel | 4 000 | 0,0182 | 0,0544 | 0,0565 | 0,0557 | 3,1 | 3,1 | 0,99 |
| liste | 500 | 0,0053 | 0,4966 | 0,5027 | **0,1007** | 94,8 | **19,0** | **0,20** |
| chaine | 10 000 | 0,0039 | 0,1931 | 0,2621 | 0,1904 | 67,2 | 48,8 | 0,73 |
| table | 300 | 0,0078 | 0,6624 | 0,6456 | **0,4177** | 82,8 | **53,6** | **0,65** |
| recursif | 100 | 0,0029 | 0,0399 | 0,0443 | 0,0475 | 15,3 | 16,4 | 1,07 |
| exact | 1 500 | 0,0239 | 1,0255 | 0,6918 | 0,7380 | 28,9 | 30,9 | 1,07 |
| fibiter | 50 000 | 0,0022 | 0,2621 | 0,2399 | 0,2761 | 109,0 | 125,5 | 1,15 |
| crible | 20 000 | 0,0192 | 0,4892 | 0,5573 | 0,6157 | 29,0 | 32,1 | 1,10 |

Confirmation sur les deux domaines ciblés (5 tirages, A/B entrelacés) :
`table` A 0,6633 / 0,6565 → B 0,4334 / 0,4262 (**×1,53**) ; `liste`
A 0,5031 / 0,5062 → B 0,0815 / 0,1040 (**×4,8 à ×6,2 selon le tirage**).

Lecture :
- **liste ×5** et **table ×1,5** sont ATTRIBUABLES aux fenêtres : `liste` passe
  de ×95 à ×19 du Rust, `table` de ×83 à ×54.
- Les autres lignes ne bougent pas d'algorithme : leurs écarts (±10 à 45 %)
  sont les effets d'ADRESSE déjà caractérisés en §8.2 (code identique à
  l'instruction près, disposition différente). `boucle` en est le cas extrême :
  A y est un outlier lent (fix25 0,1055, A 0,1603, B 0,0881) alors qu'aucune
  fonction de boucle n'est touchée. `crible` garde sa divergence connue
  (`tampon`), antérieure et inchangée.
- Mémoire : `table` 49,4 → 59,6 Mio (+21 %), `liste` 36,6 → 40,5 Mio
  (+11 %) : les fenêtres allouent des chaînes transitoires que l'allocateur
  bump de G5 ne libère pas. Compromis accepté pour ×1,5 et ×5.

## 9.5 Diffs

Appliqués à `compilateur/moteur_complet.rose` (mêmes noms de fonctions : aucun
site d'appel ne change). Fichier diff complet :
`/tmp/opencode/vitesse3/engine/correctifs.diff` (volatile) ; copie ci-dessous.

```diff
--- a/compilateur/moteur_complet.rose
+++ b/compilateur/moteur_complet.rose
@@ -5511,18 +5511,45 @@
   retour "l:" + chaine(entier(sous_chaine($p, 0, $i)) + 1) + "|" + sous_chaine($p, $i + 1, longueur($p)) + item_enc($v)
 }
 fn lst_get($l: chaine, $ix: entier) -> chaine {
-  $b = vpay($l)
-  $p = body_off($b) + 1
-  $N = longueur($b)
+  $N = longueur($l)
+  $n = num_at($l, 2)
+  si ($n < 0) { retour "v:" }
+  $p = 2 + longueur(chaine($n)) + 1
   $k = 0
-  tant_que ($p < $N et $k <= $ix) {
-    $j = $p
-    tant_que ($j < $N et ordre($b[$j]) != 58) { $j = $j + 1 }
-    $ln = entier(sous_chaine($b, $p, $j))
-    $val = sous_chaine($b, $j + 1, $j + 1 + $ln)
-    si ($k == $ix) { retour $val }
-    $p = $j + 1 + $ln + 1
-    $k = $k + 1
+  tant_que ($p < $N) {
+    $fin = $p + 64
+    si ($fin > $N) { $fin = $N }
+    $x = sous_chaine($l, $p, $fin)
+    $m = longueur($x)
+    $d = 0
+    $avance = 0
+    $stop = 0
+    tant_que ($d < $m et $stop == 0) {
+      $e = $d
+      tant_que ($e < $m et ordre($x[$e]) >= 48 et ordre($x[$e]) <= 57) { $e = $e + 1 }
+      si ($e >= $m ou $e == $d) { $stop = 1 }
+      sinon {
+        $ln = entier(sous_chaine($x, $d, $e))
+        $f = $e + 1 + $ln + 1
+        si ($f > $m) { $stop = 1 }
+        sinon {
+          si ($k == $ix) { retour sous_chaine($l, $p + $e + 1, $p + $e + 1 + $ln) }
+          $k = $k + 1
+          $d = $f
+          $avance = $d
+        }
+      }
+    }
+    si ($avance == 0) {
+      $ln = num_at($l, $p)
+      si ($ln < 0) { retour "v:" }
+      $q = $p + longueur(chaine($ln)) + 1
+      si ($k == $ix) { retour sous_chaine($l, $q, $q + $ln) }
+      $k = $k + 1
+      $p = $q + $ln + 1
+    } sinon {
+      $p = $p + $avance
+    }
   }
   retour "v:"
 }
@@ -5549,20 +5576,53 @@
   retour "v:"
 }
 fn tab_has($t: chaine, $k: chaine) -> booleen {
-  $b = vpay($t)
-  $p = body_off($b) + 1
-  $N = longueur($b)
+  $N = longueur($t)
+  $n = num_at($t, 2)
+  si ($n < 0) { retour faux }
+  $p = 2 + longueur(chaine($n)) + 1
+  $lk = longueur($k)
   tant_que ($p < $N) {
-    $j = $p
-    tant_que ($j < $N et ordre($b[$j]) != 58) { $j = $j + 1 }
-    $ln = entier(sous_chaine($b, $p, $j))
-    $key = sous_chaine($b, $j + 1, $j + 1 + $ln)
-    si ($key == $k) { retour vrai }
-    $q = $j + 2 + $ln
-    $j2 = $q
-    tant_que ($j2 < $N et ordre($b[$j2]) != 58) { $j2 = $j2 + 1 }
-    $lv = entier(sous_chaine($b, $q, $j2))
-    $p = $j2 + 1 + $lv + 1
+    $fin = $p + 64
+    si ($fin > $N) { $fin = $N }
+    $x = sous_chaine($t, $p, $fin)
+    $m = longueur($x)
+    $d = 0
+    $avance = 0
+    $stop = 0
+    tant_que ($d < $m et $stop == 0) {
+      $e = $d
+      tant_que ($e < $m et ordre($x[$e]) >= 48 et ordre($x[$e]) <= 57) { $e = $e + 1 }
+      si ($e >= $m ou $e == $d) { $stop = 1 }
+      sinon {
+        $lkk = entier(sous_chaine($x, $d, $e))
+        $q = $e + 1
+        si ($lkk == $lk et sous_chaine($x, $q, $q + $lkk) == $k) { retour vrai }
+        $r = $q + $lkk + 1
+        si ($r > $m) { $stop = 1 }
+        sinon {
+          $e2 = $r
+          tant_que ($e2 < $m et ordre($x[$e2]) >= 48 et ordre($x[$e2]) <= 57) { $e2 = $e2 + 1 }
+          si ($e2 >= $m ou $e2 == $r) { $stop = 1 }
+          sinon {
+            $lv = entier(sous_chaine($x, $r, $e2))
+            $f = $e2 + 1 + $lv + 1
+            si ($f > $m) { $stop = 1 } sinon { $d = $f; $avance = $d }
+          }
+        }
+      }
+    }
+    si ($avance == 0) {
+      $lk2 = num_at($t, $p)
+      si ($lk2 < 0) { retour faux }
+      $q = $p + longueur(chaine($lk2)) + 1
+      $r = $q + $lk2 + 1
+      si ($lk2 == $lk et sous_chaine($t, $q, $q + $lk2) == $k) { retour vrai }
+      $lv = num_at($t, $r)
+      si ($lv < 0) { retour faux }
+      $p = $r + longueur(chaine($lv)) + 1 + $lv + 1
+    } sinon {
+      $p = $p + $avance
+    }
   }
   retour faux
 }
```

Les deux fonctions sont indépendantes (aucune ne s'appelle l'autre) : les
deux hunks se composent sans interaction.

# 10. Quatrième passe (11/12/2026) : `tab_get`, `tab_set`, `bmul`

Méthode inchangée (§1) : A/B sur ELF natifs compilés par le même C0
(`fix25.elf`, pipeline `rir` puis `aot-rir`), CPU épinglé (15), médiane de 3
tirages, jamais de mesure sous l'interpréteur ni sous l'oracle. Copies,
harnais et moteurs reconstruits : `/tmp/opencode/vitesse4/` (dossier
volatile). Aucun fichier de code du dépôt modifié ; les trois correctifs
sont en §10.5.

Trois correctifs indépendants (fonctions disjointes) :

1. `tab_get` : même fenêtre de 64 points de code que `tab_has` (§9) ;
2. `tab_set` : fenêtre de 64 + copie de TRANCHES contiguës (au lieu d'une
   copie par entrée gardée) ;
3. `bmul` : chemin court quand un opérande tient en ≤ 9 chiffres (blocs de
   8 chiffres natifs, fenêtre W=128, assemblage par liste + `tv_join`).

## 10.1 Micro A/B natif (3 tailles)

A/B entrelacés (A, B, A2, B2), médiane de 3 exécutions par variante,
construction des données hors chrono. `gain` = min(A,A2) / min(B,B2).

### `tab_get` (W=64), N recherches par tour, 6 tours

| N | A s | A2 s | B s | B2 s | A/A | B/B | gain |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 150 | 0,1587 | 0,1629 | 0,0338 | 0,0377 | 2,6 % | 11,5 % | **×4,69** |
| 300 | 1,2702 | 1,2704 | 0,1820 | 0,1540 | 0,0 % | 18,2 % | **×8,25** |
| 500 | 5,9785 | 5,9811 | 0,5391 | 0,5525 | 0,0 % | 2,5 % | **×11,09** |

### `tab_set` (W=64 + tranches), N insertions de clés neuves

| N | A s | A2 s | B s | B2 s | A/A | B/B | gain |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 150 | 0,0301 | 0,0306 | 0,0069 | 0,0076 | 1,6 % | 10,0 % | **×4,37** |
| 300 | 0,2475 | 0,2439 | 0,0315 | 0,0375 | 1,5 % | 19,0 % | **×7,75** |
| 500 | 1,1130 | 1,1110 | 0,1263 | 0,1233 | 0,2 % | 2,5 % | **×9,01** |

### `bmul`, factorielle itérative (le domaine « calcul exact »)

B = blocs de 8 seuls ; C = blocs + fenêtre W=128 (variante retenue).

| N | A s | A2 s | B s | C s | C2 s | A/A | C/C | gain B | gain C |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 300 | 0,0074 | 0,0071 | 0,0051 | 0,0041 | 0,0043 | 4,8 % | 4,8 % | ×1,40 | **×1,74** |
| 800 | 0,1094 | 0,1075 | 0,0801 | 0,0367 | 0,0390 | 1,8 % | 6,4 % | ×1,34 | **×2,93** |
| 1 500 | 0,6737 | 0,6638 | 0,5529 | 0,1587 | 0,1626 | 1,5 % | 2,5 % | ×1,21 | **×4,18** |

Le gain CROÎT avec N (×1,7 → ×4,2) : signature d'un gain asymptotique (moins
d'accès O(position) par nombre), pas d'un effet d'adresse. Tuning de W à
N=1 500 : W=64 ×3,62 ; **W=128 ×4,18** ; W=256 ×3,89 (C/C 25 %).

Contrôle du chemin GÉNÉRAL de `bmul` (deux opérandes > 9 chiffres, L chiffres,
K produits) : le code exécuté y est identique (seules deux comparaisons de
longueurs sont ajoutées en tête) et les mesures restent dans le bruit de
disposition : gain C ≈ 1,0 à 1,3 selon les tirages (L = 100 / 300 / 500),
avec A/A jusqu'à 31 % et C/C jusqu'à 54 %.

## 10.2 Validation (original contre variante, sorties comparées)

Programmes natifs comparant l'original renommé et la variante sur les mêmes
valeurs, clés/valeurs hostiles (vides, `:`, `|`, unicode, longues > 64,
préfixes, doublons, champs à 8 chiffres), dans les deux ordres :

| paire | cas | écarts |
|---|---:|---:|
| `tab_get` | 1 173 recherches (60 tables, clés présentes et inventées) | **0** |
| `tab_set` | 240 écritures (clé existante, neuve, hostile, vide) | **0** |
| `bmul` | 408 produits (120 paires aléatoires dans les deux ordres, matrice de 12 cas limites, grand nombre ; 1..140 chiffres signés, zéros, zéros de tête, seuils 9/10) | **0** |

Un écart transitoire de `tab_set` a été attribué à un ELF périmé réutilisé
par le harnais, pas à l'algorithme : après suppression de l'ELF, 0 écart. Le
`-0` de `bmul` a été corrigé (signe omis quand le résultat normalisé est
« 0 »).

## 10.3 Non-régression `tests_selfhost/` (144 tests)

Moteurs A (source actuelle) et B (A + les 3 correctifs) reconstruits par le
même C0 en parallèle (rir 1492 s / 1521 s, aot-rir 90 s / 91 s) :

| paire | identiques | divergents |
|---|---:|---:|
| fix25 vs B | **144** | 0 |
| A vs B | **144** | 0 |

## 10.4 Bout en bout (8 domaines)

Même harnais que §9.4, même session. A = source actuelle reconstruite,
B = A + les 3 correctifs. Médiane de 3 tirages, CPU épinglé.

| domaine | N | A s | B s | B/A | pic A Mio | pic B Mio |
|---|---:|---:|---:|---:|---:|---:|
| boucle | 20 000 | 0,0976 | 0,0903 | 0,93 | 134,3 | 105,0 |
| appel | 4 000 | 0,0627 | 0,0584 | 0,93 | 21,8 | 21,7 |
| liste | 500 | 0,0619 | 0,0671 | 1,08 | 39,0 | 38,9 |
| chaine | 10 000 | 0,1983 | 0,1665 | 0,84 | 212,6 | 212,5 |
| **table** | 300 | 0,3255 | **0,0842** | **0,26** | 58,3 | **49,9** |
| recursif | 100 | 0,0212 | 0,0200 | 0,94 | 22,9 | 22,8 |
| **exact** | 1 500 | 0,5904 | **0,2311** | **0,39** | 292,7 | **163,6** |
| fibiter | 50 000 | 0,2397 | 0,2148 | 0,90 | 283,7 | 283,6 |
| crible | 20 000 | 0,5427 | 0,5210 | 0,96 | 620,4 | 592,5 |

Deuxième salve sur les cibles : `table` A 0,3263 → B 0,0869 (**×3,75**) ;
`exact` A 0,5652 → B 0,2238 (**×2,53**).

Ratios contre l'oracle Rust mesuré dans la même session (démarrage inclus,
donc indicatifs) : `table` A ×13,1 → B **×3,5** ; `exact` A ×39,2 → B
**×15,5**. L'oracle lui-même varie fortement d'une session à l'autre
(`exact` : 0,0056 s en §8.6, 0,0144 s ici) : seul l'avant/après A→B se
compare.

Lecture : seules les lignes `table` et `exact` sont ATTRIBUABLES aux
correctifs ; les autres écarts (±10 à 16 %) sont les effets d'ADRESSE déjà
caractérisés en §8.2 (aucune fonction de ces domaines n'est touchée).

## 10.5 Diffs prêts à appliquer

Fichier `compilateur/moteur_complet.rose`, mêmes noms de fonctions (aucun
site d'appel ne change). Diff complet :
`/tmp/opencode/vitesse4/engine/correctifs.diff` (volatile) ; copie
ci-dessous.

```diff
--- a/compilateur/moteur_complet.rose
+++ b/compilateur/moteur_complet.rose
@@ -5166,11 +5166,58 @@
   si ($neg) { $r = "-" + $r }
   retour bnorm($r)
 }
+fn bmul_small_fen($a: chaine, $k: entier) -> chaine {
+  si ($k == 0 ou $a == "0") { retour "0" }
+  $neg = faux
+  $aa = $a
+  si (longueur($aa) > 0 et sous_chaine($aa, 0, 1) == "-") { $neg = vrai; $aa = sous_chaine($aa, 1, longueur($aa)) }
+  $ia = longueur($aa)
+  $carry = 0
+  $mor = [""]
+  tant_que ($ia > 0) {
+    $d = $ia - 128
+    si ($d < 0) { $d = 0 }
+    $x = sous_chaine($aa, $d, $ia)
+    $e = longueur($x)
+    tant_que ($e > 0) {
+      $s = $e - 8
+      si ($s < 0) { $s = 0 }
+      $bloc = entier(sous_chaine($x, $s, $e))
+      $p = $bloc * $k + $carry
+      $carry = $p div 100000000
+      joindre($mor, brib_huit($p % 100000000))
+      $e = $s
+    }
+    $ia = $d
+  }
+  tant_que ($carry > 0) {
+    joindre($mor, brib_huit($carry % 100000000))
+    $carry = $carry div 100000000
+  }
+  $rev = [""]
+  $j = longueur($mor) - 1
+  tant_que ($j >= 1) { joindre($rev, $mor[$j]); $j = $j - 1 }
+  $r = bnorm(tv_join($rev))
+  si ($neg et $r != "0") { $r = "-" + $r }
+  retour $r
+}
 fn bmul($a: chaine, $b: chaine) -> chaine {
-  # Superinstruction bigint : produit en limbs base 10^8 avec des entiers
-  # natifs (< 10^16 par produit, sans débordement du tag G5), puis une
-  # seule mise en forme décimale. Remplace l'école décimale O(na*nb) en
-  # chaînes (bmul_small + badd + bcmp par chiffre).
+  $sa = 0
+  si (longueur($a) > 0 et sous_chaine($a, 0, 1) == "-") { $sa = 1 }
+  $sb = 0
+  si (longueur($b) > 0 et sous_chaine($b, 0, 1) == "-") { $sb = 1 }
+  $da = longueur($a) - $sa
+  $db = longueur($b) - $sb
+  si ($db <= 9 et $da > 9) {
+    $r = bmul_small_fen($a, entier(sous_chaine($b, $sb, longueur($b))))
+    si ($sb == 1 et $r != "0") { $r = bneg($r) }
+    retour $r
+  }
+  si ($da > 0 et $da <= 9) {
+    $r = bmul_small_fen($b, entier(sous_chaine($a, $sa, longueur($a))))
+    si ($sa == 1 et $r != "0") { $r = bneg($r) }
+    retour $r
+  }
   $pa = bi_depuis_chaine($a)
   $pb = bi_depuis_chaine($b)
   retour bi_texte(bi_mul($pa, $pb))
@@ -5556,25 +5603,75 @@
 fn tab_empty() -> chaine { retour "t:0|" }
 fn tab_len($t: chaine) -> entier { retour lst_len($t) }
 fn tab_body($t: chaine) -> chaine { retour lst_body($t) }
+
 fn tab_get($t: chaine, $k: chaine) -> chaine {
-  $b = vpay($t)
-  $p = body_off($b) + 1
-  $N = longueur($b)
+  $N = longueur($t)
+  $n = num_at($t, 2)
+  si ($n < 0) { retour "v:" }
+  $p = 2 + longueur(chaine($n)) + 1
+  $lk = longueur($k)
   tant_que ($p < $N) {
-    $j = $p
-    tant_que ($j < $N et ordre($b[$j]) != 58) { $j = $j + 1 }
-    $ln = entier(sous_chaine($b, $p, $j))
-    $key = sous_chaine($b, $j + 1, $j + 1 + $ln)
-    $q = $j + 2 + $ln
-    $j2 = $q
-    tant_que ($j2 < $N et ordre($b[$j2]) != 58) { $j2 = $j2 + 1 }
-    $lv = entier(sous_chaine($b, $q, $j2))
-    $val = sous_chaine($b, $j2 + 1, $j2 + 1 + $lv)
-    si ($key == $k) { retour $val }
-    $p = $j2 + 1 + $lv + 1
+    $fin = $p + 64
+    si ($fin > $N) { $fin = $N }
+    $x = sous_chaine($t, $p, $fin)
+    $m = longueur($x)
+    $d = 0
+    $avance = 0
+    $stop = 0
+    tant_que ($d < $m et $stop == 0) {
+      $e = $d
+      tant_que ($e < $m et ordre($x[$e]) >= 48 et ordre($x[$e]) <= 57) { $e = $e + 1 }
+      si ($e >= $m ou $e == $d) { $stop = 1 }
+      sinon {
+        $lkk = entier(sous_chaine($x, $d, $e))
+        $q = $e + 1
+        si ($lkk == $lk et sous_chaine($x, $q, $q + $lkk) == $k) {
+          $r = $q + $lkk + 1
+          $e2 = $r
+          tant_que ($e2 < $m et ordre($x[$e2]) >= 48 et ordre($x[$e2]) <= 57) { $e2 = $e2 + 1 }
+          si ($e2 < $m et $e2 > $r) {
+            $lv = entier(sous_chaine($x, $r, $e2))
+            si ($e2 + 1 + $lv <= $m) { retour sous_chaine($x, $e2 + 1, $e2 + 1 + $lv) }
+          }
+          $rv = $p + $r
+          $lv = num_at($t, $rv)
+          $dv = longueur(chaine($lv))
+          retour sous_chaine($t, $rv + $dv + 1, $rv + $dv + 1 + $lv)
+        }
+        $r = $q + $lkk + 1
+        si ($r > $m) { $stop = 1 }
+        sinon {
+          $e2 = $r
+          tant_que ($e2 < $m et ordre($x[$e2]) >= 48 et ordre($x[$e2]) <= 57) { $e2 = $e2 + 1 }
+          si ($e2 >= $m ou $e2 == $r) { $stop = 1 }
+          sinon {
+            $lv = entier(sous_chaine($x, $r, $e2))
+            $f = $e2 + 1 + $lv + 1
+            si ($f > $m) { $stop = 1 } sinon { $d = $f; $avance = $d }
+          }
+        }
+      }
+    }
+    si ($avance == 0) {
+      $ln = num_at($t, $p)
+      si ($ln < 0) { retour "v:" }
+      $q = $p + longueur(chaine($ln)) + 1
+      si ($ln == $lk et sous_chaine($t, $q, $q + $ln) == $k) {
+        $rv = $q + $ln + 1
+        $lv = num_at($t, $rv)
+        $dv = longueur(chaine($lv))
+        retour sous_chaine($t, $rv + $dv + 1, $rv + $dv + 1 + $lv)
+      }
+      $lv = num_at($t, $q + $ln + 1)
+      si ($lv < 0) { retour "v:" }
+      $p = $q + $ln + 1 + longueur(chaine($lv)) + 1 + $lv + 1
+    } sinon {
+      $p = $p + $avance
+    }
   }
   retour "v:"
 }
+
 fn tab_has($t: chaine, $k: chaine) -> booleen {
   $N = longueur($t)
   $n = num_at($t, 2)
@@ -5626,29 +5723,81 @@
   }
   retour faux
 }
+
 fn tab_set($t: chaine, $k: chaine, $v: chaine) -> chaine {
   $N = longueur($t)
   $n = num_at($t, 2)
   si ($n < 0) { retour $t }
   $q = 2 + longueur(chaine($n)) + 1
   $mor = [""]
-  $cnt = 0
+  $cnt = $n
+  $lk = longueur($k)
+  $run = $q
   tant_que ($q < $N) {
-    $lk = num_at($t, $q)
-    si ($lk < 0) { $q = $N } sinon {
-      $qk = $q + longueur(chaine($lk)) + 1
-      $key = sous_chaine($t, $qk, $qk + $lk)
-      $qv = $qk + $lk + 1
-      $lv = num_at($t, $qv)
-      $fin = $qv + longueur(chaine($lv)) + 1 + $lv + 1
-      si ($key != $k) { joindre($mor, sous_chaine($t, $q, $fin)); $cnt = $cnt + 1 }
-      $q = $fin
-    }
-  }
+    $fin = $q + 64
+    si ($fin > $N) { $fin = $N }
+    $x = sous_chaine($t, $q, $fin)
+    $m = longueur($x)
+    $d = 0
+    $avance = 0
+    $stop = 0
+    tant_que ($d < $m et $stop == 0) {
+      $d0 = $d
+      $e = $d
+      tant_que ($e < $m et ordre($x[$e]) >= 48 et ordre($x[$e]) <= 57) { $e = $e + 1 }
+      si ($e >= $m ou $e == $d) { $stop = 1 }
+      sinon {
+        $lkk = entier(sous_chaine($x, $d, $e))
+        $qk = $e + 1
+        si ($qk + $lkk >= $m) { $stop = 1 }
+        sinon {
+          $r = $qk + $lkk + 1
+          $e2 = $r
+          tant_que ($e2 < $m et ordre($x[$e2]) >= 48 et ordre($x[$e2]) <= 57) { $e2 = $e2 + 1 }
+          si ($e2 >= $m ou $e2 == $r) { $stop = 1 }
+          sinon {
+            $lv = entier(sous_chaine($x, $r, $e2))
+            $f = $e2 + 1 + $lv + 1
+            si ($f > $m) { $stop = 1 }
+            sinon {
+              $d = $f
+              $avance = $d
+              si ($lkk == $lk et sous_chaine($x, $qk, $qk + $lkk) == $k) {
+                $abs_deb = $q + $d0
+                $abs_fin = $q + $f
+                si ($abs_deb > $run) { joindre($mor, sous_chaine($t, $run, $abs_deb)) }
+                $run = $abs_fin
+                $cnt = $cnt - 1
+              }
+            }
+          }
+        }
+      }
+    }
+    si ($avance == 0) {
+      $lk2 = num_at($t, $q)
+      si ($lk2 < 0) { $q = $N } sinon {
+        $qk = $q + longueur(chaine($lk2)) + 1
+        $qv = $qk + $lk2 + 1
+        $lv = num_at($t, $qv)
+        $f = $qv + longueur(chaine($lv)) + 1 + $lv + 1
+        si ($lk2 == $lk et sous_chaine($t, $qk, $qk + $lk2) == $k) {
+          si ($q > $run) { joindre($mor, sous_chaine($t, $run, $q)) }
+          $run = $f
+          $cnt = $cnt - 1
+        }
+        $q = $f
+      }
+    } sinon {
+      $q = $q + $avance
+    }
+  }
+  si ($N > $run) { joindre($mor, sous_chaine($t, $run, $N)) }
   joindre($mor, item_enc($k))
   joindre($mor, item_enc($v))
   retour "t:" + chaine($cnt + 1) + "|" + tv_join($mor)
 }
+
 
 # ── Valeurs ───────────────────────────────────────────────────────────
 fn val_type($v: chaine) -> chaine {
```
# 11. Cinquième passe (11-12/12/2026) : `bi_mul`, `bsub_pos`, `bcmp`, `bnorm`, chemins ASCII du runtime

Méthode inchangée (§1) : A/B sur ELF natifs compilés par le même C0
(`fix25.elf`, pipeline `rir` puis `aot-rir`), CPU épinglé, médiane de 3
tirages, A/A entrelacés ; jamais de mesure sous l'interpréteur ni sous
l'oracle. Copies, harnais et moteurs reconstruits : `/tmp/opencode/vitesse5/`
(dossier volatile). Aucun fichier de code du dépôt modifié ; les correctifs
sont en §11.5.

Quatre correctifs Rose indépendants, plus un volet runtime :

1. `bi_mul_ecole` : convolution directe (un seul `joindre` par limb de
   sortie, aucune rangée intermédiaire copiée) au lieu d'une rangée de
   `bi_mul_small` + `bi_add_shift` par limb du multiplicateur ;
2. `bsub_pos` : blocs de 8 chiffres comme `badd_pos` (au lieu d'un
   `digit_at` O(position) par chiffre et d'une concaténation à gauche) ;
3. `bcmp` : lecture des blocs en fenêtre de 64 points de code ;
4. `bnorm` : `longueur()` mis en cache au lieu d'être recalculé à chaque
   tour de la boucle des zéros de tête ;
5. volet runtime : balayage et copie ASCII 8 octets d'un coup dans
   `sous_chaine`, `index` et `longueur` (`g5_emit_sous`, `g5_emit_idx`,
   `g5_emit_len`). Le motif UTF-8 reste le repli des octets non ASCII.

## 11.1 Micro A/B natifs

A/B entrelacés (A, B, A2, B2), médiane de 3 exécutions par variante,
construction des données hors chrono. `gain` = min(A, A2) / min(B, B2).

### `bi_mul_ecole` (chemin général de `bmul`, deux opérandes > 9 chiffres)

| L chiffres | K produits | A s | A2 s | B s | B2 s | A/A | B/B | gain |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 100 | 1 200 | 0,0331 | 0,0330 | 0,0150 | 0,0145 | 0,3 % | 3,4 % | **×2,29** |
| 300 | 400 | 0,0753 | 0,0759 | 0,0221 | 0,0223 | 0,8 % | 0,9 % | **×3,40** |

### `bsub_pos` (L chiffres, K soustractions, A ≥ B)

| L | K | A s | A2 s | B s | B2 s | A/A | B/B | gain |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 2 000 | 200 | 1,4795 | 1,4775 | 0,1038 | 0,1048 | 0,1 % | 1,0 % | **×14,23** |

### `bcmp` (même préfixe, balayage complet, 3 comparaisons par tour)

| L | K | A s | A2 s | B s | B2 s | A/A | B/B | gain |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 2 000 | 200 | 0,1706 | 0,1705 | 0,0575 | 0,0585 | 0,1 % | 1,7 % | **×2,97** |

### `bnorm` (chaîne de L chiffres avec 6 zéros de tête)

| L | K | A s | A2 s | B s | B2 s | A/A | B/B | gain |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 2 000 | 200 | 0,0028 | 0,0027 | 0,0015 | 0,0016 | 3,7 % | 6,7 % | **×1,80** |

### Rejetés (mesurés)

| variante | mesure | raison |
|---|---|---|
| `bi_huit_chiffres` sans boucle de concat | ×0,98 / ×1,00 | pas le goulot |
| `bmul_small_fen` formatage à branche rapide | ×1,05 | sous le bruit d'adresse |
| `bmul_small_fen` deux blocs par tranche | ×0,98 | plus de travail par tranche |
| `bmul_small_fen` blocs de 9 chiffres | boucle sans fin | débordement i64 (produit ~1e18, tag G5) |
| `bi_depuis_chaine` en fenêtre de 128 | ×1,02 | marginal après `bi_mul` |

## 11.2 Validation (original contre variante, sorties comparées)

Programmes natifs comparant l'original renommé et la variante sur les mêmes
entrées, dans les deux ordres :

| paire | cas | écarts |
|---|---:|---:|
| `bi_mul_ecole` | 60 produits aléatoires (1..37 limbs) + 64 cas limites (zéro, un, chaînes de retenues `B-1`) | **0** |
| `bsub_pos` | 80 soustractions aléatoires (1..90 chiffres) + 144 paires limites | **0** |
| `bcmp` | 80 comparaisons aléatoires + 144 paires limites (deux ordres) | **0** |
| `bnorm` | 80 normalisations + 144 paires limites | **0** |

## 11.3 Non-régression `tests_selfhost/` (144 tests)

| paire | identiques | divergents |
|---|---:|---:|
| fix25 vs B (moteur, correctifs Rose) | **144** | 0 |
| fix25 vs C (moteur + volet runtime) | **144** | 0 |

## 11.4 Volet runtime : validation et mesure

Les 144 tests tournent sous `run`, qui exécute aussi du code émis par le
moteur (c'est `run` qui a révélé le bug du chemin 8 octets de la
concaténation, cf. plus bas). La validation native reste la preuve directe :
chaque programme est compilé avec B (sans le volet) puis avec C (avec), et
les deux ELF exécutés sont comparés :

| programme | B | C |
|---|---|---|
| `g5b501_unicode_latin1` | `café / naïve élève / 11 / ca / 224 / à` | identique |
| `g5b502_unicode_grec_cyrillique` | `αβγ / Привет / 6 / 937 / Ω / При` | identique |
| `g5b503_unicode_cjk` | `日本語 / 한국어 / 3 / 26085 / 日 / 本語` | identique |
| `g5b504_unicode_astral` | `🎯🏁 / 𝔘𝄞 / 2 / 127919 / 🎯 / 🎯` | identique |
| `g5b505_unicode_compare_concat` | `vrai / faux / café 🎯 / vrai / vrai` | identique |
| ASCII long + préfixe `é` | `N:14364 S:1311486 T:7000 U:abc / B:14365:abc:b` | identique |

Gain mesuré (même programme `bmul_small_fen` + pilote factoriel, compilé par
B puis par C, A/B entrelacé, médiane de 3) :

| charge | B s | C s | gain |
|---|---:|---:|---:|
| factorielle N=800 | 0,0313 | 0,0209 | **×1,50** |
| factorielle N=1 500 | 0,1322 | 0,0824 | **×1,60** |

Contrôles sans opération de chaîne longue : `boucle` ×0,98, `fibiter` ×1,00,
`chaine` (concaténation) ×1,00 (aucune de ces charges n'utilise le balayage
de chaîne) — le gain est bien celui des balayages `sous_chaine`/`index`/
`longueur`, pas un effet d'adresse.

Rejeté : le même chemin 8 octets dans la copie de `g5_emit_cat` donnait
`chaine` ×1,74 et la factorielle ×1,72, MAIS cassait `t90_graine`,
`t91_prng` et `t92_hasard_bornes` sous `run` (sortie vide ou SIGSEGV ;
la compilation native complète, elle, restait correcte). Non retenu : un
runtime qui casse le générateur aléatoire n'est pas livrable.

## 11.5 Bout en bout (9 domaines, moteur A = passe 4, B = passe 5)

Même harnais que §10.4 (`run` interprété, démarrage inclus, indicatif),
médiane de 3 tirages :

| domaine | N | A s | B s | B/A |
|---|---:|---:|---:|---:|
| boucle | 20 000 | 0,0718 | 0,0625 | 0,87 |
| appel | 4 000 | 0,0443 | 0,0460 | 1,04 |
| liste | 500 | 0,0643 | 0,0770 | 1,20 |
| chaine | 10 000 | 0,1629 | 0,1721 | 1,06 |
| table | 300 | 0,0766 | 0,0949 | 1,24 |
| recursif | 100 | 0,0183 | 0,0159 | 0,87 |
| exact | 1 500 | 0,1761 | 0,1849 | 1,05 |
| fibiter | 50 000 | 0,1966 | 0,1724 | 0,88 |
| crible | 20 000 | 0,4175 | 0,3574 | 0,86 |

Un second tirage de `table`/`liste`/`chaine`/`exact` donne table 1,20,
liste 1,01, chaine 1,05, exact 0,96 : ces écarts sont les effets de
DISPOSITION déjà caractérisés en §8.2 (aucune fonction de ces domaines
n'est modifiée ici ; `liste` et `exact` changent de signe d'un tirage à
l'autre). Seuls les micro A/B natifs de §11.1 attribuent.

## 11.6 Diffs prêts à appliquer

Fichier `compilateur/moteur_complet.rose`, mêmes noms de fonctions (aucun
site d'appel ne change). Les diffs complets sont aussi dans
`/tmp/opencode/vitesse5/engine/correctifs.diff` et `runtime.diff`
(volatiles).

### Correctifs Rose (moteur B)

```diff
@@ -5006,10 +5006,11 @@
 # ── Arithmétique entière exacte sur chaînes décimales ─────────────────
 fn bnorm($a: chaine) -> chaine {
   $neg = faux
-  si (longueur($a) > 0 et sous_chaine($a, 0, 1) == "-") { $neg = vrai; $a = sous_chaine($a, 1, longueur($a)) }
+  $n = longueur($a)
+  si ($n > 0 et sous_chaine($a, 0, 1) == "-") { $neg = vrai; $a = sous_chaine($a, 1, $n); $n = $n - 1 }
   $i = 0
-  tant_que ($i < longueur($a) - 1 et sous_chaine($a, $i, $i + 1) == "0") { $i = $i + 1 }
-  $r = sous_chaine($a, $i, longueur($a))
+  tant_que ($i < $n - 1 et sous_chaine($a, $i, $i + 1) == "0") { $i = $i + 1 }
+  $r = sous_chaine($a, $i, $n)
   si ($neg et $r != "0") { $r = "-" + $r }
   retour $r
 }
 fn babs($a: chaine) -> chaine {
   si (longueur($a) > 0 et sous_chaine($a, 0, 1) == "-") { retour sous_chaine($a, 1, longueur($a)) }
   retour $a
 }
 fn bneg($a: chaine) -> chaine {
   si ($a == "0") { retour "0" }
   si (longueur($a) > 0 et sous_chaine($a, 0, 1) == "-") { retour sous_chaine($a, 1, longueur($a)) }
   retour "-" + $a
 }
 fn bcmp($a: chaine, $b: chaine) -> entier {
   $la = longueur($a)
   $lb = longueur($b)
   $ia = 0
   $ib = 0
   $sa = 0
   $sb = 0
   si ($la > 0 et sous_chaine($a, 0, 1) == "-") { $sa = 1; $ia = 1; $la = $la - 1 }
   si ($lb > 0 et sous_chaine($b, 0, 1) == "-") { $sb = 1; $ib = 1; $lb = $lb - 1 }
   si ($sa != $sb) {
     si ($sa == 1) { retour -1 }
     retour 1
   }
   $c = 0
   si ($la > $lb) { $c = 1 }
   si ($la < $lb) { $c = -1 }
   si ($c == 0) {
     $k = 0
     tant_que ($k < $la et $c == 0) {
-      $n = 8
-      si ($la - $k < 8) { $n = $la - $k }
-      $xa = entier(sous_chaine($a, $ia + $k, $ia + $k + $n))
-      $xb = entier(sous_chaine($b, $ib + $k, $ib + $k + $n))
-      si ($xa > $xb) { $c = 1 }
-      si ($xa < $xb) { $c = -1 }
-      $k = $k + $n
+      $fin = $k + 64
+      si ($fin > $la) { $fin = $la }
+      $xa = sous_chaine($a, $ia + $k, $ia + $fin)
+      $xb = sous_chaine($b, $ib + $k, $ib + $fin)
+      $n = $fin - $k
+      $d = 0
+      tant_que ($d < $n et $c == 0) {
+        $t = 8
+        si ($n - $d < 8) { $t = $n - $d }
+        $va = entier(sous_chaine($xa, $d, $d + $t))
+        $vb = entier(sous_chaine($xb, $d, $d + $t))
+        si ($va > $vb) { $c = 1 }
+        si ($va < $vb) { $c = -1 }
+        $d = $d + $t
+      }
+      $k = $fin
     }
   }
   si ($sa == 1) { $c = 0 - $c }
   retour $c
 }
@@ -5112,19 +5123,55 @@
 fn bsub_pos($a: chaine, $b: chaine) -> chaine {
-  $i = longueur($a) - 1
-  $j = longueur($b) - 1
-  $borrow = 0
-  $r = ""
-  tant_que ($i >= 0) {
-    $d = digit_at($a, $i) - $borrow
-    si ($j >= 0) { $d = $d - digit_at($b, $j) }
-    si ($d < 0) { $d = $d + 10; $borrow = 1 } sinon { $borrow = 0 }
-    $r = chaine($d) + $r
-    $i = $i - 1
-    $j = $j - 1
-  }
-  retour bnorm($r)
+  $la = longueur($a)
+  $lb = longueur($b)
+  si ($la < 17 ou $lb < 17) {
+    $i = $la - 1
+    $j = $lb - 1
+    $borrow = 0
+    $r = ""
+    tant_que ($i >= 0) {
+      $d = digit_at($a, $i) - $borrow
+      si ($j >= 0) { $d = $d - digit_at($b, $j) }
+      si ($d < 0) { $d = $d + 10; $borrow = 1 } sinon { $borrow = 0 }
+      $r = chaine($d) + $r
+      $i = $i - 1
+      $j = $j - 1
+    }
+    retour bnorm($r)
+  }
+  $ia = $la
+  $ib = $lb
+  $borrow = 0
+  $mor = [""]
+  tant_que ($ia > 0) {
+    $d = $ia - 8
+    si ($d < 0) { $d = 0 }
+    $da = entier(sous_chaine($a, $d, $ia))
+    $ia = $d
+    $db = 0
+    si ($ib > 0) {
+      $d = $ib - 8
+      si ($d < 0) { $d = 0 }
+      $db = entier(sous_chaine($b, $d, $ib))
+      $ib = $d
+    }
+    $s = $da - $db - $borrow
+    $borrow = 0
+    si ($s < 0) { $s = $s + 100000000; $borrow = 1 }
+    joindre($mor, brib_huit($s))
+  }
+  $rev = [""]
+  $k = longueur($mor) - 1
+  tant_que ($k >= 1) { joindre($rev, $mor[$k]); $k = $k - 1 }
+  retour bnorm(tv_join($rev))
 }
@@ -10411,15 +10458,42 @@
 fn bi_mul_ecole(a: liste<entier>, b: liste<entier>) -> liste<entier> {
-  $acc = bi_zero()
-  $j = 0
-  tant_que ($j < b[1]) {
-    $row = bi_mul_small(a, b[2 + $j])
-    $acc = bi_add_shift($acc, $row, $j)
-    $j = $j + 1
-  }
-  retour $acc
+  # Convolution directe : chaque paire (i, j) est lue UNE fois, un seul
+  # joindre par limb de sortie, aucune rangée intermédiaire copiée.
+  # p = ai*bj < 1e16 ; q = p div B < 1e8 ; r = p % B < 1e8.
+  # total = B*Σq + Σr + retenue : rsum < n*B (i64) et qsum < n*B (i64).
+  $na = $a[1]
+  $nb = $b[1]
+  $n = $na + $nb
+  $tmp = [0]
+  $carry = 0
+  $k = 0
+  tant_que ($k < $n) {
+    $i0 = 0
+    si ($k >= $nb) { $i0 = $k - $nb + 1 }
+    $i1 = $k
+    si ($i1 >= $na) { $i1 = $na - 1 }
+    $rsum = $carry
+    $qsum = 0
+    $i = $i0
+    tant_que ($i <= $i1) {
+      $p = $a[2 + $i] * $b[2 + $k - $i]
+      $qsum = $qsum + ($p div 100000000)
+      $rsum = $rsum + ($p % 100000000)
+      $i = $i + 1
+    }
+    $limb = $rsum % 100000000
+    $carry = $qsum + ($rsum div 100000000)
+    joindre($tmp, $limb)
+    $k = $k + 1
+  }
+  tant_que ($carry > 0) {
+    joindre($tmp, $carry % 100000000)
+    $carry = $carry div 100000000
+  }
+  $r = bi_normalise(0, $tmp)
+  retour $r
 }
```

### Volet runtime (moteur C) : `g5_emit_sous`, `g5_emit_idx`, `g5_emit_len`

```diff
+  # dans g5_emit_sous, après movz(20, 0) et avant g5_mark($lbl + 1)
+  $lrap = g5_next(1)
+  g5_emit(movz(9, 32896))
+  g5_emit(movk(9, 32896, 1))
+  g5_emit(movk(9, 32896, 2))
+  g5_emit(movk(9, 32896, 3))
+  g5_mark($lrap)
+  g5_emit(addi(17, 14, 8))
+  g5_emit(cmpr(17, 12))
+  g5_branch(112, $lbl + 1)         # ci+8 > a -> lent
+  g5_emit(addi(17, 15, 8))
+  g5_emit(cmpr(17, 11))
+  g5_branch(112, $lbl + 1)         # bo+8 > len -> lent
+  g5_emit(addr(17, 10, 15))
+  g5_emit(ldroff(18, 17, 16))
+  g5_emit(andr(18, 18, 9))
+  g5_emit(cmpi(18, 0))
+  g5_branch(101, $lbl + 1)         # pas ASCII -> lent
+  g5_emit(addi(15, 15, 8))
+  g5_emit(addi(14, 14, 8))
+  g5_branch(0, $lrap)

+  # dans la copie de g5_emit_sous, après branch(110, $lbl + 9)
+  $lc8 = g5_next(1)
+  g5_emit(addi(17, 6, 8))
+  g5_emit(cmpr(17, 3))
+  g5_branch(113, $lc8)            # j+8 <= len -> copie 8 octets
+  ...
+  g5_mark($lc8)
+  g5_emit(addr(7, 16, 6))
+  g5_emit(addr(7, 10, 7))
+  g5_emit(ldroff(17, 7, 16))
+  g5_emit(addi(4, 6, 16))
+  g5_emit(addr(4, 5, 4))
+  g5_emit(stroff(17, 4, 0))
+  g5_emit(addi(6, 6, 8))
+  g5_branch(0, $lbl + 8)

+  # dans g5_emit_idx, avant g5_mark($lscan) : même balayage 8 octets
+  # (bornes ci+8 <= i et bo+8 <= len), sortie vers $lscan.

+  # dans g5_emit_len, avant g5_mark($lbl + 3) : même balayage
+  # (borne i+8 <= len), $0 += 8 par groupe, sortie vers $lbl + 3.

+```

# 12. Sixième passe (12/12/2026) : cache de mémoïsation en table, champs de position sans boucle

Méthode inchangée (§1) : A/B sur ELF natifs compilés par le même C0
(`fix25.elf`, pipeline `rir` puis `aot-rir`), CPU épinglé (15), médiane de
3 à 5 tirages ; jamais de mesure sous l'interpréteur ni sous l'oracle pour
ATTRIBUER un gain. Copies, harnais et moteur reconstruit :
`/tmp/opencode/vitesse6/` (dossier volatile). Aucun fichier de code du dépôt
modifié ; le correctif est en §12.6. Moteur reconstruit : 3 984 077 octets
(rir 1 471 s, aot-rir 91 s).

Deux correctifs indépendants, mesurés séparément au niveau natif :

1. `cache_get`/`cache_put` : le cache des fonctions pures était deux listes
   balayées LINÉAIREMENT (jusqu'à 1 024 comparaisons de chaînes entières par
   appel manqué). Il devient une TABLE clé → valeur.
2. `rvm_p10`/`rvm_ip`/`rvm_i2` : le remplissage à 10 chiffres se faisait par
   une boucle de concaténations à gauche (jusqu'à 10 itérations), et la
   lecture d'un champ sautait les zéros de tête un par un
   (`sous_chaine` par caractère). Remplissage par gabarit et `entier()`
   direct.

## 12.1 Micro A/B natifs

La fonction réelle est extraite de `compilateur/moteur_complet.rose` par son
nom, compilée par C0 dans un petit programme natif, médiane de 5 exécutions.

### `cache_get` : 4 000 recherches MANQUÉES après préremplissage de C entrées

| C entrées | liste linéaire s | table s | gain |
|---:|---:|---:|---:|
| 8 | 0,0047 | 0,0043 | ×1,09 |
| 32 | 0,0055 | 0,0040 | ×1,38 |
| 128 | 0,0083 | 0,0059 | ×1,41 |
| 256 | 0,0098 | 0,0055 | ×1,78 |
| 1 024 | 0,0253 | 0,0083 | **×3,05** |

Le cache réel du domaine `appel` atteint la borne de 1 024 entrées : c'est la
dernière ligne qui s'applique. REJETÉ : la variante « préfiltre entier » (un
hash stocké à côté de la clé, comparé avant la chaîne) donne ×1,3 à ×1,7 au
mieux (0,0074 contre 0,0040 à C=32 ; 0,0418 contre 0,0083 à C=1 024) : un
entier de plus dans une liste ne bat pas la lecture par longueurs préfixées
de la table.

### `rvm_p10` + `rvm_ip` : K = 200 000 conversions, n < 100 000

| variante | s |
|---|---:|
| actuelle (boucle de concaténations + saut des zéros) | 0,0654 |
| gabarit de zéros + `entier()` direct | **0,0480** |

Gain ×1,36 sur la paire, qui est sur le chemin de CHAQUE instruction et de
chaque expression de la RVM (`rvm_instr`, `rvm_exec`, `rvm_eval` rendent tous
`p10(position) + p10(statut) + valeur`). `entier` accepte les zéros de tête
(vérifié : `entier("0000000042")` = 42, `entier("0000123456")` = 123456).

## 12.2 Validation du cache en table

Programme natif comparant les deux implémentations sur la MÊME séquence :
1 500 insertions (au-delà de la borne de 1 024), puis 2 000 recherches
(mélange de clés présentes et absentes, y compris la clé vide).

| paire | cas | écarts |
|---|---:|---:|
| cache linéaire contre cache en table | 2 000 recherches | **0** |

## 12.3 Non-régression `tests_selfhost/` (144 tests)

| paire | identiques | divergents |
|---|---:|---:|
| C (avant) vs B (après) | **144** | 0 |

## 12.4 Bout en bout (9 domaines, moteur C = avant, B = après)

Même harnais que §8.6/§9.4 (`run` interprété, démarrage inclus, indicatif),
médiane de 3 tirages, CPU épinglé. Rust = oracle du dépôt. Le plancher de
démarrage mesuré le même jour est de 2,25 ms pour Rust et 2,31 ms pour le
moteur : sur ces petits domaines une part importante du ×absolu est du
démarrage, et seul l'avant/après se compare.

| domaine | N | Rust s | C s | B s | ×Rust C | ×Rust B | B/C |
|---|---:|---:|---:|---:|---:|---:|---:|
| boucle | 20 000 | 0,0045 | 0,0626 | 0,0627 | 13,9 | 13,9 | 1,00 |
| appel | 4 000 | 0,0060 | 0,0502 | **0,0345** | 8,3 | **5,7** | **1,46** |
| liste | 500 | 0,0054 | 0,0614 | 0,0703 | 11,3 | 12,9 | 0,87 |
| chaine | 10 000 | 0,0035 | 0,1589 | 0,1765 | 45,6 | 50,6 | 0,90 |
| table | 300 | 0,0053 | 0,0857 | 0,0924 | 16,1 | 17,4 | 0,93 |
| recursif | 100 | 0,0026 | 0,0158 | 0,0160 | 6,0 | 6,1 | 0,99 |
| exact | 1 500 | 0,0064 | 0,1711 | 0,1843 | 26,7 | 28,7 | 0,93 |
| fibiter | 50 000 | 0,0026 | 0,1710 | 0,1745 | 66,2 | 67,6 | 0,98 |
| crible | 20 000 | 0,0401 | 0,3759 | 0,3879 | 9,4 | 9,7 | 0,97 |

Pic RSS : identique à 0,1 Mio près sur les 9 domaines (le cache en table
occupe la même place que les deux listes).

Confirmation sur `appel` (5 tirages par moteur, A/B entrelacé, deux tours) :

| tour | C s | B s | gain |
|---|---:|---:|---:|
| 1 | 0,0499 | 0,0376 | ×1,33 |
| 2 | 0,0512 | 0,0341 | ×1,50 |

Lecture : seule la ligne `appel` est ATTRIBUABLE aux correctifs (les deux
micro A/B ci-dessus la composent). Les B/C de 0,87 à 1,00 des autres
domaines sont les effets d'ADRESSE déjà caractérisés en §8.2 (aucune fonction
de ces domaines n'est touchée) : ils changent de signe d'un build à l'autre.

## 12.5 Où Rust reste devant

Après cette passe, le domaine le plus proche de Rust reste `appel` (×5,7 au
lieu de ×8,3), puis `recursif` (×6,1), `crible` (×9,7, sortie divergente
connue) ; tous les autres sont à ×12 ou plus. Hors démarrage (~2,25 ms),
`appel` est encore à ~×9 et les autres domaines à ×20 ou plus (×139 sur
`chaine` ; sur `fibiter` le Rust tient sous son propre plancher de démarrage,
donc le rapport corrigé n'y a pas de sens) : Rust reste DEVANT partout.

Raisons structurelles, pas des réglages manqués :

- **Valeurs sérialisées** : la RVM encode chaque valeur et chaque position en
  CHAÎNES décimales (`"i:123"`, `"0000000042|..."`), découpées et reformatées
  à chaque nœud d'AST ; Rust a des énumérations natives sans allocation par
  opération.
- **Listes et tables sérialisées** : `lst_get`/`tab_get` rescanent la chaîne
  depuis le début (O(n) par accès, §6) ; Rust utilise `Vec`/`HashMap`.
- **Allocation sans libération** : l'allocateur bump de G5 ne rend jamais
  rien ; les chaînes intermédiaires s'accumulent (204 Mio de pic sur `chaine`
  contre ~10,5 Mio pour Rust). Rust libère et réutilise.
- **Compteur de boucle en bigint décimal** : chaque `pour` fait `bcmp`,
  `badd` et `vi` (mesuré ~2,5 µs par mise à jour en natif) ; Rust incrémente
  un registre.

Rose ne gagne que là où une SPÉCIALISATION s'applique (récurrences fib /
accumulateur prouvées) ; mesuré le même jour, `fib(35)` reste ×2 plus lent
que l'oracle Rust (7,3 ms contre 3,4 ms), qui est lui aussi optimisé — 3,4 ms
est impossible pour la récursion naïve de 29,8 M d'appels.

## 12.6 Diff prêt à appliquer

Fichier `compilateur/moteur_complet.rose`, mêmes noms de fonctions (aucun
site d'appel ne change). Diff complet aussi dans
`/tmp/opencode/vitesse6/engine/memo_table.diff` (volatile).

```diff
--- a/compilateur/moteur_complet.rose
+++ b/compilateur/moteur_complet.rose
@@ -4938,10 +4938,11 @@
 $fn_pure = [0]          # 1 = fonction pure, mémoïsable (calculé après parse_rir)
 $fn_fib = [0]
 $fn_acc = [0]           # récurrence à accumulateur prouvée (detecter_acc)           # 1 = récurrence fibonaccienne PROUVEE dans le RIR (forme strictement vérifiée)
-$cache_key = [""]       # clés d'appels 1-based
-$cache_val = [""]       # valeurs correspondantes
+# Cache clé -> valeur : une TABLE (table_get balaie des longueurs préfixées,
+# bien moins cher que comparer 1024 chaînes entières à chaque appel manqué).
+$cache_t = table()
 # Fenêtre BORNÉE de la mémoïsation : on n'ajoute plus d'entrée au-delà de
-# $cache_cap (append-only, aucune éviction par `lset` qui recopierait tout).
+# $cache_cap (aucune éviction : une clé absente est un défaut de cache).
 $cache_cap = 1024      # nombre max d'appels mémoïsés (borne du RSS du cache)
 
 fn io_wr_trouver($p: chaine) -> entier {
@@ -8272,18 +8273,12 @@
 # EXACTITUDE : aucune éviction n'est nécessaire — une clé absente est un
 # défaut de cache, donc un simple recalcul ; jamais une valeur fausse.
 fn cache_get($key: chaine) -> chaine {
-  $k = longueur($cache_key) - 1
-  tant_que ($k >= 1) {
-    si ($cache_key[$k] == $key) { retour $cache_val[$k] }
-    $k = $k - 1
-  }
-  retour ""
+  $r = ""
+  si (cle_existe($cache_t, $key)) { $r = $cache_t[$key] }
+  retour $r
 }
 fn cache_put($key: chaine, $v: chaine) -> entier {
-  si (longueur($cache_key) < $cache_cap + 1) {
-    joindre($cache_key, $key)
-    joindre($cache_val, $v)
-  }
+  si (longueur($cache_t) < $cache_cap) { inserer($cache_t, $key, $v) }
   retour 0
 }
 fn call_fn_direct($m: table, $fi: entier, $args: liste<chaine>) -> liste<chaine> {
@@ -23137,26 +23132,23 @@
 # (10 chiffres). Un séparateur '|' serait ambigu : une valeur Rose (liste,
 # table, chaîne) peut contenir ce caractère.
 fn rvm_p10($n: entier) -> chaine {
+  # Remplissage par un gabarit unique : une seule découpe + concaténation,
+  # au lieu d'une boucle de concaténations à gauche (10 itérations).
   $s = chaine($n)
-  tant_que (longueur($s) < 10) { $s = "0" + $s }
-  retour $s
+  $m = longueur($s)
+  si ($m >= 10) { retour $s }
+  retour sous_chaine("0000000000", 0, 10 - $m) + $s
 }
 
 fn rvm_ip($s: chaine) -> entier {
-  $t = sous_chaine($s, 0, 10)
-  $j = 0
-  tant_que ($j < 9 et sous_chaine($t, $j, $j + 1) == "0") { $j = $j + 1 }
-  retour entier(sous_chaine($t, $j, 10))
+  # `entier` accepte les zéros de tête (vérifié : "0000000042" -> 42) :
+  # la boucle qui les sautait un par un était du travail pur perdu.
+  retour entier(sous_chaine($s, 0, 10))
 }
 
 fn rvm_iv($s: chaine) -> chaine { retour sous_chaine($s, 10, longueur($s)) }
 fn rvm_ival($s: chaine) -> entier { $v = rvm_iv($s); retour entier($v) }
-fn rvm_i2($s: chaine) -> entier {
-  $t = sous_chaine($s, 10, 20)
-  $j = 0
-  tant_que ($j < 9 et sous_chaine($t, $j, $j + 1) == "0") { $j = $j + 1 }
-  retour entier(sous_chaine($t, $j, 20))
-}
+fn rvm_i2($s: chaine) -> entier { retour entier(sous_chaine($s, 10, 20)) }
 fn rvm_v2($s: chaine) -> chaine { retour sous_chaine($s, 20, longueur($s)) }
 
 # pack(s) = "<longueur>:<s>" — longueur en POINTS DE CODE (sans '|').
```

## 13. Compteur de boucle natif, `badd` court, ajout de chaîne sans copie

Constat daté du 12/12/2026. Aucun commit. Base = source du dépôt au commit
`d44734f` (md5 `897a2aef697e9bba40f6435e4671fc36`), exactement la source du
moteur A (ELF de la §12) ; C0 = `fix25.elf` ; moteur B7 reconstruit par le
pipeline `rir` puis `aot-rir` (rir 1 481 s, aot-rir 90 s, ELF 3 986 805 o
contre 3 984 077 pour A). Copies, harnais, diff et ELF :
`/tmp/opencode/vitesse7/` (dossier volatile). Mesures sur ELF natifs, CPU
épinglé (15), un seul processus à la fois ; jamais sous l'interpréteur ni
sous l'oracle pour ATTRIBUER un gain.

Trois correctifs indépendants, chacun micro-mesuré séparément :

1. **Compteur de boucle de la RVM** (`rvm_instr`, tag `pour`) : la forme
   actuelle payait par itération `bcmp` bigint + `badd` bigint + `vi`
   (re-`bnorm`) + `rvm_lier` (re-encodage du nom). Quand
   `chaine(entier(x)) == x` des DEUX côtés (garantie de représentation
   identique : pas de zéro de tête, pas de `+`, pas de `-0`), un compteur
   entier natif suffit : `di < fi`, `di = di + 1`, et le nom pré-encodé une
   seule fois. Les bornes de plus de 18 chiffres gardent le chemin bigint.
2. **`badd`** : pour deux opérandes de 1 à 9 chiffres, l'addition native
   (i64) remplace la boucle de chiffres `digit_at` (O(position) par chiffre)
   et la concaténation à gauche. Garde de longueur : jamais de dépassement.
3. **`val_add`, branche chaîne** : `vs(vpay($a) + vpay($b))` recopiait la
   chaîne accumulée trois fois (découpe de $a, concaténation, ré-étiquetage).
   Comme `$a` porte déjà `s:`, `$a + vpay($b)` est la même valeur avec une
   copie de moins.

### 13.1 Micro A/B natifs

Fonctions réelles extraites de `compilateur/moteur_complet.rose`, compilées
par C0, médiane de 5 exécutions. Sources : `bench_compteur.py` et
`bench_ops.py` (dans le dossier volatile).

#### Compteur de boucle : K mises à jour + liaison, même checksum

| K | forme actuelle s | forme courte s | gain |
|---:|---:|---:|---:|
| 4 000 | 0,0117 | 0,0059 | ×2,00 |
| 100 000 | 0,0598 | 0,0242 | **×2,47** |

#### `badd(9 chiffres, 1)` contre `chaine(entier(a)+entier(b))`

| K | actuel s | natif s | gain |
|---:|---:|---:|---:|
| 2 000 | 0,0068 | 0,0048 | ×1,40 |
| 8 000 | 0,0084 | 0,0055 | ×1,54 |
| 20 000 | 0,0273 | 0,0075 | **×3,65** |

#### Ajout de chaîne : `val_add` contre la branche sans copie

| K | actuel s | sans copie s | gain |
|---:|---:|---:|---:|
| 2 000 | 0,0320 | 0,0071 | ×4,50 |
| 8 000 | 0,1043 | 0,0358 | ×2,92 |
| 20 000 | 0,5045 | 0,1049 | **×4,81** |

#### REJETÉ : `bmod` en voie courte

`chaine(entier(a) % entier(b))` directement dans `bmod` au lieu de passer par
`bdivmod` (qui calcule aussi le quotient) : ×0,96 / ×0,87 / ×1,13 à
K = 2 000 / 8 000 / 20 000 = aucun gain reproductible. Le chemin court de
`bdivmod` est déjà en entiers natifs ; ce qui reste (deux `chaine`, la liste
de retour) n'est pas le goulot.

### 13.2 Validation

- Non-régression `tests_selfhost/` : **144 identiques, 0 divergent**
  (mêmes rc et même stdout entre A et B7 sur les 144 `.rose`).
- Les 9 domaines rendent la MÊME sortie avec A et B7 (le `crible` diverge de
  l'oracle des deux côtés : divergence connue d'avant cette passe).
- Micro-benchs : checksums identiques entre variante A et variante B.

### 13.3 Bout en bout (9 domaines, A/B entrelacés)

Même harnais que §8.6/§12.4 (`run` interprété, démarrage inclus), un
processus à la fois, CPU épinglé, paires A/B alternées, médiane de 5 paires
(9 pour `liste` et `table`). Rust = oracle du dépôt, médiane de 5.

| domaine | N | Rust s | A s | B7 s | ×Rust A | ×Rust B7 | B7/A |
|---|---:|---:|---:|---:|---:|---:|---:|
| boucle | 20 000 | 0,0049 | 0,0594 | 0,0419 | 12,1 | **8,6** | ×1,42 |
| appel | 4 000 | 0,0065 | 0,0336 | 0,0337 | 5,2 | 5,2 | ×1,00 |
| liste | 500 | 0,0053 | 0,0716 | 0,0760 | 13,5 | 14,3 | ×0,94 |
| chaine | 10 000 | 0,0033 | 0,1663 | 0,0377 | 50,4 | **11,4** | **×4,41** |
| table | 300 | 0,0052 | 0,0884 | 0,0951 | 17,0 | 18,3 | ×0,93 |
| recursif | 100 | 0,0029 | 0,0159 | 0,0144 | 5,5 | 5,0 | ×1,11 |
| exact | 1 500 | 0,0058 | 0,1766 | 0,1769 | 30,4 | 30,5 | ×1,00 |
| fibiter | 50 000 | 0,0023 | 0,1635 | 0,1126 | 71,1 | **49,0** | ×1,45 |
| crible | 20 000 | 0,0356 | 0,3705 | 0,3176 | 10,4 | 8,9 | ×1,17 |

Pic RSS (médiane, Mio) : `chaine` 204,0 → **66,6** ; `fibiter` 215,2 →
**141,0** ; `boucle` 82,2 → 57,1 ; `crible` 416,6 → 349,9 ; `appel` 18,2 →
15,4 ; `recursif` 19,0 → 16,6 ; `exact`, `liste` et `table` inchangés à
0,1 Mio. La baisse suit la disparition des chaînes intermédiaires de la
voie bigint (allocateur bump qui ne libère jamais).

Isolation de la part compteur (boucle VIDE, N = 50 000, médiane de 3) :
A 0,1078 s → B7 0,0896 s (×1,20) ; ajout de chaîne sur variable
(`$s = $s + $x`, N = 50 000) : A 3,6659 s → B7 0,6726 s (×5,45).

Lecture : `boucle`, `fibiter`, `chaine`, `recursif` et `crible` gagnent de
façon reproductible ; `appel` et `exact` sont neutres ; `liste` (×0,94) et
`table` (×0,93) ne sont attribuables à aucune fonction visée et tombent dans
la bande d'effets d'ADRESSE déjà caractérisée en §8.2 (les rapports y
changeaient de signe d'un build à l'autre) : à re-mesurer après tout
changement de base. `exact` reste neutre : `bmul` y domine, pas `badd`.

### 13.4 Où Rust reste devant

Après cette passe : `recursif` ×5,0, `appel` ×5,2, `boucle` ×8,6, `crible`
×8,9, `chaine` ×11,4, `fibiter` ×49 (Rust y tient sous son plancher de
démarrage : le rapport corrigé n'a pas de sens), les autres à ×14 et plus.
Rust reste devant partout, mais `chaine` passe de ×50 à ×11 et `fibiter` de
×67 à ×49. Ce qui reste est structurel : la RVM manipule des valeurs
SÉRIALISÉES en chaînes décimales (`"i:123"`, positions à largeur fixe), les
listes et tables sont des chaînes re-balayées à chaque accès, l'allocateur
bump ne rend rien, et une chaîne Rose est IMMUABLE : `$s = $s + "x"` restera
O(longueur) par ajout tant que la valeur n'aura pas une représentation à
capacité réutilisable (Rust amortit en place). Le correctif de cette passe
supprime une copie et le compteur bigint, pas cette structure.

### 13.5 Diff prêt à appliquer

Fichier `compilateur/moteur_complet.rose`, mêmes noms de fonctions (aucun
site d'appel ne change). Diff complet aussi dans
`/tmp/opencode/vitesse7/engine/vitesse7.diff` (volatile) ; il s'applique sur
la version courante du dépôt (post-`231ce8c`) avec des décalages
+4/−1/−236 (vérifié par `patch --dry-run`).

```diff
--- a/moteur_complet.rose
+++ b/moteur_complet.rose
@@ -5175,6 +5175,15 @@
   retour bnorm(tv_join($rev))
 }
 fn badd($a: chaine, $b: chaine) -> chaine {
+  # Voie courte : deux opérandes de moins de 10 chiffres → l'entier natif
+  # (i64) fait l'addition en une instruction, au lieu d'une boucle de
+  # chiffres avec digit_at (O(position) par chiffre) et concaténation à
+  # gauche. Borné à 9 chiffres de chaque côté : la somme tient dans i64.
+  $la = longueur($a)
+  si ($la >= 1 et $la <= 9) {
+    $lb = longueur($b)
+    si ($lb >= 1 et $lb <= 9) { retour chaine(entier($a) + entier($b)) }
+  }
   $na = faux
   $nb = faux
   si (longueur($a) > 0 et sous_chaine($a, 0, 1) == "-") { $na = vrai }
@@ -5974,7 +5983,11 @@
 fn val_eq($a: chaine, $b: chaine) -> booleen { retour val_cmp($a, $b) == 0 }
 fn val_add($a: chaine, $b: chaine) -> chaine {
   $ta = vtag($a); $tb = vtag($b)
-  si ($ta == "s" et $tb == "s") { retour vs(vpay($a) + vpay($b)) }
+  si ($ta == "s" et $tb == "s") {
+    # "s:" + (a + b) == a + b quand $a porte déjà l'étiquette : une copie
+    # de la chaîne accumulée en moins que vs(vpay($a) + vpay($b)).
+    retour $a + vpay($b)
+  }
   si ($ta == "i" et $tb == "i") { retour vi(badd(vpay($a), vpay($b))) }
   $ra = $a; $rb = $b
   si ($ta == "i") { $ra = rat_make(vpay($a), "1") }
@@ -23714,13 +23727,37 @@
     $q = $fc + 4
     rvm_lier($nom, vi($d))
     $garde = 0
-    tant_que (bcmp($d, $fm) < 0 et $st == 0 et $garde < 10000000) {
-      $rr = rvm_exec($dc, $fc, $base, $prof)
-            $st = rvm_i2($rr)
-      $v = rvm_v2($rr)
-      $d = badd($d, "1")
-      rvm_lier($nom, vi($d))
-      $garde = $garde + 1
+    # Voie courte : compteur entier natif. `chaine(entier(x)) == x` des DEUX
+    # côtés garantit une représentation décimale identique (pas de zéro de
+    # tête, pas de '+', pas de "-0"), donc la liaison "i:<n>" et la
+    # comparaison `<` sont exactement celles du chemin bigint.
+    $court = faux
+    $di = 0
+    $fi = 0
+    si (longueur($d) <= 18 et longueur($fm) <= 18) {
+      $di = entier($d)
+      $fi = entier($fm)
+      si (chaine($di) == $d et chaine($fi) == $fm) { $court = vrai }
+    }
+    si ($court) {
+      $pn = rvm_pack($nom)
+      tant_que ($di < $fi et $st == 0 et $garde < 10000000) {
+        $rr = rvm_exec($dc, $fc, $base, $prof)
+              $st = rvm_i2($rr)
+        $v = rvm_v2($rr)
+        $di = $di + 1
+        joindre($rvm_env, $pn + rvm_pack("i:" + chaine($di)))
+        $garde = $garde + 1
+      }
+    } sinon {
+      tant_que (bcmp($d, $fm) < 0 et $st == 0 et $garde < 10000000) {
+        $rr = rvm_exec($dc, $fc, $base, $prof)
+              $st = rvm_i2($rr)
+        $v = rvm_v2($rr)
+        $d = badd($d, "1")
+        rvm_lier($nom, vi($d))
+        $garde = $garde + 1
+      }
     }
   } sinon si ($tag == 8) {
     $r = rvm_bool($q); $b = rvm_ival($r); $q = rvm_ip($r)
```

# 14. Septième passe (12/12/2026) : boucle canonique native et cadre par fonction

Constat daté du 12/12/2026. Aucun commit. Base = source du dépôt au commit
`0c66de7` (md5 `3415727f576ab560345ba6cf24635a65`) ; le dépôt a reçu un
nouveau commit (`c96863b`) pendant la passe, et le diff ci-dessous a été
REBASÉ et vérifié par `patch --dry-run` sur la version courante
(`moteur_complet.rose` md5 `1c7e99374bb7cf0ee822ac03eff7447d`). C0 =
`fix25.elf` ; moteur B8 = `moteur3.elf` (4 074 941 o), reconstruit par le
pipeline `rir` puis `aot-rir` (rir ~1 020 s, aot-rir ~60 s). Copies, harnais,
diff et ELF : `/tmp/opencode/vitesse8/` (dossier volatile). Mesures sur ELF
natifs, CPU épinglé (15), un seul processus à la fois ; jamais sous
l'interpréteur ni sous l'oracle pour un chiffre de performance.

## 14.0 Le tableau natif n'a rien à voir avec le tableau interprété

Les ratios des §12.4/§13.3 (recursif ×5,0, fibiter ×49…) mesurent le moteur
`run` (RVM, valeurs sérialisées en chaînes décimales). Le même source compilé
en ELF natif par C0 donne, avec un équivalent Rust compilé `rustc -O` (pas
l'oracle) : `recursif` ×2,1, `fibrec` ×2,4, `fibiter` ×2,7, `liste` ×3,9,
`appel` ×6,3, `boucle` ×268, `table` ×42,8, `chaine` ×71. Les deux tableaux
ne se comparent pas : la RVM n'est pas le code natif.

## 14.1 Correctif 1 : chemin rapide de la boucle canonique (`g5_essai_boucle`)

Le RIR abaisse `pour k de A vers B` en `saut_si_faux T (bin < slot K X)` /
corps / `affect slot K = (bin + slot K entier 1)` / `saut i`. La voie
générique re-évalue la condition à chaque tour : chargement des deux slots
(adresse matérialisée par `mov`+`movk`+`ldr`), tests d'étiquettes, comparaison,
saut ; puis ré-écriture du compteur par le chemin `+` générique : ~55
instructions par tour mesuré sur une boucle VIDE.

`g5_essai_boucle` reconnaît la forme EXACTE et émet EN PLUS un chemin
rapide : compteur et borne relus depuis leurs slots (le corps clobbe x0),
`cmp` entière directe, `add #8` (entier étiqueté = n<<3, tag 0), `str`, saut.
Les deux valeurs sont vérifiées étiquetées entières à l'entrée, sinon on
retombe sur la copie générique : sémantique identique dans tous les cas
(l'arithmétique du chemin rapide est exactement celle du chemin générique
pour deux tag 0). Gardes : le corps ne doit ni écrire le compteur hors
incrément canonique (qui doit être le DERNIER op), ni toucher la borne, ni
contenir saut/retour/affichage ; aucun saut extérieur ne doit viser le corps ;
dans la fonction principale aucun appel n'est admis (une fonction appelée
pourrait viser les mêmes globales par nom).

Validation de logique hors mesure : 10 scénarios autonomes (canonique
acceptée, `<=`, écriture du compteur, écriture de la borne, appel dans le
principal refusé, appel en fonction accepté, saut extérieur, `si` dans le
corps, incrément déplacé) : **10/10 justes**.

Effet mesuré (A/B, ELF natifs, A/A entrelacé, médiane de 7) :

| domaine | N | A s | A/A s | B8 s | B8/A |
|---|---:|---:|---:|---:|---:|
| boucle | 100 M | 0,3322 | 0,3323 | 0,3035 | **1,095** |
| liste | 2 M | 0,0235 | 0,0235 | 0,0225 | 1,045 |
| fibiter | 100 M | 0,7556 | 0,7557 | 0,7537 | 1,003 |
| appel | 2 M | 0,0128 | 0,0127 | 0,0128 | 1,005 |

`fibiter` est le contre-exemple instructif : la micro-mesure (10 M de tours)
donne boucle vide 3,2 ns, `+` +0,6 ns, `%` **+4,4 ns** par tour. Le `%` natif
est déjà en ligne (`sdiv`+`msub`+ ajustement plancher) mais la division
matérielle domine : retirer le surcoût de boucle ne change presque rien au
tour complet. Rust gagne là par réduction de force sur diviseur CONSTANT
(multiplie-haut), pas par son compteur de boucle.

## 14.2 Correctif 2 : cadre par fonction (`g5_layout`)

Le cadre était FIXE à 9 232 o pour toute fonction (128 slots + 16 blocs de 64
mots), donc chaque appel de récursion touchait 2,25 pages de pile NEUVES et
payait leurs défauts de page (mesuré : à profondeur 400, un deuxième appel de
la même récursion ne coûte que 0,04 ms contre 0,58 ms au premier).

`g5_layout` mesure le besoin RÉEL avant l'émission : nombre de slots
déclarés, nombre maximal d'arguments d'un appel (borné par erreur de +4), et
profondeur d'expression maximale (borne exacte : chaque niveau d'imbrication
RIR = une parenthèse, et `g5_eval` n'incrémente `$d` qu'en entrant dans une
sous-expression ; +1 bloc de marge). Le bloc par profondeur garde les
décalages RELATIFS d'origine (temps 8, args larg, marge 12, listes 8, marge
4).

Piège rencontré et mesuré : en G5 natif `inserer` sur une clé existante
**AJOUTE** une paire au lieu de remplacer (`$t["x"]` rend 1 après deux
`inserer($t,"x",1)` puis `2`, là où l'oracle rend 2). Une table ne peut donc
pas porter un gabarit qui change : `g5_lay` est une liste APPEND-ONLY de 4
entiers par fonction, lue sur ses derniers éléments. (La première version à
table gardait silencieusement les valeurs par défaut : cadre resté à 9 744 o,
mesuré.)

Cadres mesurés sur l'ELF émis : `recursif` 9 232 → **1 616 o** (principal) et
**1 632 o** (`somme`), 5,7× plus petit ; une récursion de profondeur 1 200
passe désormais sans dépasser la pile. Défauts de page mineurs mesurés
(`/usr/bin/time -v`, même programme, N=500) : A **832** → B8 **275**.

Effet mesuré (médiane de 15, A/A entrelacé) :

| domaine | N | A s | A/A s | B8 s | Rust -O s | ×A/Rust | ×B8/Rust | B8/A |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| recursif | 500 | 0,0016 | 0,0015 | 0,0008 | 0,0008 | 1,9 | **1,0** | **2,02** |
| fibrec | 27 | 0,0030 | 0,0030 | 0,0025 | 0,0011 | 2,7 | 2,3 | 1,173 |
| liste | 2 M | 0,0235 | 0,0235 | 0,0225 | 0,0060 | 3,9 | 3,7 | 1,045 |
| boucle | 100 M | 0,3322 | 0,3323 | 0,3035 | 0,0012 | 267 | 244 | 1,095 |
| fibiter | 100 M | 0,7556 | 0,7557 | 0,7537 | 0,2839 | 2,7 | 2,7 | 1,003 |
| appel | 2 M | 0,0128 | 0,0127 | 0,0128 | 0,0021 | 6,3 | 6,2 | 1,005 |
| chaine | 20 000 | 0,1024 | 0,1021 | 0,1012 | 0,0014 | 71,2 | 70,3 | 1,012 |
| table | 20 000 | 0,0841 | 0,0840 | 0,0838 | 0,0020 | 42,8 | 42,7 | 1,003 |

Lecture honnête : `recursif` atteint la PARITÉ en temps mural (×1,0), mais les
deux programmes sont alors au plancher de démarrage du processus (~0,7 ms) :
le calcul Rose reste plus lourd que le calcul Rust, dont la boucle interne
constante est repliée par `rustc` (1225 au lieu de 50 tours réels). La parité
murale ne prouve pas la parité du calcul. `boucle` est le même cas extrême :
`rustc` replie la somme en forme close (1,2 ms pour 100 M de tours) ; ce
n'est pas une comparaison à travail égal.

## 14.3 Non-régression native (144 tests `tests_selfhost`)

Chaque test compilé en ELF natif par A et par B8, exécuté, rc et stdout
comparés (les 7 tests que `aot-rir` ne compile pas des deux côtés sont
comptés à part) :

| paire | identiques | divergents | non compilables des deux côtés |
|---|---:|---:|---:|
| A (fix25) vs B8 (moteur3) | **137** | 0 | 7 |

Deux domaines sont CASSÉS nativement, avant comme après cette passe, et ne
sont pas attribuables aux correctifs :
`exact` (1 500!) rend `RESULT:1` au lieu de 4 112 chiffres, et `crible`
rend 0 premier. Ils ne figurent donc pas dans le tableau comme victoires ou
défaites.

## 14.4 Où Rust reste devant, et pourquoi c'est structurel

Après cette passe : `recursif` ×1,0 mural mais hors démarrage le calcul Rose
reste plus lourd (la boucle interne y est réelle, repliée chez Rust), `fibrec` ×2,3,
`fibiter` ×2,7, `liste` ×3,7, `appel` ×6,2, `table` ×42,7, `chaine` ×70.
Les murs mesurés, pas supposés :

- **`%` natif** : 4,4 ns des 7,5 ns du tour `fibiter` (sdiv matérielle).
  Rust réduit la division par un diviseur constant ; il faudrait implémenter
  la multiplication magique dans l'émetteur.
- **Appel** : ~6 ns par appel Rose contre ~1 ns Rust (marshalling des
  arguments en zone d'arguments + prologue qui recopie les paramètres en
  slots + épilogue).
- **`chaine`/`table`** : quadratiques par construction - chaîne immuable
  recopiée à chaque `+` (Rust amortit en place), table native à paires
  balayées linéairement (Rust hache).
- **`boucle`** : `rustc` replie la somme en forme close ; aucune boucle
  native ne peut battre un calcul supprimé.

## 14.5 Diff prêt à appliquer

Fichier `compilateur/moteur_complet.rose`. Diff complet :
`/tmp/opencode/vitesse8/engine/mes_hunks.diff` (volatile), vérifié par
`patch --dry-run` sur la version courante du dépôt. Aucun nom de fonction
existant ne change.

```diff
--- compilateur/moteur_complet.rose	2026-12-12 14:05:13.314719590 +0100
+++ /tmp/opencode/vitesse8/engine/B/moteur_complet.rose	2026-12-12 14:15:58.984398713 +0100
@@ -15529,6 +15269,25 @@
 # affiche parfois 1/0 — bug de l'interpréteur, hors de ce fichier).
 $g5_fret = [0 : chaine]
 $g5_ops = [0 : chaine]
+# Gabarit de cadre PAR FONCTION (voir g5_layout) : liste APPEND-ONLY de 4
+# entiers par fonction émise (base, larg, blk, maxd), lue par les quatre
+# accesseurs ci-dessous sur ses DERNIERS éléments. Une liste et non des
+# scalaires : une affectation scalaire dans une fonction crée une LOCALE en
+# Rose. Et pas une table : en G5 natif `inserer` AJOUTE une paire sans
+# remplacer (mesuré : x=1 au lieu de x=2), donc une table ne peut pas servir
+# à écraser. Valeurs initiales = l'ancien cadre fixe 9232 o.
+#   slot s   : 16 + 8*s
+#   bloc d   : 16 + 8*(base + blk*d), bloc = [temps 8][args larg][marge 12]
+#              [listes 8][marge 4]
+$g5_lay = [0 : entier]
+joindre($g5_lay, 128)
+joindre($g5_lay, 32)
+joindre($g5_lay, 64)
+joindre($g5_lay, 16)
+fn g5_lay_v($k: entier) -> entier {
+  $n = longueur($g5_lay)
+  retour $g5_lay[$n - 4 + $k]
+}
 $g5_RL = [0, 15, 16, 17, 24, 28, 39, 47, 50, 58, 64, 72, 77, 86, 90, 91, 92, 93, 102, 107, 114, 127, 140, 149, 150, 151, 154, 157, 158, 159, 164, 165, 166, 168, 170, 172, 177, 180, 183, 184, 191, 227, 231, 244, 252, 254, 255, 256, 257]
 $g5_oplbl = [0 : entier]
 $g5_endlbl = [0 : entier]
@@ -15825,7 +15584,9 @@
   retour 0
 }
 
-fn g5_argoff($i: entier, $d: entier) -> entier { retour 16 + 8 * (128 + 64 * $d + 8 + $i) }
+fn g5_argoff($i: entier, $d: entier) -> entier {
+  retour 16 + 8 * (g5_lay_v(0) + g5_lay_v(2) * $d + 8 + $i)
+}
 
 fn g5_asr3($rd: entier, $rn: entier) -> entier { retour 2470706176 + $rn * 32 + $rd }
 
@@ -15876,7 +15637,219 @@
   retour $g5_oplbl[$g5_fop[$f] + $c]
 }
 
+# ── Boucle canonique à compteur entier : chemin natif serré ─────────────────
+# Le RIR abaisse `pour k de A vers B` en
+#   i   : saut_si_faux T (bin < slot K X)
+#   i+1 : corps ...
+#   ... : affect slot K = (bin + slot K entier 1)
+#   T-1 : saut i
+# La voie générique re-évalue la condition à chaque tour (chargement des deux
+# slots, tests d'étiquettes, comparaison, saut) et ré-écrit le compteur. Quand
+# la forme est EXACTEMENT canonique, un chemin rapide est émis EN PLUS :
+# compteur et borne relus depuis leurs slots (le corps clobbe x0), comparaison
+# entière directe, incrément par `add #8` (entier étiqueté = n<<3, tag 0).
+# Les DEUX valeurs sont vérifiées étiquetées entières à l'entrée, sinon on
+# tombe sur la copie générique : sémantique identique dans tous les cas.
+# Le corps ne doit ni écrire le compteur (hors incrément canonique), ni
+# toucher la borne, ni contenir de saut/retour/affichage, et aucun saut
+# EXTÉRIEUR ne doit viser le corps. Dans la fonction principale, un appel
+# quelconque est refusé (une fonction appelée pourrait viser les mêmes
+# globales par nom).
+
+fn g5_op_slot($op: chaine, $f: entier, $sl: entier) -> entier {
+  $t = g5_tokens($op)
+  $j = 0
+  tant_que ($j < longueur($t)) {
+    si ($t[$j] == "slot" et $j + 1 < longueur($t)) {
+      si (g4_entier_ou_zero($t[$j + 1]) == $sl) { retour 1 }
+    }
+    si ($t[$j] == "v" et $j + 1 < longueur($t)) {
+      si (g5_slot_of($f, $t[$j + 1]) == $sl) { retour 1 }
+    }
+    $j = $j + 1
+  }
+  retour 0
+}
+
+fn g5_op_ecrit($op: chaine, $f: entier, $sl: entier) -> entier {
+  $t = g5_tokens($op)
+  si (longueur($t) > 2 et g5_sub($t[0], 0, 6) == "affect") {
+    si ($t[1] == "slot" et g4_entier_ou_zero($t[2]) == $sl) { retour 1 }
+  }
+  $vj = 0
+  $j = 0
+  tant_que ($j < longueur($t)) {
+    si ($t[$j] == "joindre") { $vj = 1 }
+    $j = $j + 1
+  }
+  si ($vj == 1 et g5_op_slot($op, $f, $sl) == 1) { retour 1 }
+  retour 0
+}
+
+fn g5_op_app($op: chaine) -> entier {
+  $t = g5_tokens($op)
+  $j = 0
+  tant_que ($j < longueur($t)) {
+    si ($t[$j] == "app" ou $t[$j] == "appel_rir" ou $t[$j] == "appel") { retour 1 }
+    $j = $j + 1
+  }
+  retour 0
+}
+
+fn g5_est_incr($op: chaine, $sl: entier) -> entier {
+  $t = g5_tokens($op)
+  si (longueur($t) != 12) { retour 0 }
+  si ($t[0] != "affect" ou $t[1] != "slot") { retour 0 }
+  si (g4_entier_ou_zero($t[2]) != $sl) { retour 0 }
+  si ($t[3] != "=" ou $t[4] != "(" ou $t[5] != "bin" ou $t[6] != "+") { retour 0 }
+  si ($t[7] != "slot" ou g4_entier_ou_zero($t[8]) != $sl) { retour 0 }
+  si ($t[9] != "entier" ou $t[10] != "1" ou $t[11] != ")") { retour 0 }
+  retour 1
+}
+
+fn g5_essai_boucle($f: entier, $i: entier, $principal: entier, $printl: entier, $exitl: entier) -> entier {
+  $op = $g5_ops[$g5_fop[$f] + $i]
+  si (g5_sub($op, 0, 12) != "saut_si_faux") { retour -1 }
+  $t = g5_tokens($op)
+  si (longueur($t) < 10) { retour -1 }
+  $T = g4_entier_ou_zero($t[1])
+  si ($T <= $i + 2 ou $T > $g5_fnop[$f]) { retour -1 }
+  $jt = g5_tokens($g5_ops[$g5_fop[$f] + $T - 1])
+  si (longueur($jt) < 2) { retour -1 }
+  si ($jt[0] != "saut" ou g4_entier_ou_zero($jt[1]) != $i) { retour -1 }
+  si ($t[2] != "(" ou $t[3] != "bin") { retour -1 }
+  $opc = $t[4]
+  si ($opc != "<" et $opc != "<=") { retour -1 }
+  si ($t[5] != "slot" ou $t[7] != "slot") { retour -1 }
+  $K = g4_entier_ou_zero($t[6])
+  $X = g4_entier_ou_zero($t[8])
+  si ($K == $X) { retour -1 }
+  # ── gardes du corps ──
+  $ninc = 0
+  $incpos = -1
+  $j = $i + 1
+  tant_que ($j < $T - 1) {
+    $bo = $g5_ops[$g5_fop[$f] + $j]
+    $bt = g5_tokens($bo)
+    si (longueur($bt) == 0) { retour -1 }
+    si ($bt[0] == "retour" ou $bt[0] == "retour_abstrait") { retour -1 }
+    si ($bt[0] == "saut" ou g5_sub($bt[0], 0, 12) == "saut_si_faux") { retour -1 }
+    si ($bt[0] == "afficher" ou $bt[0] == "afficher_abstrait") { retour -1 }
+    si (g5_est_incr($bo, $K) == 1) { $ninc = $ninc + 1; $incpos = $j }
+    sinon {
+      si (g5_op_ecrit($bo, $f, $K) == 1) { retour -1 }
+      si (g5_op_slot($bo, $f, $X) == 1) { retour -1 }
+      si ($f == $principal et g5_op_app($bo) == 1) { retour -1 }
+    }
+    $j = $j + 1
+  }
+  # l'incrément doit être le DERNIER op du corps : sinon le corps qui suit
+  # lirait le compteur déjà incrémenté dans la voie générique, pas dans la nôtre.
+  si ($ninc != 1 ou $incpos != $T - 2) { retour -1 }
+  # aucun saut EXTÉRIEUR ne vise le corps (i+1 .. T-1)
+  $j = 0
+  tant_que ($j < $g5_fnop[$f]) {
+    $so = $g5_ops[$g5_fop[$f] + $j]
+    si (g5_sub($so, 0, 4) == "saut") {
+      $st = g5_tokens($so)
+      $c = g4_entier_ou_zero($st[1])
+      si ($c > $i et $c <= $T - 1) { retour -1 }
+    }
+    $j = $j + 1
+  }
+  # ── émission : chemin rapide, puis copie générique ──
+  g5_mark($g5_oplbl[$g5_fop[$f] + $i])
+  g5_read_slot($f, $X)
+  g5_emit(orrr(1, 31, 0))
+  g5_read_slot($f, $K)
+  $lfast = g5_next(1)
+  $lexit = g5_next(2)
+  $lgen = g5_next(3)
+  g5_emit(g5_tagbits(2, 0)); g5_emit(cmpi(2, 0)); g5_branch(101, $lgen)
+  g5_emit(g5_tagbits(2, 1)); g5_emit(cmpi(2, 0)); g5_branch(101, $lgen)
+  g5_mark($lfast)
+  g5_read_slot($f, $X)
+  g5_emit(orrr(1, 31, 0))
+  g5_read_slot($f, $K)
+  g5_emit(cmpr(0, 1))
+  si ($opc == "<") { g5_branch(110, $lexit) } sinon { g5_branch(112, $lexit) }
+  $j = $i + 1
+  tant_que ($j < $T - 1) {
+    $bo = $g5_ops[$g5_fop[$f] + $j]
+    g5_mark($g5_oplbl[$g5_fop[$f] + $j])
+    si (g5_est_incr($bo, $K) == 0) {
+      g5_op($bo, $f, $principal, $printl, $exitl)
+      si (longueur($g5_err) > 0) { retour -1 }
+    }
+    $j = $j + 1
+  }
+  g5_read_slot($f, $K)
+  g5_emit(addi(0, 0, 8))
+  g5_write_slot($f, $K)
+  g5_branch(0, $lfast)
+  g5_mark($lexit)
+  g5_branch(0, g5_cible($f, $t[1]))
+  g5_mark($lgen)
+  $j = $i
+  tant_que ($j < $T) {
+    si ($j > $i) { g5_mark($g5_oplbl[$g5_fop[$f] + $j]) }
+    g5_op($g5_ops[$g5_fop[$f] + $j], $f, $principal, $printl, $exitl)
+    si (longueur($g5_err) > 0) { retour -1 }
+    $j = $j + 1
+  }
+  retour $T
+}
+
+# ── Gabarit de cadre par fonction ────────────────────────────────────────────
+# L'ancien cadre était FIXE à 9232 o pour toute fonction (128 slots + 16 blocs
+# de 64 mots) : chaque appel touchait plus de deux pages de pile neuves, donc
+# payait des défauts de page à chaque niveau de récursion. g5_layout mesure le
+# besoin RÉEL de la fonction avant son émission : nombre de slots déclarés,
+# nombre maximal d'arguments d'un appel, et profondeur d'expression maximale
+# (borne exacte : chaque niveau d'imbrication RIR = une parenthèse, et g5_eval
+# n'incrémente $d qu'en entrant dans une sous-expression). Le bloc par
+# profondeur garde les décalages relatifs d'origine (temps 8, args larg,
+# marge 12, listes 8, marge 4).
+
+fn g5_layout($f: entier) -> entier {
+  $nsl = $g5_fnslot[$f]
+  si ($nsl < 1) { $nsl = 1 }
+  # les paramètres occupent les slots 0..nparam-1 (le prologue les y range).
+  si ($g5_fparam[$f] > $nsl) { $nsl = $g5_fparam[$f] }
+  $larg = 0
+  $mdep = 0
+  $k = 0
+  tant_que ($k < $g5_fnop[$f]) {
+    $t = g5_tokens($g5_ops[$g5_fop[$f] + $k])
+    $dep = 0
+    $j = 0
+    tant_que ($j < longueur($t)) {
+      si ($t[$j] == "(") {
+        $dep = $dep + 1
+        si ($dep > $mdep) { $mdep = $dep }
+      } sinon si ($t[$j] == ")") { $dep = $dep - 1 }
+      si ($t[$j] == "app" ou $t[$j] == "appel_rir" ou $t[$j] == "appel") {
+        $p = $j + 2
+        $na = 0
+        tant_que ($p < longueur($t) et $t[$p] != ")") {
+          $na = $na + 1
+          $p = $p + g5_atom_len($t, $p)
+        }
+        si ($na > $larg) { $larg = $na }
+      }
+      $j = $j + 1
+    }
+    $k = $k + 1
+  }
+  joindre($g5_lay, $nsl)
+  joindre($g5_lay, $larg + 4)
+  joindre($g5_lay, 8 + $larg + 12 + 8 + 4)
+  joindre($g5_lay, $mdep + 1)
+  retour 0
+}
+
 fn g5_compile_fonction($f: entier, $principal: entier, $printl: entier, $exitl: entier) -> entier {
+  g5_layout($f)
   g5_mark($g5_flbl[$f])
   # G5-IO : AVANT de déplacer sp, mémoriser argc et l'adresse de argv[0]
   # tels que le noyau les a posés sur la pile initiale. Ces cases sont sous
@@ -15909,10 +15882,13 @@
   }
   $i = 0
   tant_que ($i < $g5_fnop[$f]) {
-    g5_mark($g5_oplbl[$g5_fop[$f] + $i])
-    g5_op($g5_ops[$g5_fop[$f] + $i], $f, $principal, $printl, $exitl)
-    si (longueur($g5_err) > 0) { retour -1 }
-    $i = $i + 1
+    $suiv = g5_essai_boucle($f, $i, $principal, $printl, $exitl)
+    si ($suiv < 0) {
+      g5_mark($g5_oplbl[$g5_fop[$f] + $i])
+      g5_op($g5_ops[$g5_fop[$f] + $i], $f, $principal, $printl, $exitl)
+      si (longueur($g5_err) > 0) { retour -1 }
+      $i = $i + 1
+    } sinon { $i = $suiv }
   }
   g5_mark($g5_endlbl[$f])
   si ($f == $principal) { g5_branch(1, $exitl)
@@ -18882,8 +18858,11 @@
 }
 
 fn g5_framesize($f: entier) -> entier {
-  # 16 + 8*(128 + 64*16) = 9232 octets, multiple de 16 (alignement AArch64).
-  retour 9232
+  # Taille du cadre de CETTE fonction, calculée par g5_layout : 16 + 8*n, n
+  # arrondi pair pour que sp reste aligné sur 16 (AArch64).
+  $n = g5_lay_v(0) + g5_lay_v(2) * (g5_lay_v(3) + 1)
+  si ($n % 2 == 1) { $n = $n + 1 }
+  retour 16 + 8 * $n
 }
 
 fn g5_gaddr($ix: entier, $rd: entier) -> entier {
@@ -18969,7 +18948,9 @@
   retour 0
 }
 
-fn g5_listoff($i: entier, $d: entier) -> entier { retour 16 + 8 * (128 + 64 * $d + 52 + $i) }
+fn g5_listoff($i: entier, $d: entier) -> entier {
+  retour 16 + 8 * (g5_lay_v(0) + g5_lay_v(2) * $d + 8 + g5_lay_v(1) + 12 + $i)
+}
 
 fn g5_load($rd: entier, $v: entier) -> entier {
   # SH10 : les anciennes bornes ±2^63/2^64 ne sont PAS représentables dans
@@ -19623,7 +19604,9 @@
 
 fn g5_tagbits($rd: entier, $rn: entier) -> entier { retour 2453669888 + $rn * 32 + $rd }
 
-fn g5_tmpoff($d: entier) -> entier { retour 16 + 8 * (128 + 64 * $d) }
+fn g5_tmpoff($d: entier) -> entier {
+  retour 16 + 8 * (g5_lay_v(0) + g5_lay_v(2) * $d)
+}
 
 fn g5_tokens($s: chaine) -> liste<chaine> {
   # RAM : un SEUL sous-chaîne par caractère (l'ancien balayage en faisait 5 :
```

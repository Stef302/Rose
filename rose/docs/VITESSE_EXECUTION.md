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

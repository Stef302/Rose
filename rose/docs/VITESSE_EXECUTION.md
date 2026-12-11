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

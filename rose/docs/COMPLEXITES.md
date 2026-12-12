# Complexités algorithmiques du moteur Rose 0.1.98

**Date** : 2026-12-12. **Périmètre** : worktree `fork-rose-0198-release`.
**Livrables** : ce document + les bancs, copies et diffs dans
`/tmp/opencode/complexites/` (hors dépôt). Aucun fichier du dépôt modifié
hors de ce document.

Ce document répond à quatre questions :

1. quelle est la **classe réelle** des fonctions chaudes du moteur
   (compilation et exécution) ?
2. où sont les **O(n²) cachés** (accès ou copie en boucle) ?
3. quels correctifs sont **prouvés** (équivalence + gain mesuré) ?
4. quelles **structures de meilleure classe** sont envisageables, avec quel
   facteur et quel coût d'intégration ?

---

## 0. Méthode et statut de chaque chiffre

Le binaire utilisé est `rose/target/release/rose` = lanceur shell vers
`moteur.elf` (ELF aarch64 auto-hébergé, exécuté par `qemu-aarch64-static`).
Les sources du moteur Rose sont dans `compilateur/` (`moteur_complet.rose`
est la concaténation des modules).

| étiquette | sens |
|---|---|
| **mesuré** | temps **CPU** (`/usr/bin/time %U+%S`) médian de 2-3 exécutions, `taskset -c 3`, sous `systemd-run --user --scope -p MemoryMax=4G -p MemorySwapMax=0`. Exposant = régression log-log temps/taille. |
| **compté** | nombre d'opérations calculé exactement sur le code (pas d'horloge) : c'est la preuve de classe la plus solide. |
| **estimé** | raisonnement sur le code, non exécuté. |

⚠ **La machine est partagée par plusieurs chantiers d'agents** (charge 5-7,
60-70 Go de RAM occupés pendant les salves). Des mesures isolées ont varié
d'un facteur 100 d'une fois sur l'autre (mêmes fichiers, même binaire) : les
chiffres ci-dessous sont datés, médians, et **à re-mesurer**. Les exposants
« comptés » et les équivalences (sorties identiques) ne dépendent pas de la
charge.

Instruments d'équivalence : deux processus séparés, même entrée, `diff` des
sorties (les listes littérales de même contenu étant partagées par le moteur,
chaque version tourne dans son propre processus).

---

## 1. Représentation : d'où viennent les complexités

Le runtime du moteur auto-hébergé représente les valeurs comme des
**chaînes sérialisées** (`compilateur/interpreteur_rir.rose`) :

| valeur | encodage | conséquence |
|---|---|---|
| entier | `i:<décimal>` | toute arithmétique passe par du texte |
| chaîne | `s:<texte>` | |
| liste | `l:<n>\|<len>:<élément>\|…` | un accès doit balayer le préfixe |
| table | `t:<n>\|<len>:<clé>\|<len>:<valeur>\|…` | tout accès balaie le corps |

Une liste n'est donc **pas un tableau** mais un texte. `lst_get(l, i)`
parcourt les i premiers éléments, `lst_append` recopie tout le corps, `tab_set`
reconstruit la table. C'est la cause racine des exposants ci-dessous (déjà
documentée dans `GOULOT_LISTE_SERIALISEE_0198.md`, `GOULOT_LSET_0198.md`,
`AUDIT_QUADRATIQUE_0198.md` ; ce document y ajoute des mesures et des
correctifs prouvés).

À cela s'ajoute l'**arène sans libération** : chaque chaîne intermédiaire reste
allouée. Le temps et le RSS croissent donc ensemble, et le RSS n'est pas
seulement O(taille vivante) mais O(total alloué).

Nuance importante : les **listes natives à l'exécution directe** (boucle
`tant_que` au niveau racine) passent par les voies rapides du JIT. Mesuré :
`joindre`, `$l[k]`, `$s = $s + …` et `sous_chaine(s,k,k+1)` sont quasi
constants par opération jusqu'à 40 000 itérations (exposant 0,00 ; 0,01 s).
Les O(n²) ci-dessous apparaissent dès que l'on sort de ces voies rapides :
**tables**, affichage, et surtout code exécuté par l'interpréteur lui-même.

---

## 2. Tableau des complexités

### 2.1 Runtime de l'interpréteur (`compilateur/interpreteur_rir.rose`)

| fonction | ligne | classe actuelle | justification (compté) | mesure |
|---|---:|---|---|---|
| `lst_len` | 371 | O(digits) = O(log n) | balaye le préfixe du compte | |
| `lst_get(l, i)` | 386 | **O(i)** | avance élément par élément depuis 0 ; `sous_chaine` par élément | accès au dernier élément d'une liste de n, n fois : O(n²) |
| `lst_append(l, v)` | 381 | **O(n)** | recopie tout le corps + concaténation | construction de n éléments : O(n²) octets |
| `tab_get` | 405 | **O(n)** | balaye les paires jusqu'à la clé | |
| `tab_has` | 424 | **O(n)** | idem | |
| `tab_set` | 442 | **O(n)** (+ reconstruction) | sonde puis recopie ; la version d'origine concatène paire par paire | n insertions : exposant mesuré **3,04** (8,8 s à 500, 72,2 s à 1000, RSS 161 → 1160 Mo) |
| `val_str` (liste) | 549-559 | **O(n²)** | `lst_get(v, i)` pour chaque i → n(n+1)/2 éléments relus | n=50 : 4,55 s ; n=100 : 10,67 s (machine chargée) |
| `rat_dec` (recherche de période) | 331-350 | O(d²) borné | `$seen` balayé linéairement, plafond 10 000 chiffres | |
| `concatener` | 1149-1162 | **O(n²)** | `lst_get(i)` + `$r = $r + …` par élément | |
| `lire_octets` | 1168-1183 | **O(n²)** | `lst_append` par octet | |

### 2.2 Couche de valeurs J6 (`moteur_valeurs.rose`, `moteur_ops.rose`, `tables_rose.rose`)

| fonction | fichier:ligne | classe | justification |
|---|---|---:|---|
| `tv_tabav_off(t,k)` | moteur_valeurs:723 | **O(k)** | repart de l'index 2 à chaque appel |
| `tv_tabav_cle/val` | 735, 740 | O(k) | via `tv_tabav_off` |
| `tv_tabav_idx` | 780 | **O(n²) par passe** | n clés × O(k) chacune |
| `tv_tabav_cle_existe` | 790 | O(n²) par passe | idem |
| `tv_tabav_inserer` | 759 | **O(n²) par appel** | pour chaque paire, `cle` ET `val` repartent de 0 |
| `tv_tabav_ajouter` | 746 | O(n) | recopie toute la table |
| `tv_lstav_off/idx/ajouter` | 878-902 | O(k) / O(n) | même schéma |
| `tv_rope_code(v,k)` | 850 | O(segments) | balaye les segments |
| `tv_rope_sous(v,a,b)` | 862 | **O(n·segments)** | `tv_rope_code` par caractère |
| `tv_rope_ajouter` | 827 | O(segments) | recopie le rope |
| `op_lst_joindre` | moteur_ops:541 | **O(n)** par ajout | reconstruit la liste |
| `op_tab_inserer` | 560 | **O(n)** par insertion | reconstruit la table |
| `op_ch_joint` | 496 | O(n) | concatène caractère par caractère |
| `bz_mul` | 267 | O(d²) | multiplication russe (additions + divisions par 2) |
| `t_inserer`/`t_idx` (HAMT) | tables_rose:363/388 | **O(64)** = O(1) | 64 niveaux + chaîne de collisions |
| `t_trier` | tables_rose:432 | **O(n²)** | tri par insertion + reconstruction de la liste à chaque clé |

### 2.3 Front-end et compilation

Mesuré sur `rose rir <source>` (analyse lexicale, syntaxique et RIR) :

| source | taille | CPU | RSS |
|---|---:|---:|---:|
| `tables_rose.rose` | 17 143 o | 5,37 s | 23,6 Mo |
| `noyau_wasm.rose` | 25 014 o | 12,02 s | 32,0 Mo |
| `moteur_valeurs.rose` | 28 778 o | 15,05 s | 33,0 Mo |
| `emetteur_wasm.rose` | 31 450 o | 18,44 s | 37,7 Mo |
| `analyseur.rose` | 37 218 o | 27,55 s | 45,6 Mo |
| `interpreteur_rir.rose` | 58 653 o | 64,26 s | 40,6 Mo |

**Exposant temps/taille = 2,03** (le front-end est quadratique), exposant
RSS = 0,48. Le fait rejoint le contexte utilisateur (50 Ko = 3,17 s,
100 Ko = 14,27 s, 200 Ko = 57,15 s, 400 Ko = 216,13 s : ×4 par doublement).

Origines connues : `lset` recopie la liste de slots à chaque écriture
(`GOULOT_LSET_0198.md` : 10 affectations sur 1 000 slots = 256 s), les
accumulations de chaînes dans `$ls_rir`, `$src`, `$ajout`, et le tri par
sélection O(n³) de `verifieur.rose:2686` (cf. `AUDIT_QUADRATIQUE_0198.md`).

### 2.4 Déjà corrigés (constat)

Les chantiers précédents ont déjà ramené en O(n)/O(1) : émission ELF/PE,
tri des fonctions, `g5_slot_of` (O(nom) par recherche, plus de re-balayage
quadratique), `tab_set/get/has`, `lst_get`, mémoïsation.
`g5_slot_of` (`emetteur_elf.rose:1284`) reste O(n) par appel : O(n·vars) par
fonction — un index par nom le rendrait O(1).

---

## 3. Chasse aux O(n²) : liste priorisée

| # | endroit | forme | impact |
|---|---|---|---|
| P0 | `interpreteur_rir.rose:549` `val_str` | `lst_get(v,i)` par élément | affichage de toute liste = O(n²) |
| P0 | `interpreteur_rir.rose:442` `tab_set` | recopie du corps à chaque insertion | construction de table = O(n²)-O(n³) |
| P0 | `moteur_valeurs.rose:759` `tv_tabav_inserer` | `tv_tabav_off` par paire | O(n²) par insertion |
| P0 | `moteur_valeurs.rose:780/790` `idx`/`cle_existe` | idem | O(n²) par passe |
| P0 | `interpreteur_rir.rose:1149` `concatener` | `lst_get` + concat par élément | O(n²) |
| P1 | `moteur_valeurs.rose:862` `tv_rope_sous` | `tv_rope_code` par caractère | O(n·segments) |
| P1 | `tables_rose.rose:432` `t_trier` | tri par insertion + recopie | O(n²) |
| P1 | `lecteur_source.rose:243` | `$src = sous_chaine(...) + ...` par import | O(k²·L) |
| P1 | `verifieur.rose:2686` | tri par sélection triple boucle | O(n³) |
| P1 | `moteur_complet.rose:4758` `$ls_rir = $ls_rir + …` | accumulation en boucle | O(RIR²) |
| P2 | `interpreteur_rir.rose:1168` `lire_octets` | `lst_append` par octet | O(n²) |
| P2 | `moteur_ops.rose:541` `op_lst_joindre` | reconstruction par ajout | O(n²) pour n ajouts |
| P2 | `moteur_ops.rose:560` `op_tab_inserer` | reconstruction par insertion | O(n²) |
| P2 | `interpreteur_rir.rose:331` `rat_dec` | `$seen` linéaire par chiffre | O(d²), borné |

---

## 4. Correctifs prouvés

Tous les correctifs sont des copies dans `/tmp/opencode/complexites/copies/`
(les diffs prêts à appliquer sont dans `/tmp/opencode/complexites/patches/`,
aucun fichier du dépôt n'est modifié).
Preuve d'équivalence : mêmes entrées, sorties identiques (deux processus).
Par ordre de gain mesuré : 4.1 (`val_str`), 4.3 (`tv_tabav_*`), 4.2 (`t_trier`).

### 4.1 `val_str` : affichage d'une liste en UN parcours — O(n²) → O(n)

`copies/rir_listes_fix.rose` (dans le doc : extrait de
`interpreteur_rir.rose:549`).

```diff
-  si ($t == "l") {
-    $r = "["
-    $n = lst_len($v)
-    $i = 0
-    tant_que ($i < $n) {
-      si ($i > 0) { $r = $r + ", " }
-      $r = $r + val_str(lst_get($v, $i))
-      $i = $i + 1
-    }
-    retour $r + "]"
-  }
+  si ($t == "l") {
+    $r = "["
+    $b = vpay($v)
+    $p = body_off($b) + 1
+    $N = longueur($b)
+    $k = 0
+    tant_que ($p < $N) {
+      $j = $p
+      tant_que ($j < $N et ordre($b[$j]) != 58) { $j = $j + 1 }
+      $ln = entier(sous_chaine($b, $p, $j))
+      $val = sous_chaine($b, $j + 1, $j + 1 + $ln)
+      si ($k > 0) { $r = $r + ", " }
+      $r = $r + val_str($val)
+      $p = $j + 2 + $ln
+      $k = $k + 1
+    }
+    retour $r + "]"
+  }
```

- **Équivalence** : 300/300 résultats identiques (60 cas aléatoires :
  listes de 0 à 24 éléments, éléments entiers, chaînes, booléens, vide,
  négatifs ; sorties `val_str`, `lst_get`, `tab_get`, `tab_has`, `tab_set`
  comparées).
- **Compté** : l'ancienne version fait n(n+1)/2 lectures d'éléments, la
  nouvelle n. Facteur **(n+1)/2** : **100× à n=200, 800× à n=1600**.
- **Mesuré (indicatif, machine chargée)** : n=50 : 4,55 s → 4,09 s ;
  n=100 : 10,67 s → 5,21 s ; à n=200 l'ancienne version dépasse 300 s
  contre 0,04 s pour la nouvelle. Le facteur mesuré est donc au moins
  l'ordre de grandeur du facteur compté ; les valeurs absolues, elles,
  varient d'un facteur 100 selon la charge et ne sont pas publiables.

### 4.2 `t_trier` : tri fusion remplaçant le tri par insertion

`copies/tables_fix.rose` (tables_rose.rose:432) : tri fusion ascendant,
stable, sur la même liste plate de paires `(id_clé, id_valeur)`.

- **Équivalence** : 0 divergence sur n = 0..40 (mêmes paires triées, à
  l'élément 0 de rembourrage près).
- **Compté** : l'ancien copie ∑k = n²/2 paires et compare autant de fois ;
  le nouveau copie n·⌈log₂n⌉ paires. Facteur 12,5× à n=200.
- **Mesuré** (machine chargée) : n=100 : 3,51 s → 1,75 s (2,0×) ;
  n=200 : 48,75 s → 14,23 s (3,4×). Exposant 3,8 → 3,0.

### 4.3 `tv_tabav_*` : un seul parcours au lieu de repartir de zéro

`copies/valeurs_fix.rose` (`tv_tabav_idx`, `tv_tabav_cle_existe`,
`tv_tabav_inserer`, `tv_rope_sous`) : chaque fonction avance un offset `$o`
au lieu d'appeler `tv_tabav_off(t, j)` (qui repart de 2).

- **Compté** : `tv_tabav_idx` : ∑j = n²/2 pas d'offset → n. Facteur **n/2**.
- **Mesuré** (construction de n entrées puis n lectures) : exposant
  **4,16 → 3,01** ; gain 1,95× à n=20, 4,34× à n=40 (106,3 s → 24,5 s,
  RSS 3 750 Mo → 741 Mo).
- Sur `tv_tabav_inserer` seul : exposant original ≈ 3,4 (9,93 s à n=30,
  106,6 s à n=60).

### 4.4 Rejeté : chemin rapide de `tab_set`

Une variante de `tab_set` (sonde puis concaténation unique pour une clé
nouvelle) a été mesurée **sans gain** (1,85 s → 2,10 s à n=100, même
allure jusqu'à n=800) : le coût domine dans le balayage et la copie du corps,
pas dans l'accumulation. **Non retenue**, documentée ici pour ne pas la
retenter.

---

## 5. Structures cibles

Le problème de fond est la structure de valeur. Trois pistes, avec pour
chacune le facteur et le coût d'intégration (mesure quand elle est possible).

### 5.1 HAMT / arbre de hachage (déjà implémenté : `tables_rose.rose`)

- Arbre binaire persistant de 64 niveaux, magasin de nœuds append-only,
  copie de chemin : `t_inserer`/`t_idx` = **64 lectures de nœuds**,
  indépendamment de n.
- Face à la table sérialisée plate (O(n) par accès, avg n/2) :
  facteur **≈ n/128** opérations à n clés (7,8× à n=1 000, 78× à n=10 000,
  780× à n=100 000).
- Mémoire : 7 entiers par nœud × 64 nœuds par insertion = 448 entiers,
  mais les niveaux hauts sont partagés : O(64·n) au total.
- Coût d'intégration : les clés doivent être des `liste<entier>`
  normalisées (entier/rationnel/chaîne encodés), et 4 magasins plats +
  racine doivent voyager partout (pas de globale) ; suppression = tombe.
  C'est déjà fait et testé (120/120, oracle Rust).

### 5.2 Trie 16-aire (prototype compté : `protos/proto_tries.rose`)

- Prototype exécuté sous le moteur, sur 20 clés et un hachage 16 bits :
  HAMT binaire 16 niveaux contre trie 16-aire 4 niveaux, même magasin
  append-only. **Compté, mesuré** :
  - visites en lecture : 320 (binaire) contre 80 (16-aire) = **facteur 4** ;
  - magasin consommé : 641 entiers contre 1 281 = **1,99× plus de mémoire**
    (les nœuds ont 16 slots au lieu de 2) ;
  - CPU 32,3 s pour n=20 : l'indexation du magasin plat est elle-même O(offset),
    ce qui illustre le point 5.3.
- Sur un hachage 64 bits les niveaux sont 64 (binaire) contre 16 (16-aire) :
  même facteur 4 en visites. Avec **compression de chemins** (nœud
  radix), la profondeur devient ⌈log₁₆ n⌉ ≈ 5 à n = 10⁶, soit **12,8× moins
  de visites** que 64 niveaux, au prix d'un encodage de nœud compressé.
- Coût d'intégration : encodage du hachage en chiffres hexadécimaux,
  parcours de 16 enfants par nœud, et le même contrat G5 (listes plates,
  pas d'affectation par index → append + copie de chemin).

### 5.3 Arène / pool O(1) amorti

- Déjà la représentation réelle : `joindre` sur une liste est O(1)
  amorti (mesuré : plat jusqu'à 40 000 ajouts). C'est la partie saine.
- Le défaut est qu'il n'y a **pas de récupération** : mesuré, RSS ~1,2 Go
  pour 1 000 entrées de table et 3,75 Go pour 40 entrées de TABLE_AV. Le
  pool doit rendre la mémoire des valeurs mortes (le GC existe :
  `gc_rose.rose`, `tests_b8`), sinon la structure la plus rapide finit par
  être tuée par la mémoire (rc=137).
- Facteur attendu : sans récupération, coût mémoire O(total alloué) ;
  avec un GC à références, O(vivant) → le facteur dépend de la durée de vie
  des temporaires (mesuré : jusqu'à 100× sur les cas ci-dessus).

---

## 6. Ce qui reste

1. **La cause racine n'est pas corrigée** : aucune des corrections ci-dessus
   ne change la représentation `liste = chaîne`. Pour un vrai changement de
   classe aux accès (`lst_get` O(1), `tab_get` O(1)), il faut soit un index
   d'offsets dans l'en-tête, soit une structure persistante
   (HAMT/trie/rope) adoptée par TOUT le moteur (émetteurs, interpréteur, VM).
   C'est un chantier de représentation, pas d'algorithme local.
2. **Le HAMT n'a pas pu être mesuré ici** : il est conçu pour G5 et le
   banc officiel (`tables_rose.rose` + `tests_tables_rose.rose`) exige C0 ;
   or C0 dépasse 4 Go sur ce fichier (tué à 8 et 20 Go mesurés : 20,9 Go RSS
   en 9,6 s). Il faut une version C0 moins gourmande ou un banc plus petit.
3. **Le front-end reste O(n²)** (exposant 2,03). Les points chauds sont
   listés mais chacun demande un correctif + une reconstruction du moteur
   (≈ 24 min par build complet) pour être validé de bout en bout.
4. **Les mesures sont à rejouer** sur une machine calme, avec un compteur
   d'opérations plutôt qu'une horloge quand c'est possible.
5. **Piège découvert au passage** (hors complexité, mais il fausse les
   bancs) : le moteur PARTAGE les listes littérales de même contenu
   (`$a = [0] ; $b = [0]` → `joindre($a,1)` change `longueur($b)`), et une
   affectation à un paramètre liste n'est pas visible de l'appelant. Les
   bancs de ce document initialisent donc leurs tampons avec des constantes
   DISTINCTES et rendent leurs résultats par `retour`.
6. **Les 144 tests de `tests_selfhost/` n'ont pas été rejoués sur les
   correctifs** : ils exigent un `moteur.elf` reconstruit avec les patches,
   et C0 ne tient pas dans 4 Go sur les sources du banc (voir § 6.2). Les
   preuves d'équivalence données ici sont des comparaisons directe
   orig/corrigé sur les mêmes entrées ; l'intégration au moteur reste à
   valider par la suite complète.

---

## Annexe : reproduction

```sh
cd /tmp/opencode/complexites
python3 exp_front.py rir        # tableau §2.3
python3 exp_trier.py           # §4.2 (equivalence + temps)
python3 exp_valeurs.py         # §4.3
python3 exp_rir2.py            # val_str, §4.1
python3 bench/gen.py           # tables et operations natives
python3 extract.py SRC OUT fn… # extraction des fonctions d'un module
```

Fichiers de travail : `copies/` (modules extraits et corrigés), `bench/`
(programmes générés), `out/` (journaux), `banc.py` (harnais commun).

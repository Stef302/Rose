# Rapport — Fonctions quadratiques du front-end Rose et optimisations proposées

**Date** : 26/12/2026 — **Périmètre** : `compilateur/` (front-end : lexage, parsing,
vérification). **Analyse seule, aucun code modifié.**

Suit le rapport Pollen (comportement superlinéaire du front-end) :

| entrée | lignes | débit mesuré |
|---|---:|---:|
| `compilateur/analyseur.rose` | 1 281 | 628 lignes/s |
| `compilateur/verifieur.rose` | 2 825 | 170 lignes/s |
| `compilateur/moteur_complet.rose` | 30 369 | < 145 lignes/s |

Goulot confirmé : fonctions natives `ordre()` / `sous_chaine()` appelées dans des
boucles. Ce rapport catalogue les fonctions **quadratiques ou Cubiques** (ou
linéaires à constante énorme) du front-end, propose une optimisation concrète
par fonction et chiffre le gain attendu, en s'appuyant sur les mesures déjà
produites du dépôt (`rose/docs/FRONTEND_MEMOIRE.md`,
`rose/docs/COMPILATION_GOULOTS.md`, notes de release 0.1.98).

---

## 0. Modèle de coût (rappel mesuré)

Le front-end existe en **plusieurs copies miroir** (mêmes fonctions, préfixes
différents) :

| copie | rôle | front-end embarqué |
|---|---|---|
| `compilateur/lexeur.rose` (451 l.) | tokeniseur autonome | — |
| `compilateur/analyseur.rose` (1 281 l.) | parseur « oracle » (AST en chaînes S-expressions) | phase 1 lexage + phase 2 descente |
| `compilateur/verifieur.rose` (2 825 l.) | vérificateur autonome (pools de nœuds) | idem + vérification |
| `compilateur/lecteur_source.rose` (4 769 l.) | composite lecteur + émetteur RIR (pools) | idem + émission |
| `compilateur/cli_rose.rose` (16 000 l.) | CLI composite (préfixes `vf_`) | idem |
| `compilateur/rose_natif.rose`, `compilateur/compilateur.rose` | composites | idem |
| `compilateur/moteur_complet.rose` (30 369 l., préfixe `lsrc_`) | moteur auto-hébergé — **seule copie où certains correctifs sont déjà appliqués** | `lsrc_lire_programme_reg` (L4933) |

Coût des primitives selon le moteur d'exécution (mesures du dépôt) :

- **Runtime G5** (ELF compilés par C0/fix22) : `joindre` mute la liste **en
  place**, realloc amorti O(1) (`emetteur_elf.rose:2291-2296`) ; l'indexation
  `$g[$q]` est O(1) ; **mais** `+` sur chaînes **copie les deux opérandes** et
  l'allocateur bump (`g5_alloc_inline`) **ne libère jamais** — chaque
  concaténation en bouche est une fuite (commentaire `lecteur_source.rose:255-259`,
  mesure `FRONTEND_MEMOIRE.md` §3.4 : ×4 de mémoire par doublement,
  24,5 / 97,8 / 391,0 Mo pour 5k / 10k / 20k ajouts).
- **Interpréteur** (`moteur_complet.rose` interprété) : les listes sont des
  **chaînes plates** `l:<n>#<id>|<items>` ; `lst_append` (L6335) recopie toute
  la liste (O(n) par ajout) ; `lst_get` (L6343) **rescanne depuis le début**
  (O(k) par accès) ; `tab_get`/`tab_set` (L6390/L6560) sont des scans linéaires
  ; `$src[$i]` = `vs(sous_chaine($x, 2+$ix, 3+$ix))` (L8530) ; `ordre` =
  `ordre(sous_chaine($a[1], 2, 3))` (L8050) ; `vpay` = `sous_chaine($v, 2,
  longueur($v))` (L5630) = copie O(n) du payload.
- Par caractère source, le lexeur appelle `ordre($src[$i])` : **chaque appel =
  1 indexation (allocation d'une chaîne d'1 caractère) + 1 natif `ordre`**.
  La boucle principale en fait **3 par caractère** (`$c`, `$suiv`, `$pchar`).

Ancres mesurées réutilisables :

| phénomène | mesure du dépôt | source |
|---|---|---|
| auto-concaténation `s = s + morceau` | ×4 par doublement (O(n²)) | FRONTEND_MEMOIRE §3.4 |
| tri par sélection → tri fusion (1 330 noms) | 116,7 Mo → 3,0 Mo ; 1,02 s → < 0,01 s | FRONTEND_MEMOIRE §4 |
| tri O(N³) → table de hachage | N=800 : 30,82 s → 4,88 s (6,3×) ; N=1 600 : 226,52 s → 19,04 s (11,9×) | notes release 0.1.98 |
| liste de jetons | ~165 o/jeton | FRONTEND_MEMOIRE §3.6 |
| coût diffus par nœud de pool | ~5 Ko/nœud | FRONTEND_MEMOIRE §3.5 |
| croissance globale front-end | ×50 de source → ×22 de temps | COMPILATION_GOULOTS §1 |

Chiffres de `moteur_complet.rose` (entrée la plus lourde, mesurés ce jour) :
30 369 lignes, 1 167 179 o, **1 341 fonctions**, **16 312 nœuds `(app`** au RIR,
45 454 occurrences de `$variable` (1 746 distinctes), 10 846 affectations,
6 `importer` (lignes 2-9), ~175 k jetons.

---

## 1. Inventaire des fonctions quadratiques / superlinéaires

Complexité notée en fonction de : `S` = taille source (octets), `L` = lignes,
`T` = jetons, `F` = fonctions, `C` = nœuds d'appel, `E` = nœuds d'expression,
`R` = lectures de variables, `V` = taille d'environnement, `K` = constantes
repliées, `k` = longueur d'une chaîne accumulée.

### Classe A — quadratique ou pire (algorithmique)

#### A1. `fusionner_imports_prof` — O(S² / longueur_moyenne_ligne)  ⚠️ la plus lourde
- **Où** : `verifieur.rose:2291-2316` (appel inconditionnel L2325) ;
  `cli_rose.rose:12519-12544` (appel L12551) ; `rose_natif.rose:12195-12220`
  (appel L12227). Absente du moteur (`lsrc_*` passe par `lsrc_ls_charger`).
- **Pourquoi** : `nb_pieces($src, 10)` compte les lignes (O(S)), puis pour
  **chaque ligne k** appelle `piece($src, 10, $k)` qui **rescanne depuis 0**
  (`verifieur.rose:258-274` ; `cli_rose.rose:1048-1063`). Total =
  Σ_k position(ligne k) ≈ L·S/2 balayages de caractères. Dans `verifieur.rose`,
  `piece` accumule en plus la pièce par **auto-concaténation**
  (`$buf = $buf + $s[$j]`, L269) → O(longueur_ligne²) par ligne.
- **Coût pour 1,17 Mo / 30 369 lignes** : ≈ 30 369² × 39 / 2 ≈ **1,8×10¹⁰
  balayages de caractères**, chaque caractère = `$s[$j]` (allocation 1 octet) +
  `ordre()` (natif) ≈ 2 natifs + 1 allocation. À 10-50 ns/natif : **plusieurs
  minutes à elle seule** — cohérent avec le < 145 lignes/s (> 209 s) mesuré.
- **Dégradation** : quadratique en taille de source, **pour un fichier sans
  aucun `importer`** (le test « la ligne commence-t-elle par importer » est
  fait ligne par ligne après rescans).

#### A2. Tri par sélection avec test « déjà pris » — O(F³) (O(F⁴) interprété)
- **Où** : `analyseur.rose:1245-1267` ; `verifieur.rose:2688-2710` ;
  `lecteur_source.rose:4460-4482` ; `cli_rose.rose:503-510` et `:4755` ;
  `compilateur.rose:2917-2924`.
- **Pourquoi** : pour chacun des F tours, boucle sur F noms, et **pour chaque
  nom un rescan complet de `$ordre`** pour savoir si l'index est déjà pris
  (`si ($ordre[$u] == $j) { $pris = 1 }`). Total = Σ_tours F·t ≈ F³/2 tests.
  En interprété, `$ordre[$u]` = `lst_get` = O(u) → F⁴/6.
- **Coût pour F = 1 341** : ≈ 1,2×10⁹ tests. Ancre mesurée (release 0.1.98) :
  N=1 600 → **226,52 s** avant correctif ; extrapolation n=1 341 : **~130-150 s**.
- **Déjà corrigé dans une seule copie** : `moteur_complet.rose:5306-5340`
  (tri fusion, 116,7 Mo → 3,0 Mo, 1,02 s → < 0,01 s en banc isolé).

#### A3. `check_appel` — recherche linéaire de `$fnoms` à CHAQUE appel — O(C × F)
- **Où** : `verifieur.rose:1917-1923` (1 scan/appel) ;
  `lecteur_source.rose:2291-2297` + `:2339-2344` (**2 scans**/appel :
  candidats de surcharge puis premier match) ;
  `moteur_complet.rose:2997-3004` + `:3041-3047` (idem 2 scans) ;
  `cli_rose.rose` (miroir). Puis `std_sig` (~90 comparaisons,
  `verifieur.rose:1707-1793`) pour les appels stdlib.
- **Pourquoi** : chaque nœud `(app …)` parcourt **tous** les noms de fonctions
  utilisateur avant de consulter la stdlib. Les appels stdlib (majoritaires)
  paient aussi le scan complet.
- **Coût pour le moteur** : 16 312 appels × 1 341 noms × 2 scans ≈ **4,4×10⁷
  comparaisons de chaînes** (chaque comparaison = natif O(longueur) ; en
  interprété, `$fnoms[$u]` = O(u) → C×F²/2 ≈ 1,5×10¹⁰, intenable).

#### A4. `entree` — recherche linéaire de `$foi` à CHAQUE nœud vérifié — O(E × K)
- **Où** : `verifieur.rose:1151-1159` (appelé en tête de `check_expr`, L1454) ;
  `moteur_complet.rose:1929-1937` (appelé en tête de `lsrc_ce_raw`, L2266) ;
  miroirs `lecteur_source.rose` / `cli_rose.rose`.
- **Pourquoi** : `$foi` = liste des indices de nœuds repliés (constantes).
  Chaque visite de nœud **rescanne toute la liste** (`si ($foi[$j] == $i)`).
  La plupart des nœuds ne sont PAS repliés → scan complet à chaque fois.
- **Coût** : E ≈ 10⁵ nœuds (175 k jetons) × K/2 ; pour K = 10 k repliées :
  **5×10⁸ comparaisons** ; K = 50 k : 2,5×10⁹. En interprété, `$foi[$j]` =
  O(j) → E×K²/2, catastrophique.

#### A5. `env_get` / `env_put` — environnement sans déduplication — O(R × V)
- **Où** : `verifieur.rose:398-410` ; `moteur_complet.rose:840-852` ; miroirs.
- **Pourquoi** : `env_put` = `joindre` **inconditionnel** (chaque affectation
  ajoute une entrée, même si la variable existe déjà) ; `env_get` = scan
  linéaire (de la fin) avec comparaison de chaînes. L'environnement grossit
  d'une entrée par **occurrence** d'affectation, pas par variable distincte.
  FRONTEND_MEMOIRE §3.3 : « les listes d'environnement sont la variable
  quadratique n° 2 ».
- **Coût pour le moteur** : R ≈ 35 k lectures × V/2 ; V global = affectations
  de tête (petit pour le moteur), V local = affectations de la fonction courante
  (quelques centaines) → ~10⁷ comparaisons. Pour la famille mesurée
  « 4 000 variables distinctes » (tout en tête) : V = 4 000, mémoire ≈ 30·N²
  octets (FRONTEND_MEMOIRE §1).

#### A6. `ls_charger` / `lsrc_ls_charger` — imports — O(k × S) + O(pos²) par import
- **Où** : `lecteur_source.rose:195-247` ; `moteur_complet.rose:224-276`.
- **Trois défauts cumulés** :
  1. `lsrc_ls_import_suivant($src, 0)` **redémarre depuis 0 pour chaque
     import** (L225/L196) ; le scan teste `sous_chaine($src, $j, $j+8) ==
     "importer"` **à chaque position** (`moteur_complet.rose:165`,
     `lecteur_source.rose:136`) → 2 natifs + 1 allocation par caractère, k fois.
  2. `$blanc = $blanc + " "` un espace à la fois jusqu'à `$fin+1`
     (`moteur_complet.rose:271`, `lecteur_source.rose:242`) → **O(pos²) par
     import** (pos = position de l'instruction `importer`).
  3. `$src = $src + "\n" + $enfant + "\n"` (`moteur_complet.rose:273`,
     `lecteur_source.rose:244`) → recopie O(S) par import, S croissant →
     O(k² × taille_enfant) au pire.
- **Coût pour le moteur** (6 imports en tête de fichier) : 6 × 1,17 M × 2 ≈
  1,4×10⁷ natifs (modéré) ; mais pour un fichier à 32 imports en fin de
  fichier de 1 Mo : 32 × (10⁶)² = **3,2×10¹³** sur le seul `$blanc`.

#### A7. `piece($s, $sep, $k)` — rescanne depuis 0 pour chaque k — O(k × len)
- **Où** : `verifieur.rose:258-274` (+ auto-concaténation `$buf`) ;
  `cli_rose.rose:1048-1063` ; `rose_natif.rose:277` ; `compilateur.rose:238` ;
  `lecteur_source.rose:520` ; `moteur_complet.rose:630-645` (`lsrc_piece`,
  version `sous_chaine` — extraction O(1) mais rescan conservé).
- **Usage courant** : paramètres de fonctions (`piece($ps, 59, $j)` par
  argument par site d'appel — chaînes courtes, coût modéré) et
  `fusionner_imports_prof` (voir A1 — coût énorme).

#### A8. `vider` — boucle interne sans arrêt — O(L × taille_du_bloc)
- **Où** : `analyseur.rose:827-851`.
- **Pourquoi** : la boucle interne `tant_que ($i < $m)` parcourt **jusqu'à la
  fin** de `$s` même après avoir trouvé le `\n` (le garde `$trouve < 0` empêche
  seulement l'écrasement). Chaque ligne du bloc paie un scan complet restant.
- **Coût** : Σ blocs (lignes × taille/2). Pour le moteur (dumps par fonction) :
  ~10⁷-10⁸ balayages × 2 natifs. Fix trivial (voir §2.10).

#### A9. `est_nom_nud` — scan complet du nœud — O(taille_nœud) par `(` nud
- **Où** : `analyseur.rose:271-288` (boucle `ordre($e[$i]) == 32` sur tout le
  nœud). Appelé à chaque jeton `(` suivant un nud. Coût modéré (nœuds courts)
  mais constante lourde (2 natifs/caractère).

#### A10. `contient` — recherche sous-chaîne naïve — O(len × m)
- **Où** : `lecteur_source.rose:2737` (`sous_chaine($s, $i, $i+$m) == $d` à
  chaque position, avec allocation par position).

### Classe B — linéaire à constante énorme (le « ordre/sous_chaine en boucle » du rapport Pollen)

#### B1. Boucle de lexage principale — ~6 natifs + 3 allocations par caractère
- **Où** : `analyseur.rose:911-1173` ; `lexeur.rose:117-449` ;
  `moteur_complet.rose:4987+` ; miroirs `cli_rose`/`rose_natif`/`lecteur_source`.
- **Pourquoi** : par caractère, `$c = ordre($src[$i])`, `$suiv =
  ordre($src[$i+1])`, `$pchar = ordre($src[$i-1])` (L912-916) = **3 indexations
  + 3 `ordre`** ; la chaîne `$apres` fait **13 comparaisons de chaînes par
  caractère** (L918) ; `paire($c,$suiv)`, `uni($c)`, `car($c)` sont **appelés
  deux fois** (test puis valeur : L1148-1149, L1161-1163 ; `lexeur.rose:372-374,
  426-428, 433-435`).
- **Coût** : 1,17 M caractères × ~6 natifs ≈ 7×10⁶ natifs + 3,5×10⁶
  allocations — linéaire mais c'est le plancher de débit (et le « goulot »
  nommé par Pollen).

#### B2. Construction des jetons par auto-concaténation — O(L_jeton²) par jeton
- **Où** : `$nu = $nu + $src[$i]` (`analyseur.rose:1122,1138` ;
  `lexeur.rose:343,362`), `$txt = $txt + $src[$i]` (L1059,1078),
  `$buf = $buf + $src[$i]` (L1043), `echapper` (L97-102).
- Jetons courts (quelques caractères) → coût par jeton faible, mais même
  défaut que le puits mesuré ×4/doublement (FRONTEND_MEMOIRE §3.4) ; les
  littéraux de chaînes longs paient O(longueur²).

#### B3. `SEPR`/`NOD` + remontée par niveau de précédence — O(profondeur × taille_nœud)
- **Où** : `analyseur.rose:148-170` (SEPR/NOD scannent `ordre($r[$q]) == 124`
  caractère par caractère) ; chaque niveau atom→post→unai→puis→prod→somme→
  compa→nonx→etx→expr1 (~9 niveaux) fait `SEPR($r)` + `NOD($r)` +
  reconstruction `chaine($q) + "|" + $e` = **copie complète du nœud par
  niveau**. Dans `analyseur.rose`, le nœud EST la S-expression entière →
  O(9 × taille) par jeton. Dans `verifieur`/`lecteur_source` (pools), le nœud
  est un **identifiant entier court** → NOD O(1) : ce sont les copies
  d'analyseur.rose qui font mal.

#### B4. Accumulateurs d'opérateurs binaires — O(k²) pour k termes
- **Où** : `$e = "(bin " + $op + " " + $e + " " + NOD($d) + ")"` —
  `analyseur.rose:428` (prod), `:448` (somme), `:467` (compa), `:488` (etx),
  `:500` (expr1) ; `post:335,352,356` ; `unai:392-393`. Chaque itération
  recopie `$e` entièrement accumulé → chaîne de k termes = O(k²) octets copiés
  (×9 niveaux de remontée en plus, voir B3).

#### B5. `atom` — littéraux liste/table — O(k²)
- **Où** : `$e = $e + " " + $nd` (`analyseur.rose:201,227,232`) ;
  `post:313` (`$a = $a + " " + NOD($rr)` pour les arguments).

#### B6. `cmp_str` — comparaison caractère par caractère — 2 natifs/caractère
- **Où** : `analyseur.rose:808-824` ; `verifieur.rose:2198-2211` ;
  `moteur_complet.rose:3409-3425` (`lsrc_cmp_str`). Acceptable avec un tri
  O(F log F) ; rédhibitoire avec le tri A2 (F² comparaisons × O(longueur)).

#### B7. `replier_chaine` / `parcourir` / `collecter_globaux` — 2 natifs par caractère
- **Où** : `verifieur.rose:1347-1361` (`$cur = $cur + $cs[$j]`), `:2172-2188`,
  `:2265-2277` ; miroirs moteur. Linéaire en taille des listes d'indices, mais
  `$cs[$j]` + `ordre()` = 2 natifs + 1 allocation par caractère.

#### B8. `$topb` / `$dump` — auto-concaténations de sortie
- **Où** : `verifieur.rose:2682-2683` (`$topb = $topb + NOD($r)`) ;
  `lecteur_source.rose:4453-4454` ; `analyseur.rose:1227`
  (`$dump = $dump + $tamp[$u] + "\n"` — O(lignes_fonction² × longueur_ligne)
  par fonction). Le moteur a déjà `rnat_join` (O(n log n)) mais ces sites ne
  l'utilisent pas.

---

## 2. Optimisations proposées (par fonction, avec gain attendu)

Catégories : **T** = table de pré-calcul / hachage, **C** = cache / fenêtre
glissante, **A** = algorithme plus efficace, **J** = joint équilibré (liste +
`rnat_join` au lieu de `s = s + morceau`).

### 2.1 `fusionner_imports_prof` (A1) — **priorité 1**
- **Problème** : O(S²) inconditionnel (rescan `piece` par ligne).
- **Proposition (A+T)** :
  1. Sortie anticipée : `si (g4_pos($src, "importer") < 0) { retour $src }` —
     `g4_pos`/`mc_scan_pos` existent déjà (`moteur_complet.rose:17426`,
     `:23404`, recherche par blocs de 64 o). Un fichier sans import coûte alors
     O(S) avec ~S/64 extractions de blocs.
  2. Si imports : découper les lignes **en une seule passe** avec le motif
     `mc_scan_lignes` (`moteur_complet.rose:23425-23439`, déjà écrit) au lieu
     de `piece($src, 10, $k)` par ligne ; ou `mc_scan_pos($src, "\n", $deb)`
     en boucle avec `$deb` qui avance.
  3. `$ajout = $ajout + "\n" + …` (L2310) → accumuler dans une liste et
     `rnat_join` en fin (J).
- **Gain attendu** : O(S²) → O(S). Pour 1,17 Mo : **~1,8×10¹⁰ → ~2×10⁶
  opérations de caractère (≈ 10 000×)** sur la phase. Si la phase représentait
  la moitié du temps total (> 100 s sur 209 s), le front-end entier revient
  vers le régime linéaire ; gain global estimé **2 à 10×** sur les gros
  fichiers (Amdahl : 1/(1−X+X/10⁴)).

### 2.2 Tri des fonctions (A2) — **priorité 2**
- **Problème** : O(F³) (test « pris » par rescan de `$ordre`).
- **Proposition (A)** : répliquer l'un des deux correctifs **déjà validés dans
  le dépôt** :
  - tri fusion sur indices (`moteur_complet.rose:5306-5340`, copy-paste des
    30 lignes) — comparaison `cmp_str` inchangée, permutation identique ;
  - ou table de hachage des index pris (`cle_existe`/`inserer`, correctif
    release 0.1.98).
- **Gain attendu (mesuré)** : banc isolé 1 330 noms : 116,7 Mo → 3,0 Mo,
  1,02 s → < 0,01 s. Release notes : N=800 6,3×, N=1 600 11,9×. Pour
  F = 1 341 : **~130-150 s → < 1 s** (≈ 100-150×).

### 2.3 `check_appel` (A3) — **priorité 3**
- **Problème** : O(C × F), 2 scans par appel, paies aussi par les appels stdlib.
- **Proposition (T)** : après la collecte des `def_fn`, construire **une fois**
  une table `nom → liste d'indices` (`table()` + `inserer`, déjà utilisée pour
  les mots-clés : `analyseur.rose:882-907`) ; `check_appel` fait alors
  `cle_existe($table_fonctions, $nom)` + lecture directe. Ordre : d'abord la
  table (O(1)), puis `std_sig` en repli.
- **Gain attendu** : 4,4×10⁷ comparaisons → 1,6×10⁴ lookups O(1)
  (**≈ 2 700×** sur la phase ; la phase elle-même est estimée à quelques
  secondes pour le moteur, donc gain global modéré mais coût de correctif
  faible). En interprété, le gain passe de « intenable » (1,5×10¹⁰) à gérable.

### 2.4 `entree` (A4) — **priorité 4**
- **Problème** : O(E × K), scan complet de `$foi` par nœud.
- **Proposition (T)** : table `indice_nœud → position` (`cle_existe` sur
  `chaine($i)`) alimentée par `stocker` ; `entree` devient un lookup O(1).
  Alternative sans table : pool parallèle `$foi_case` indexé par nœud avec
  sentinelle « pas de vue » (O(1) aussi, mais E slots).
- **Gain attendu** : E×K/2 → E lookups. Pour E=10⁵, K=10⁴ : **5×10⁸ → 10⁵
  (≈ 5 000×)** ; K=5×10⁴ : 2,5×10⁹ → 10⁵ (≈ 25 000×). En interprété, évite
  E×K²/2.

### 2.5 `env_get` / `env_put` (A5) — **priorité 5**
- **Problème** : O(R × V) ; V = une entrée par **occurrence** d'affectation.
- **Proposition (T+A)** :
  1. `env_put` avec déduplication : lookup `cle_existe($vn_table, $nom)` ;
     si présent, mise à jour de la valeur en place (table `nom → type`), sinon
     `joindre`. V devient le nombre de variables **distinctes** (1 746 au lieu
     de 45 454 occurrences pour le moteur : **÷26**).
  2. `env_get` par table `nom → type` (O(1)) au lieu du scan ; la sémantique
     « shadow » locals/globals se préserve avec deux tables (locale puis
     globale), comme aujourd'hui.
- **Gain attendu** : R×V/2 → R lookups. ~10⁷ comparaisons → 3,5×10⁴
  (**≈ 300×** sur la phase) ; mémoire des listes d'environnement ÷26 (ancre
  FRONTEND_MEMOIRE : « variable quadratique n° 2 »).

### 2.6 `ls_charger` / `lsrc_ls_charger` (A6) — **priorité 6**
- **Problème** : O(k × S) de scans + O(pos²) de `$blanc` + O(k × S) de copies.
- **Proposition (A+J)** :
  1. Collecter **tous** les imports en une seule passe (remplacer la boucle
     « relancer `ls_import_suivant` depuis 0 » par un scan qui avance : passer
     la position de fin du dernier import trouvé, ou lister les imports via
     `mc_scan_pos($src, "importer", $deb)` avec `$deb` qui avance).
  2. `$blanc` : construire la chaîne d'espaces **une fois** (pool de 4 Ko
     d'espaces + `sous_chaine($espaces, 0, $pos)`, O(1)) au lieu de
     `$blanc = $blanc + " "` (O(pos²)).
  3. `$src = $src + "\n" + $enfant` : accumuler les morceaux dans une liste et
     `rnat_join` en fin (J) — le motif existe (`lecteur_source.rose:260-267`).
- **Gain attendu** : O(k×S) → O(S) ; O(pos²) → O(1) par import. Pour 32
  imports sur 1 Mo : **~10¹³ → ~10⁷ octets copiés (≈ 10⁶×)** sur le pire cas ;
  pour le moteur (6 imports en tête) : 1,4×10⁷ → ~2×10⁶ natifs (≈ 7×).

### 2.7 Lexeur (B1+B2) — **priorité 7** (attaque la constante « ordre/sous_chaine en boucle »)
- **Problème** : ~6 natifs + 3 allocations par caractère ; 13 comparaisons
  `$apres` ; `paire`/`uni`/`car` appelés 2×.
- **Proposition (C+T)** :
  1. **Fenêtre glissante** : ne lire que `$src[$i]` une fois par itération ;
     dériver `$pchar` du `$c` précédent et `$suiv` de la prochaine lecture
     (cache `$c_prec`, `$c_cour`). 3 indexations+ordres → **1** par caractère.
  2. **Table de classes pré-calculée** : une chaîne de 256+ caractères où la
     position `c` porte la classe du codepoint (lettre/chiffre/espace/opérateur) ;
     la classe se lit par `ordre(sous_chaine($classes, $c+1, $c+2))` — ou mieux,
     une `table()` codepoint → classe construite une fois (T). Remplace
     `est_lettre`/`est_suite`/`est_chiffre` (chaînes de comparaisons) et la
     chaîne `$apres` (13 comparaisons → 1 lookup).
  3. **Cache `paire`/`uni`/`car`** : appeler une fois, tester le résultat
     (C) — divise par 2 ces branches.
  4. **Jetons par liste + `rnat_join`** (J) au lieu de `$nu = $nu + $src[$i]` ;
     ou conserver les positions `[début, fin)` du jeton dans `$src` et ne faire
     **qu'un** `sous_chaine` à la fin (le jeton n'est jamais modifié) — supprime
     l'O(L²) par jeton et les allocations intermédiaires.
- **Gain attendu** : phase de lexage **≈ 3× plus rapide** (6 → 2 natifs/caractère)
  + suppression du terme O(L_jeton²). Sur le front-end entier, la lexage étant
  le plancher linéaire, gain global estimé **1,5-2,5×** une fois les A1-A6
  corrigés.

### 2.8 `SEPR`/`NOD` + précédence (B3+B4+B5) — **priorité 8** (spécifique `analyseur.rose`)
- **Problème** : le nœud (S-expression complète) est recopié ~9 fois (un par
  niveau de précédence) ; les chaînes de k termes coûtent O(k²).
- **Proposition (A)** : adopter la **discipline des pools** déjà utilisée par
  `verifieur.rose`/`lecteur_source.rose` : les nœuds vivent dans des pools
  parallèles, la descente ne fait voyager que des **entiers** (identifiants de
  nœud) ; `SEPR`/`NOD` deviennent O(1) ; la S-expression est **matérialisée une
  seule fois** en fin de parse (récursion post-ordre + `rnat_join`). Pour les
  accumulateurs binaires (B4/B5) : collecter les termes dans une liste et
  `rnat_join` (J) — O(k²) → O(k log k) octets.
- **Gain attendu** : analyseur.rose passe de O(9 × taille_nœud × profondeur)
  à O(taille_nœud) ; chaînes de k termes : **k²/2 → k log k** octets copiés
  (k=100 : ≈ 50× ; k=1000 : ≈ 500×). C'est le correctif qui restaure la
  linéarité du parseur sur les expressions profondes.

### 2.9 `cmp_str` (B6) — pas de correctif algorithmique requis
- Avec A2 (tri fusion), les comparaisons passent de F² à F log F ≈ 1,4×10⁴
  pour F=1 341 — le coût caractère par caractère (2 natifs/caractère) devient
  négligeable. Optionnel (T) : **interner** les noms en entiers à la collecte
  (table `nom → rang`), le tri compare alors des entiers (0 natif).

### 2.10 `vider` (A8) — **correctif trivial**
- **Proposition (A)** : ajouter `et $trouve < 0` à la condition de la boucle
  interne (`analyseur.rose:837`) : `tant_que ($i < $m et $trouve < 0)`.
- **Gain attendu** : O(L × taille) → O(taille) par bloc ; ~10⁷-10⁸ → ~10⁶
  balayages de caractères (**≈ 10-100×** sur la fonction).

### 2.11 `$dump` / `$topb` (B8) — **priorité 9**
- **Proposition (J)** : accumuler les lignes dans une liste (`$tamp` est déjà
  une liste pour `def_fn`) et `rnat_join` une seule fois (`analyseur.rose:1223-1230`) ;
  idem `$topb` (`verifieur.rose:2682`, `lecteur_source.rose:4453`) avec
  `rnat_join` (motif déjà en place dans le moteur).
- **Gain attendu** : O(n²) → O(n log n) octets (ancre mesurée : ×4/doublement
  supprimé). Pour une fonction de 500 lignes : ~5×10⁶ → ~5×10⁴ octets copiés.

### 2.12 `piece` (A7) — usage résiduel
- **Proposition (A)** : pour k extractions sur la même chaîne, précalculer les
  positions des séparateurs **une fois** (liste) puis `sous_chaine` par
  pièce — ou `mc_scan_pos($s, sep, $deb)` avec `$deb` avancé. Les sites
  courants (paramètres de fonctions) restent O(k × len) mais len est court ;
  le site critique est A1 (déjà corrigé par 2.1).

### 2.13 `est_nom_nud` / `contient` (A9/A10) — coût modéré
- **Proposition (A)** : `est_nom_nud` — le test « pas d'espace intérieur »
  peut se faire par `mc_scan_pos($e, " ", 5)` (bloc, arrêt au premier espace)
  au lieu du scan caractère par caractère ; `contient` — remplacer par
  `mc_scan_pos` (existe déjà, recherche par blocs).
- **Gain attendu** : constante ÷64 (blocs de 64 o) sur ces scans.

### 2.15 Note transversale — interpréteur vs G5
Si le front-end est exécuté **interprété** (listes = chaînes plates :
`joindre` O(n), `$g[$q]` O(q), `tab_get` O(n)), chaque correctif ci-dessus
vaut du double (les accès deviennent O(n) au lieu d'O(1)). Le levier
transversal le plus rentable reste alors d'exécuter le front-end **compilé**
(G5/AOT) — mais les correctifs A1-A6 sont nécessaires dans les deux cas, car
ils sont algorithmiques.

---

## 3. Tableau récapitulatif

| # | fonction (fichier:lignes) | complexité actuelle | n | optimisation | catégorie | gain attendu |
|---|---|---|---|---|---|---|
| 2.1 | `fusionner_imports_prof` (verifieur:2291, cli_rose:12519, rose_natif:12195) | O(S²/ligne) | S | `g4_pos` sortie anticipée + `mc_scan_lignes` une passe + `rnat_join` | A+T+J | **~10 000×** sur la phase ; 2-10× global gros fichiers |
| 2.2 | tri sélection+pris (analyseur:1245, verifieur:2688, lecteur_source:4460, cli_rose:503/4755, compilateur:2917) | O(F³) | F | tri fusion (déjà dans moteur:5306) ou table hachage | A | **mesuré 116,7→3,0 Mo, 1,02 s→<0,01 s** ; ~130-150 s→<1 s pour F=1341 |
| 2.3 | `check_appel` (verifieur:1917, lecteur_source:2291+2339, moteur:2997+3041) | O(C×F) | C,F | table `nom→indices` (cle_existe/inserer) | T | **≈ 2 700×** sur la phase (4,4×10⁷→1,6×10⁴) |
| 2.4 | `entree` (verifieur:1151, moteur:1929) | O(E×K) | E,K | table `indice→vue` ou pool sentinelle | T | **≈ 5 000-25 000×** (5×10⁸→10⁵) |
| 2.5 | `env_get`/`env_put` (verifieur:398, moteur:840) | O(R×V) | R,V | déduplication + tables `nom→type` | T+A | **≈ 300×** ; V ÷26 (45 454→1 746) |
| 2.6 | `ls_charger` (lecteur_source:195, moteur:224) | O(k×S)+O(pos²) | k,S | scan une passe + pool d'espaces + `rnat_join` | A+J | pire cas **~10⁶×** ; moteur ≈ 7× |
| 2.7 | lexeur (analyseur:911, lexeur:117, moteur:4987) | O(S) ×6 natifs/car. | S | fenêtre glissante + table de classes + cache paire/uni/car + jetons par positions | C+T | **≈ 3×** sur la lexage ; 1,5-2,5× global |
| 2.8 | SEPR/NOD + précédence (analyseur:148,428-500) | O(9×taille×prof.) + O(k²) | taille,k | pools (nœuds = entiers) + `rnat_join` | A+J | k=100 : ≈ 50× ; k=1000 : ≈ 500× |
| 2.10 | `vider` (analyseur:827) | O(L×taille) | L | `et $trouve < 0` dans la boucle interne | A | **≈ 10-100×** (correctif 1 ligne) |
| 2.11 | `$dump`/`$topb` (analyseur:1227, verifieur:2682, lecteur_source:4453) | O(n²) octets | n | liste + `rnat_join` | J | ×4/doublement supprimés |
| 2.12 | `piece` (verifieur:258 et miroirs) | O(k×len) | k,len | positions pré-calculées ou `mc_scan_pos` | A | site critique déjà traité par 2.1 |
| 2.13 | `est_nom_nud`/`contient` (analyseur:271, lecteur_source:2737) | O(len×m) | len | `mc_scan_pos` (blocs 64 o) | A | constante ÷64 |

**Motifs de référence déjà écrits dans le dépôt** (à répliquer, pas à réinventer) :
tri fusion `moteur_complet.rose:5306-5340` ; `rnat_join` `lecteur_source.rose:260-267`
et `moteur_complet.rose:289+` ; `mc_scan_pos`/`mc_scan_lignes`
`moteur_complet.rose:23404-23439` ; lecture par tranches de 64 o
`lecteur_source.rose:4506-4518` ; tables `cle_existe`/`inserer` (mots-clés :
`analyseur.rose:882-907` ; correctif release 0.1.98 : 6,3-11,9×).

## 4. Ordre d'attaque recommandé et protocole de vérification

1. **2.1** (fusionner_imports) puis **2.2** (tri) : les deux termes
   superlinéaires dominants pour les gros fichiers — correctifs localisés,
   motifs déjà validés ailleurs dans le dépôt.
2. **2.3/2.4/2.5** (tables nom→index, nom→vue, nom→type) : rendent la
   vérification O(E) au lieu de O(E×F), O(E×K), O(R×V).
3. **2.7** (lexeur) : abaisse le plancher linéaire (le « goulot ordre/
   sous_chaine » de Pollen).
4. **2.8/2.10/2.11** : linéarisent analyseur.rose et suppriment les
   auto-concaténations restantes.

Protocole de mesure (celui du dépôt, à rejouer après chaque correctif) :
- **Parité stricte** : RIR/AST identique **octet pour octet** avant/après
  (md5) sur `math.rose`, `verifieur.rose`, `moteur_complet.rose` et la famille
  synthétique (fn_2000, variables distinctes) — méthode FRONTEND_MEMOIRE §4-5.
- **Chronomètre** : `/usr/bin/time -f 'wall=%e rss=%MKB'`, ≥ 6 échantillons
  entrelacés A/A/A, médianes, échecs journalisés (règle GB10 du dépôt).
- **Amdahl** : mesurer chaque phase séparément (injection d'erreur pour couper
  le pipeline, méthode FRONTEND_MEMOIRE §2) afin d'attribuer le gain réel.
- Toute mesure est un **constat daté** : re-mesurer après chaque changement de
  moteur/quantification/topologie.

## 5. Limites de cette analyse

- Les débits Pollen (628/170/145 lignes/s) n'ont pas été re-mesurés ici
  (analyse statique uniquement, aucun code modifié, aucun moteur lancé) ; les
  gains sont des **ordres de grandeur calculés** à partir des complexités et
  des ancres mesurées du dépôt, pas des mesures directes.
- La répartition temporelle exacte entre phases (lexage/descente/tri/vérif/
  émission) dépend du moteur d'exécution (G5 compilé vs interprété) ; le
  protocole §4 doit trancher.
- `K` (constantes repliées) et la taille réelle des environnements par
  fonction ne sont pas connus statiquement ; les estimations 2.4/2.5 utilisent
  des fourchettes.

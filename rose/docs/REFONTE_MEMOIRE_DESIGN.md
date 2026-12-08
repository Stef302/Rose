# REFONTE MÉMOIRE DE L'INTERPRÉTEUR AUTO-HÉBERGÉ

**Date** : 2026-12-08 · **Statut** : conception seulement, aucun code modifié.
**Livrable** : ce fichier (`rose/docs/REFONTE_MEMOIRE_DESIGN.md`), aucun autre fichier du dépôt touché, aucun build C0 lancé.
**Sources lues** : `compilateur/interpreteur_rir.rose` (1589 l.), `compilateur/moteur_valeurs.rose` (971 l.), `compilateur/gc_rose.rose` (243 l.), `compilateur/tables_rose.rose` (512 l.), `compilateur/chaine_rose.rose` (366 l.), `compilateur/moteur_complet.rose` (périmètre interpréteur : 7899-8114, 5934-5968, 6530-6537), `compilateur/emetteur_elf.rose` (ABI G5 : 2960-3441), `rose/docs/PERF_PLAN.md`, `rose/docs/G5_ABI_VALEURS.md`, `rose/docs/STRATEGIE_INCREMENTALE.md`, `rose/docs/G5_MEMOIRE.md`, `rose/docs/ARCHI_VALEURS.md`, `rose/docs/BENCH_PERF.md`.

**Méthode** : lecture du code et des mesures existantes, plus quelques micro-programmes compilés par le C0 **déjà présent** sur la machine (jamais reconstruit) pour trancher la faisabilité du langage. Étiquettes : **[MESURÉ]** (sortie d'une commande, citée avec sa source), **[SOURCE]** (lecture de code), **[ESTIMATION]** (extrapolation explicite, à vérifier).

---

## 0. Verdict en une page

Le cadre de l'interpréteur auto-hébergé est aujourd'hui une `liste<chaine>` plate, et **chaque écriture de slot recopie tout le cadre** (`lset`, `interpreteur_rir.rose:54-62, 932-937`). De plus, `call_fn` ajoute les slots du callee par `joindre` (mutation en place du descripteur, `emetteur_elf.rose:3288-3341`) mais **ne les retire jamais** : `|m|` croît avec l'historique d'appels, donc le coût d'une écriture croît linéairement avec le déroulement du programme. C'est le terme quadratique mesuré (PERF_PLAN §10-§12).

Les trois architectures demandées, confrontées aux contraintes réelles du langage Rose et de l'ABI G5 :

| # | Architecture | Verdict | Argument |
|---|---|---|---|
| (a) | Tampon d'octets mutable + table d'offsets | **Partiellement faisable** : le tampon natif `tampon` existe mais sa LECTURE est cassée sous G5 [MESURÉ] ; la variante « cellules mutables » est **bloquée par le langage** ; la variante « journal + compaction » est faisable (écriture O(1) amortie, lecture O(K)) ; la variante « table d'offsets » est rejetée par la mesure | listes de listes non supportées [MESURÉ] ; `tampon_case` non émis par l'émetteur G5 ; `PERF_PLAN` §12 : 500 `inserer` = OOM à 1 Go |
| (b) | Table persistante avec partage structurel | **Faisable et recommandée** : lecture O(1), écriture O(1) (constante 16·D ajouts), appel O(pn·16·D), retour O(1) | n'utilise que des listes plates, `joindre` amorti O(1) en place et index O(1) sont dans l'ABI |
| (c) | Pile globale mutée par `joindre` + pointeurs de profondeur | **Partiellement faisable** : la pile et les profondeurs le sont ; l'écriture O(1) avec lecture O(1) exige des cellules, bloquées | même argument que (a) ; la variante plate a des lectures O(K) et un état global |

**Réponse honnête à la question « aucune n'est faisable sans changer C0 ? »** : non, il en reste une. **(b) est entièrement réalisable en Rose pur avec le C0 actuel.** (a) et (c), dans leur forme « écriture et lecture O(1) », exigent soit un tampon natif dont la lecture soit réellement implémentée, soit l'affectation par index, soit les listes de listes : trois capacités que le langage/le C0 n'offre pas aujourd'hui (mesuré ci-dessous). Aucune des trois, en revanche, ne borne la mémoire totale : l'allocateur bump de l'ABI ne libère jamais (`G5_ABI_VALEURS.md` §5, `G5_MEMOIRE.md` §1), donc une refonte réduit l'allocation **par opération**, pas le total alloué. Borner la mémoire demande un GC côté C0, ou de traiter le problème au niveau processus (cache incrémental, `STRATEGIE_INCREMENTALE.md` N0/N2).

---

## 1. Constats mesurés

### 1.1 Le cadre actuel coûte O(|m|) par écriture

- **Écriture d'un slot** : `write_slot` (`interpreteur_rir.rose:932-937`) délègue à `lset` (54-62), qui reconstruit la liste entière : boucle `tant_que ($k < longueur($l))` avec un `joindre` par élément. Coût en temps **et en allocation** : O(|m|) par affectation.
- **Lecture** : `read_slot` (926-931) et `read_var` (893-912) sont O(1) (index de liste).
- **Entrée d'appel** : `call_fn` (1562-1576) calcule `$base = longueur($m)` (1565), puis `joindre($m, "v:")` pour chacun des `$fn_nslots[$fi]` slots (1567-1568). Sous G5, `joindre` mute le descripteur partagé en place : **le `$m` de l'appelant grandit même si la mémoire rendue par l'appel est jetée** (c'est le cas dans `eval_expr` : `$pr = call_fn(...)` puis seul `$pr[1]` est utilisé, 1466-1467). Les cadres ne sont donc jamais dépilés.
- **Paramètres** : `lset($m, $base + $j - 1, $args[$j])` par argument (1571-1574) = O(|m|) par paramètre. `call_fn_direct` (`moteur_complet.rose:7925-7938`) fait déjà mieux : une seule passe `joindre`, O(ns+pn).
- **Retour** : `pack_ret` (1479-1485) recopie tout `$m` derrière la valeur de retour = O(|m|) par retour.
- **Mutation d'une liste interprétée** : après `joindre`/`inserer` sur une variable, le patch d'alias (1547-1553) scanne tout `$m` et fait un `lset` par slot égal à l'ancienne valeur = O(|m| × nombre d'alias).

Conséquence : `|m| ≈ G + Σ cadres jamais dépilés`. À l'appel n° d, une écriture copie ≈ d × ns mots. Sur C appels, le total est en O(C²) mots.

### 1.2 Les valeurs interprétées sont sérialisées

- Une valeur est une `chaine` étiquetée (`i:`, `s:`, `l:...`, `t:...`, cf. §2.1). `vpay` (30) = `sous_chaine($v, 2, longueur($v))` : copie O(len) à chaque déballage.
- `lst_append` (381-385) reconstruit toute la liste sérialisée à chaque ajout : O(len).
- `lst_get` (386-401) et `tab_get` (405-423) repartent du début et scannent : O(k) / O(paires).
- `tab_set` (442-464) reconstruit toute la table à chaque écriture : O(len).
- Sous G5, `longueur(s)` est O(octets), `s[i]` et `sous_chaine` sont O(i) (scan UTF-8 depuis le début, `emetteur_elf.rose:2972-3014, 3062-3151, 3164-3286`).

### 1.3 L'allocateur ne libère jamais

- ABI G5 : listes et chaînes sont allouées par un bump `g5_alloc_inline` (`emetteur_elf.rose:985`), sans libération (`G5_ABI_VALEURS.md` §5 ; `G5_MEMOIRE.md` §1).
- `gc_rose.rose` existe (arène en table + file libre + checkpoints) mais **n'est appelé nulle part** hors de ses propres définitions (constat `PERF_PLAN` §7.1). Il ne pourrait de toute façon pas rendre les allocations faites par l'ABI elle-même (chaque `joindre`, chaque concaténation, chaque `sous_chaine`).

### 1.4 Mesures existantes (reprises telles quelles, non refaites)

| Mesure | Valeur | Source |
|---|---|---|
| Boucle simple 1 000 itérations, garde 1 Go | tuée (OOM) en 0,71 s | PERF_PLAN §10 |
| 20 000 `joindre` + 5 000 `inserer` | timeout 120 s, **12,96 Go** | PERF_PLAN §10 |
| Ajout de liste n = 500, garde 1 Go | tuée (OOM) | PERF_PLAN §11 |
| 500 `inserer` dans une table, garde 1 Go | tuée (OOM) en 7,23 s, 1 049 132 Kio | PERF_PLAN §12 |
| 2 000 `inserer` | tuée (OOM) en 7,21 s, 1 048 492 Kio | PERF_PLAN §12 |
| `fib_iter` (1 M itérations) | 3,30 s, RSS 5,3 Gio | PERF_PLAN §3.5 |
| Troncature des cadres (L9) | **aucun gain**, retirée (fix16) | PERF_PLAN §11 |
| Build complet C0 | 38 min 13 s, pic 3,94 Go | PERF_PLAN §0 |

Modèle explicatif (et non ventilation mesurée) : avec |m| ≈ 10 000 slots après quelques milliers d'appels et ~10 écritures par itération, 1 000 itérations allouent ≈ 10 000 × 10 000 × 8 o ≈ 800 Mo. **[ESTIMATION]** cohérente avec l'OOM à 1 Go, mais ce n'est pas une décomposition mesurée.

### 1.5 Nouvelles mini-mesures du jour (faisabilité du langage)

Exécutées avec le C0 **déjà présent** (`/home/clausake/.local/share/opencode/rose-release-0198-build/C0-0198-rir-to-elf.elf`) et le moteur Rust oracle (`/home/clausake/Stefan/ROSE/rose/target/release/rose`), sur des programmes de 3 à 8 lignes (`/tmp/opencode/tn/`, fichiers éphémères).

| Programme | Moteur Rust oracle | C0 → ELF G5 |
|---|---|---|
| `$a = [["x"]]` puis affichage | **refusé** : `Rose : erreur — [Ligne 1, Colonne 0] Listes de listes non supportées pour l'instant` | ELF émis (rc=0), **SIGILL** à l'exécution (`Illegal instruction`, rc=132) |
| `joindre($a, $inner)` (liste dans liste) | refusé : `joindre: élément liste<chaine> ne correspond pas à la liste chaine` | SIGILL |
| `$t = table(); inserer($t, 1, $c); $d = $t[1]` | `index hors des limites de la liste` | affiche `0` au lieu du contenu |
| `fn h($x: liste<chaine>) -> chaine { retour $x[1] }` (liste en paramètre) | OK | OK (`y`) |
| `fn f() -> liste<chaine> { ... }` (liste en retour) | OK | OK (`y`) |
| `$g` global mutée par `joindre` dans une fonction | OK | OK (`9` lu après deux ajouts) |
| prototype `pf_lire`/`pf_ecrire` du §3.2 (trie persistant sur arènes globales) | `i:31 i:32 i:170 v:` | **identique** `i:31 i:32 i:170 v:` |

**Conclusion [MESURÉE]** : les listes en paramètre/retour fonctionnent ; **les listes imbriquées ne sont pas supportées par le langage**, et C0 émet du code qui plante au lieu de le refuser. Toute architecture à « cellules mutables dans une liste » est donc hors du périmètre « sans changer C0 » (et même « sans changer le langage »).

**Constat externe (non reproduit ici)** : le prototype `jardins/tests/proto_cadre_tampon.rose` (autre agent, 08/12/2026, `fix18.elf`) mesure le type natif `tampon` : écriture `tampon_pose` en place, mais `tampon_case` rend une valeur inutilisable (`type() = vide`, `==` vrai contre 65 ET 66), tampon de taille fixe, écriture hors bornes silencieuse. Ce fichier n'appartient pas à cette mission et n'a été ni modifié ni repris ; ses chiffres sont cités comme constat daté à re-mesurer.

---

## 2. Modèle de valeurs actuel

Il y a **deux modèles parallèles** dans le dépôt : celui de l'interpréteur auto-hébergé (chaînes étiquetées, celui qui tourne) et celui du module J6 `moteur_valeurs.rose` (listes plates d'entiers).

### 2.1 L'interpréteur RIR auto-hébergé : valeurs = chaînes étiquetées

En-tête `interpreteur_rir.rose:10-13` ; `vtag` = premier caractère (29), `vpay` = reste de la chaîne (30, copie O(len) sous G5).

| Tag | Forme | Exemple | Lignes |
|---|---|---|---|
| `i:` | entier décimal normalisé | `i:-42` | `vi` 31-35 |
| `r:` | rationnel `num/den` | `r:3/2` | `rat_make` 269-282 |
| `f:` | flottant exact `num/den` | `f:15/10` | `vf` 647-707 |
| `s:` | texte | `s:abc` | `vs` 36 |
| `b:` | booléen `0|1` | `b:1` | `vb` 37 |
| `l:` | liste : `l:<n>|<len>:<v>|…` | `l:2|1:a|3:i:5|` | `lst_*` 362-401 |
| `t:` | table : `t:<n>|<len>:<k>|<len>:<v>|…` | `t:1|1:a|3:i:5|` | `tab_*` 402-464 |
| `v:` | vide | `v:` | `vv` 38 |
| `n:` | référence de fonction | `n:carre` | 979 |
| `g:` | grand flottant scientifique | `g:1.234e+12` | `big_sci` 940-967 |

**Listes** (`interpreteur_rir.rose`) :
- encodage : `item_enc($v) = chaine(longueur($v)) + ":" + $v + "|"` (361) ; vide : `l:0|` (362) ;
- découpe : `body_off` (363-370) lit les chiffres du compte, `lst_len` (371-375), `lst_body` (376-380) ;
- ajout : `lst_append` (381-385) = `"l:" + compte+1 + "|" + corps + item_enc(v)` : **recopie complète** ;
- lecture : `lst_get` (386-401) scanne depuis le début jusqu'à l'index : O(k).

**Tables** : même cadre `t:` ; `tab_get` (405-423) et `tab_has` (424-441) scannent les paires ; `tab_set` (442-464) réécrit toute la table.

**Chaînes** : `s:<texte>`, où `<texte>` est une `chaine` Rose native. Sous G5, un descripteur `[tag=1][len octets][UTF-8]` : `longueur` est O(octets), l'index et `sous_chaine` sont O(i) (scan depuis le début).

**Cadre / mémoire** (`$m` : `liste<chaine>`) :
- disposition : index 0 = sentinelle (écrasée par la valeur de retour dans `pack_ret`), index 1..G = globaux, puis un segment par appel actif de `$fn_nslots` entrées ;
- adressage : `$base + $ix`, avec `$base = longueur($m)` à l'entrée (1565) ;
- règles de résolution (à préserver à l'identique) : `read_slot`/`write_slot` donnent la priorité au global (928-929, 934-935) ; `read_var` donne la priorité au global dans `$principal` (901-904) mais **au local d'abord** dans les autres fonctions (905-910) ; `write_var` (914-924) idem ;
- entrée/sortie : `call_fn` 1562-1576, `pack_ret` 1479-1485, `unpack_mem` 1486-1491 (mort dans ce module), `exec_fn` 1492-1560.

### 2.2 Le module J6 `moteur_valeurs.rose`

Une valeur = une `liste<entier>` plate, index 0 = tag (17-27) :

| Tag | Type | Forme (index 0 = tag) | Lignes |
|---|---|---|---|
| 0 | VIDE | `[0]` | 56-59 |
| 1 | ENTIER | `[1, n]` | 61-64 |
| 2 | BOOLÉEN | `[2, 0|1]` | 66-71 |
| 3 | CHAÎNE | `[3, c0, c1, …]` codes de caractères | 76-85 |
| 4 | LISTE | `[4, e0, e1, …]` | 87-90 |
| 5 | TABLE | `[5, c1, v1, c2, v2, …]` clés = 1 caractère ASCII | 92-95 |
| 6 | BIGZ | `[6, signe, cnt, d0..]` chiffres décimaux | 97-107 |
| 7 | ERREUR | `[7, code]` | 109-112 |
| 8 | FLOTTANT | `[8, signe, exp, cnt, d0..]` | 244, 289-294 |
| 9 | RATIONNEL | `[9, ns, ncnt, nd.., ds, dcnt, dd..]` | 245, 485-503 |
| 10 | COMPLEXE | `[10, rlen, re.., ilen, im..]` | 246, 615-625 |
| 11 | IRRATIONNEL | `[11, signe, cnt, chiffres..]` | 247, 688-696 |
| 12 | TABLE_AV | `[12, cnt, (klen,k.., vlen,v..)*]` | 248, 715-757 |
| 13 | CHAÎNE_REP | `[13, n, (len,codes..)*]` rope | 249, 820-836 |
| 14 | LISTE_AV | `[14, n, (len,valeur..)*]` | 250, 871-902 |

Les accès se font par index de liste O(1) (`v_longueur` 139-145, `v_liste_idx` 157-159, `v_tab_cle`/`v_tab_val` 166-167), mais **toute écriture reconstruit** : il n'y a ni affectation par index ni suppression ; `tv_tabav_inserer` (759-778) reconstruit la table complète. Les variantes `_AV` encodent les sous-valeurs à plat avec des préfixes de longueur, donc chaque extraction est une copie (`tv_copier` 255-260).

Ce module n'est **pas** le modèle utilisé par `interpreteur_rir.rose` (qui est en chaînes étiquetées) : c'est une implémentation J6 parallèle, présente dans le composite.

### 2.3 Modules compagnons

- `gc_rose.rose` : état = une table (arène, pointeur libre, file de réutilisation, compteurs, checkpoints). `gc_allouer` (134-156), `gc_liberer` (160-167), `gc_save`/`gc_restore` (170-207). Toute écriture passe par `gc_set` = `supprimer` + `inserer` (124-128), car sous G5 `inserer` sur une clé existante crée un doublon et la lecture rend l'ancienne valeur (119-123). **Jamais branché** dans l'interpréteur.
- `tables_rose.rose` : table à hachage **persistante** de 64 niveaux, copie de chemin dans quatre listes plates (`$nd`, `$cl`, `$vl`, `$fl`, 36-49). `t_ins_rec` (307-326) reconstruit un nœud par niveau ; `t_idx_rec` (348-359). C'est la preuve que l'architecture (b) est exprimable, mais 64 niveaux + hachage coûtent bien plus qu'un trie 16-aire sur un index de slot.
- `chaine_rose.rose` : rope AVL immuable en arène append-only (modèle 10-47). `cr_join` (203-219) est O(log n) amorti. Branché uniquement dans `tok_line` (commentaire `interpreteur_rir.rose:730-736`) ; le reste de l'interpréteur utilise le repli natif.

### 2.4 Tableau de complexité (état actuel)

| Opération | Coût | Source |
|---|---|---|
| `read_slot` / `read_var` | O(1) | 926-931, 893-912 |
| `write_slot` / `write_var` | **O(\|m\|)** temps et allocation | 932-937, 913-925, 54-62 |
| entrée `call_fn` | O(ns + pn·\|m\|) | 1562-1576 |
| retour `pack_ret` | O(\|m\|) | 1479-1485 |
| littéral de liste `(lst …)` | O(n²) (n ajouts × copie) | 1349-1363, 381-385 |
| `lst_get` | O(k) | 386-401 |
| `tab_set` | O(paires) | 442-464 |
| `joindre` sur liste hôte | O(1) amorti, en place | `emetteur_elf.rose:3288-3341` |
| index de liste hôte | O(1) | `emetteur_elf.rose:3242-3254` |
| `t[k]` table hôte | O(entrées) | `emetteur_elf.rose:3255-3284` |
| `inserer` table hôte | O(1) amorti | `emetteur_elf.rose:3347-3394` |
| `supprimer` table hôte | O(entrées) | `emetteur_elf.rose:3396-3441` |
| `s[i]`, `sous_chaine`, `longueur(s)` | O(i), O(i), O(n) | `emetteur_elf.rose:2972-3014, 3062-3151, 3164-3286` |

---

## 3. Trois architectures cibles

### 3.0 Contraintes communes (ce que le langage et l'ABI permettent)

1. **Pas d'affectation par index** : `$l[$i] = $v` est refusé (« on ne peut pas y affecter par index », `moteur_complet.rose:7900-7903`).
2. **Pas de listes de listes** : refusées par l'oracle, SIGILL sous C0 [MESURÉ §1.5].
3. **Mutation uniquement par** `joindre` (liste), `inserer`/`supprimer` (table), et ces mutations sont visibles par tous les alias du descripteur (`emetteur_elf.rose:3288-3291`).
4. **Une affectation de globale dans une fonction crée une locale** (`interpreteur_rir.rose:5-8`) ; seule la mutation (`joindre`) traverse.
5. **ABI G5** : `joindre` = O(1) amorti en place ; index de liste = O(1) ; table = scan linéaire, insertion en place, suppression avec décalage ; chaîne = O(i) à l'index ; allocateur bump sans libération.
6. **Le type `tampon` existe dans le langage** (`tampon(n)`, `tampon_case`, `tampon_pose`, `compilateur.rose:1653-1656, 5199-5210`) : c'est le seul tampon d'octets mutable à écriture en place. Mais `emetteur_elf.rose` ne l'émet pas (aucune occurrence de `tampon_case`/`tampon_pose`), et le prototype concurrent `jardins/tests/proto_cadre_tampon.rose` (08/12/2026, `fix18.elf`) mesure que `tampon_case` rend une valeur inutilisable. À utiliser exigerait donc de changer l'émetteur C0.

Conséquence : une écriture aléatoire O(1) ne peut se faire que par **ajout + indirection** (journal), **copie de chemin persistante** (trie), ou un **tampon natif** dont l'émetteur G5 implémente la lecture. Aujourd'hui, seul le journal et le trie sont utilisables sans changer C0.

### 3.1 Architecture (a) : tampon mutable + table d'offsets

#### a1. Cellules mutables (BLOQUÉE par le langage [MESURÉ])

L'idée : un cadre = une liste de cellules, une cellule = une liste d'historique à un élément, écrire = `joindre` la valeur à la cellule (O(1) amorti), lire = dernier élément (O(1)).

```rose
# $m : liste<liste<chaine>>  (bloqué : listes de listes non supportées)
fn cl_neuve($v: chaine) -> liste<chaine> { $c = [$v]; retour $c }
fn cl_lire($c: liste<chaine>) -> chaine { retour $c[longueur($c) - 1] }
fn cl_ecrire($c: liste<chaine>, $v: chaine) -> entier { joindre($c, $v); retour 0 }
fn rs($m: liste<liste<chaine>>, $ix: entier) -> chaine { retour cl_lire($m[$ix]) }
fn ws($m: liste<liste<chaine>>, $ix: entier, $v: chaine) -> entier { cl_ecrire($m[$ix], $v); retour 0 }
```

- Complexité : lecture O(1), écriture O(1) amortie, entrée d'appel O(ns).
- Pourquoi c'est bloqué : `[["x"]]` et `joindre(liste, liste)` sont refusés par l'oracle (§1.5) ; C0 émet un ELF qui plante. Il faudrait modifier le vérificateur et l'émetteur C0, donc le binaire.
- Risque d'aliasing : faible sur les valeurs (les valeurs restent des chaînes immuables) ; le seul objet partagé est la cellule, jamais rendue.

#### a2. Tampon d'octets natif + décalage fixe (écriture possible, LECTURE CASSÉE sous G5)

Rose a un type `tampon` de première classe : `tampon(n)` alloue n octets, `tampon_case(t, i)` lit un octet, `tampon_pose(t, i, v)` écrit en place (`compilateur.rose:1653-1656, 5199-5210`). C'est exactement le « tampon d'octets mutable » demandé, et l'écriture est O(1) sans allocation :

```rose
# un tampon de ns * 8 octets : par slot, 1 octet de longueur + 7 octets de valeur
fn tampon_ecrire($t: tampon, $slot: entier, $v: chaine) -> entier {
  $base = $slot * 8
  $lg = longueur($v)
  si ($lg > 7) { $lg = 7 }
  tampon_pose($t, $base, $lg)
  $j = 0
  tant_que ($j < $lg) {
    tampon_pose($t, $base + 1 + $j, ordre(sous_chaine($v, $j, $j + 1)))
    $j = $j + 1
  }
  retour 0
}

fn tampon_lire($t: tampon, $slot: entier) -> chaine {
  $base = $slot * 8
  $lg = tampon_case($t, $base)
  $s = ""
  $j = 0
  tant_que ($j < $lg) {
    $s = $s + caractere(tampon_case($t, $base + 1 + $j))
    $j = $j + 1
  }
  retour $s
}
```

- La table d'offsets est inutile si chaque slot a une taille fixe : décalage = `slot × pas`. Avec un tampon de taille fixe par cadre (ou un tampon global découpé par profondeur), la mémoire du cadre est **bornée et réutilisable** : c'est la seule variante sans fuite.
- Statut mesuré : `tampon_pose` écrit bien en place, mais `tampon_case` rend une valeur inutilisable (`type() = vide`, `==` vrai contre 65 ET 66, `+0` donne 0/1), donc on ne peut pas relire ce qu'on a écrit ; le tampon est de taille FIXE (pas de redimensionnement ni de concaténation) et `tampon_pose` hors bornes est silencieusement accepté. Ces constats viennent du prototype concurrent `jardins/tests/proto_cadre_tampon.rose` (08/12/2026, `fix18.elf`), non reproduits ici. Ils sont cohérents avec le fait que `emetteur_elf.rose` n'implémente pas ces primitives.
- Complexité (si la lecture était réparée) : lecture O(1), écriture O(1), mémoire O(ns × pas) bornée.
- Risques : valeurs tronquées à 7 octets, aucun contrôle de bornes, taille fixe à dimensionner, lecture cassée.
- Appelants à changer : `read_slot`/`write_slot` (926-937), `call_fn`/`exec_fn` (le tampon se passe comme `$m` aujourd'hui), et les appelants de `$m[...]`.
- Verdict : la meilleure cible à long terme (mémoire bornée), mais elle exige une correction de l'émetteur G5 → hors périmètre sans changer C0.

#### a3. Journal plat + compaction (FAISABLE)

Deux listes plates globales : `$jsl` (slot absolu) et `$jvl` (valeur), plus `$bases`, pile des débuts de cadre. Écrire = ajouter une paire (O(1)). Lire = remonter le journal depuis la fin jusqu'à la base du cadre (O(K), K = taille du journal depuis la dernière compaction).

```rose
$jsl = [0]
$jvl = ["v:"]
$bases = [1]

fn j_base() -> entier { retour $bases[longueur($bases) - 1] }

fn j_ecrire($slot: entier, $v: chaine) -> entier {
  joindre($jsl, $slot)
  joindre($jvl, $v)
  retour 0
}

fn j_lire($slot: entier) -> chaine {
  $k = longueur($jsl) - 1
  $b = j_base()
  tant_que ($k >= $b) {
    si ($jsl[$k] == $slot) { retour $jvl[$k] }
    $k = $k - 1
  }
  retour "v:"
}
```

Compaction : quand `longueur($jsl) - j_base() > K` (K = 64 par exemple), on réécrit chaque slot vivant du cadre dans un nouveau segment, puis on empile la nouvelle base. Coût O(ns × K) par compaction, amorti sur K écritures → O(ns) par écriture en pire cas amorti, O(1) si ns est constant. Lecture bornée à K.

- Complexité : écriture O(1) ; lecture O(K) ; appel O(pn) + O(1) ; retour O(1).
- Mémoire : 2 mots par écriture, plus la compaction.
- Risques : la base doit être lue **avant** de pousser la nouvelle (sinon on lit un segment vide) ; les entrées du callee restent au-dessus de la base de l'appelant (les lectures de l'appelant les traversent → K grandit à chaque appel, la compaction par cadre le borne) ; une écriture de globale par le callee reste visible après retour (changement sémantique par rapport à l'interpréteur actuel, mais conforme à l'oracle Rust).
- Appelants à changer : `read_slot`/`write_slot`/`read_var`/`write_var` (926-937, 893-925), `pack_ret` (1479-1485), `call_fn` (1562-1576), `exec_fn` (1492-1560), et toutes les références `$m[...]` (61 occurrences).
- Verdict : possible, mais lecture non O(1) et complexité de compaction.

#### a4. Table d'offsets (REJETÉE par la mesure)

Un tampon plat + `$off: table` (slot → index) : écrire exige `supprimer($off, slot)` puis `inserer(...)` (pas d'écrasement de clé sous G5, `gc_rose.rose:119-123`), soit O(entrées) par écriture, et `$off[slot]` est un scan linéaire. `PERF_PLAN` §12 l'a mesuré : 500 `inserer` = OOM à 1 Go en 7,23 s ; 2 000 = OOM aussi. Rejetée.

### 3.2 Architecture (b) : table persistante avec partage structurel

Principe : un cadre = une **racine entière** d'un trie persistant 16-aire dans deux arènes plates (`$nd` : nœuds d'entiers, `$vl` : valeurs). Écrire = copier le chemin (un seau + une racine), en ajoutant les nouveaux nœuds en fin d'arène. Lire = descendre la racine. Aucune mutation d'un nœud déjà publié : les anciennes racines restent valides.

```rose
# ── Arènes persistantes (globales, mutées par joindre uniquement) ────────────
# $nd : nœuds d'entiers (racine = 16 indices de seaux ; seau = 16 indices de valeurs)
# $vl : valeurs ; index 0 = "v:" (valeur par défaut d'un slot absent)
$nd = [0]
$vl = ["v:"]

fn pf_lire($r: entier, $s: entier) -> chaine {
  si ($r == 0) { retour "v:" }
  $seau = $nd[$r + ($s div 16)]
  si ($seau == 0) { retour "v:" }
  $vid = $nd[$seau + ($s % 16)]
  si ($vid == 0) { retour "v:" }
  retour $vl[$vid]
}

fn pf_ecrire($r: entier, $s: entier, $v: chaine) -> entier {
  joindre($vl, $v)
  $vid = longueur($vl) - 1
  $bi = $s div 16
  $bo = $s % 16
  $os = 0
  si ($r != 0) { $os = $nd[$r + $bi] }
  # 1) seau neuf = copie de l'ancien seau, case $bo remplacée
  $nseau = longueur($nd)
  $k = 0
  tant_que ($k < 16) {
    $x = 0
    si ($os != 0) { $x = $nd[$os + $k] }
    si ($k == $bo) { $x = $vid }
    joindre($nd, $x)
    $k = $k + 1
  }
  # 2) racine neuve = copie de l'ancienne racine, seau $bi remplacé
  $nrac = longueur($nd)
  $k = 0
  tant_que ($k < 16) {
    $x = 0
    si ($r != 0) { $x = $nd[$r + $k] }
    si ($k == $bi) { $x = $nseau }
    joindre($nd, $x)
    $k = $k + 1
  }
  retour $nrac
}
```

Cadre et globaux : le cadre courant est un entier `$r` (paramètre) ; les globaux vivent dans une **pile de racines** `$grac` (une globale ; la dernière entrée est la racine courante), mise à jour par `joindre` (O(1)) :

```rose
$grac = [0]

fn g_lire($g: entier) -> chaine { retour pf_lire($grac[longueur($grac) - 1], $g) }
fn g_ecrire($g: entier, $v: chaine) -> entier {
  joindre($grac, pf_ecrire($grac[longueur($grac) - 1], $g, $v))
  retour 0
}

fn read_slot($r: entier, $fi: entier, $ix: entier) -> chaine {
  $nm = $slot_nom[$fn_soff[$fi] + $ix]
  $g = glob_idx($nm)
  si ($g > 0) { retour g_lire($g) }
  retour pf_lire($r, $ix)
}

fn write_slot($r: entier, $fi: entier, $ix: entier, $v: chaine) -> entier {
  $nm = $slot_nom[$fn_soff[$fi] + $ix]
  $g = glob_idx($nm)
  si ($g > 0) { g_ecrire($g, $v); retour $r }
  retour pf_ecrire($r, $ix, $v)
}

fn call_fn($name: chaine, $args: liste<chaine>) -> chaine {
  $fi = find_fn($name)
  si ($fi < 1) { retour "v:" }
  $r = 0
  $pn = $fn_pn[$fi]
  $j = 1
  tant_que ($j <= $pn et $j < longueur($args)) {
    $r = write_slot($r, $fi, $j - 1, $args[$j])
    $j = $j + 1
  }
  retour exec_fn($r, $fi)
}
```

- `exec_fn($r, $fi)` rend directement la valeur de retour (`chaine`) ; `pack_ret`/`unpack_mem` disparaissent.
- `eval_expr` reçoit `$r` en lecture seule (aucune écriture de slot dans l'évaluation, hors appels qui ont leur propre cadre).
- `read_var`/`write_var` : locaux via `$r`, globaux via `$grac` (893-925).
- Le patch d'alias (1547-1553) lit/écrit par `pf_lire`/`pf_ecrire` sur les slots du cadre courant + les globaux ; pour une parité stricte avec l'actuel (qui scanne tout `$m`), il faut garder une pile des racines de cadres vivants et la scanner (O(profondeur × ns + G) par mutation de liste, au lieu de O(|m|)).
- Taille de nœud : la profondeur D doit couvrir `ns_max` slots (D = 2 → 256, D = 3 → 4 096, D = 4 → 65 536). Le coût par écriture est 16·D ajouts d'entiers + 1 valeur.
- **[MESURÉ]** Le prototype `pf_lire`/`pf_ecrire` ci-dessus (arènes globales, racine entière) a été compilé par le C0 existant et exécuté : `i:31 i:32 i:170 v:` sous C0/G5, identique à l'oracle Rust, y compris la persistance (l'ancienne racine lit encore `i:31` après une écriture sur une nouvelle racine). C'est la preuve que l'architecture (b) ne demande aucun changement de binaire.
- Complexité : lecture O(D) index O(1) ; écriture O(16·D) ajouts amortis ; appel O(pn·16·D) ; retour O(1) ; mémoire par écriture 16·D+1 mots.
- Risques d'aliasing : **nul par construction** (persistant : une ancienne racine ne voit jamais les écritures d'une nouvelle). Le seul objet partagé est l'arène, append-only. Les valeurs sont des chaînes immuables. Attention : les écritures de globales faites par le callee deviennent visibles immédiatement (`$grac` global) ; c'est la sémantique de l'oracle Rust, pas exactement celle de l'interpréteur actuel (qui perd ces écritures quand la mémoire rendue est jetée) → à valider par le harnais oracle.
- Appelants à changer : `read_slot`/`write_slot`/`read_var`/`write_var` (926-937, 893-925), `pack_ret`/`unpack_mem` (1479-1491), `call_fn` (1562-1576), `exec_fn` (1492-1560), `eval_expr` (signature 1213 et 61 références à `$m`), `$mem0` (1586-1588) et le point d'entrée (1590).
- Verdict : **la seule architecture qui donne lecture O(1) et écriture O(1) avec le C0 actuel**. Recommandée.

Variante b2 (arbre AVL de slots, comme `chaine_rose.rose`) : O(log ns) nœuds de 4 entiers par écriture, lecture O(log ns). Moins bonne que b1 sur les petites ns, utile seulement si D devient grand. Variante b3 (table à hachage 64 niveaux de `tables_rose.rose`) : inutilement coûteuse pour un index de slot entier.

### 3.3 Architecture (c) : pile globale mutée par `joindre` + pointeurs de profondeur

#### c1. Pile plate + journal (FAISABLE, lecture O(K))

```rose
$pile_sl = [0]      # slot écrit
$pile_vl = ["v:"]   # valeur
$prof = [1]         # pile des bases ; la dernière = base courante

fn p_base() -> entier { retour $prof[longueur($prof) - 1] }

fn p_entrer($pn: entier, $args: liste<chaine>) -> entier {
  joindre($prof, longueur($pile_sl))     # nouvelle base AVANT d'écrire
  $j = 1
  tant_que ($j <= $pn et $j < longueur($args)) { p_ecrire($j - 1, $args[$j]); $j = $j + 1 }
  retour 0
}

fn p_sortir() -> entier {
  $n = longueur($prof)
  si ($n >= 2) { joindre($prof, $prof[$n - 2]) }
  retour 0
}

fn p_ecrire($slot: entier, $v: chaine) -> entier {
  joindre($pile_sl, $slot)
  joindre($pile_vl, $v)
  retour 0
}

fn p_lire($slot: entier) -> chaine {
  $k = longueur($pile_sl) - 1
  $b = p_base()
  tant_que ($k >= $b) {
    si ($pile_sl[$k] == $slot) { retour $pile_vl[$k] }
    $k = $k - 1
  }
  retour "v:"
}
```

- Complexité : écriture O(1) ; lecture O(K) (journal depuis la base) ; appel O(pn) ; retour O(1).
- Risque principal : **état global**. Toute sortie de fonction doit passer par `p_sortir` (y compris les retours anticipés de `exec_fn`) ; un `quitter` au milieu laisse la pile sale ; les entrées du callee restent au-dessus de la base de l'appelant ; les écritures de globales sont immédiatement visibles.
- Sans changement de C0, la lecture O(1) exigerait c2 (cellules) = BLOQUÉE par les listes de listes.

#### c2. Cellules (BLOQUÉE)

`$pile[i]` = cellule = liste d'historique. Même code que a1, avec une base globale. Bloqué par §1.5. Appelants à changer : tous ceux de (a3) plus la suppression du paramètre `$m` (61 références).

- Verdict : la partie « pointeurs de profondeur » est faisable et utile (c'est le mécanisme de pile de cadres), mais l'objectif « lecture O(1) » retombe sur (a3).

### 3.4 Comparaison

| Critère | (a3) journal + compaction | (b1) trie persistant 16-aire | (c1) pile globale + journal |
|---|---|---|---|
| Lecture d'un slot | O(K), K borné (64) | **O(D)** (2-3 index) | O(K) |
| Écriture d'un slot | O(1) amorti | O(16·D) amorti | O(1) |
| Entrée d'appel | O(pn) | O(pn·16·D) | O(pn) |
| Retour d'appel | O(1) | O(1) | O(1) |
| Mémoire par écriture | 2 mots | 16·D+1 mots | 2 mots |
| Croissance du cadre par appel | aucune | aucune | aucune |
| Aliasing | faible | **nul** | élevé (global) |
| Changement d'appelants | moyen | moyen | élevé |
| Faisable sans C0 | oui | **oui** | oui (variante plate) |
| Recommandation | repli | **premier choix** | non recommandé |

Recommandation : **(b1)**, parce qu'elle est la seule à donner lecture O(1) et écriture O(1) sans exiger une capacité que le C0 actuel n'implémente pas, et parce que son coût par écriture est une constante qui ne dépend ni de la taille du cadre ni de l'historique d'appels. (a3) est le repli si l'on veut éviter de changer la signature de toute la chaîne d'exécution ; (a2) serait le meilleur choix si l'émetteur G5 implémentait un jour la lecture d'un `tampon`.

---

## 4. Plan d'implémentation

Chaque étape est validée **sémantiquement sur l'oracle** avant tout build C0. Protocole oracle (aucun build) :

```bash
# pour chaque programme de test
rose rir prog.rose > prog.rir          # RIR identique avant/après : on ne touche pas le front-end
rose prog.rose > attendu.txt            # oracle Rust
rose moteur.rose prog.rir > obtenu.txt  # l'interpréteur modifié, exécuté par le moteur Rust
cmp attendu.txt obtenu.txt
```

`moteur.rose` se régénère par `scripts/build_moteur_sans_rust.sh` (composite des modules + point d'entrée) ; le lancer sous le moteur Rust ne demande aucun build C0. Pour les tests G5, le composite se lance sous `opt.elf` (ELF G5 existant).

**E0. Harnais oracle (aucun fichier de code modifié).**
- Constituer un corpus : `tests_selfhost/*.rose`, `jardins/*.rose`, plus les dumps RIR produits par `rose rir`.
- Enregistrer les sorties de référence et les md5 des RIR produits (identiques avant/après puisque le front-end n'est pas touché).
- Preuve : aucun fichier du dépôt modifié.

**E1. Trie persistant isolé (nouveau bloc, non câblé).**
- Ajouter `$nd`, `$vl`, `pf_lire`, `pf_ecrire` après `iset` (`interpreteur_rir.rose:71`), plus un modèle de référence en liste plate et un test aléatoire d'équivalence (N écritures puis relecture de chaque slot).
- Oracle : test pur exécutable sous `rose` et sous `opt.elf` ; comparer trie vs liste plate.
- Gain : aucun encore ; valide la correction (partage structurel, index 0, absence de slot).

**E2. Cadre local (le plus gros gain).**
- `read_slot`/`write_slot` (926-937) prennent une racine entière `$r` et n'ont plus `$base` ; leurs appelants 1218 et 1507.
- `exec_fn` (1492-1560) garde `$r` local, `$r = write_slot($r, ...)` (1507) ; `call_fn` (1562-1576) crée `$r = 0`, écrit les paramètres, appelle `exec_fn`.
- `pack_ret` (1479-1485) garde la valeur en index 1 et recopie `$m` (globaux) : O(G), borné.
- Oracle : `cmp` sur le corpus.
- Gain [ESTIMATION] : supprime le facteur |m| de chaque affectation. Avec 10 000 écritures et F = 10 000, le terme passe de ~800 Mo à ~2,6 Mo pour la partie cadre (facteur ~300) ; les autres termes (valeurs, temporaires) restent.

**E3. Globaux.**
- `read_var`/`write_var` (893-925) : locaux via `$r`, globaux via `$grac` ; `$mem0` (1586-1588) devient `[0, 0]` ; point d'entrée 1590.
- Oracle : programmes qui lisent/écrivent des globaux (le corpus en contient ; le patch d'alias et `read_var` local-d'abord sont les cas sensibles, cf. CORR6).
- Gain : entrée d'appel O(1) pour les globaux (plus de liste G+1 à copier), et écriture de globale O(32) au lieu de O(G).

**E4. Patch d'alias.**
- 1547-1553 : comparer `pf_lire` au lieu de `$m[$z]`, écrire `pf_ecrire` au lieu de `lset`, et scanner les racines vivantes + globaux (pas seulement le cadre courant, pour la parité).
- Oracle : tests de mutation de liste (`tests_interpreteur_rir.rose`).
- Gain : O(|m| × alias) → O((profondeur × ns + G) × alias).

**E5. Nettoyage.**
- Supprimer `unpack_mem` (1486-1491, mort), `iset` (63-71, mort dans ce module), le paramètre `$base` et les derniers `lset` de la chaîne d'exécution.
- Oracle : `cmp` + la batterie `tests_interpreteur_rir.rose`.

**E6. Mesure A/B (un seul build C0, à la fin).**
- Trois bancs avec garde 1 Go (`systemd-run --user --scope -p MemoryMax=1G`) : boucle 1 000 itérations, 500 `joindre`, 500 `inserer`.
- Attendu [ESTIMATION, à mesurer] : la boucle passe de l'OOM à quelques dizaines de Mo ; les listes/tables restent dominées par la sérialisation des valeurs (§1.2), donc le gain y est plus faible.

**E7. Chantier compagnon (hors périmètre de cette refonte).**
- Représentation des listes/tables interprétées : `lst_append`/`lst_get`/`tab_set` en structure indexée (`PERF_PLAN` L11). C'est le seul moyen de supprimer les copies O(len) des valeurs ; il change le type des valeurs et dépasse largement le cadre.

Ordre de grandeur total [ESTIMATION] : le terme cadre (dominant dans les OOM mesurés) passe de O(|m|) à O(32) par écriture, soit un facteur F/33 sur ce terme ; le total dépend des termes restants, à mesurer en E6.

---

## 5. Risques d'aliasing concrets

1. **Valeur rendue qui référence le cadre** : en (a1)/(c2), ne jamais rendre la cellule elle-même, toujours son dernier élément. Le code actuel rend des `chaine` (immuables), donc partager un slot ne crée pas d'alias modifiable ; partager une *cellule* en créerait un.
2. **Listes/tables interprétées partagées** : la sémantique de mutation est approchée par égalité de valeur (patch 1547-1553). Deux listes distinctes mais égales sont confondues ; une valeur mutée via une variable est propagée aux slots égaux. Toute refonte doit conserver ce patch, sous peine de changer les sorties.
3. **`$old = read_var(...)` avant mutation** (1543) : si les valeurs devenaient des objets mutables hôtes, `$old` aliasserait le même objet et le test d'égalité verrait déjà la mutation → plus aucun alias mis à jour. Aujourd'hui les valeurs sont des chaînes immuables, donc `$old` est stable ; à préserver.
4. **Écritures de globales par un callee** : l'interpréteur actuel les perd quand la mémoire rendue est jetée (`eval_expr:1466-1467`). Une pile globale (c1) ou une pile de racines `$grac` (b1) les rend visibles immédiatement : changement de comportement, conforme à l'oracle Rust mais à valider.
5. **Discipline de profondeur** (c1) : tout retour anticipé de `exec_fn` doit dépiler ; une exception/`quitter` laisse la pile sale ; les bases doivent être capturées avant l'évaluation des arguments (un appel niché dans `$args` déplace la profondeur).
6. **Réutilisation de cellules au même niveau** (c2) : sauter l'initialisation d'un cadre laisse voir les valeurs de l'appel précédent.
7. **`$m[0]` sentinelle** : `pack_ret` écrase l'index 0 avec la valeur de retour (1479-1485). Si le cadre devient indexé depuis 0, il faut réserver la clé 0 ou déplacer la sentinelle.
8. **Listes plates et descripteurs** : `lset` copie des descripteurs (copie de surface). Aujourd'hui toutes les valeurs sont des `chaine` : aucun alias. Si des valeurs hôtes mutables arrivaient, les copies deviendraient des alias.
9. **Clés de table** : une valeur utilisée comme clé puis mutée change de sérialisation. Aucune fermeture en Rose ne capture de valeurs (une fonction est un nom, `n:<nom>`), mais une liste mutable stockée en slot puis mutée en change le contenu.
10. **Racines persistantes et valeurs mortes** : en (b1), une ancienne racine garde vivantes les valeurs qu'elle référençait ; sans GC, l'arène ne les rend jamais. Ce n'est pas un bug d'alias mais un choix de durée de vie.
11. **Deux racines (cadre/globaux)** : une lecture de globale ne doit jamais passer par la racine du cadre, et réciproquement ; confondre les deux espaces de clés donnerait des valeurs fantômes.
12. **`read_var` local-d'abord vs `read_slot` global-d'abord** (901-910 vs 928-929) : deux règles différentes sur le même nom ; toute refonte doit les préserver exactement.

---

## 6. Ce qui exigerait de changer C0

Cas où l'architecture décrite n'est pas réalisable en Rose pur avec le C0 actuel :

1. **Tampon d'octets mutable** (architecture (a) stricte) : le type `tampon` et ses primitives existent dans le langage (`compilateur.rose:1653-1656, 5199-5210`), mais `emetteur_elf.rose` ne les émet pas, et le prototype concurrent mesure que `tampon_case` rend une valeur inutilisable sous G5. Il faudrait implémenter `tampon_case`/`tampon_pose` dans l'émetteur G5. Pour un remplacement de valeur dans une liste, `$l[$i] = $v` reste refusé (`moteur_complet.rose:7900-7903`).
2. **Cadres en cellules** ((a1), (c2)) : les listes de listes ne sont pas supportées par l'oracle (`Listes de listes non supportées pour l'instant` [MESURÉ]) et C0 émet un ELF qui plante en SIGILL [MESURÉ]. Il faudrait changer le vérificateur **et** l'émetteur C0.
3. **Borner la mémoire totale** : l'allocateur bump ne libère jamais (`G5_ABI_VALEURS.md` §5, `G5_MEMOIRE.md` §1). Aucune primitive Rose ne libère une entrée de liste ; `gc_rose.rose` gère des descripteurs dans des tables mais ne peut pas récupérer les allocations de l'ABI, et ses écritures `supprimer`+`inserer` sont O(n) (mesuré : `PERF_PLAN` §12). Un vrai GC exigerait un changement du runtime C0.
4. **Table à hachage dans l'ABI** : la table G5 est un tableau linéaire (`emetteur_elf.rose:3255-3284`) ; utile seulement si l'on voulait la table persistante native comme cadre, ce que (b1) évite précisément.
5. **Retour de liste par une fonction G5** : le commentaire de `tables_rose.rose:27-29` dit qu'une fonction G5 ne sait pas retourner une liste. [MESURÉ aujourd'hui] un retour `-> liste<chaine>` fonctionne (`x2.rose` affiche `y`). Le commentaire est daté ; le design (b) n'en dépend pas (il retourne des entiers et des chaînes).

---

## 7. Annexe : commandes et sorties des mini-mesures

Toutes exécutées le 08/12/2026, dans `/tmp/opencode/tn` (fichiers éphémères), avec :

```
C0    = /home/clausake/.local/share/opencode/rose-release-0198-build/C0-0198-rir-to-elf.elf
oracle= /home/clausake/Stefan/ROSE/rose/target/release/rose
```

| Fichier | Source | Résultat |
|---|---|---|
| `n4.rose` | `$a = [["x"]]` + `>> "ok"` | oracle : `Listes de listes non supportées pour l'instant` ; C0 : ELF, SIGILL |
| `n1.rose` | `$inner=[""], joindre(...,"x"), $a=[""], joindre($a,$inner), >> $a[1][1]` | oracle : `joindre: élément liste<chaine> ne correspond pas à la liste chaine` ; C0 : SIGILL |
| `w2.rose` | `$t=table(); $c=["x"]; inserer($t,1,$c); $d=$t[1]; >> $d[1]` | oracle : `index hors des limites de la liste` ; C0 : affiche `0` |
| `x1.rose` | liste passée en paramètre, `$x[1]` | `y` (oracle et C0) |
| `x2.rose` | fonction retournant `liste<chaine>`, `$b[1]` | `y` (oracle et C0) |
| `x3.rose` | globale `$g` mutée par `joindre` dans une fonction, relue par `$g[longueur($g)-1]` | `9` (oracle et C0) |
| `pf.rose` | prototype du §3.2 : 4 écritures persistantes puis relectures | `i:31 i:32 i:170 v:` (oracle et C0) |

Note : le C0 utilisé ici est celui déjà construit sur la machine ; il n'a pas été reconstruit pour cette mission.

---

## 8. Limites de ce document

- Les gains (§4) sont des **estimations** fondées sur le modèle de coût du §1.1 et les mesures du §1.4 ; ils ne sont pas mesurés.
- La ventilation exacte des ~2 Mo/opération des mesures OOM n'est pas établie ; le modèle cadre+valeurs est cohérent mais non prouvé.
- La faisabilité des architectures a été tranchée par des programmes de quelques lignes sous C0 et l'oracle Rust, pas par une implémentation complète.
- Aucun fichier de code n'a été modifié, aucun build C0 n'a été lancé, rien n'a été commité.

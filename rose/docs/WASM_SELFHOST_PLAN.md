# Plan d'extension du backend WASM auto-hébergé : listes et tables

**Rapport documentaire — constat daté du 07/12/2026.**
Aucun fichier `.rose`, `.js` ou `.wasm` n'a été modifié ; aucun build C0 n'a été
lancé ; rien n'a été commité. Toutes les mesures ci-dessous ont été faites avec
l'ELF publié `docs/telechargements/rose-aarch64-linux` (Rose 0.1.98, auto-hébergé)
ou l'ELF de build
`/home/clausake/.local/share/opencode/rose-release-0198-build/fix10b/opt.elf`,
et Node v26.12.1.

---

## 0. Résumé

1. **Le message « rose: transpile wasm — listes/tables non couvertes » ne vient
   PAS du moteur auto-hébergé.** Il existe dans le transpileur **Rust**
   (`rose/src/transpile.rs`, commit `4538a0d`, ligne 1792). Re-mesuré ici : les
   binaires Rust 0.1.73 et 0.1.93 le rendent (`rc=1`) sur un programme à liste.
   L'ELF auto-hébergé 0.1.98, lui, n'émet aucun refus : il produit un module
   wasm **valide mais faux** (`rose_main() = 0`).
2. Le backend WASM auto-hébergé vit dans `compilateur/ser_wasm.rose` (copie dans
   `compilateur/moteur_complet.rose` et `compilateur/cli_rose.rose`) pour la
   commande `transpile --cible wasm`, et dans `compilateur/emetteur_wasm.rose`
   (émetteur plus complet, utilisé pour `compilateur/noyau_wasm.rose`).
3. **Aucun des deux n'a de représentation mémoire pour les listes ou les tables.**
   Toute expression `lst`/`lstvide`/`idx`/`app table`/`app joindre`/`app inserer`/
   `app cle_existe`/`app longueur`/`app concatener`, ainsi que les chaînes, est
   rendue par `i64.const 0` (ou un `call 0` en `emetteur_wasm`), sans erreur ;
   les affectations `affect_ast` sont simplement ignorées par `sw_module`.
4. Le moteur sait, lui, représenter listes et tables à deux niveaux : chaînes
   sérialisées dans l'interpréteur C0 (`l:<n>|…`, `t:<n>|…`) et descripteurs
   tagués dans le runtime natif G5 (`[tag][len][cap][ptr]`). Ces deux modèles
   sont décrits au §4.
5. **Estimation honnête** : implémenter listes + chaînes + tables dans
   `emetteur_wasm` pour de petits programmes exécutés sous Node est réaliste
   (étapes E0–E5, quelques jours à semaines). Transpiler **le moteur entier**
   en WASM dépasse ce chantier : il manque un GC de tas WASM, le contrôle de
   flot croisé, les entiers arbitraires et les E/S (étapes E6–E9). Détail au §8.

---

## 1. Où le backend WASM est implémenté

| Fichier | Lignes | Rôle |
|---|---|---|
| `compilateur/ser_wasm.rose` | 338 | Sérialiseur RIR → module wasm minimal : **une seule fonction** `rose_main() -> i64`, sous-ensemble i64. C'est le module « propre » de `--cible wasm`. |
| `compilateur/moteur_complet.rose` | 13638–13953 | **Copie** du sérialiseur `sw_*` dans le moteur composé (généré). `sw_expr` 13767, `sw_module` 13853. |
| `compilateur/moteur_complet.rose` | 24378–24437 | Commande officielle `rose wasm` (inspection / source `.rose` → wasm) ; appelle `sw_module` ligne 24426. |
| `compilateur/moteur_complet.rose` | 24446–24494 | Dispatch `rose transpile` ; branche wasm 24485–24491, appel `sw_module($mc_rir)` ligne 24486. |
| `compilateur/cli_rose.rose` | 9754 / 9829 / 10152 | Autre copie historique : `sw_expr` 9754 (variante qui rend une chaîne unique au lieu d'une liste), `sw_module` 9829, `sb_module` (ROSEBC) 10152. |
| `compilateur/emetteur_wasm.rose` | 918 | Émetteur wasm **plus complet** écrit en Rose : plusieurs fonctions, appels directs, sauts avant/arrière, mémoire linéaire, table funcref, sections data, 7 primitives mémoire. `ew_module` 690, `ew_expr` 233, `ew_corps` 468. |
| `compilateur/noyau_wasm.rose` | 869 | Mini-interpréteur Rose écrit en Rose, compilé par `emetteur_wasm.rose`. Il n'utilise **aucune** liste ni table (vérifié : `grep -n "joindre\|liste<\|table<"` → aucune ligne) ; uniquement des entiers et des primitives mémoire. |

Docs de référence : `rose/docs/TRANSPILE_WASM.md` (transpileur Rust),
`rose/docs/BRICS_WASM.md` (couverture Rust des briques),
`rose/docs/WASM_SELFHOST.md` (§4 : bloqueurs du moteur complet),
`rose/docs/WASM_SELF.md` (commande `rose wasm` auto-hébergée),
`rose/docs/G5_ABI_VALEURS.md` (ABI des valeurs du backend natif).

> Remarque : le fichier `wasm_rose.rose` cité dans la consigne **n'existe pas**
> dans ce worktree (recherche `find` sur le dépôt et les worktrees frères).

---

## 2. Couverture actuelle, mesurée

### 2.1 `ser_wasm.rose` (et la copie du composite) : ce qui est émis

- Module : magic/version, **section type unique** `() -> i64`, section fonction,
  export `rose_main`, section code (`ser_wasm.rose:314–332`).
- Locaux : `__result` en local 0, slots 1..n (`sw_module`, 280–284).
- Opérations de `$principal` seulement (248–268) : `afficher(_abstrait)`,
  `retour(_abstrait)`, `affect` (288–312). **Tout le reste est ignoré** :
  `affect_ast`, `expr`, `saut`, `saut_si_faux`, `lire`, etc.
- Expressions (`sw_expr`, 146–215) : `(bin + - * div)`, `(n k)`, `(v nom)`,
  jetons nus `entier/f/n`, `slot`, `booleen/vrai`, `faux`.
- **Toute autre forme est sautée** et remplacée par `i64.const 0`
  (174–183) : `(lst …)`, `(lstvide T)`, `(idx …)`, `(app …)`, `(s …)`,
  `(fn …)`, `(surcharge …)`, `(neg …)`, `(fact …)`, etc.
- Aucune section mémoire, aucune table funcref, aucune fonction auxiliaire :
  même `appel_rir` (appel de fonction Rose) n'est pas émis.

### 2.2 `emetteur_wasm.rose` : plus complet, mais toujours pas de valeurs non-i64

- Émet plusieurs fonctions et leurs types (734–780), les appels
  `app`/`appel_rir`/`appel` (255–268), les sauts avant (`block`) et arrière
  (`loop`) avec calcul de profondeur (468–611), `retour`, `affect(_ast)`,
  `afficher`/`expr` en `drop` (581–584).
- Mémoire linéaire exportée de 8 pages (805–806), table funcref de 1 entrée
  (803–804), `rose_main` en `call_indirect` (864–866), section data
  version/message/signature (870–883), wrappers ABI `rose_*` (615–640),
  7 primitives mémoire `lm/em/lmo/emo/escr_u32/ler_u32/copie` (172–229).
- Expressions non couvertes : `(s …)` et `(chaine …)` → `i64.const 0`
  (281–284) ; `idx/lst/lstvide/tbl/f/rationnel/complexe/…` → `i64.const 0`
  (286–294) ; une primitive non connue (`longueur`, `joindre`, `inserer`,
  `cle_existe`, `table`, `concatener`, …) n'est ni dans `fnoms` ni dans
  `ew_builtin_num` → `$idx = -1` puis `$idx = 0` → **`call 0`** (263–267),
  donc un appel silencieux vers la première fonction du module.

### 2.3 Mesures de la transpilation `--cible wasm`

Mesures faites avec l'ELF de build `fix10b/opt.elf` (Rose 0.1.98
auto-hébergé) ; l'ELF publié `docs/telechargements/rose-aarch64-linux` donne
le même résultat sur `liste.rose` (`rose_main() = 0`).

| Programme | RIR | wasm produit | `rose_main()` attendu | mesuré |
|---|---|---|---|---|
| `>> 7 * 6` | `afficher (bin * (n 7) (n 6))` | 48 o | 42 | **42** |
| `$x = 0; tant_que ($x < 3) { $x = $x + 1 }; >> $x` | boucle complète | valide | 3 | **1** (corps émis une fois, sauts perdus) |
| `$x = 5; si ($x > 3) { $x = 10 } sinon { $x = 20 }; >> $x` | `saut_si_faux` | valide | 10 | **20** (les deux branches s'exécutent) |
| `$xs = [1, 2, 3]; >> $xs[0]` | `affect_ast … (lst …)` + `afficher (idx …)` | 48 o | 1 | **0** |
| `$xs = [1, 2, 3]; >> longueur($xs)` | `afficher (app longueur …)` | valide | 3 | **0** |
| `$xs = [1]; joindre($xs, 2); >> $xs[1]` | `expr (app joindre …)` | valide | 2 | **0** |
| `$t = table(); inserer($t,"a",5); >> $t["a"]` | `affect_ast … (app table)` + `expr (app inserer …)` + `afficher (idx …)` | 48 o | 5 | **0** |
| `$t = table(); inserer($t,"a",5); >> cle_existe($t,"a")` | idem | valide | vrai | **0** |
| `compilateur/tests_final_t2.rose` (20 cas de tables) | ~175 apps | 488 o | 20 lignes | **0** |
| `compilateur/ser_wasm.rose` (338 l.) | 16 331 o de RIR | 44 o | — | **0** (module vide) |

Exemple de module minimal produit pour `$xs = [1,2,3]; >> $xs[0]` (48 octets,
`xxd -g1`) :

```
00 61 73 6d 01 00 00 00 01 05 01 60 00 01 7e 03 02 01 00
07 0d 01 09 72 6f 73 65 5f 6d 61 69 6e 00 00
0a 0c 01 0a 01 02 7e 42 00 21 00 20 00 0b
```

soit : un seul groupe de 2 locaux i64, puis `i64.const 0; local.set 0;
local.get 0`. Deux pertes distinctes :
- l'affectation de la liste est `affect_ast` (et non `affect`) : `sw_module`
  ne reconnaît que `affect` (ser_wasm.rose:303), donc l'affectation est
  **entièrement ignorée** ;
- l'indexation `(idx (v xs) (n 0))` est une forme inconnue de `sw_expr` :
  remplacée par `i64.const 0` (ser_wasm.rose:174–183).

Le slot `xs` n'est donc jamais écrit et `rose_main` rend `0`.

Le module de `ser_wasm.rose` fait 44 octets, sans même un `local.set` : le
corps de `$principal` ne contient que des `si` dont toutes les opérations
tombent dans les formes ignorées.

### 2.4 Le banc `tests_wasm_self.rose`

`compilateur/tests_wasm_self.rose` compare octet pour octet les modules produits
par le moteur C0 et par le binaire Rust, et les résultats de `rose_main`, sur
5 fixtures **entièrement i64** (`t01_entiers`, `t20_add`, `t21_sous`, `t22_mul`,
`t29_precedence`). C'est cette identité octet pour octet qui interdit de changer
la représentation des entiers du sous-ensemble historique sans casser le banc
(voir l'ABI proposée, §5.2).

---

## 3. Le message « listes/tables non couvertes » : origine exacte

### 3.1 Source

`rose/src/transpile.rs` au commit `4538a0d` (« Transpilation WASM : module
valide, rose_main exécuté (25/25) ») :

- ligne 1792 : `Err("rose: transpile wasm — listes/tables non couvertes".into())`
  pour `Expr::ListeLit` / `Expr::TableLit` ;
- refus voisins : `Instr::AffectIndex` 1731, `Expr::ChaineLit` 1790,
  `Expr::LitComplexe` 1789, primitive non couverte 1782 (voir aussi
  `rose/docs/BRICS_WASM.md` ligne 183 et `rose/docs/TRANSPILE_WASM.md` §3).

Ce fichier **n'existe plus** dans ce worktree 0.1.98 : `rose/src/` ne contient
plus `transpile.rs` (le produit est passé au moteur Rose/C0). La chaîne de
transpilation wasm auto-hébergée est désormais `ser_wasm.rose` /
`emetteur_wasm.rose`, et **elle ne contient pas ce message**.

### 3.2 Reproduction exacte

```
$ /home/clausake/Stefan/ROSE/rose/target/release/rose --version
Rose 0.1.93 …
$ /home/clausake/Stefan/ROSE/rose/rose --version
Rose 0.1.73 …
$ (les deux) transpile liste.rose --cible wasm -o /tmp/opencode/wasm_probe/rust_liste.wasm
rose: transpile wasm — listes/tables non couvertes
rc=1
```

avec `liste.rose` = `$xs = [1, 2, 3]` puis `>> $xs[0]`.

### 3.2 bis Côté auto-hébergé : silence

```
$ docs/telechargements/rose-aarch64-linux transpile liste.rose --cible wasm -o pub_liste.wasm
rose: pub_liste.wasm produit (transpilation wasm)
rc=0
$ node -e '…new WebAssembly.Module…rose_main()'
VALID rose_main() = 0
```

Le même ELF sur `compilateur/ser_wasm.rose` donne 44 octets et `0`.

### 3.3 État du build `fix6`

Dans `/home/clausake/.local/share/opencode/rose-release-0198-build/fix6/` :
`opt.elf` fait **0 octet** et `opt.err` montre l'échec de la compilation C0
(exit 1, 42 min 15 s, pic 858 272 Kio de RSS). Aucun ELF `fix*` disponible sur
cette machine (fix8b à fix11) ne contient la chaîne « listes/tables non
couvertes » (`strings` vérifié sur chacun). Conclusion factuelle : le message
mesuré par la consigne vient d'un binaire **Rust**, pas du moteur auto-hébergé.
Si l'artefact appelé « fix6 » par la consigne est en réalité un lanceur ou un
binaire Rust publié sous ce nom, le message est cohérent avec lui, mais il ne
décrit pas le backend wasm auto-hébergé (`ser_wasm.rose`). Ce backend doit
d'abord être corrigé pour **refuser** au lieu de mentir (étape E0), puis
étendu (E1+).

---

## 4. Représentation des listes et des tables dans le moteur

### 4.1 Niveau interpréteur C0 (valeurs des programmes interprétés)

Dans `compilateur/moteur_complet.rose:5390–5494`, **une valeur est une chaîne
sérialisée** :

```
entier      "i:<décimal>"
chaîne      "s:<texte>"
liste       "l:<n>|<long>|<élément>|…"       chaque élément : <long>:<valeur>|
table       "t:<n>|<long>|<clé>|<long>|<valeur>|…"
```

- `item_enc($v) = chaine(longueur($v)) + ":" + $v + "|"` (5391) ;
- `lst_append` recopie toute la chaîne et incrémente le compteur (5411–5415) :
  `joindre` est donc O(n) par appel ;
- `lst_get` balaye linéairement jusqu'à l'index (5416–5431) : O(n) par accès ;
- `tab_set` retire toutes les clés égales puis réajoute la paire (5472–5494) :
  O(n) par insertion ;
- la clé d'une table est `val_str($clé)` : `1` (entier) et `"1"` (chaîne) ont la
  même clé ; c'est une divergence connue, documentée dans l'en-tête de
  `compilateur/tests_final_t2.rose` ;
- l'affichage d'une table est littéralement `table` (`val_str`, 5590) ; une
  liste s'affiche `[a, b, c]` (5579–5589).

Les opérations sont dans `call_prim` (6001) : `longueur` 6054, `table` 6137,
`inserer` 6138, `cle_existe` 6143, `joindre` 6148, `concatener` 6149.
L'indexation est dans `eval_expr` : `idx` 6386–6398, `lst`/`lstvide` 6400–6414.
`inserer`/`joindre`/`supprimer` sont des primitives à effet de bord
« en place » : le dispatch `expr` du moteur réécrit la variable (7654–7677) et,
pour les listes, tous les slots qui contenaient l'ancienne valeur (7670–7676).

### 4.2 Niveau runtime natif G5 (code Rose compilé en ELF)

`moteur_complet.rose` contient un second backend, G5, qui émet du code aarch64.
Son ABI de valeurs est documentée dans `rose/docs/G5_ABI_VALEURS.md` §2 :

| Valeur | Bits | Descripteur |
|---|---|---|
| entier | `n << 3` | aucun (immédiat) |
| booléen | `0` ou `8` | aucun |
| chaîne | `ptr \| 1` | `[tag=1][len_octets][octets…]` |
| liste | `ptr \| 2` | `[tag=2][len][cap][ptr_données]` (en-tête 32 o), données = valeurs taguées |
| table | `ptr \| 2` | `[tag=2][len][cap NÉGATIF][ptr_clés][ptr_valeurs]` (en-tête 40 o, 176 o alloués) |

Preuves dans le code : `g5_eval` 17293–17341 (allocation des listes, capacités
8 puis doublement), `g5_emit_join` 16221 (mutations, realloc du bloc de
données), `g5_emit_idx` 16048 (indexation chaîne par point de code, liste, puis
table par balayage linéaire), `g5_emit_inser` 16172, `g5_emit_len` 16272,
`g5_emit_suppr` 17155, `g5_emit_table` 17199, `g5_listoff` 17961,
`g5_tmpoff` 18588, dispatch des primitives 17647–17699. Le tas est un
allocateur bump simple, sans récupération (`G5_ABI_VALEURS.md` §5–6).

### 4.3 Modèle expérimental J6

`compilateur/moteur_valeurs.rose:17–30` (conventions) et 56–109
(constructeurs) définissent une troisième représentation,
`liste<entier>` plate avec tags `4` = LISTE et `5` = TABLE
(`[4, e0, e1…]`, `[5, c1, v1, c2, v2…]`), utilisée par les modules
`moteur_valeurs/moteur_ops` dans des pilotes séparés. Ce n'est pas la
représentation du moteur composé mais elle documente une alternative « tableau
d'entiers » réutilisable en WASM.

### 4.4 Niveau WASM aujourd'hui

**Aucune représentation.** Toute valeur est un `i64` local brut ; les formes
non-i64 sont remplacées par `0`. Il n'y a ni tas, ni objet, ni type dynamique.

---

## 5. Ce qui manque exactement pour supporter listes et tables en WASM

### 5.1 Inventaire des formes RIR et traitement actuel

Relevé sur les RIR réels de `ser_wasm.rose` (16 331 o) et
`tests_final_t2.rose` (union des deux) : formes `v, bin, app, n, s, idx,
appel_rir, lst, neg, b`. Les primitives listes/tables rencontrées : `joindre,
longueur, table, inserer, cle_existe, chaine` (les autres primitives sont
numériques). La source du moteur lui-même utilise massivement ces formes :
887 `joindre(`, 18 `table()`, 56 `inserer(`, 22 `cle_existe(`,
1 453 `longueur(` et 2 896 littéraux de liste dans
`compilateur/moteur_complet.rose`.

| Forme RIR | `sw_expr` (ser_wasm) | `ew_expr` (emetteur_wasm) | Sémantique du moteur |
|---|---|---|---|
| `(lst e1 … en)` | sauté → `0` | `0` | liste de n éléments (6400) |
| `(lstvide T)` | sauté → `0` | `0` | liste vide typée |
| `(idx x i)` | sauté → `0` | `0` | chaîne/liste/table (6386) |
| `(app longueur x)` | sauté → `0` | `call 0` | taille selon le tag (6054) |
| `(app joindre l v)` | sauté → `0` | `call 0` | ajoute, mute en place (6148) |
| `(app inserer t k v)` | sauté → `0` | `call 0` | pose clé/valeur, mute (6138) |
| `(app cle_existe t k)` | sauté → `0` | `call 0` | booléen (6143) |
| `(app table)` | sauté → `0` | `call 0` | table vide (6137) |
| `(app concatener l)` | sauté → `0` | `call 0` | chaîne des éléments (6149) |
| `(app supprimer t k)` | sauté → `0` | `call 0` | déclarée `booleen|table,tout` (2365) ; non traitée par `call_prim` |
| `(s "…")` | sauté → `0` | `0` | chaîne |
| `(bin + s1 s2)` | `i64.add` sur 0 | `i64.add` | concaténation si chaînes |
| `(app appel_rir …)` | sauté → `0` | `call idx` | appel de fonction Rose |

### 5.2 ABI de valeurs proposée (préserve l'identité octet du sous-ensemble i64)

Tagger les objets dans les **bits hauts** plutôt que dans les 3 bits bas (ABI G5)
permet de ne pas toucher à la représentation des entiers, donc de garder les
5 fixtures du banc `tests_wasm_self.rose` octet pour octet identiques :

```
bit 63      = 1  -> valeur « objet »
bits 61–62  = espèce : 1 = chaîne, 2 = liste, 3 = table
bits 0–31   = adresse dans la mémoire linéaire wasm32 (multiple de 8)

entier/booleen = tout i64 dont le bit 63 est 0  (inchangé)
```

Décodage : `i64.shr_u v, 63` → indicateur ; `i64.shr_u v, 61` puis
`i64.and 3` → espèce ; `i32.wrap_i64 v` → adresse. Aucune opération n'est
nécessaire sur les entiers existants. (Alternative : l'ABI G5 `n<<3` du §4.2,
plus proche du backend natif mais qui casserait l'identité octet.)

Objets (champs i64, offsets multiples de 8) :

```
chaîne : [0] tag=1  [8] nb_octets  [16..] UTF-8
liste  : [0] tag=2  [8] len  [16] cap  [24] ptr_données (cap × i64)
table  : [0] tag=3  [8] count [16] cap [24] ptr_seaux
seau   : [0] hash   [8] état (0 vide, 1 occupé, 2 effacé)
         [16] clé (i64)  [24] valeur (i64)          (32 o par seau)
```

Tous les champs sont stockés par `i64.store`/`i64.load`, ce qui reste
homogène avec l'émetteur actuel (pas de mélange i32/i64 aux mêmes offsets).

### 5.3 Tas et allocation

- Mémoire linéaire : réserver une zone tas après les données statiques ; le
  pointeur de bump peut vivre à une adresse fixe (ex. `8`) plutôt que dans un
  global wasm, pour éviter d'ajouter la section global à l'émetteur.
- Allouer = aligner à 8, lire le curseur, écrire le curseur + taille, rendre
  l'ancien. `memory.grow` quand la fin est atteinte.
- Premier jalon : bump sans libération. Risque mémoire réel (voir §8).
- Jalon suivant : mark-sweep. Attention : les **locaux WASM ne sont pas
  adressables**, un GC a besoin d'une pile d'ombres où tous les pointeurs
  vivants sont recopiés à chaque appel (coût et complexité importants), ou
  d'un comptage de références (fuite des cycles).

### 5.4 Listes

Fonctions runtime à émettre en WASM (une par primitive) :
`lst_new(n)` (alloue descripteur + données, cap = max(8, n)),
`lst_empty()`, `lst_get(l, i)` (avec borne), `lst_len(l)`,
`lst_append(l, v)` (doublement si len == cap, copie du bloc de données, même
adresse de descripteur pour que les alias voient la mutation),
`lst_concat(l)` (chaîne des éléments), `lst_print(l)`.
Test d'alias : `$ys = $xs; joindre($xs, 9); $ys[3]` doit valoir 9, comme dans
l'interpréteur C0 (mutation partagée) et G5.

### 5.5 Chaînes (prérequis des tables et de tout le moteur)

`str_new`, `str_concat`, `str_len` en **points de code** UTF-8 (pas en octets :
le moteur compte les points de code, cf. `G5_UTF8` dans `g5_emit_len`),
`str_sub` par bornes de points de code, `str_ordre`, `str_caractere`,
`str_chaine(entier)` (décimal), comparaison d'égalité de contenu.
Les tables indexent par `val_str` : sans `val_str` complet, les clés de table
ne peuvent pas être reproduites.

### 5.6 Tables

- `tab_new()` : descripteur + seaux.
- clé = chaîne canonique de la valeur (équivalent `val_str`, §4.1) ; hash
  FNV-1a 32 bits sur ses octets.
- `tab_set(t, k, v)` : sonde linéaire, remplace si clé égale (même sémantique
  que `tab_set` de l'interpréteur, qui déduplique), rehash à 2/3 de charge.
- `tab_get(t, k)`, `tab_has(t, k)`, `tab_len(t)`, `tab_del(t, k)`,
  `tab_print(t)` = `table` (parité 0.1.98), éventuellement `{k => v}` plus tard.
- Décision de sémantique à figer par test : mutation en place (G5) ou
  copie-sur-écriture (interpréteur C0). L'interpréteur réécrit la variable après
  coup, ce qui rend les deux observables identiques dans le cas usuel, mais pas
  quand un alias lit la table entre l'insertion et la réécriture.

### 5.7 Contrôle de flux, appels, fonctions

`emetteur_wasm` couvre déjà appels directs, `retour`, sauts avant/arrière.
`rose/docs/WASM_SELFHOST.md` §4.1 documente ce qui manque encore pour le moteur
complet : les **sauts croisés** (intervalles de branches qui s'entrecroisent) ne
peuvent pas être refermés en LIFO ; il faut un dispacheur
`loop + br_table` sur un compteur d'opération (une op par `block`, puis
`br_table` vers la cible) ou une normalisation SSA. `emetteur_wasm` a
aujourd'hui des `block`/`loop` imbriqués et ne gère pas ces croisements.

### 5.8 E/S

`emetteur_wasm` compile `afficher` en `drop` : aucune sortie. Pour exécuter le
moteur il faut au moins :
- `afficher` : imprimer entiers, chaînes, listes, tables (format `val_str`) ;
- entrée programme : `lire_texte`, `argument`, `nb_arguments` ;
- sorties : `ecrire_bytes`, `ecrire_texte`, `quitter`.
Deux options : imports `env.*` fournis par Node (l'émetteur doit alors ajouter
la section import), ou tampon de sortie en mémoire + exports lus par le harnais
Node après `rose_main` (aucun import, plus simple pour les tests).

### 5.9 Mémoire et GC (le vrai mur)

Le moteur alloue massivement des chaînes temporaires (sous-chaînes, concaté-
nations) pour chaque opération d'interprétation. Un bump allocator sans
libération fait croître la mémoire linéaire sans borne sur le RIR d'un vrai
programme. Un GC précis exige une pile d'ombres (les locaux wasm ne sont pas
visitables). C'est le principal risque d'échec à moyen terme.

---

## 6. Plan d'implémentation par étapes

Chaque étape est testable par un petit programme Rose transpilé puis exécuté
sous Node (`new WebAssembly.Module` + `rose_main()`). Les étapes marquées
« prérequis » ne concernent pas listes/tables mais conditionnent l'exécution.

| # | Étape | Livrable | Test et résultat attendu |
|---|---|---|---|
| **E0** | **Garde-fou** : dans `sw_expr`/`ew_expr`, refuser par un nom de cause (`rose: transpile wasm — forme non couverte : lst`) au lieu d'émettre 0. Toute forme listée au §5.1. | petits diffs dans `ser_wasm.rose`, copies, `emetteur_wasm.rose` | `transpile liste.rose --cible wasm` → `rc=1`, message nommé, aucun .wasm écrit ; `>> 7*6` inchangé (42, module identique). |
| **E1** | Socle multi-fonctions et contrôle de flot : intégrer `ew_*` au moteur composé (ou remplacer `sw_*`) et brancher `--cible wasm` sur `ew_module` pour tout programme hors du sous-ensemble historique (garder `sw_module` pour les 5 fixtures i64). | câblage CLI, tests | `carre(9)` → 81 ; `si` → 10 ; boucle → 3. |
| **E2** | ABI de valeurs (§5.2) + tas bump + `i64` de tag. | helpers wasm émis par `emetteur_wasm` | `$xs = [7]; >> longueur($xs)` → 1. |
| **E3** | Listes : `lst`, `lstvide`, `idx`, `longueur`, `joindre`, `concatener`. | idem | `[1,2,3][1]` → 2 ; `joindre` puis `[3]` → 4 ; alias → 9 ; `concatener` → `"123"`. |
| **E4** | Chaînes UTF-8 : littéral, concaténation, longueur en points de code, `sous_chaine`, `ordre`, `caractere`, `chaine(entier)`. | idem | `longueur("héllo")` → 5 ; `sous_chaine("héllo",1,3)` → `él`. |
| **E5** | Tables à hachage : `table`, `inserer`, `cle_existe`, `idx`, `longueur`, `supprimer`. | idem | `compilateur/tests_final_t2.rose` sous wasm rend exactement les 20 lignes `T01…T20` mesurées nativement (voir §7). |
| **E6** | Contrôle de flot complet : dispacheur `br_table` (§5.7). | refonte de `ew_corps` | un module du dépôt à sauts croisés (ex. `ser_wasm.rose`) se transpile et rend la même valeur que l'interpréteur. |
| **E7** | E/S : `afficher`, `lire_texte`, `argument`, `ecrire_bytes`, `quitter` (§5.8). | imports ou tampon | un programme lit un fichier source et affiche `bonjour`. |
| **E8** | **Auto-hébergement partiel prouvé** : transpiler `ser_wasm.rose` en wasm, l'exécuter sous Node sur un RIR de fixture, comparer les octets du `.wasm` produit à ceux du moteur natif. | chaîne complète, test reproductible | sortie wasm = sortie native octet pour octet (ex. `>> 7*6` → 48 o identiques). |
| **E9** | Moteur complet : transpiler `moteur_complet.rose`, exécuter un programme invité simple (`>> 1+1` → 2) et comparer à l'interpréteur. | preuve de bout en bout | dépend de E6/E7/GC ; estimation §8. |

Ordre recommandé : E0 immédiat (corrige un mensonge), puis E1, E2, E3, E4,
E5. E6–E9 sont des chantiers distincts, à ne pas annoncer comme acquis.

---

## 7. Vérifications faites sans build (journal)

Toutes les commandes ci-dessous ont été exécutées dans ce worktree ou dans
`/tmp/opencode/wasm_probe`, sans build, sans modification de source.

1. **Recherche du message** : `grep -r "listes/tables non couvertes"` sur le
   worktree → uniquement `rose/docs/BRICS_WASM.md:183`. `strings` sur les ELF
   `fix8b, fix8c, fix9, fix9b, fix10, fix10b, fix11` → aucun. Sur
   `/home/clausake/Stefan/ROSE/rose/target/release/rose` et
   `/home/clausake/Stefan/ROSE/rose/rose` → présent.
2. **Reproduction Rust** : les deux binaires rendent
   `rose: transpile wasm — listes/tables non couvertes`, `rc=1` (versions
   0.1.93 et 0.1.73).
3. **Moteur auto-hébergé** (`fix10b/opt.elf` et ELF publié 0.1.98) : sur 10
   petits programmes (listes, tables, boucle, si) : modules valides sous Node,
   valeurs fausses mesurées au §2.3 ; aucun refus.
4. **RIR réels** : `opt.elf rir ser_wasm.rose` → 16 331 o, formes
   `v,bin,app,n,s,idx,appel_rir,lst,neg` ; `opt.elf rir tests_final_t2.rose`
   → apps `chaine, cle_existe, inserer, table, longueur` ; exécution native de
   `tests_final_t2.rose` → 20 lignes `T01:0:faux … T20:0:faux`.
5. **Limite mémoire** : `opt.elf rir compilateur/moteur_complet.rose` sous
   `ulimit -v 1000000` et timeout 120 s → SIGSEGV `rc=139`, 0 octet. La
   compilation C0 du `moteur_complet` du build fix10b a mesuré
   **3 866 144 Kio** de RSS maximal (`rose-release-0198-build/fix10b/time.log`) :
   itérer sur le moteur complet demande plusieurs Go, au-delà du plafond de
   1 Go de cette mission.
6. **Node** : v26.12.1 ; `new WebAssembly.Module` + `rose_main()` utilisé comme
   validateur/exécuteur pour chaque module (script `/tmp/opencode/wasm_probe/runwasm.js`).

---

## 8. Risques, limites et estimation honnête

### Réalisable à court terme

- **E0** (garde-fou) : quelques heures ; supprime une classe entière de faux
  succès silencieux.
- **E1** (brancher `emetteur_wasm`) : quelques jours ; l'émetteur existe déjà
  et compile `noyau_wasm.rose`.
- **E2–E3** (ABI + listes) : environ une à deux semaines ; le modèle de
  descripteur G5 (§4.2) est une référence complète et testée.
- **E5** (tables à hachage sur les 20 cas de `tests_final_t2.rose`) : une
  semaine après E4.

### Réalisable mais incertain

- **E4** (chaînes UTF-8) : indispensable (clés de tables, affichage,
  sous-chaînes) ; la sémantique en points de code est déjà documentée dans G5,
  mais `val_str` couvre entiers arbitraires, rationnels, flottants, listes…
  c'est plus large que « listes/tables ».
- **E6** (sauts croisés) : nécessaire au moteur, correctif architectural
  (dispacheur `br_table`), risque de régression sur les modules qui marchent.
- **E8** (auto-hébergement de `ser_wasm.rose`) : bon jalon de preuve, dépend de
  E1–E4 et E6 ; la performance sous wasm n'est pas garantie.

### Pas faisable à court terme

- **E9 (moteur complet en WASM)** : il manque un GC de tas (pile d'ombres
  obligatoire car les locaux wasm ne sont pas adressables), les entiers
  arbitraires (le moteur calcule en décimal au-delà d'i64 : un i64 wasm ne
  reproduit pas `bnorm`/bigint), les E/S complètes, et la performance. Le
  module serait de plusieurs centaines de Ko à plusieurs Mo ; une exécution
  utile du moteur interprétant un programme demanderait un GC et des semaines
  de mise au point. Le plafond de 1 Go de cette mission ne permet même pas de
  produire le RIR du moteur (mesure §7.5).
- **Parité octet pour octet avec le binaire Rust** : seulement pour le
  sous-ensemble i64 historique ; dès qu'on ajoute listes/tables, la référence
  de parité devient le moteur C0 (interpréteur), pas le transpileur Rust.

### Risque principal

Le **tas wasm**. Sans GC, un moteur complet interprétant un vrai programme
épuisera la mémoire linéaire (les allocations temporaires de chaînes sont
proportionnelles au travail, pas à l'état vivant). Avec GC, il faut une pile
d'ombres et un balayage précis, ce qui est un chantier à part entière. C'est ce
qui sépare « transpiler de petits programmes à listes/tables » (faisable) de
« transpiler le moteur Rose lui-même » (non faisable à court terme).

---

## Annexe A — Formes RIR de listes/tables

- `(lst e1 … en)`, `(lstvide TYPE)` (`moteur_complet.rose:3228–3239`)
- `(idx conteneur index)` (3205–3208)
- `(app table)`, `(app inserer t k v)`, `(app cle_existe t k)`,
  `(app longueur x)`, `(app joindre l v)`, `(app concatener l)`
  (signatures `moteur_complet.rose:2363–2372`) ; `(app supprimer t k)`,
  `(app cles t)`, `(app valeurs t)` sont déclarées par le front-end mais
  `call_prim` n'implémente pas `cles`/`valeurs` et ne traite pas `supprimer`.
- littéraux de chaînes `(s "…")`, booléens `(b vraie|faux)`

## Annexe B — Reproduction

```sh
R=/home/clausake/.local/share/opencode/rose-release-0198-build/fix10b/opt.elf
D=/home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release
cd /tmp/opencode/wasm_probe
printf '$xs = [1, 2, 3]\n>> $xs[0]\n' > liste.rose
$R rir liste.rose
$R transpile liste.rose --cible wasm -o liste.wasm
node -e 'const fs=require("fs");const m=new WebAssembly.Module(fs.readFileSync("liste.wasm"));console.log(new WebAssembly.Instance(m).exports.rose_main())'
# -> 0  (attendu 1)

$R rir $D/compilateur/tests_final_t2.rose > t2.rir
$R $D/compilateur/tests_final_t2.rose            # 20 lignes T01..T20
$R transpile $D/compilateur/tests_final_t2.rose --cible wasm -o t2.wasm
node -e '…rose_main()…'                          # -> 0
```

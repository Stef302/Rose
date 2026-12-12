# Bugs du moteur auto-hébergé (fix25) — repro, causes, correctifs

**Constat daté : 11/12/2026.** Moteur auto-hébergé C0
`/home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf`
(oracle sémantique : `/home/clausake/Stefan/ROSE/rose/target/release/rose`,
0.1.93 Rust). Toutes les mesures sous
`systemd-run --user --scope -p MemoryMax=4G -p MemorySwapMax=0`.
Aucun fichier du dépôt n'est modifié par les expériences : les copies de
travail et les diffs sont dans `/tmp/opencode/bugs_moteur/`.

Les moteurs de preuve ont été reconstruits depuis une copie corrigée de
`compilateur/moteur_complet.rose` avec la chaîne shardée du dépôt
(`scripts/build_shards.sh`, C0 = fix25, ~11 min par build).

## Résumé

| # | Bug | Cause | État |
|---|---|---|---|
| 1 | Chaîne littérale > ~4080 : `$s[i]`/`sous_chaine` vides au-delà | `strb w,[xn,#imm]` : immédiat 12 bits dans l'émetteur G5 (`g5_make_str`, `g5_puts`, `g5_puts2`, `g5_emit_sous_eq_lit`) | **corrigé, mesuré** |
| 2 | `somme(200)` : segfault natif | pile native épuisée (~46 Kio par appel interprété) ; `detecter_acc` refusait la détection dès que `$principal` déclarait une globale | **corrigé, mesuré** (limite générale restante) |
| 4 | `ou` : `faux ou vrai` rend faux | `(b vraie)` rend `$pos + 3` au lieu de `$pos + 4` : le `)` reste jeton courant, l'opérande droite est lue comme 0 | **corrigé, mesuré sous wine x64** |
| 3 | `tampon`/`tampon_case`/`tampon_pose` | primitives interceptées par le runtime natif, pas par `call_prim` | **partiel** : implémentation ajoutée dans `call_prim`, non suffisante |
| 5 | `rose.exe info` muet sous Windows | non reproduit ici (sous wine x64 le texte complet s'affiche) | **analyse, non prouvé** |

Diffs prêts à appliquer : `/tmp/opencode/bugs_moteur/diffs/`
(`bug1_chaines_longues.diff`, `bug2_recursion.diff`, `bug3_tampon.diff`,
`bug4_ou.diff`, `bug4_autres.diff`). Chacun s'applique sur l'état du dépôt
au 11/12/2026 (`patch --dry-run -p1` vérifié).

---

## 1. Chaînes longues (> ~4080 caractères)

### Repro

```rose
$s = "<6000 caractères>"     # littéral généré
$n = longueur($s)
$i = 0
tant_que ($i < $n) {
  $att = caractere(65 + $i % 26)
  si ($s[$i] != $att ou sous_chaine($s, $i, $i + 1) != $att) { … compte KO … }
  $i = $i + 1
}
```

| Exécution | Résultat |
|---|---|
| oracle Rust (interprété) | `6000`, `ko=0` |
| fix25 interprété | `6000`, `ko=0` |
| fix25 AOT (`fix25 aot t_bug1.rose`) | `6000`, `KO 4080…`, **`ko=1920`** |
| moteur corrigé AOT | `6000`, **`ko=0`** |

Le bug n'apparaît que sur le chemin NATIF (AOT/JIT) : l'interpréteur lit
correctement.

### Cause (prouvée sur le binaire émis)

`g5_make_str` écrit les octets du littéral avec `strbio(1, 0, 16 + $i)`,
c.-à-d. `strb w1,[x0,#16+i]`. Or l'immédiat de `STRB (imm)` occupe les bits
21:10, soit **12 bits** : maximum 4095. Dès `16 + $i = 4096`, l'encodage
déborde sur le bit 22 et change d'opcode. Désassemblage du binaire AOT de
fix25 (`objdump -D -b binary -m aarch64`) :

```
    82bc: 393ffc01  strb w1, [x0, #4095]   # dernier store valide
    82c0: d2800b21  mov  x1, #0x59
    82c4: 39400001  ldrb w1, [x0]           # était strb w1,[x0,#4096] !
    82c8: d2800b41  mov  x1, #0x5a
    82cc: 39400401  ldrb w1, [x0, #1]       # était strb w1,[x0,#4097] !
```

Les octets au-delà de 4080 ne sont donc **jamais écrits** : le descripteur
fraîchement alloué (mmap) reste à zéro. `longueur` reste correcte car elle
est stockée dans l'en-tête du descripteur, écrite séparément.

Trois autres sites ont le même défaut latent :
- `g5_puts` / `g5_puts2` : `strbio(1, 31, 64 + $i)` déborde au 4032e
  caractère (sortie console) ;
- `g5_emit_sous_eq_lit` (fusion `sous_chaine(s,a,b) == "littéral"`) :
  `ldrbio(8, 7, $li)` au-delà de 4095.

### Correctif (même forme partout : adresse en registre, immédiat 0)

```diff
-  $i = 0
-  tant_que ($i < $nb) {
-    g5_load(1, $oct[$i])
-    g5_emit(strbio(1, 0, 16 + $i))
-    $i = $i + 1
-  }
+  g5_emit(addi(2, 0, 16))         # x2 = début des données
+  $i = 0
+  tant_que ($i < $nb) {
+    g5_load(1, $oct[$i])
+    g5_emit(strbio(1, 2, 0))
+    g5_emit(addi(2, 2, 1))
+    $i = $i + 1
+  }
```

`g5_puts`/`g5_puts2` : `g5_emit(addi(3, 31, 64))` avant la boucle, puis
`strbio(1, 3, 0)` + `addi(3, 3, 1)`. `g5_emit_sous_eq_lit` : `x19` reçoit
l'adresse courante (`orrr(19, 31, 7)`), puis `ldrbio(8, 19, 0)` +
`addi(19, 19, 1)`.

---

## 2. `somme(200)` : segfault natif

### Repro

```rose
fn somme($n: entier) -> entier {
  si ($n == 0) { retour 0 }
  retour $n + somme($n - 1)
}
$d = entier(argument(0))
>> somme($d)
```

Un argument **littéral** (`somme(200)`) est replié/spécialisé à la
compilation et ne plante pas : il faut un argument dynamique.

| Profondeur | fix25 (pile 8 Mio) | oracle |
|---|---|---|
| 100 | 5050 | 5050 |
| 170 | 14535 | 14535 |
| 180 | **SEGFAULT (139)** | 16290 |
| 1000 | **SEGFAULT** | 500500 |

Avec `ulimit -s 65536` : 1000 OK, 1500 SEGFAULT. C'est un **débordement de
pile native** (~46 Kio par appel interprété), pas une erreur du programme.

### Cause (mesurée)

Le moteur contient une optimisation pour exactement cette forme : un
détecteur `detecter_acc` puis une boucle d'accumulation dans `call_fn`.
Un build d'instrumentation a affiché, à chaque appel :

```
DBG somme ac=0 nops=3 pn=1 ns=1 ng=2     -> récursion -> segfault
DBG somme ac=1 nops=3 pn=1 ns=1 ng=1     -> boucle -> 16290 (oracle 16290)
```

`ng = longueur($glob_nom)`. `detecter_acc` commençait par
`si (longueur($glob_nom) != 1) { retour 0 }` : la détection était refusée
dès que `$principal` déclarait **une** globale (cas courant : `$d`, même un
simple argument). La forme étant vérifiée strictement (3 ops exactement,
aucun autre appel), la boucle d'accumulation ne lit ni n'écrit aucun slot :
ce contrôle est inutile.

### Correctif

```diff
 fn detecter_acc($fi: entier) -> entier {
   si ($fi < 1 ou $fi >= longueur($fn_nom)) { retour 0 }
   si ($fn_pn[$fi] != 1 ou $fn_nslots[$fi] != 1 ou $fn_nops[$fi] != 3) { retour 0 }
-  si (longueur($glob_nom) != 1) { retour 0 }
+  # Pas de contrôle sur $glob_nom : la forme est STRICTEMENT vérifiée …
```

### Preuve après (moteur corrigé)

| Programme | Avant | Après | Oracle |
|---|---|---|---|
| `somme(180)` | SEGFAULT | **16290** | 16290 |
| `somme(200)` | SEGFAULT | **20100** | 20100 |
| `somme(5000)` | SEGFAULT | **12502500** | 12502500 |
| `facto(20)` (`*`, `<=`) | — | **2432902008176640000** | idem |
| `s2(5)` (base 100) | — | **115** | 115 |

### Limite restante (honnête)

La correction ne couvre que la forme reconnue. Une récursion non reconnue
(`fn h($n) { si ($n == 0) { retour 0 }; retour 1 + h($n - 1) }`) fait
**toujours** un SEGFAULT à 200 (la pile native n'est pas agrandie). La
parité sur `tests_selfhost` reste intacte : 144/144 identiques avant/après.

---

## 3. `tampon` (partiel)

### Repro

```rose
$t = tampon(4)
tampon_pose($t, 0, 65)
tampon_pose($t, 1, 66)
>> type(tampon_case($t, 0))
>> tampon_case($t, 0)
>> tampon_case($t, 1)
>> longueur($t)
```

| Moteur | Sortie |
|---|---|
| oracle | `entier` `65` `66` `4` |
| fix25 | `vide` (vide) (vide) `0` |

### Ce qui a été mesuré

J'ai ajouté dans `call_prim` une implémentation complète (`tp_*`) : valeur
`o:<id>`, octets dans une table globale native (O(1), partagée par
référence), `longueur`, `type`, bornes avec le message de l'oracle.
Mais les mesures montrent que **le runtime natif intercepte déjà ces
primitives** : `tampon(4)` + `tampon_pose(0,65)` + `tampon_case(0)` rend
`65` même sur fix25 **sans** aucun de mes changements, alors que
`type`/`longueur` ne voient pas le même objet (ils rendent `chaine`/`3`,
la longueur de la représentation interne) et que `tampon_case` avant tout
`tampon_pose` plante. L'implémentation de `call_prim` n'est donc pas le
chemin réellement exécuté pour ces primitives, et corriger le runtime natif
dépasse le cadre d'une modification de `moteur_complet.rose`.

### État

Le diff `bug3_tampon.diff` est fourni (il ne régresse pas : 144/144 de
parité), mais le test documenté **diverge encore** sur le moteur corrigé.
Il faut un correctif du runtime natif (interception de `tampon`,
`tampon_case`, `tampon_pose`, `longueur`, `type`) pour atteindre l'oracle.

---

## 4. Cas résiduel de `ou` : `faux ou vrai` rend faux

### Repro (PE x64, mesuré sous wine x64)

```rose
si (vrai ou vrai) { >> 1 } sinon { >> 2 }
si (vrai ou faux) { >> 3 } sinon { >> 4 }
si (faux ou vrai) { >> 5 } sinon { >> 6 }
si (faux ou faux) { >> 7 } sinon { >> 8 }
```

Émetteur PE compilé puis exécuté sous wine x64 (`qemu-x86_64-static` +
`wine64` amd64) : **`6138`** avant, **`5138`** après ; oracle `5 1 3 8`.

Autre programme (`>> vrai ou faux`, etc.) :
avant `vraivraifauxfauxfauxfauxfauxfaux` →
après `vraivraivraifauxvraifauxfauxfaux` = oracle.

### Cause

`emetteur_pe_x64.rose`, `x_eval`, littéral booléen parenthésé :

```rose
si ($head == "b") {
  $v = 4
  si ($t[$pos + 2] == "vraie") { $v = 12 }
  x_movimm(0, $v)
  retour $pos + 3        # ← laisse le ')' comme jeton courant
}
```

`(b vraie)` fait 4 jetons `( b vraie )`. En rendant `$pos + 3`, l'appelant
(cas `bin` : évaluation de l'opérande droite, ou boucle d'arguments d'un
`app`) repart sur `)`, qui n'est aucune forme connue et tombe sur
`x_movimm(0, 8 * x_ent(")"))` = 0. L'opérande droite vaut donc 0 :
`truth(gauche) | truth(0)` = `truth(gauche)`, et `et` rend toujours faux.

C'est le même défaut que celui déjà corrigé dans l'émetteur G5 de
`moteur_complet.rose` (commentaire SH3 : « Renvoyer $pos+3 laissait le ')'
comme jeton courant »).

### Correctif

```diff
-      retour $pos + 3
+      retour $pos + 4
```

Le même défaut existe, non mesuré, dans `emetteur_pe.rose`,
`emetteur_pe_sel.rose` et `emetteur_x64.rose` (diff `bug4_autres.diff`).

---

## 5. `rose.exe info` muet sous Windows

### Constat

`docs/FEUILLE_DE_ROUTE.md` : « `rose.exe info` reste muet sous Windows »,
alors que `version`/`aide` s'affichent. Sous wine x64, le texte complet
s'affiche : `qemu-x86_64-static -L wine-amd64 wine64 docs/telechargements/rose.exe info`
imprime les six lignes, rc=0 (re-mesuré). `rose/docs/PE_WINE_DEBUG.md`
(suite 13) a établi que le descripteur de `cli_info` est exact
(420 points de code / 432 octets UTF-8) et que le même helper d'écriture
sert à `version` et `info`.

### État honnête

- **Non reproduit** ici : wine x64 n'est pas Windows natif et aucun runner
  Windows n'est disponible dans cet environnement.
- Aucune différence de code trouvée entre `version` et `info` dans le
  dispatch (`ecrire_bytes("/dev/stdout", cli_info())` pour les deux).
- Les correctifs PE du 10-11/12 (bibliothèque d'exécution, pile 64 Mio,
  espace d'ombre des cadres) sont postérieurs au binaire publié et peuvent
  déjà couvrir ce cas ; le vérifier exige un runner Windows.
- Expérience discriminante à faire sur Windows : `rose.exe info`,
  `rose.exe version`, et une variante où `cli_info()` rend une chaîne
  courte, pour séparer échec d'écriture et échec de dispatch.

---

## Annexes : où sont les preuves

| Élément | Chemin |
|---|---|
| Diffs prêts à appliquer | `/tmp/opencode/bugs_moteur/diffs/` |
| Source corrigée complète | `/tmp/opencode/bugs_moteur/src/moteur_final.rose` |
| Moteur corrigé (ELF) | `/tmp/opencode/bugs_moteur/final2_engine.elf` |
| Moteur de référence non corrigé (reconstruit) | `/tmp/opencode/bugs_moteur/base_engine.elf` |
| Mesures brutes | `/tmp/opencode/bugs_moteur/preuves/` |
| Parité `tests_selfhost` (144 tests) | `/tmp/opencode/bugs_moteur/parite_base_final2.log` |
| Émetteur PE corrigé + exe de test | `/tmp/opencode/bugs_moteur/pe_ou/` |

---

# Audit différentiel de TOUTES les primitives (fix25 vs oracle) — constat du 12/12/2026

**But.** Après la découverte de `complexe` cassé (`>> 2+3i` en vrac), vérifier
systématiquement chaque primitive, opérateur, littéral et conversion du moteur
auto-hébergé contre l'oracle Rust 0.1.93.

**Méthode.** 403 programmes Rose d'une à quelques lignes générés par script
(`/tmp/opencode/audit_prim/harness.py`), chacun exécuté 3 fois : fix25 (mode par
défaut), fix25 `interprete`, oracle ; comparaison OCTET À OCTET de stdout et du
code de retour (timeout 15 s). Toutes les mesures sous
`systemd-run --user --scope -p MemoryMax=4G -p MemorySwapMax=0`. Corpus :
littéraux de chaque type, opérateurs `+ - * / div % ^` et comparaisons sur
entiers / rationnels / flottants / complexes, les 122 primitives déclarées dans
`lsrc_std_sig` (avec cas limites 0, négatifs, grands nombres, chaînes vides,
unicode), conversions `entier()/flottant()/chaine()` et `->`.

**Résultat.** 220 OK, **113 divergences**, 63 cas où l'oracle est en erreur
(dont 31 où self continue et 32 où les deux erreurent), 3 divergences entre les
DEUX modes du self, 4 cas non déterministes. Résultats bruts :
`/tmp/opencode/audit_prim/resultats.tsv`.

**Limite honnête sur l'oracle.** L'oracle est en 0.1.93, le self en 0.1.98 :
quand l'oracle REFUSE un programme que 0.1.98 accepte (`->`, `[]`,
`[0:entier]`, `1.5e3`, table littérale `{"a": 1}`…), ce n'est PAS une preuve
que self a raison ; ces cas sont classés ORACLE_ERR à part. Deux bugs sont en
revanche PARTAGÉS par les deux moteurs (même sortie fausse) : ils sont signalés
comme tels.

## A. Cause systémique n°1 : `call_prim` n'implémente que 55 des 122 primitives déclarées

`compilateur/moteur_complet.rose`, `fn call_prim` : toute primitive sans branche
retombe sur `retour "v:"` (= vide), SILENCIEUSEMENT. Inventaire statique
(`$nom ==` de `lsrc_std_sig` croisé avec `$name ==` de `call_prim`) : **67
primitives déclarées n'ont aucune branche d'exécution** :

```
afficher, approx, arg, cles, compter_premiers, conj, derangement, e, factorial_approx,
factorial_rapide, factorielle_rapide, fenetre_afficher, fenetre_attendre, fenetre_fermer,
fenetre_native, fraction, im, inv_est_avant, inv_etat_a, inv_historique, kurepa,
message_native, modulus, multifactoriel, multifactorielle, nombre_e, nombre_pi, octets,
phi, pi, primorielle, racine, racine_decimales, rapide, re, remplir_hasard_philox,
rev_etat, saisir_entier, saisir_flottant, sous_factorial, sous_factorielle,
super_factorielle, supprimer, tampon, tampon_case, tampon_pose, termial, termial_classique,
termial_kurepa, terminal, tmp_accord, tmp_changements, tmp_changer, tmp_changer_delta,
tmp_chrono_depuis_deltas, tmp_etat_journal, tmp_journal_pousser, tmp_longueur, tmp_noter,
tmp_snapshot, tmp_trace, tmp_valeur_courante, tmp_variable, triangulaire, valeurs
```

Certaines existent sur le chemin NATIF/G5 (`racine`, `tampon`, …) mais pas dans
l'interpréteur RIR, qui est le chemin emprunté par tout programme non accéléré :
`>> racine(4)` n'imprime rien (oracle `2`), `>> type(racine(2))` = `vide`
(oracle `irrationnel`), `>> compter_premiers(100)` rien (oracle `25`),
`>> pi(10)` rien (oracle `π ≈ 3.1415926535`), `>> fraction(1,3)` rien (oracle
`0.[3]`), `>> cles($t)` / `valeurs($t)` rien, `>> saisir_entier()` rien (oracle
lit `42`).

## B. `afficher()` ne fait RIEN (tous types)

```
afficher("a")
afficher("b")
```
self : aucune sortie ; oracle : `a` puis `b`. Le `>>` marche. Preuve RIR :

```
afficher("x")  →  expr (app afficher (s "x"))     # passe par call_prim
>> "x"         →  afficher (s "x")                # op dédiée, gérée par exec_ops
```

Cause : aucune branche `afficher` dans `call_prim`. Correctif (une ligne) :

```diff
 si ($name == "afficher_erreur") { si ($n >= 1) { afficher_erreur(vpay($a[1])) }; retour "v:" }
+si ($name == "afficher") { si ($n >= 1) { show($a[1]) }; retour "v:" }
```

(`show()` existe déjà : `>> val_str($v)`.)

## C. Complexe : aucun support au RUNTIME  →  CORRIGÉ (12/12/2026, tag `c`)

Constat initial : le type complexe n'existait que dans le vérificateur
(`lsrc_*`), pas dans le modèle de valeurs de l'interpréteur : `val_type`,
`val_str`, `val_add`, `val_mul`, `val_div`, `val_pow`, `val_cmp` n'avaient
AUCUN tag complexe, et `eval_expr` n'avait pas de cas pour le nœud
`(c re im)`. Conséquence : le nœud `c` tombait dans le « jeton inconnu »
(consomme 1 jeton, rend 0) et la boucle d'affichage imprimait chaque morceau
séparément :

| Programme | Oracle | Self (avant) |
|---|---|---|
| `>> 2+3i` | `2+3i` | 5 lignes `2 0 3 0 0` |
| `>> i` | `i` | `0 0 0 1 0` |
| `>> (2+3i)*(2-3i)` | `13` | 9 lignes de nombres |
| `>> re(2+3i)` / `im` / `conj` / `modulus` | `2` / `3` / `2-3i` / `5` | vide + `0 0` |
| `>> type(2+3i)` | `complexe` | `entier` + `0 0` |

Le RIR self conserve `(bin + (n 2) (c 0 3))` là où l'oracle replie en `(c 2 3)`.

### Correctif (`compilateur/moteur_complet.rose`, diff `complexes_moteur.diff`)

`moteur_complet.rose` est la source UNIQUE du moteur auto-hébergé : le
correctif profite donc à Rose standard ET à Mini Rose. Représentation :

```
complexe  =  "c:" + re + "|" + im        (re, im : valeurs i:/r:/f:)
```

Aucune composante numérique ne contient `|` : découpage non ambigu. Un
imaginaire NUL se replie sur la partie réelle (`8+0i` → l'entier `8`).

| Endroit | Ajout |
|---|---|
| `eval_expr` | branche `(c re im)` (consomme les 2 composantes + `)`) ; `lit_nombre` accepte `-N`, `N.M`, `N/M`, `NeK` comme jeton littéral |
| `val_type` | `c` → `complexe` |
| `val_str` | `c` → `cx_texte` : `2+3i`, `4i`, `i`, `-i`, `2-i` |
| `val_add/sub/mul/div` | dispatch `cx_add/sub/mul/div` (arithmétique EXACTE en rationnels) |
| `val_neg`, `val_pow` | `cx_neg`, `cx_pow` (puissance entière par carrés successifs) |
| `call_prim` | `re`, `im`, `conj`, `modulus`, `arg` |
| `cx_*` | module exact sur carré parfait sinon 18 décimales (`cx_isqrt` Newton bigint) ; `arg` = atan2 décimal (4 réductions + série, échelle 10^18) |

### Preuve de parité

`/tmp/opencode/complexes/parite.rose` : 36 expressions (littéraux, sommes,
produits, quotients, puissances imaginaires, `re`/`im`/`conj`/`modulus`/`arg`,
`type`, repliements `8+0i`, `i*i`, `5i-5i`). Sortie identique ORACLE vs moteur
corrigé : **36/36**.

### Mesures

Ces mesures sont faites sur l'arbre au DÉBUT de la session
(`b07f845`), avec `fix26.elf` construit depuis `moteur_complet.rose` + ce
correctif :

- Build shardé (`scripts/build_shards.sh --c0 fix25.elf --shards 4 --par 4`) :
  460 s, ELF `fix26.elf` 4 077 901 o.
- `rose verif` (oracle) sur la source modifiée : `vérifié`.
- Batterie `tests_selfhost` (144 sources, nonces exécutables contre le cache
  de résultat) : **144/144 sorties identiques** au moteur de référence
  `base_engine.elf` (arbre courant d'alors, même build shardé, sans ce
  correctif) ; rc identiques (137 rc=0, 7 erreurs connues). Vs fix25 :
  143/144, seul `t35_factorielle` diffère — régression PRÉEXISTANTE de
  l'arbre (`20!` tronqué à 2^60), déjà documentée §Parité plus bas.

⚠ Depuis, HEAD a bougé (19 commits, dont `fd6cab4` « cadre par fonction ») :
sur HEAD, le correctif REBASÉ est sémantiquement identique mais le moteur
planté sur des programmes entiers SANS complexe. Ce n'est pas ce
correctif : voir la section « T. Fragilité d'émission » ci-dessous. Le
correctif est aussi fourni en diff contre `b07f845`
(`/tmp/opencode/complexes/complexes_b07f845.diff`).

### Divergences restantes connues (hors parité stricte)

| Cas | Moteur corrigé | Oracle |
|---|---|---|
| `modulus(2+3i)` | `3.605551275463989293` (18 décimales) | `3.605551275463989` (f64 le plus court) |
| `arg(2+3i)` | `0.982793723247328992` | `0.982793723247329` |
| `1/(2+3i)` | `0.[153846]-0.[230769]i` (exact) | `0.15384615384615385-0.23076923076923078i` |
| `-$a` | `-2-3i` | erreur « Unaire - sur un complexe » |
| `$a ^ 2` | `-5+12i` | erreur « Puissance sur une base complexe » |
| `$a == $a` | `vrai` | erreur « conversion vers entier impossible » |

Le moteur corrigé est EXACT (rationnels) là où l'oracle passe en f64 : les
décimales diffèrent au-delà de la précision f64. Artefacts :
`/tmp/opencode/complexes/` (diff, parite.rose, oracle.out/apres.out/avant.out,
batteries comparées).

## D. `supprimer(table, clé)` DÉTRUIT la table

```
$t = table(); inserer($t, "a", 1); supprimer($t, "a"); >> type($t)
```
self : `vide` ; oracle : `table`. Le chemin de mutation d'`exec_ops` écrit la
valeur de retour de l'appel dans la variable ; `call_prim` n'ayant pas de
branche `supprimer`, elle vaut vide → la table est ÉCRASÉE. Correctif :
implémenter `supprimer` dans `call_prim` (`tab_set` n'a pas de suppression :
ajouter `tab_del` ou reconstruire la table) ET n'écrire la mutation que si la
valeur rendue n'est pas vide.

## E. Comparaison de listes et de tables : TOUJOURS égales

`val_cmp` ne gère que i/s/b et les numériques ; pour tout autre tag il
retombe sur `retour 0`. Donc `[1,2] == [1,3]` → `vrai`, `[1,2] != [1,3]` →
`faux` (oracle : `faux` / `vrai`). Correctif : comparer les listes élément par
élément (`lst_len`, `lst_get`, `val_cmp` récursif) et les tables par
clés/valeurs.

## F. `rat_dec` : affichage faux de TOUT négatif non entier (bug PARTAGÉ avec l'oracle)

`>> -1/2` → `-1.5`, `>> -1/10` → `-1.1`, `>> -35/8` → `-5.375` :
l'oracle fait EXACTEMENT pareil (mesuré), donc ce n'est pas une divergence
self, mais c'est FAUX (-0.5, -0.1, -4.375). Cause exacte dans `rat_dec` : le
signe est retiré, la partie entière calculée sur la valeur POSITIVE, puis

```
si ($sgn != "" et $rem != 0) { $ip = $ip + 1 }
$ip = badd($ip, "1")   # variante de la voie bigint
```

ce qui ajoute 1 à la partie entière de tout négatif non entier. Preuve locale
sur le MÊME moteur (`/tmp/opencode/audit_prim/preuve_rat_dec.rose`, ancienne
vs corrigée) :

```
attendu -0.1   ancien -1.1   corrigé -0.1
attendu -0.5   ancien -1.5   corrigé -0.5
attendu -4.375 ancien -5.375 corrigé -4.375
attendu 0.1    ancien 0.1    corrigé 0.1
attendu 4.375  ancien 4.375  corrigé 4.375
```

Correctif : SUPPRIMER les deux lignes `+ 1` (voie rapide et voie bigint) ;
`$sgn + $ip + "." + $frac` avec `$ip` = quotient tronqué de la valeur absolue
est correct. L'oracle 0.1.93 étant lui-même faux, il ne peut pas servir de
référence sur ce point.

## G. Littéral flottant négatif passé en ARGUMENT : `(f --0.5)`

```
>> chaine(-0.5)        self "0/2"        oracle "0" (lui aussi faux)
>> abs(-0.5)           self 0            oracle 0.5
>> partie_entiere(-0.5) self 0           oracle -1
>> entier(-3.9)        self -4.9         oracle -3
```

Preuve RIR : `chaine(-0.5)` → `(app chaine (f --0.5))` : DEUX moins. Le code
source l'écrit lui-même en commentaire (`lsrc_em_ast_expr`) :

> « Quand le texte replié porte deja un '-', le neg rend deux moins
> (ex. `moitie(-2.5)` -> `(f --2.5)`) »

Correctif : dans `lsrc_em_ast_expr`, ne PAS préfixer par `-` quand le texte
replié commence déjà par `-` (`retour "(f " + $un + ")"`). Attention : ne PAS
« corriger » `bnorm` en parité de signes (ce serait sémantiquement faux :
`--0.5` doit valoir -0.5, pas +0.5, car le second moins est un artefact
d'émission).

## H. `entier()` ne tronque pas

`entier(3.9)` = `3.9`, `entier(7/2)` = `3.5`, `entier("3.9")` = `3.9` ;
oracle `3`, `3`, `3`. Cause : `call_prim` fait `vi(bnorm(vpay(...)))` ;
`bnorm("39/10")` = `"39/10"` → étiqueté entier mais affiché comme rationnel
(le piège est déjà documenté dans le source pour `->`). Correctif : pour les
tags `r`/`f`, tronquer vers zéro (`bdiv(num, den)` puis, si num < 0 et reste
non nul, +1), et réserver `partie_entiere` au PLANCHER (oracle : `entier(-3.9)`
= -3 mais `partie_entiere(-3.9)` = -4).

## I. `fibonacci` décalé d'un cran

self `fib(3)=1`, `fib(4)=2`, `fib(10)=34` ; oracle `2, 3, 55`. `fib_big`
démarre `(a,b)=(0,1)` à `k=2` et boucle `k < n` : n-2 itérations = fib(n-1).
Correctif : `k = 1`.

## J. `puissance` / `^`

- exposant négatif : `puissance(2,-1)` = `0` (oracle `0.5`) ; `bpow` renvoie
  `"0"` dès `n < 0` ;
- base non entière : `puissance(2.5,2)` = `242064` (oracle `6.25`) : `bpow`
  reçoit `vpay` = `"5/2"` et `bmul` le traite comme des chiffres décimaux ;
- exposant fractionnaire : `2^0.5` = `1` (oracle `1.4142…`) : `val_pow` fait
  `entier(rat_dec($b))` puis un exposant entier.
Correctif : `val_pow` doit traiter les tags r/f (num/den : `(n/d)^k` =
`n^k / d^k`, exposant négatif = inverse, exposant fractionnaire = erreur ou
racine) au lieu de passer la chaîne `"n/d"` à `bpow`.

## K. `div` sur non-entiers

`0.1 div 0.2` self `0.5`, oracle `0` ; `3.5 div -1.25` self `-3.8` (affichage
de -2.8), oracle `-3`. `val_div_ent` retombe sur la division rationnelle pour
les non-entiers. Décider : plancher (oracle) ou documenter la division exacte.

## L. Divisions par zéro SILENCIEUSES

| Cas | Oracle | Self |
|---|---|---|
| `1 % 0` | PANIC Rust (bug oracle) | `1` |
| `1.0 div 0` | erreur | `0` |
| `12345678901234567890 ^ 98765432109876543210` | erreur « exposant démesuré » | `0` |

`bmod(x,"0")` et `val_div_ent(x,"0")` rendent 0 sans erreur. Correctif :
lever la même erreur que l'oracle (sauf pour `% 0` où c'est l'oracle qui doit
être corrigé).

## M. Tables : affichage incomplet

`>> table()` self `table`, oracle `[]` ; `>> $t` (a=>1) self `table`, oracle
`[a => 1]`. `val_str` branche `t` retourne littéralement `"table"`. Correctif :
parcourir les paires (`tab_len`, `tab_get`…) pour rendre `[clé => valeur, …]`.

## N. `chaine(flottant)` expose la représentation interne

`chaine(3.5)` self `7/2`, oracle `3` : les deux sont faux, le résultat attendu
est `3.5`. `call_prim` retire seulement un suffixe `/1`. Correctif : utiliser
le même formatage que `val_str` (branche f) pour les flottants.

## O. Modes : `argument()` / `nb_arguments()` décalés en `interprete`

Avec `rose prog.rose aa bb` : `nb_arguments()` = 2 et `argument(0)` = `aa`
(mode défaut, correct) ; en mode `interprete`, `nb_arguments()` = 3 et
`argument(0)` = le CHEMIN DU SCRIPT. Le chemin est compté comme argument dans
ce mode. Correctif : même découpage des arguments dans les deux modes.

## P. Laxisme silencieux sur les bornes (à spécifier)

| Cas | Oracle | Self |
|---|---|---|
| `[1,2,3][5]`, `[1,2,3][-1]` | erreur | vide |
| `"abc"[9]` | erreur | vide |
| `sous_chaine("abcdef",4,2)`, `(…,-1,3)` | erreur | `""` |
| `ordre("")` | erreur | `0` |
| `tampon_case(tampon(4),9)` | erreur | vide |
| `concatener([])` | erreur | `""` |
| `factorielle(-1)` | erreur | `1` |

Ce n'est pas forcément faux (un langage peut choisir la tolérance), mais rien
n'est documenté : à trancher.

## Q. `tampon`

Déjà section 3 de ce document (partiel). Mesures ajoutées : `type(tampon(1))`
= `vide` (oracle `tampon`), `longueur(tampon(4))` = `0` (oracle `4`),
`tampon_case` = vide, `chaine(octets("abc"))` = vide (oracle `abc`).

## R. Flottants exacts vs f64 (probablement par conception)

`0.1+0.2` self `0.3`, oracle `0.30000000000000004` ; `123456789.123456789`
self exact, oracle arrondi f64. Le self est en maths exactes (rationnels), ce
qui n'est pas un bug en soi, MAIS plusieurs opérations rendent un tag
`rationnel` là où l'oracle garde `flottant` (`type(0.1-0.2)` = rationnel), ce
qui expose les flottants au bug d'affichage F.

## S. Cas où l'ORACLE est le fautif (à re-vérifier sur un oracle plus récent)

| Cas | Oracle | Self | Verdict |
|---|---|---|---|
| `1 % 0` | PANIC | `1` | les deux faux (erreur attendue) |
| `(1/2)^2` | `1` | `0.25` | self juste |
| `1/2 == 0.5` | `faux` | `vrai` | self mathématiquement juste |
| `nb_chiffres(-123)` | `1` | `3` | self juste |
| `-7 ^ -2` | erreur « 0^exposant négatif » | `1/49` | self juste |
| `chaine(3.5)` | `3` | `7/2` | les deux faux (attendu `3.5`) |
| `-1/2` (affichage) | `-1.5` | `-1.5` | PARTAGÉ, les deux faux |
| `√2·√2` | `4` | `2` | self juste (l'oracle opère sur le radicande, §U) |
| `√2·√8` | `16` | `4` | self juste |
| `√2+√8` | `10` | `√18` | self juste |
| `√8−√2` | `6` | `√2` | self juste |
| `2·√2` | `4` | `√8` | self juste |
| `√8/√2` | `4` | `2` | self juste |
| `√2 == √2` | erreur de conversion | `vrai` | self juste |

Les lignes `√` sont mesurées sur le moteur corrigé (ELF E4, 12/12/2026).

## T. Fragilité d'émission sur HEAD : toute addition notable à `call_prim` casse `>> 1+2`

**Constat daté : 12/12/2026, HEAD `fd6cab4`** (« vitesse : boucle
canonique native, cadre par fonction 9 232 -> 1 616 o »). Ce n'est PAS un
bug de complexes : le programme qui plante (`>> 1+2`) n'en contient aucun.

Symptôme : un moteur construit par `scripts/build_shards.sh` depuis HEAD +
une addition d'une vingtaine d'opérations à `call_prim` (les branches
`re/im/conj/modulus/arg` du correctif complexes, par exemple) SEGFAUTE sur
`>> 1+2`, `$z = 5; >> $z * 2`, `type($z)`… Mesure gdb : au point de plantage,
`mcf_programme` vient de rendre une valeur NULLE (0) ; `longueur(0)`
déréférence alors l'adresse 0 (`ldr x2,[x1]` avec x1=0, routine native
`longueur`). Le programme entier `$z=5; >> $z*2` est replié par
`mcf_programme` ; c'est son retour qui est nul.

Témoins (même arbre, même chemin de build, sources dans
`/tmp/opencode/complexes/`) :

| Variante | Contenu ajouté | `>> 1+2` |
|---|---|---|
| `v0.rose` | 23 fonctions triviales | OK |
| `v1.rose` | mes 23 helpers complexes, AUCUN dispatch | OK |
| `v3.rose` | v1 + dispatch arithmétique (`val_*`) | OK |
| `v4.rose` | v1 + branche `(c re im)` d'`eval_expr` | OK |
| `v5d.rose` | v1 + UNE branche `re` dans `call_prim` | OK |
| `v5.rose` | v1 + les 5 branches `re/im/conj/modulus/arg` | **SEGFAUTE** |
| `v5e.rose` | idem, branches déplacées en FIN de `call_prim` | **SEGFAUTE** |
| `v5b.rose` | v5 + 64 octets de marge de cadre | **SEGFAUTE** (le +64 déplace l'échec, ne le corrige pas) |
| `v6.rose` | dispatch compact `cx_prim` (une seule branche) | **SEGFAUTE** |
| `v7.rose` | dispatch déplacé dans `eval_expr` | **SEGFAUTE** |

Preuves complémentaires : le code machine de `mcf_programme` est IDENTIQUE
(à la relocalisation près) entre `v5` (plante) et `v5d` (marche), et toutes
ses cibles d'appel se décalent d'une constante unique (2 920 octets) → aucun
appel mal patché dans cette fonction. Aucune des branches ajoutées n'est
exécutée par `>> 1+2` (vérifié : le RIR du moteur n'appelle jamais
`re/im/conj/modulus/arg`). La sortie change donc selon la seule MISE EN PAGE
du code émis.

Conclusion : fragilité latente de l'émetteur G5 de HEAD (probablement liée
au cadre par fonction de `fd6cab4`) ; à corriger dans l'émetteur avant
d'ajouter du code à `call_prim`. Le correctif complexes est validé sur
l'arbre d'avant ces commits (`b07f845`) : parité oracle 36/36 et
144/144 tests_selfhost (section C).

### Cause réelle (trouvée le 12/12) : espaces d'identifiants d'étiquettes qui se chevauchent

Ce n'est PAS le cadre par fonction de `fd6cab4`. Trois producteurs
d'étiquettes coexistaient dans l'émetteur :

| Producteur | Formule | Plage sur un ELF du moteur |
|---|---|---|
| runtime (`$g5_lctr`) | compteur | 0 .. quelques centaines |
| local (`g5_next`) | `(longueur($g5_code)+16)*64+k` | 1024 .. ~66 M |
| fonctions/opérations (`$lc` de `g5_parse`) | `50000000 + n` | 50 000 000 .. 50 029 041 |

Un ELF du moteur fait ~1,03 M de mots de code : `g5_next` dépasse donc
50 M et CHEVAUCHE la plage des étiquettes d'opérations. `$g5_lbtabs` étant
une table append-only où la dernière insertion gagne, une branche locale
pouvait être réécrite vers l'étiquette d'une opération d'une AUTRE
fonction.

Preuves (12/12/2026) :
- 6 branches de `mcf_programme` dans l'ELF `v5` visent hors de la
  fonction (ex. `b.ne` vers `0x71e3e4` au lieu du code d'allocation
  `0x6fb104`) ; dans la variante qui marche (`v5d`) les mêmes branches
  visent DANS la fonction (décalages relatifs 4, 0x1e, 4, 0xf8, 4, 0x188).
- ces 6 mots réécrits avec les décalages de `v5d` : `>> 7 * 6` rend 42 et
  `>> 1 + 2 + 3` rend 6.
- l'ELF reconstruit après correctif n'a AUCUNE branche hors fonction
  (v5 : 6, v5d : 10) et `>> 1+2`, `>> 7*6`, `>> 1+2+3` passent
  (`/tmp/opencode/build_fixlab/E1.elf`).

Correctif (commit `a3b7afe`) : trois espaces DISJOINTS documentés dans
`g5_parse` et `g5_next` — runtime sous ~1000 ; locales à partir de `1e9` ;
fonctions/opérations à partir de `1e12` (marge : 62 Go de code avant tout
chevauchement). Les deux bases sont multiples de 256, donc la distribution
des seaux de `$g5_lbtabs` est inchangée.

## U. Irrationnels `√n` : `racine` non câblée, affichage vide → CORRIGÉ (12/12/2026)

Constat : `>> racine(2)` n'affichait RIEN (le repli `$g5_RL[14]` rendait 0 ;
`type(racine(2))` = vide) et `racine(2) == racine(2)` rendait `vrai` par
accident (deux 0). `v_irr`/`tv_irr_*` existaient dans le moteur mais
n'étaient appelées nulle part.

Correctif (représentation « chaine » de l'interpréteur) : tag `q`, valeur
`"q:" + radicande` décimal. Un radicande carré parfait n'est jamais stocké
(il devient l'entier exact).
- `call_prim` : `racine` (carré parfait → entier ; sinon `q:n` ; radicande
  négatif conservé tel quel, comme l'affichage `√-4` de l'oracle) ;
- `val_type` → `irrationnel`, `val_str` → `√n`, `val_truth`, `val_neg` ;
- `val_cmp` : √x vs √y par radicands, √x vs k via x vs k² ;
- `val_add/sub/mul/div/pow` : arithmétique EXACTE quand le résultat reste
  représentable (√x·√y = √(xy), √x/√y = √(xy)/y, √x±√y si xy est un carré,
  k·√x = √(k²x), (√x)^(2m) = x^m…) ; sinon 0, comme la division par zéro ;
- front-end : `-`, `*`, `/`, `^` acceptent irrationnel (type résolu à
  l'exécution), comme `+` le faisait déjà.

Mesures sur le moteur corrigé : `racine(2)`=√2, `racine(8)`=√8,
`racine(4)`=2, `racine(9)`=3, `type`=irrationnel ; √2·√2=2, √2·√8=4,
√2+√8=√18, √8−√2=√2, √2−√2=0, 2·√2=√8, √2/√2=1, √8/√2=2, (√2)²=2,
(√2)³=√8.

Écarts à l'oracle 0.1.93 (voir aussi section S) : l'oracle convertit le
RADICANDE en f64 avant d'opérer, donc √2·√2 = 4, √2·√8 = 16, √2+√8 = 10,
√8−√2 = 6, 2·√2 = 4, √8/√2 = 4, et `√2 == √2` LÈVE une erreur. Le moteur
corrigé est mathématiquement exact là où l'oracle ne l'est pas.

## Correctifs prioritaires (ordre de gravité)

| # | Correctif | Où | Preuve |
|---|---|---|---|
| 1 | branche `afficher` | `call_prim` | section B (RIR) |
| 2 | branches des 67 primitives manquantes (commencer par racine/pi/fraction/cles/valeurs/saisir/supprimer/re/im/conj/modulus) | `call_prim` | section A |
| 3 | tag complexe complet — **FAIT** (tag `c`, 12/12/2026) | `val_*`, `eval_expr`, `call_prim` | section C |
| 4 | `supprimer` sans écraser la variable | `call_prim` + `exec_ops` | section D |
| 5 | comparaison listes/tables | `val_cmp` | section E |
| 6 | retirer les `+1` de `rat_dec` | `rat_dec` (2 endroits) | section F (prouvé) |
| 7 | pas de double moins à l'émission | `lsrc_em_ast_expr` | section G |
| 8 | `entier()` tronquant | `call_prim` | section H |
| 9 | `k = 1` dans `fib_big` | `fib_big` | section I |
| 10 | `val_pow` r/f et exposant négatif | `val_pow` | section J |

## Annexe : matrice complète (113 divergences, 63 oracle en erreur, 3 modes)

Colonnes : Oracle = rose 0.1.93 Rust ; Self = fix25.elf (mode par défaut) ;
`⏎` = fin de ligne. Le TSV brut est dans `/tmp/opencode/audit_prim/resultats.tsv`.

### Divergences (oracle ≠ self-host)

| Famille | Cas | Oracle | Self-host fix25 |
|---|---|---|---|
| A1. Littéraux et affichage des valeurs | `cplx_0_1i` | out=i⏎ | out=0⏎0⏎1⏎0⏎0⏎ |
| A1. Littéraux et affichage des valeurs | `cplx_2_3i` | out=2+3i⏎ | out=2⏎0⏎3⏎0⏎0⏎ |
| A1. Littéraux et affichage des valeurs | `cplx_2i` | out=2i⏎ | out=0⏎0⏎0⏎2⏎0⏎ |
| A1. Littéraux et affichage des valeurs | `cplx_8_0i` | out=8⏎ | out=8⏎0⏎0⏎0⏎0⏎ |
| A1. Littéraux et affichage des valeurs | `cplx_i` | out=i⏎ | out=0⏎0⏎0⏎1⏎0⏎ |
| A1. Littéraux et affichage des valeurs | `cplx_neg` | out=-2-3i⏎ | out=-2⏎0⏎3⏎0⏎0⏎ |
| A1. Littéraux et affichage des valeurs | `flt_grand` | out=123456789.12345679⏎ | out=123456789.123456789⏎ |
| A1. Littéraux et affichage des valeurs | `irr_0` | out=0⏎ | out=⏎ |
| A1. Littéraux et affichage des valeurs | `irr_2` | out=√2⏎ | out=⏎ |
| A1. Littéraux et affichage des valeurs | `irr_8` | out=√8⏎ | out=⏎ |
| A1. Littéraux et affichage des valeurs | `irr_9` | out=3⏎ | out=⏎ |
| A1. Littéraux et affichage des valeurs | `irr_neg` | out=√-1⏎ | out=⏎ |
| A1. Littéraux et affichage des valeurs | `tab_vide` | out=[]⏎ | out=table⏎ |
| A2. Opérateurs arithmétiques | `0.1 * 0.2` | out=0.020000000000000004⏎ | out=0.02⏎ |
| A2. Opérateurs arithmétiques | `0.1 + 0.2` | out=0.30000000000000004⏎ | out=0.3⏎ |
| A2. Opérateurs arithmétiques | `0.1 - 0.2` | out=-0.1⏎ | out=-1.1⏎ |
| A2. Opérateurs arithmétiques | `0.1 ^ 0.2` | out=0.6309573444801932⏎ | out=1⏎ |
| A2. Opérateurs arithmétiques | `0.1 div 0.2` | out=0⏎ | out=0.5⏎ |
| A2. Opérateurs arithmétiques | `12345678901234567890 / 98765432109876543210` | out=0.1249999988609375000142382812498220214843772247314452846908569339… | out=0.1249999988609375000142382812498220214843772247314452846908569339… |
| A2. Opérateurs arithmétiques | `2+3i * 1-1i` | out=2+2i⏎ | out=2⏎0⏎1⏎0⏎0⏎0⏎0⏎0⏎0⏎1⏎0⏎0⏎ |
| A2. Opérateurs arithmétiques | `2+3i + 1-1i` | out=3+2i⏎ | out=2⏎1⏎0⏎0⏎0⏎0⏎1⏎0⏎0⏎ |
| A2. Opérateurs arithmétiques | `2+3i - 1-1i` | out=1+2i⏎ | out=2⏎1⏎0⏎0⏎0⏎0⏎1⏎0⏎0⏎ |
| A2. Opérateurs arithmétiques | `2+3i / 1-1i` | out=2+2i⏎ | out=2⏎0⏎1⏎0⏎0⏎0⏎0⏎0⏎0⏎1⏎0⏎0⏎ |
| A2. Opérateurs arithmétiques | `3.5 * -1.25` | out=-4.375⏎ | out=-5.375⏎ |
| A2. Opérateurs arithmétiques | `3.5 / -1.25` | out=-2.8⏎ | out=-3.8⏎ |
| A2. Opérateurs arithmétiques | `3.5 ^ -1.25` | out=0.20888869877400706⏎ | out=0⏎ |
| A2. Opérateurs arithmétiques | `3.5 div -1.25` | out=-3⏎ | out=-3.8⏎ |
| A2. Opérateurs arithmétiques | `8+0i * 2+0i` | out=8⏎ | out=8⏎0⏎2⏎0⏎0⏎0⏎0⏎0⏎0⏎0⏎0⏎0⏎ |
| A2. Opérateurs arithmétiques | `8+0i + 2+0i` | out=10⏎ | out=8⏎2⏎0⏎0⏎0⏎0⏎0⏎0⏎0⏎ |
| A2. Opérateurs arithmétiques | `8+0i - 2+0i` | out=6⏎ | out=8⏎2⏎0⏎0⏎0⏎0⏎0⏎0⏎0⏎ |
| A2. Opérateurs arithmétiques | `8+0i / 2+0i` | out=8⏎ | out=8⏎0⏎2⏎0⏎0⏎0⏎0⏎0⏎0⏎0⏎0⏎0⏎ |
| A2. Opérateurs arithmétiques | `pow_frac` | out=1.4142135623730951⏎ | out=1⏎ |
| A2. Opérateurs arithmétiques | `pow_rat` | out=1⏎ | out=0.25⏎ |
| A3. Comparaisons et logique | `eq_rm` | out=faux⏎ | out=vrai⏎ |
| A3. Comparaisons et logique | `ne_ll` | out=vrai⏎ | out=faux⏎ |
| A5. Conversions | `ch_cplx` | out=2+3i⏎ | out=2⏎0⏎0⏎ |
| A5. Conversions | `ch_f` | out=3⏎ | out=7/2⏎ |
| A5. Conversions | `ch_irr` | out=√2⏎ | out=⏎ |
| A5. Conversions | `ent_39` | out=3⏎ | out=3.9⏎ |
| A5. Conversions | `ent_72` | out=3⏎ | out=3.5⏎ |
| A5. Conversions | `ent_ch_dec` | out=3⏎ | out=3.9⏎ |
| A5. Conversions | `ent_m39` | out=-3⏎ | out=-4.9⏎ |
| A5. Conversions | `flt_13` | out=0.3333333333333333⏎ | out=0.[3]⏎ |
| A6. afficher() | `b` | out=vrai⏎ | out= |
| A6. afficher() | `c` | out=2+3i⏎ | out= |
| A6. afficher() | `f` | out=3.5⏎ | out= |
| A6. afficher() | `i` | out=3⏎ | out= |
| A6. afficher() | `l` | out=[1, 2]⏎ | out= |
| A6. afficher() | `r` | out=0.[3]⏎ | out= |
| A6. afficher() | `s` | out=abc⏎ | out= |
| A7. Divers vague 2 | `cles` | out=[a, b]⏎ | out=⏎ |
| A7. Divers vague 2 | `flt_grand2` | out=1.2345678901234568e+17⏎ | out=123456789012345678⏎ |
| A7. Divers vague 2 | `long_tampon` | out=4⏎ | out=0⏎ |
| A7. Divers vague 2 | `lst_eq_diff` | out=faux⏎ | out=vrai⏎ |
| A7. Divers vague 2 | `lst_ne_diff` | out=vrai⏎ | out=faux⏎ |
| A7. Divers vague 2 | `saisir_entier` | out=42⏎ | out=⏎ |
| A7. Divers vague 2 | `saisir_flottant` | out=3.5⏎ | out=⏎ |
| A7. Divers vague 2 | `supprimer_effet` | out=[]⏎ | out=⏎ |
| A7. Divers vague 2 | `supprimer_retour` | out=vrai⏎ | out=⏎ |
| A7. Divers vague 2 | `tab_deux` | out=[a => 1, b => 2]⏎ | out=table⏎ |
| A7. Divers vague 2 | `tampon_pose` | out=65⏎ | out=⏎ |
| A7. Divers vague 2 | `valeurs` | out=[1, 2]⏎ | out=⏎ |
| A8. Primitives | `$t=table(); inserer($t,"a",1); >> $t` | out=[a => 1]⏎ | out=table⏎ |
| A8. Primitives | `$t=table(); inserer($t,"a",1); >> supprimer($t,"a"…` | out=vrai⏎ | out=⏎ |
| A8. Primitives | `abs(-0.5)` | out=0.5⏎ | out=0⏎ |
| A8. Primitives | `afficher_multi` | out=a⏎b⏎ | out= |
| A8. Primitives | `arg(2+3i)` | out=0.982793723247329⏎ | out=⏎0⏎0⏎ |
| A8. Primitives | `chaine(octets("abc"))` | out=abc⏎ | out=⏎ |
| A8. Primitives | `compter_premiers(0)` | out=0⏎ | out=⏎ |
| A8. Primitives | `compter_premiers(100)` | out=25⏎ | out=⏎ |
| A8. Primitives | `conj(2+3i)` | out=2-3i⏎ | out=⏎0⏎0⏎ |
| A8. Primitives | `conj(8+0i)` | out=8⏎ | out=⏎0⏎0⏎ |
| A8. Primitives | `e(10)` | out=e = \sum_{k=0}^{\infty} \frac{1}{k!}⏎e ≈ 2.7182818284⏎ | out=⏎ |
| A8. Primitives | `factorielle_rapide(10)` | out=3628800⏎ | out=⏎ |
| A8. Primitives | `fib(10)` | out=55⏎ | out=34⏎ |
| A8. Primitives | `fibonacci(10)` | out=55⏎ | out=34⏎ |
| A8. Primitives | `fraction(-2,4)` | out=-1.5⏎ | out=⏎ |
| A8. Primitives | `fraction(1,0)` | out=1⏎ | out=⏎ |
| A8. Primitives | `fraction(1,3)` | out=0.[3]⏎ | out=⏎ |
| A8. Primitives | `fraction(4,6)` | out=0.[6]⏎ | out=⏎ |
| A8. Primitives | `im(2+3i)` | out=3⏎ | out=⏎0⏎0⏎ |
| A8. Primitives | `modulus(3+4i)` | out=5⏎ | out=⏎0⏎0⏎ |
| A8. Primitives | `multifactorielle(6,2)` | out=48⏎ | out=⏎ |
| A8. Primitives | `nb_chiffres(-123)` | out=1⏎ | out=3⏎ |
| A8. Primitives | `nombre_e(10)` | out=e = \sum_{k=0}^{\infty} \frac{1}{k!}⏎e ≈ 2.7182818284⏎ | out=⏎ |
| A8. Primitives | `nombre_pi(10)` | out=π = 4\cdot\arctan(1/5) - \arctan(1/239)⏎π ≈ 3.1415926535⏎ | out=⏎ |
| A8. Primitives | `partie_entiere(-3.9)` | out=-4⏎ | out=0⏎ |
| A8. Primitives | `phi(10)` | out=φ = \frac{1 + \sqrt{5}}{2}⏎φ ≈ 1.6180339887⏎ | out=⏎ |
| A8. Primitives | `pi(10)` | out=π = 4\cdot\arctan(1/5) - \arctan(1/239)⏎π ≈ 3.1415926535⏎ | out=⏎ |
| A8. Primitives | `primorielle(5)` | out=30⏎ | out=⏎ |
| A8. Primitives | `puissance(2,-1)` | out=0.5⏎ | out=0⏎ |
| A8. Primitives | `puissance(2.5,2)` | out=6.25⏎ | out=242064⏎ |
| A8. Primitives | `racine(-4)` | out=√-4⏎ | out=⏎ |
| A8. Primitives | `racine(0)` | out=0⏎ | out=⏎ |
| A8. Primitives | `racine(16)` | out=4⏎ | out=⏎ |
| A8. Primitives | `racine(2)` | out=√2⏎ | out=⏎ |
| A8. Primitives | `racine(4)` | out=2⏎ | out=⏎ |
| A8. Primitives | `racine_decimales(2,10)` | out=14142135623⏎ | out=⏎ |
| A8. Primitives | `racine_decimales(4,10)` | out=20000000000⏎ | out=⏎ |
| A8. Primitives | `re(2+3i)` | out=2⏎ | out=⏎0⏎0⏎ |
| A8. Primitives | `sous_factorielle(5)` | out=44⏎ | out=⏎ |
| A8. Primitives | `super_factorielle(3)` | out=12⏎ | out=⏎ |
| A8. Primitives | `tampon_case(tampon(4),0)` | out=0⏎ | out=⏎ |
| A8. Primitives | `tampon_case(tampon(4),2)` | out=0⏎ | out=⏎ |
| A8. Primitives | `termial(5)` | out=15⏎ | out=⏎ |
| A8. Primitives | `type(2+3i)` | out=complexe⏎ | out=entier⏎0⏎0⏎ |
| A8. Primitives | `type(duree(5))` | out=chaine⏎ | out=vide⏎ |
| A8. Primitives | `type(millisecondes())` | out=entier⏎ | out=vide⏎ |
| A8. Primitives | `type(ms())` | out=entier⏎ | out=vide⏎ |
| A8. Primitives | `type(racine(2))` | out=irrationnel⏎ | out=vide⏎ |
| A8. Primitives | `type(tampon(1))` | out=tampon⏎ | out=vide⏎ |
| A8. Primitives | `type(temps())` | out=entier⏎ | out=vide⏎ |
| A8. Primitives | `type(time())` | out=chaine⏎ | out=vide⏎ |

### Oracle en erreur (comportement self-host à part)

| Cas | Oracle | Self-host |
|---|---|---|
| `-2/3 % 5/7` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Le modulo… | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Le modulo… |
| `-7 ^ -2` | rc=1 out= err=Rose : erreur — 0^exposant négatif⏎ | out=0.[020408163265306122448979591836734693877551]⏎ |
| `0.1 % 0.2` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Le modulo… | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Le modulo… |
| `1/2 % 0` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Le modulo… | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Le modulo… |
| `1/2 % 1/3` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Le modulo… | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Le modulo… |
| `1/2 / 0` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Division … | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Division … |
| `1/2 div 0` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] division … | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] division … |
| `12345678901234567890 ^ 98765432109876543210` | rc=1 out= err=Rose : erreur — exposant démesuré (la puissanc… | out=0⏎ |
| `2+3i % 1-1i` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Le modulo… | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Le modulo… |
| `2+3i ^ 1-1i` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Puissance… | out=3⏎0⏎1⏎0⏎0⏎0⏎0⏎0⏎0⏎1⏎0⏎0⏎ |
| `2+3i div 1-1i` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] div atten… | out=2⏎0⏎1⏎0⏎0⏎0⏎0⏎0⏎0⏎1⏎0⏎0⏎ |
| `3.5 % -1.25` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Le modulo… | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Le modulo… |
| `8+0i % 2+0i` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Le modulo… | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Le modulo… |
| `8+0i ^ 2+0i` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Puissance… | out=9⏎0⏎2⏎0⏎0⏎0⏎0⏎0⏎0⏎0⏎0⏎0⏎ |
| `8+0i div 2+0i` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] div atten… | out=8⏎0⏎2⏎0⏎0⏎0⏎0⏎0⏎0⏎0⏎0⏎0⏎ |
| `>> lire_texte("/tmp/opencode/audit_prim/nexist…` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 4] Attente d… | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Variable … |
| `abs(2+3i)` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] abs: un n… | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] abs: un n… |
| `abs(racine(2))` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] abs: un n… | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] abs: un n… |
| `afficher("x")` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Rien à af… | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Rien à af… |
| `argument_neg` | rc=1 out= err=Rose : erreur — index hors des limites des arg… | rc=1 out= err=Rose : erreur — index hors des limites des arg… |
| `arrow_ch` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 8] Attente d… | out=5⏎ |
| `arrow_ch_rat` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 10] Attente … | out=0⏎ |
| `arrow_ent` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 10] Attente … | out=3⏎ |
| `arrow_ent_neg` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 11] Attente … | out=-3⏎ |
| `arrow_ent_rat` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 10] Attente … | out=3.5⏎ |
| `arrow_flt` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 10] Attente … | out=0.[3]⏎ |
| `ch_oob` | rc=1 out= err=Rose : erreur — index hors des limites de la c… | out=⏎ |
| `concatener([])` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Liste vid… | out=⏎ |
| `div0` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] division … | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] division … |
| `ecrire_texte("/tmp/opencode/audit_prim/io1.txt…` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Rien à af… | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Rien à af… |
| `eq_cc` | rc=1 out= err=Rose : erreur — conversion vers entier impossi… | out=faux⏎0⏎0⏎2⏎0⏎3⏎0⏎0⏎0⏎ |
| `factorielle(-1)` | rc=1 out= err=Rose : erreur — factorielle trop grande⏎ | out=1⏎ |
| `fdiv0` | rc=1 out= err=Rose : erreur — division euclidienne par zéro⏎ | out=0⏎ |
| `flt_exp` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Variable … | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Variable … |
| `flt_exp_neg` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Opération… | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Variable … |
| `fmod0` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Le modulo… | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Le modulo… |
| `grand_pow_neg` | rc=1 out= err=Rose : erreur — 0^exposant négatif⏎ | out=0.[020408163265306122448979591836734693877551]⏎ |
| `joindre(["a"],"b")` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Rien à af… | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Rien à af… |
| `joindre([1,2],3)` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Rien à af… | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Rien à af… |
| `joindre([],1)` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Liste vid… | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Rien à af… |
| `lst_eq_ord` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Ordre lis… | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Ordre lis… |
| `lst_imbriq` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Listes de… | out=[[1, 2], [3]]⏎ |
| `lst_neg` | rc=1 out= err=Rose : erreur — index hors des limites de la l… | out=⏎ |
| `lst_oob` | rc=1 out= err=Rose : erreur — index hors des limites de la l… | out=⏎ |
| `lst_profond` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Liste hét… | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Liste hét… |
| `lst_vide` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Liste vid… | out=[]⏎ |
| `lstvide_type` | rc=-6 out= err=panicked at src/jit.rs:10131:36:⏎index out of… | out=[]⏎ |
| `min("a","b")` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] min: un n… | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] min: un n… |
| `mod0` | rc=-6 out= err=panicked at /rustc/58cf8f9c35b355199727627d07… | out=1⏎ |
| `neg_ch` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Unaire - … | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Unaire - … |
| `octets_abc` | rc=1 out= err=Rose : erreur — Un tampon ne s'affiche pas dir… | out=⏎ |
| `ordre("")` | rc=1 out= err=Rose : erreur — ordre attend une chaîne d'un s… | out=0⏎ |
| `pow_cplx` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Puissance… | out=1⏎0⏎0⏎2⏎0⏎ |
| `pow_zero_neg` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] 0^négatif… | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] 0^négatif… |
| `rat_s` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Conversio… | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Conversio… |
| `slash0` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Division … | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Division … |
| `slice_lst` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] sous_chai… | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] sous_chai… |
| `sous_chaine("abcdef",-1,3)` | rc=1 out= err=Rose : erreur — sous_chaine : bornes invalides… | out=⏎ |
| `sous_chaine("abcdef",4,2)` | rc=1 out= err=Rose : erreur — sous_chaine : bornes invalides… | out=⏎ |
| `tab_cle` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 6] Attente d… | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Variable … |
| `tab_litteral` | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 5] Attendu u… | rc=1 out= err=Rose : erreur — [Ligne 1, Colonne 0] Variable … |
| `tampon_4` | rc=1 out= err=Rose : erreur — Un tampon ne s'affiche pas dir… | out=⏎ |
| `tampon_case(tampon(4),9)` | rc=1 out= err=Rose : erreur — index hors tampon⏎ | out=⏎ |

### Modes (défaut vs interprete)

| Cas | Oracle | Self défaut | Self interprete |
|---|---|---|---|
| `nb_arguments` | out=2⏎ | out=2⏎ | out=3⏎ |
| `argument_0` | out=aa⏎ | out=aa⏎ | out=/tmp/opencode/audit_prim/cases/case.… |
| `argument_1` | out=bb⏎ | out=bb⏎ | out=aa⏎ |

---

# Réparation des 7 bugs prioritaires de l'audit (moteur_complet.rose) — 12/12/2026

**Périmètre.** Correctifs de `compilateur/moteur_complet.rose` uniquement, un par
un, dans l'ordre de gravité du rapport d'audit. Aucun fichier du dépôt n'est
modifié : les copies de travail et les diffs sont dans `/tmp/opencode/repare/`
(`diffs/` = un diff par bug, appliqués ensemble ils reproduisent exactement
`src/moteur_repare.rose`, vérifié par `patch`).

**Moteurs.** C0 = `/home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf`
(0.1.98, moteur auto-hébergé) ; oracle = `/home/clausake/Stefan/ROSE/rose/target/release/rose`
(0.1.93 Rust, fiable sauf mention contraire). Toutes les mesures sous
`systemd-run --user --scope -p MemoryMax=4G -p MemorySwapMax=0`.

**Preuve.** Le moteur réparé a été reconstruit depuis la copie corrigée avec
`scripts/build_shards.sh` (4 shards, C0 = fix25). Pour chaque bug : programme de
reproduction, sortie AVANT (fix25), cause, diff, sortie APRÈS (moteur réparé) et
attendu. Les fonctions pures ont en plus été extraites du moteur et exécutées
telles quelles (preuve locale avant le build, `precheck/math_test2.rose`).

**Piège du cache de résultat.** Le moteur mémoïse la sortie dans
`/tmp/opencode/trace_v3_<hash-source>-<args>.txt` : la clé est la SOURCE et les
arguments, PAS le binaire du moteur. Deux moteurs différents relançant la même
source relisent donc la sortie du premier (mesuré : après reconstruction, six
des sept bugs semblaient « non corrigés »). Toutes les mesures d'ici utilisent
des copies salées d'un commentaire unique par moteur et par test.

---

## 1. `rat_dec` : tout négatif non entier affiché faux (bug PARTAGÉ avec l'oracle)

### Repro

```rose
>> -1/2
>> -1/10
>> -35/8
>> 1/2
>> 1/10
>> 35/8
```

| Moteur | Sortie |
|---|---|
| fix25 | `-1.5  -1.1  -5.375  0.5  0.1  4.375` |
| oracle 0.1.93 | **identique** (même bug) |
| attendu (maths) | `-0.5  -0.1  -4.375  0.5  0.1  4.375` |
| moteur réparé | `-0.5  -0.1  -4.375  0.5  0.1  4.375` |

### Cause

`rat_dec` retire le signe, calcule `ip = |num| / den`, puis ajoute 1 quand le
signe est négatif et le reste non nul :

```rose
si ($sgn != "" et $fp_rem != 0) { $fp_ip = $fp_ip + 1 }   # voie rapide
si ($sgn != "" et $rem != "0") { $ip = badd($ip, "1") }    # voie bigint
```

`-1/2` devient ainsi `-(0+1).5 = -1.5`. La partie entière de la valeur absolue
est pourtant déjà le quotient tronqué : le signe se préfixe séparément.

### Correctif (`diffs/01_rat_dec.diff`)

Suppression des deux lignes `+1` (voie rapide entière et voie bigint).

### Preuve

L'oracle étant lui-même faux ici, la preuve est mathématique + locale sur le
MÊME moteur (`precheck/preuve_rat_dec.rose`, anciennement vs corrigé) :

```
attendu -0.1   ancien -1.1   corrigé -0.1
attendu -0.5   ancien -1.5   corrigé -0.5
attendu -4.375 ancien -5.375 corrigé -4.375
attendu 0.1    ancien 0.1    corrigé 0.1
attendu 4.375  ancien 4.375  corrigé 4.375
```

---

## 2. `supprimer(table, clé)` DÉTRUIT la variable (perte de données)

### Repro

```rose
$t = table()
inserer($t, "a", 1)
inserer($t, "b", 2)
supprimer($t, "a")
>> type($t)
>> longueur($t)
>> cle_existe($t, "a")
>> cle_existe($t, "b")
supprimer($t, "z")
>> type($t)
>> longueur($t)
>> supprimer($t, "b")
```

| Moteur | Sortie |
|---|---|
| fix25 | `vide 0 faux faux vide 0` (table et clé `b` PERDUES) |
| oracle | `table 1 faux vrai table 1 vrai` |
| moteur réparé | `table 1 faux vrai table 1 vrai` |

### Cause

`call_prim` n'a aucune branche `supprimer` : elle rend `v:` (vide). Or
`exec_ops` traite `supprimer` comme une mutation : il ÉCRIT la valeur de retour
dans la variable (`write_var(... $vv)`). La table est écrasée par le vide.

### Correctif (`diffs/02_supprimer.diff`)

- `tab_del(t, clé)` : même parcours que `tab_set`, mais la paire trouvée est
  omise et le compte décrémenté ;
- `call_prim` : branche `supprimer` rend le BOOLÉEN de l'oracle (`vrai` si la
  clé existait, `faux` sinon) pour le contexte expression ;
- `exec_ops` : pour une instruction `supprimer($var, clé)` seule, la variable
  reçoit la table DIMINUÉE (`tab_del`), jamais le booléen. Sur une liste (que
  l'oracle refuse) plus rien n'est détruit.

### Preuve

`tab_del`/`tab_set`/`tab_get`/`tab_has` extraits du moteur et exécutés sur
fix25 (`precheck/tab_test2.rose`) : table de 40 clés, suppression d'une clé du
milieu puis de la première et de la dernière, longueur et présence vérifiées,
mêmes sorties que l'oracle.

---

## 3. Comparaison de listes et de tables : TOUJOURS égales

### Repro

```rose
>> [1,2] == [1,3]
>> [1,2] != [1,3]
>> [1,2] == [1,2]
>> [1,2] == [1,2,3]
```

| Moteur | Sortie |
|---|---|
| fix25 | `vrai faux vrai vrai` |
| oracle | `faux vrai vrai faux` |
| moteur réparé | `faux vrai vrai faux` |

### Cause

`val_cmp` ne traite que `i/s/b` et les numériques ; tout autre tag retombe sur
`retour 0`, donc « égal ».

### Correctif (`diffs/03_comparaison_listes_tables.diff`)

- listes : longueurs, puis `val_cmp` récursif élément par élément ;
- tables : longueurs, puis pour chaque clé (`tab_cle_at`) présence dans
  l'autre table et `val_cmp` des valeurs ;
- types différents : non égaux (au lieu de 0).

---

## 4. Littéral flottant négatif en argument émis `(f --0.5)`

### Repro

```rose
>> abs(-0.5)
>> partie_entiere(-0.5)
>> chaine(-0.5)
>> entier(-3.9)
```

| Moteur | Sortie |
|---|---|
| fix25 | `0  0  0/2  -4.9` |
| oracle | `0.5  -1  -0.5  -3` |
| moteur réparé | `0.5  -1  -0.5  -3` |

### Cause

`lsrc_em_ast_expr` préfixait par `-` même quand le texte replié portait déjà le
signe : `-0.5` → `(f --0.5)`. Le second moins est un artefact d'émission (ce
n'est pas `-(-0.5) = +0.5`). `chaine()` exposait en plus la représentation
interne `0/2`/`7/2` au lieu du format décimal.

### Correctif (`diffs/04_litteral_flottant_negatif.diff`)

- n'ajouter `-` que si le texte replié n'en a pas déjà un ;
- `chaine(flottant)` passe par `val_str` (format décimal).

---

## 5. `entier()` ne tronque pas

### Repro

```rose
>> entier(3.9)
>> entier(7/2)
>> entier(-3.9)
>> entier("3.9")
>> partie_entiere(-3.9)
```

| Moteur | Sortie |
|---|---|
| fix25 | `3.9  3.5  -4.9  3.9  0` |
| oracle | `3  3  -3  3  -4` |
| moteur réparé | `3  3  -3  3  -4` |

### Cause

`call_prim` faisait `vi(bnorm(vpay(v)))` : `bnorm("39/10")` reste `39/10`,
étiqueté entier et affiché comme un rationnel.

### Correctif (`diffs/05_entier_troncature.diff`)

`ent_tronc(v)` ramène la valeur à un rationnel `num/den` (tags `r/f`, `i` portant
`p/q`, chaîne décimale via `vf`), puis `q = bdiv(num, den)` (PLANCHER) et
`q + 1` si `num < 0` et reste non nul = TRONCATURE vers zéro. `partie_entiere`
garde le plancher (oracle : `entier(-3.9) = -3`, `partie_entiere(-3.9) = -4`).

---

## 6. `puissance`/`^` faux et `fibonacci` décalé d'un cran

### Repro

```rose
>> puissance(2,-1)
>> 2^-1
>> puissance(2.5,2)
>> 2.5^2
>> (1/2)^2
>> 2^10
>> 10^-3
```

| Moteur | Sortie |
|---|---|
| fix25 | `0  0  242064  242064  0.25  1024  0` |
| oracle | `0.5  0.5  6.25  6.25  1  1024  0.001` |
| attendu (maths) | `0.5  0.5  6.25  6.25  0.25  1024  0.001` |
| moteur réparé | `0.5  0.5  6.25  6.25  0.25  1024  0.001` |

```rose
>> fibonacci(3)
>> fibonacci(4)
>> fibonacci(10)
```

| Moteur | Sortie |
|---|---|
| fix25 | `1  2  34` |
| oracle | `2  3  55` |
| moteur réparé | `2  3  55` |

### Cause

- `val_pow` : `bpow(vpay($a), entier(rat_dec($b)))`. `vpay(2.5) = "5/2"` est
  lu par `bpow` comme des CHIFFRES décimaux (`242064`) ; `bpow` rend `0` dès
  `n < 0`. De plus le dispatch de `^` court-circuitait `val_pow` pour un
  exposant entier.
- `fib_big` : `k = 2` alors que `(a,b) = (0,1)` à cet instant = `fib(1)` : la
  boucle faisait `n-2` itérations = `fib(n-1)`.

### Correctif (`diffs/06_puissance.diff`, `diffs/06b_fibonacci.diff`)

- `val_pow` raisonne sur `n/d` : `(n/d)^k = n^k/d^k`, inverse si `k < 0`,
  `0^négatif` = erreur explicite ; exposant fractionnaire `p/q` : racine
  q-ième EXACTE si elle existe (`4^0.5 = 2`), sinon erreur explicite (aucune
  approximation cachée) ;
- le dispatch `^` appelle toujours `val_pow` ;
- `fib_big` démarre à `k = 1`.

---

## 7. `afficher()` : no-op silencieux

### Repro

```rose
afficher("a")
afficher("b")
afficher(1)
```

| Moteur | Sortie |
|---|---|
| fix25 | (rien) |
| oracle | `a` `b` `1` |
| moteur réparé | `a  b  1` |

### Cause

Aucune branche `afficher` dans `call_prim` : la primitive retombe sur
`retour "v:"`.

### Correctif (`diffs/07_afficher.diff`)

`si ($name == "afficher") { si ($n >= 1) { show($a[1]) }; retour "v:" }`
(`show` est l'op dédiée utilisée par `>>`).

---

## Parité `tests_selfhost` (144 sources)

Moteur de référence = `base_engine.elf`, reconstruit depuis
`compilateur/moteur_complet.rose` NON modifié de l'arbre courant (même C0,
même `scripts/build_shards.sh`, même plafond mémoire), pour attribuer les
écarts aux seuls correctifs et non aux différences déjà présentes entre
fix25 et l'arbre courant.

Mesure (sources salées, cache de résultat contourné) :

```
TOTAL 144 ok=138 diverge=6 bloque=0
```

Les 6 divergences sont TOUTES l'affichage des rationnels négatifs, c'est-à-dire
le bug 1 corrigé (les 144 tests s'exécutent, rc identique) :

| test | avant (base) | après (réparé) | attendu (maths) |
|---|---|---|---|
| t07_rationnel_neg | `-3.[3]` | `-2.[3]` | `-7/3 = -2.[3]` |
| t23_div | `-4.5` | `-3.5` | `-7/2 = -3.5` |
| t241_rat_neg_calcul | `-3.[3]`, `-1.[428571]` | `-2.[3]`, `-0.[428571]` | `-7/3`, `3/-7` |
| g5b511_rat_calc_negatif | `…334.[3]`, `…910.[09]` | `…333.[3]`, `…909.[09]` | quotient tronqué |
| g5b606_rat_litteraux | `-…715.[285714]` | `-…714.[285714]` | idem |
| t242_rat_litteraux_grands | `-…715.[285714]` | `-…714.[285714]` | idem |

Hors correctifs : `t35_factorielle` diverge entre fix25 et l'arbre courant
(fix25 : `20! = 2432902008176640000` juste ; arbre courant ET moteur réparé :
`127058998962946048` = `20! mod 2^60`). Vérifié sur les deux moteurs de
l'arbre (base et réparé), c'est une régression PRÉEXISTANTE de l'arbre
courant, sans lien avec ces correctifs ; hors périmètre.

## Annexe : preuves complémentaires (cas étendus)

`/tmp/opencode/repare/sale/etendu.rose` (mêmes correctifs, autres cas) :

| expression | fix25 | réparé | attendu (maths) |
|---|---|---|---|
| `-1/3` | `-1.[3]` | `-0.[3]` | `-0.[3]` |
| `-123456789012345678901/7` | `-…272.[571428]` | `-…271.[571428]` | quotient tronqué |
| `[[1],[2,3]] == [[1],[2,4]]` | `vrai` | `faux` | `faux` |
| `$ta == $tc` (tables, valeurs ≠) | `vrai` | `faux` | `faux` |
| `$ta == $tb` (tables, ordre ≠) | `vrai` | `vrai` | `vrai` (ordre indifférent) |
| `entier(123456789012345678901/7)` | `…271.[571428]` | `…271` | troncature |
| `entier(-0.999)` | `-1.999` | `0` | `0` |
| `entier("2.5e3")` | `2.5e3` | `2500` | `2500` |
| `(-2)^-3` | `0` | `-0.125` | `-0.125` |
| `(4/9)^0.5` | `1` | `0.[6]` | `2/3` |
| `(8/27)^(1/3)` | `1` | `0.[6]` | `2/3` |
| `fibonacci(20)` | `4181` | `6765` | `6765` |

Artefacts (tous sous `/tmp/opencode/repare/`) :

| Élément | Chemin |
|---|---|
| Un diff par bug (appliqués ensemble = source réparée) | `diffs/*.diff` |
| Source réparée complète | `src/moteur_repare.rose` |
| Moteur réparé (ELF) | `engine_repare.elf` |
| Moteur de référence de l'arbre courant | `base_engine.elf` |
| Programmes de reproduction | `repro/b*.rose` |
| Sorties avant/après/oracle | `avant/`, `apres/`, `preuves/comparaison2.txt` |
| Preuve locale des fonctions pures (extraites, exécutées sur fix25) | `precheck/math_test2.rose`, `preuves/precheck_math.txt` |
| Parité 144 tests | `parite_base_vs_repare_final/` |

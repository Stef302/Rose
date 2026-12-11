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

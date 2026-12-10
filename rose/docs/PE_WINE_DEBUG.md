# Débogage des PE x64 sous Wine (qemu-x86_64)

État au 10/12/2026. Ce document consigne la cause EXACTE du plantage
« Unhandled illegal instruction » des petits PE produits par
`compilateur/emetteur_pe_x64.rose`, la preuve d'exécution sous Wine, et les
défauts voisins constatés mais NON corrigés ici.

## TL;DR

- La cause n'est PAS `x_patch` ni le calcul des offsets relatifs : un audit
  automatique de TOUS les sauts relatifs de `self.exe` (5 833 sauts) trouve
  **0 cible mal alignée**.
- La cause est dans `x_emit_print_val` (l'imprimeur de valeurs) :
  1. le test de tag est `x_cmp(0, 1)` = `cmp rax, rcx` : `rax` vient d'être
     copié de `rcx`, donc la comparaison est TOUJOURS égale et la branche
     « chaîne » est TOUJOURS prise, même pour un entier ;
  2. dans cette branche, `rcx` est masqué (`and rcx, -8`) mais c'est `rax`
     (non masqué) qui sert de base, et la longueur est lue à `[rax+16]`
     APRÈS avoir fait `add rax, 24`.
- L'octet `0x07` repéré à `0x1400044C0` est l'**immédiat de `and r10, 7`**,
  une instruction VOULUE (lignes 1150 et 1207 de l'émetteur : extraction du
  tag d'une valeur). Ce n'est pas un saut mal aligné.
- Après correctif : `>> 2+2` → `4`, `argument(0)` → `1`,
  `argument(1)` → `abc`, `nb_arguments()` → `2`, rc=0 partout.

## Environnement

Hôte aarch64. Wine amd64 prémonté, exécuté sous qemu-x86_64 :

```sh
W=/home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release/.preuve_exec_win
export QEMU_LD_PREFIX=$W/wine-amd64 WINEPREFIX=$W/wineprefix WINEDEBUG=-all
qemu-x86_64-static -L $W/wine-amd64 $W/wine-amd64/usr/lib/wine/wine64 MON.exe args...
```

Témoin positif : `cmd.exe /c echo CONTROL_OK` fonctionne.

## Reproduction (avant correctif)

Tous les PE sont produits par la même chaîne :
`fix23.elf rir emetteur.rose` → `fix23.elf aot-rir emetteur.rir -o emetteur.elf`,
puis `emetteur.elf programme.rir > programme.exe`.

| PE (source du programme) | args | rc | stdout du programme | message Wine |
|---|---|---|---|---|
| `a.exe` (`>> 2+2`) | – | 29 | (vide) | illegal instruction à `0x1400044C5` |
| `prog_new.exe` (`>> argument(1)` ; `>> nb_arguments()`) | `1 abc` | 29 | `bcll\0XD` (ordures) | illegal instruction à `0x1400044E5` |
| `c.exe` (`>> nb_arguments()`) | `1 abc` | 29 | (vide) | illegal instruction à `0x1400044C0` |

`prog_new.exe` reproduit EXACTEMENT le rapport initial : `0x07` à
`0x1400044C0`, faute à `0x1400044E5`.

## Analyse

### L'octet 0x07 n'est pas un saut mal aligné

Le désassemblage linéaire depuis une frontière sûre donne (a.exe) :

```
14000449d: 48 8b c1                  movq %rcx, %rax          # x_mov(0, 1)
1400044a0: 49 83 e2 07               andq $0x7, %r10          # xb(73);xb(131);xb(226);xb(7)
1400044a1: 48 39 c8                  cmpq %rcx, %rax          # x_cmp(0, 1)
1400044a4: 0f 84 05 00 00 00         je   0x1400044af
1400044aa: e9 66 00 00 00            jmp  0x140004515
1400044af: 48 8b 8d f8 ff ff ff      movq -0x8(%rbp), %rcx
1400044b6: 48 83 e1 f8               andq $-0x8, %rcx
1400044ba: 48 83 c0 18               addq $0x18, %rax
1400044be: 48 89 85 e8 ff ff ff      movq %rax, -0x18(%rbp)
1400044c5: 4c 8b 90 10 00 00 00      movq 0x10(%rax), %r10    # FAUTE
```

`and r10, 7` existe à l'identique pour d'autres valeurs (par ex. `x_emit_len`
ligne 1207, `x_emit_idx` ligne 1609) : c'est l'idiome d'extraction de tag.
`0x07` est son immédiat, pas un opcode.

### Audit de x_patch : aucun saut mal aligné

`audit_branches.py` (dans `/tmp/opencode/wine_dbg/`) désassemble un PE et
vérifie que chaque cible de saut relatif direct tombe sur un début
d'instruction :

```
a.exe             : 2667 instructions, 452 sauts  -> 0 mal alignés
a_fix2.exe        : 2669 instructions, 452 sauts  -> 0 mal alignés
prog_new.exe      : 2673 instructions, 455 sauts  -> 0 mal alignés
self.exe          : 35661 instructions, 5833 sauts -> 0 mal alignés
```

La formule de `x_patch` (`u32le($t - $i - 4)`, où `$i` est l'index du champ
rel32 et `$i+4` l'adresse de l'instruction suivante) est correcte, y compris
pour les `jcc` en `0F 8x` (deux octets d'opcode avant le champ).

### Cause réelle : x_emit_print_val

Ligne 2457 : `x_mov(0, 1)` met `rax = rcx`, puis `x_cmp(0, 1)` compare
`rax` à `rcx` : toujours égal, donc `je $Lstr` est toujours pris. Le chemin
entier (`x_sar_rax(3)`) est mort.

Dans `$Lstr` :
- `and rcx, -8` masque le tag dans `rcx`, mais c'est `rax` (non masqué) qui
  est utilisé ;
- `add rax, 24` est fait AVANT `x_ldq_rax(10, 16)` : on lit `[valeur+40]`
  au lieu de `[pointeur+16]`, et le tampon passé à `WriteFile` vaut
  `valeur+24` au lieu de `pointeur+24`.

Pour un entier (`4` = `32` étiqueté), `rax` vaut `56` et la longueur est lue
à `[72]` : le PE part ensuite dans `WriteFile` avec un tampon et une longueur
incohérents. Wine rapporte `STATUS_ILLEGAL_INSTRUCTION` à l'adresse du
`movq 0x10(%rax), %r10` (mesuré) ; le journal qemu, lui, montre une exception
vecteur `0xd` (#GP) (`check_exception old: 0xffffffff new 0xd`). Les deux
constats sont bruts, la classification exacte de Wine n'est pas creusée.

## Correctif (validé)

Un `x_cmp(a, b)` compare DEUX REGISTRES : il n'y a pas de forme immédiate.
Pour comparer un tag à une constante, il faut émettre `cmp r10, imm8`
(`49 83 fa ib` / `4d 83 fa ib`), comme le fait déjà `x_emit_truth`.

```diff
@@ -2454,14 +2454,14 @@
   $Lstr = x_new()
   $Lnum = x_new()
   $Lfin = x_new()
-  x_mov(0, 1); xb(73); xb(131); xb(226); xb(7)
-  x_cmp(0, 1)
+  x_mov(0, 1); x_mov(10, 1); xb(73); xb(131); xb(226); xb(7)
+  xb(73); xb(131); xb(250); xb(1)             # cmp r10, 1 (imm8)
   x_branch(132, $Lstr)
   x_branch(233, $Lnum)
   x_mark($Lstr)
-  x_mem(139, 1, -8); xb(72); xb(131); xb(225); xb(248); x_addi(0, 24)
-  x_mem(137, 0, -24)
+  x_mem(139, 1, -8); xb(72); xb(131); xb(225); xb(248); x_mov(0, 1)
   x_ldq_rax(10, 16); x_mem(137, 10, -32)
+  x_addi(0, 24); x_mem(137, 0, -24)
   xb(185); xb(245); xb(255); xb(255); xb(255)
   x_call_iat(0)
   x_mem(137, 0, -40)
```

`x_mov(0, 1)` en tête est conservé : le chemin entier (`sar rax, 3`) en a
besoin.

## Preuves après correctif (Wine, qemu-x86_64)

Reconstruit depuis la source PRISTINE + ce seul correctif
(`/tmp/opencode/wine_dbg/emetteur_final.rose` →
`emetteur_final.elf`), puis exécuté sous Wine :

| PE | args | rc | stdout | stderr |
|---|---|---|---|---|
| `a_final.exe` (`>> 2+2`) | – | 0 | `4` | (vide) |
| `b_final.exe` (`>> argument(0)`) | `1 abc` | 0 | `1` | (vide) |
| `c_final.exe` (`>> nb_arguments()`) | `1 abc` | 0 | `2` | (vide) |
| `d_final.exe` (`>> argument(1)`) | `1 abc` | 0 | `abc` | (vide) |
| `prog_final.exe` (`>> argument(1)` ; `>> nb_arguments()`) | `x abc` | 0 | `abc2` | (vide) |

`abc2` = `argument(1)`=`abc` puis `nb_arguments()`=`2` : la preuve demandée.

Le correctif est prêt à appliquer : `patch_print.diff` (en-têtes
`a/compilateur/emetteur_pe_x64.rose` / `b/...`, `patch -p1` ou `git apply`).
Aucun commit n'a été fait. `compilateur/emetteur_pe_x64.rose` n'a PAS été
modifié dans le dépôt.

## Autres défauts constatés (NON corrigés ici)

Ces points sont hors du périmètre du plantage initial et demandent chacun
leur propre preuve. Ils sont consignés avec l'état mesuré.

1. **`sous_chaine` est cassé en profondeur.**
   - `x_mem(139, 1, -8); and rcx, -8` puis `x_ldq_rax(...)` : `rax` n'a
     jamais été chargé depuis `rcx` (même classe que le point 2 ci-dessus).
     Avec `x_mov(0,1)` ajouté, le plantage se déplace.
   - `x_cmp(2, 240 / 224 / 192)` : `x_cmp` compare des REGISTRES ; `240`
     désigne `r8` (240 % 8 = 0, REX.R), pas la constante `0xF0`. Le test de
     longueur UTF-8 ne teste donc rien.
   - Même après ces corrections locales, `sous_chaine("abcdef", 1, 4)`
     n'imprime rien et `longueur(sous_chaine(...))` rend un entier absurde :
     il reste au moins un défaut de calcul (les bornes `o1`/`o2` et `src`
     construits en fin de fonction). Un vrai chantier.

2. **Étiquettes de dispatch jamais marquées.**
   `$x_truth_lbl`, `$x_lst_lbl`, `$x_idx_lbl` sont créés (`x_new()`) mais
   jamais `x_mark()`és : tout appel qui les vise se patche vers l'offset 0.
   Preuve : dans `e.exe` (`si x > 3 { ... }`), le `callq` de `x_truth` cible
   `0x140001000` = `$principal` → récursion infinie, rc=124 (timeout), aucune
   sortie. `$x_binop_lbl` vaut `0` et l'étiquette 0 se trouve marquée par
   accident sur le premier helper binaire : tous les opérateurs binaires
   appellent donc le même helper.
   Correctif probable : `x_mark($x_truth_lbl)` juste avant
   `x_emit_truth($h_truth)` (idem list/idx), et câbler le dispatch binaire.

3. **`x_cmp` utilisé avec des constantes** ailleurs : `x_cmp(11, 45)`
   (`x_emit_entier`, test du signe `'-'`) et `x_cmp(0, 127)`
   (`x_emit_caractere`, test ASCII) comparent à `r13`/`r15`. Le motif
   `x_cmp(reg, 0)` pour « comparer à zéro » n'est correct que si `rax`
   contient 0 au bon moment.

## Limites honnêtes

- Le PE complet (`rose.exe`, ~90 min de génération) n'a PAS été régénéré :
  la preuve finale sur le moteur complet revient au demandeur.
- Seuls les petits PE ci-dessus ont été exécutés sous Wine, un seul à la fois.
- Le correctif livré ne touche QUE `x_emit_print_val`. Il ne répare ni
  `sous_chaine`, ni `si/sinon`, ni les listes.
- `print_val` ne gère toujours que deux cas (entier / chaîne) ; une liste ou
  une table s'imprime comme un entier, comportement inchangé par rapport à
  l'existant.
- Les artefacts (PE avant/après, logs, diff) sont dans `/tmp/opencode/wine_dbg/`
  (dossier volatile).

---

# Suite du 10/12/2026 : helpers du runtime PE

## Point de départ

Le patch `print_val` ci-dessus a été appliqué, et les « dispatchs génériques »
ont été câblés (`$x_lst_lbl=$h_list`, `$x_idx_lbl=$h_idx`,
`$x_truth_lbl=$h_truth`, `$x_binop_lbl=$x_bin_lbl[0]`). Programme de contrôle :

```
>> 2 + 2
>> 10 * 3
$l = [7, 8]
>> $l[1]
$c = 0
si (3 < 4) { $c = 111 } sinon { $c = 222 }
>> $c
```

Mesuré : `430` puis blocage (rc=124) sur `$l[1]`.
(La forme exacte en une ligne avec `;` est refusée par le front-end Rose :
« Variable 'c' utilisée sans valeur » ; `$c = 0` avant le `si` est équivalent.)

## Défauts trouvés et corrigés

### D1. Le câblage tardif des dispatchs ne pouvait pas marcher

`$x_lst_lbl`, `$x_idx_lbl`, `$x_truth_lbl` sont lus par `x_eval` PENDANT
`x_compile_fonction`. Les affecter après l'émission des helpers ne change rien :
les champs `rel32` portent déjà l'ancien id (0). Preuve : `$principal` de
`m1.exe` appelait `0x140002ede` (premier helper binaire, seul label 0 marqué
par accident) au lieu de `h_list`.

Correctif : allouer `$h_truth`, `$h_idx`, `$h_list` AVANT la compilation des
fonctions et y aliasing les dispatchs. En plus, `x_eval` appelle désormais le
helper SPÉCIFIQUE de l'opcode : `x_call_lbl($x_bin_lbl[$code])` au lieu d'un
unique `$x_binop_lbl` (tous les opérateurs retombaient sur l'addition).

### D2. `make_str` sous-allouait son descripteur

Taille demandée = `2 × noct` arrondie ; il faut `24 + noct` (3 qwords + les
octets). Écrit 16 à 24 octets au-delà du bloc HeapAlloc : corruption de tas
latente. Correctif : `(noct + 31) & -8`.

### D3. `make_list` et le littéral de liste

- `x_mem(139, 1, -8)` charge le compte dans **rcx**, puis `x_addi(0, 8)`
  incrémente **rax** (jamais chargé) → capacité aléatoire → allocation
  énorme / boucle.
- le descripteur (32 octets) était alloué avec la capacité comme taille ;
- `rdx` (source des valeurs) n'était pas rechargé après les deux `HeapAlloc`
  qui l'écrasent → valeurs copiées depuis un pointeur mort ;
- le site d'appel passait `r9` comme nombre d'éléments au lieu du `$k`
  compté à la compilation (`x_movimm(1, $k)`).

### D4. `sous_chaine` réécrit

L'ancien code :
- `and rcx, -8` puis utilisait `rax` comme base (jamais chargé depuis rcx) ;
- chargeait `[rbp-88]` (pointeur des données) dans **r9** au lieu de **rcx**,
  alors que r9 est l'index d'octet ;
- testait la longueur UTF-8 par `x_cmp(2, 240/224/192)` : `x_cmp` compare des
  REGISTRES, donc contre r8 et non contre 0xF0/0xE0/0xC0.

Réécrit proprement (bornes a/b rognées, parcours d'octets, `o1`/`o2`, puis
`make_str(src=données+o1, ncp=b-a, noct=o2-o1)`). Les comparaisons de tête
UTF-8 sont maintenant des `cmp r11, imm32`.

### D5. `idx` réécrit

L'ancien code :
- comparait le tag à des registres (`x_cmp(10, 2)` = `cmp r10, rdx` = tag
  contre l'INDEX, `x_cmp(10, 3)` = contre rbx, `x_cmp(10, 1)` = contre le
  conteneur) ;
- utilisait `rax` non masqué comme descripteur ;
- faisait `sar rax, 3` sur le conteneur au lieu de l'index ;
- dans la boucle de table, rechargeait `r9` depuis la longueur à chaque
  tour → boucle infinie ;
- utilisait un pas de 4 octets pour des paires de 16.

Réécrit : test de tag par immédiat, branche liste (`[desc+24] + i*8`),
branche table (paires de 16 : clé +0, valeur +8), branche chaîne déléguée à
`sous(i, i+1)`.

### D6. Helpers binaires

- les tests de tag comparaient le tag au registre de VALEUR
  (`x_cmp(10, 1)` = `cmp r10, rcx`) au lieu de la constante 1 ;
- dans le chemin entier, l'opérande droite n'était jamais convertie :
  `cmp rax, r10` avec r10 encore étiqueté ;
- le chemin `et`/`ou` refaisait `shl 3` sur des booléens déjà étiquetés.

Réécrit avec des comparaisons immédiates et `sar r10, 3`.

### D7. Affichage du zéro

`$Lz` mettait `r10 = 1` (la LONGUEUR) au lieu de l'adresse du tampon ;
`WriteFile` recevait donc l'adresse 1 et n'écrivait rien. Correctif :
`lea r10, [rbp-97]` + longueur 1.

## Série de patches (ordre d'application)

Dans `/tmp/opencode/wine_dbg/`, à appliquer par `patch -p1` (ou `git apply`)
depuis la racine du dépôt, sur la version qui contient déjà `print_val` et le
câblage tardif :

1. `patch_01_dispatch_truth_list_idx_binop.diff`
2. `patch_02_make_str_taille.diff`
3. `patch_03_make_list_et_litteral.diff`
4. `patch_04_sous_chaine.diff`
5. `patch_05_idx.diff`
6. `patch_06_helpers_bin.diff`
7. `patch_07_print_zero.diff`

Vérifié : les 7 s'appliquent dans cet ordre sur une copie vierge et redonnent
exactement la source finale (`emetteur_final2.rose`), qui se compile
(`fix23.elf rir` + `aot-rir`).

## Preuves (sonde : `2+2`, `10*3`, `$l=[7,8]`, `$l[1]`, `si (3<4)`, `0`,
## `sous_chaine("abcdef",1,4)`)

Attendu final : `4 30 8 111 0 bcd` (concaténés : `43081110bcd`).

| état (cumul) | rc | sortie |
|---|---|---|
| base (avant série) | 124 (blocage) | `430` |
| + 01 dispatch/binop | 29 (plantage) | `430111` |
| + 02 make_str | 29 | `430111` |
| + 03 make_list | 29 | `430111` |
| + 04 sous | 0 | `430111bcd` |
| + 05 idx | 0 | `4308111bcd` |
| + 06 bin | 0 | `4308111bcd` |
| + 07 print zéro | 0 | `43081110bcd` |

Et le programme de contrôle du demandeur, à l'état final : `4308111`, rc=0.

## Limite restante

- Les TABLES restent cassées : `inserer` a la même famille de défauts
  (descripteur chargé dans rcx puis `rax` utilisé, compteur de boucle rechargé
  depuis la longueur → boucle infinie, pas de 4 octets pour des paires de 16).
  Mesuré : `$t = table(); inserer($t,"a",5); >> $t["a"]` → illegal instruction,
  rc=29, dans `h_inserer`. Hors du périmètre demandé.

---

# Suite 2 du 10/12/2026 : la famille TABLE

Point de départ : commit `953dbe9` (les 7 correctifs précédents appliqués).
Critère :

```
$t = table()
inserer($t, "a", 5)
inserer($t, "b", 7)
>> $t["a"]
>> cle_existe($t, "b")
>> $t["b"]
supprimer($t, "a")
>> cle_existe($t, "a")
```

Oracle natif (`rose run`) : `5\nvrai\n7\nfaux\n` (chaque `>>` ajoute un
saut de ligne ; le PE, lui, n'en ajoute pas : divergence PRÉEXISTANTE).

## Défauts trouvés et corrigés

### T1. `strcmp` faux dès qu'il sert

- `x_mov(10, 1); and rdx, -8` : masquait **rdx** au lieu de rcx ;
- `xb(233)` au lieu de `xb(225)` : émet `sub rcx, -8` (rcx += 8) au lieu de
  `and rcx, -8` ;
- longueur lue à `[rax+16]` alors qu'`rax` n'était jamais chargé depuis rcx ;
- sortie de préfixe commun : `sub rax, lenB` avec `rax` périmé.

Conséquence mesurée : `>> ("a" == "a")` rendait faux, `>> ("a" == "b")`
rendait vrai. Réécrit intégralement.

### T2. `inserer` / `cle_existe` / `supprimer`

Même famille de défauts dans les trois :
- descripteur : `and rcx, -8` puis utilisation d'`rax` jamais chargé ;
- compteur de boucle **rechargé depuis la longueur** à chaque tour
  (`mov r9,[rbp-n]` en tête de boucle) → boucle infinie ;
- paires de 16 octets lues avec un pas de 4 (`[arr + r9*4]`) ;
- la boucle d'insertion utilisait r9, écrasé par `strcmp` → compteur perdu.

Réécrits : paires de 16 (clé +0, valeur +8), compteur conservé, `r9` sauvé
autour de la comparaison, croissance ×2 (allocation, recopie, libération,
mise à jour des champs), décalage à la suppression.

### T3. Égalité des clés par POINTEUR

Les littéraux chaîne sont des descripteurs NEUFS à chaque évaluation :
`"a"` d'un `inserer` ≠ `"a"` d'un `$t["a"]`. Toutes les recherches échouaient
même avec T2 correct. Ajout de `xk_eq` : si les deux clés sont des chaînes
(tag 1), `strcmp` ; sinon comparaison brute. Utilisé par `inserer`,
`cle_existe`, `supprimer` et la branche table de `idx`.

### T4. Le helper binaire passait l'opérande gauche DEUX fois à strcmp

`x_mov(2, 1)` au lieu de `rdx = [rbp-16]`. Mesuré : `"a" == "b"` rendait vrai.

### T5. Booléens : vrai/faux au lieu de 1/0

Le moteur natif a une représentation booléenne distincte : `>> vrai` →
`vrai`, `>> 8` → `8`. Le PE n'avait aucun tag booléen. Ajout du tag 4 dans
l'espace des étiquettes (les entiers sont n<<3, tag 0 : pas de collision) :
`vrai = 12`, `faux = 4`. Mis à jour : `print` (affiche vrai/faux),
`truth` (tag 4 → charge la valeur), helpers binaires (`setcc` puis `or rax,4`),
`non`, littéraux `(b vraie|faux)`, `cle_existe`.

## Série de patches (ordre)

Depuis la racine du dépôt, `patch -p1` sur la version `953dbe9` :

1. `patch_table_1_strcmp.diff` (T1 + T4)
2. `patch_table_2_tables.diff` (T2 + T3, signatures et sites d'appel)
3. `patch_table_3_bool.diff` (T5)

Vérifié : les 3 s'appliquent dans cet ordre et redonnent exactement
`emetteur3_final.rose` (recompilée et rejouée sous Wine).

## Preuves Wine

Sonde : `"a"=="a"`, `"a"=="b"`, puis le critère table (inserer a/b,
`$t["a"]`, `cle_existe b`, `$t["b"]`, supprimer a, `cle_existe a`).

| état cumulé | rc | sortie |
|---|---|---|
| base `953dbe9` | 29 (plantage) | `00` |
| + 1 strcmp | 29 (plantage) | `10` |
| + 2 tables | 0 | `105170` |
| + 3 booléens | 0 | `vraifaux5vrai7faux` |

Le critère seul, à l'état final : `5vrai7faux`, rc=0 (oracle : 5, vrai, 7,
faux). Autres cas validés : croissance (9 clés → `$t[8]`=80, `$t[0]`=0),
suppression avec décalage (`a,c` retrouvés, `b` absent), mise à jour en
place (dernier `inserer` gagne), suppression d'une clé absente (sans effet).

## Limite restante

- `x_eval` ne gère pas le jeton `(c N K)` (variable locale dans une
  expression) : un `tant_que` en RIR (`bin < (c 0 1) (n 3)`) fait échouer
  l'émission (`X64 : forme non couverte : c`) → exe de 0 octet. Hors du
  périmètre table (les boucles ne sont pas nécessaires au critère).
- `>>` du PE n'ajoute pas de saut de ligne, contrairement à l'oracle natif.

---

# Suite 3 du 10/12/2026 : `(c N K)`, boucles et fonctions

Point de départ : commit `47419e7`.

## Correction d'analyse : `(c N K)` n'est PAS une variable locale

`(c N K)` est un **littéral complexe** `N + K·i`, produit par le
front-end (`lsrc_atom`, `moteur_complet.rose`) pour `i` (unité imaginaire,
`(c 0 1)`) et `4i` (`(c 0 4)`). Preuve : `rose run` affiche `i`, `4i`,
`2+3i`. Le `forme non couverte : c` observé venait d'un programme écrivant
`i` nu : le front-end l'a traité comme l'unité imaginaire, pas comme le
compteur (heuristique `lsrc_i_est_compteur`), d'où le jeton `c`.

Conséquence : le programme du critère, qui utilise `$s` et `$i` (slots
réels), **passait déjà** sur `47419e7` :

```
$s = 0 ; $i = 0
tant_que ($i < 5) { $s = $s + $i ; $i = $i + 1 }
>> $s
fn carre($x: entier) -> entier { retour $x * $x }
>> carre(7)
```

Mesures : `1049` (10 puis 49), rc=0 ; oracle `10\n49`.

## Formes voisines vérifiées

Programme en boucle/fonction ci-dessus, plus un RIR écrit à la main pour
les formes non-abstraites :

- `affect slot` / `affect_ast slot` : boucle du critère et RIR à la main ;
- `saut` / `saut_si_faux` (non-abstrait) : RIR `saut_si_faux 4 (bin < slot 0
  entier 3)` → `3`, rc=0 ;
- `appel` / `app` : `carre(7)` → `49` ;
- `tant_que` : `10`, rc=0.

## Correctif livré

`patch_loop_1_complexe.diff` : `x_eval` traite `(c R I)` comme un littéral
constant affichable - chaîne `"i"`, `"4i"`, `"2+3i"`, `"2-i"`, `"-i"` (forme
du moteur natif), ou entier `R` quand `I == 0`.

Avant : `>> i` → `X64 : forme non couverte : c`, émission rc=2, exe de
0 octet. Après : `>> i` et `>> 4i` → `i4i`, rc=0.

## Limites

- L'arithmétique sur ces littéraux n'est PAS l'arithmétique complexe
  (`i * i` ne donne pas `-1`) : la valeur est une chaîne. Le moteur natif,
  lui, a un vrai type complexe. L'émetteur ELF self-host ne gère d'ailleurs
  pas `(c ...)` du tout.
- `>>` du PE n'ajoute pas de saut de ligne (divergence préexistante).

---

# Suite 4 du 10/12/2026 : le PE du moteur complet, AV et lenteur

Point de départ : `d909e1d` + 11 patches. Le PE complet reconstruit
(`/tmp/opencode/win_build/rose.exe`, 2 773 504 o) donne, sur le runner
Windows natif : `rose.exe version` → `0xC0000005` (violation d'accès), sans
aucune sortie. Sous wine local : 99 % CPU pendant 30 min, jamais de
résultat. `rose.exe` sans argument et `>> 2+2` se comportent comme
`version` (l'initialisation est en cause, pas le dispatch `version`).

## Boucle ou lenteur ? Mesuré : LENTEUR sous wine

La journalisation qemu doit être lue par TOUS les process (wine re-exec le
PE via binfmt) : `-D fichier` est tronqué par chaque nouveau process, donc
`QEMU_LOG_FILENAME=/dev/fd/3` avec `3> >(cat >> log)` (fd hérité). Résultats
sur `rose.exe version` :

- `-d exec` (2 s) : 2 484 440 traces au total, dont **1 484 seulement** dans
  le moteur (`0x140…`), sur 723 PC distincts ; le PC moteur le plus exécuté
  l'est **48 fois**. Aucun PC ne boucle.
- `-d in_asm` (20 s) : 724 blocs moteur traduits, répartis sur tout l'image
  (0x140001000 → 0x1402a3cf7). Le moteur PROGRESSE.

Conclusion : sous wine, le temps part dans l'émulation qemu + les appels
Win32 (registre, tas, fichiers), pas dans une boucle du moteur. Avec
`WINEDEBUG=+relay`, la même exécution finit même par `ucrtbase.exit(0)` en
3 s (sensibilité au timing : non probant). C'est bien une AV spécifique au
PE/Windows.

## Le moteur ELF du même RIR fonctionne

`/tmp/opencode/win_build/moteur.elf version` → bannière, rc=0. La logique
Rose est saine : le défaut est dans le runtime/ABI spécifique au PE.

## Sondes de primitives (PE) et défauts corrigés

Sonde :

```
>> chaine(42) >> entier("123") >> "ab" + "cd"
$s = "x" ; boucle 100 × $s = $s + "y" ; >> longueur($s)
>> ordre("A") >> caractere(66) >> partie_entiere(7 / 2) >> 7 % 2 >> 2 ^ 10
```

Oracle : `42 123 abcd 101 65 B 3 1 1024`. Avant : plantage / valeurs
fausses ; après la série : `42123abcd10165B011024`, rc=0. Le `0` en 7e
position est `partie_entiere(7 / 2)` : le littéral est `(f 7/2)` (rationnel),
non représentable dans le runtime PE (voir limites).

Défauts corrigés (7 patches ordonnés) :

1. **concat** : `and rdx` au lieu de rcx (masquait le 2e opérande), base
   `rax` non masquée, taille `r8` au lieu de 24+noct1+noct2, champs [8]/[16]
   faux (2×noct2), espace d'ombre (cadre 96 → 128), et l'appel depuis le
   helper binaire passait `rdx = rcx` (`x_mov(2,1)`) au lieu de l'opérande
   droite. Mesure : `"a"+"b"` → `aa` avant, `ab` après.
2. **joindre** : descripteur pris dans rax non chargé ; taille du nouveau
   tableau `shl rax` sur le mauvais registre ; borne de copie relue depuis
   `rax` non chargé ; SIB de copie/écriture sur les mauvais registres
   (`rdx`/`r11` au lieu de `rax`) ; valeur finale relue dans `rdx` clobberé.
   Mesure : `joindre` 300 fois une liste → plantage avant, `301298298`
   (longueur 301, [299]=298) après.
3. **chaine** : test de tag comparé à la valeur, `div` sans `xor rdx,rdx`
   (#DE au 2e chiffre), zéro écrit avec `r10 = 1` (adresse 1) au lieu du
   tampon, `make_str` appelé avec `rcx = valeur` au lieu du tampon, et le
   test de signe écrasait `r10` (pointeur des chiffres) par le signe.
4. **entier** : lecture des octets sur le descripteur au lieu des données,
   test `cmp r11, 9` comparé à `r9`, signe perdu (r10 réutilisé) et testé sur
   le tag de la chaîne.
5. **ordre** : argument jamais sauvegardé dans le cadre (`[rbp-8]` lu
   vide) et adresse des données non masquée.
6. **caractere** : argument jamais sauvegardé, `sar rax` au lieu de
   l'argument, écriture à `[cp-64]` au lieu du tampon.
7. **partie_entiere** : lisait `[rbp-8]` jamais rempli, `and rdx` et
   `cmp rax, rax` (branche morte) ; renvoyait 0.

## Limites restantes (non corrigées)

- `(f 7/2)` (littéral rationnel) : le PE n'a pas de type rationnel ;
  `x_ent("7/2")` vaut 0. Hors périmètre.
- `(n --5)` : le RIR imprime `-5` en `--5` dans un argument d'appel, et
  `x_ent("--5")` vaut 0. Le moteur self-host ELF exécute `-5` correctement
  car il lit la SOURCE, pas le RIR : défaut de round-trip RIR en amont.
- L'AV du PE complet n'a PAS été reproduite sous wine dans le temps
  imparti : les PE réduits (niveaux 1 à 3 du graphe d'appels) terminent
  sans message d'AV (rc=29) ou sont trop lents. Le juge reste le runner
  natif. Les corrections ci-dessus suppriment sept causes réelles de
  plantage/ corruption mémoire du runtime PE ; elles sont nécessaires
  mais peut-être pas suffisantes pour l'AV finale.





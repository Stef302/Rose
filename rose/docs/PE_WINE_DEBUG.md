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

---

# Suite 5 du 10/12/2026 : incohérence `fe59e7e` tranchée

Constat : sur

```
$a = "a"
$b = "b"
>> $a + $b
```

le PE produit par l'émetteur « aux 7 patches » plante sous wine :
`Unhandled illegal instruction at address 000000014000182B`, rc=29,
aucune sortie.

## Ni (a) ni (b) : les patches ne sont pas dans la source du dépôt

`git show --stat fe59e7e` : le commit ne contient QUE
`rose/docs/PE_WINE_DEBUG.md` (+92 lignes). `compilateur/emetteur_pe_x64.rose`
est inchangé (md5 source `34c917eb…`), donc sans les 7 correctifs runtime.

Preuve décisive : recompiler l'émetteur DEPUIS LA SOURCE DU DÉPÔT par la
chaîne self-host (`fix23.elf rir` + `aot-rir`) redonne **exactement**
l'ELF du demandeur :

```
56a9fa08280245121b8a70f977c96953  emetteur.elf
```

L'émetteur du demandeur est donc bien celui de la source NON patchée.
Reproduction : `emetteur.elf cc.rir > cc.exe` → wine →
`illegal instruction à 0x14000182B`, rc=29. Désassemblage : dans `concat`,
juste après `callq alloc`, `movq %r10,(%rax)` : la taille avait été calculée
depuis `rax = r8` non initialisé (`x_mov(0, 8)`), `HeapAlloc` a échoué, `rax`
est invalide.

Hypothèse (a) réfutée : toutes mes preuves précédentes ont été faites avec
des émetteurs compilés par la MÊME chaîne self-host (`fix23.elf rir` +
`aot-rir`), jamais avec l'oracle `rose run emetteur.rose`.
Hypothèse (b) non nécessaire : les formes en jeu (`affect_ast slot`,
`bin + slot slot`) étaient déjà couvertes ; le plantage est entièrement
expliqué par l'ancien `concat`.

## Preuve exigée : self-host + source patchée → `ab`

7 patches appliqués à une copie de la source du dépôt
(`/tmp/opencode/wine_dbg/verif2/`), puis :

```
fix23.elf rir compilateur/emetteur_pe_x64.rose > emetteur_p.rir
fix23.elf aot-rir emetteur_p.rir -o emetteur_p.elf     # md5 c18d57a5…
emetteur_p.elf cc.rir > cc_patched.exe
wine cc_patched.exe  →  "ab", rc=0   (oracle : "ab")
```

## Diff prêt à appliquer

Les 7 patches déjà livrés, dans l'ordre, dans `/tmp/opencode/wine_dbg/` :

`patch_runtime_01_concat.diff`, `02_joindre`, `03_chaine`, `04_entier`,
`05_ordre`, `06_caractere`, `07_partie_entiere`.

Ils s'appliquent sur la source du dépôt actuelle et redonnent
`emetteur5_final.rose`. C'est le seul correctif : rien à changer dans la
chaîne self-host, qui compile correctement l'émetteur quand la source est
patchée.

---

# Suite 6 du 10/12/2026 : localiser l'AV du moteur complet

Point de départ : `f2d2c89` (7 patches réellement commités). L'exe complet
reconstruit avec l'émetteur validé (`md5 c18d57a5`) AV toujours sur le
runner Windows natif (`rose.exe version/info/aide` →
`0xC0000005`), sans sortie.

## Cause probable trouvée : `x_stq_rsp` encode une adresse de pile absurde

`x_stq_rsp($disp, $reg)` doit émettre `mov [rsp+disp], reg`. Il émettait :

- ModRM `148 + (reg%8)*8` : le champ registre est compté DEUX fois
  (148 contient déjà `reg=2`), donc `r10` devient `r12` ;
- SIB `0x2C` : index = rbp (101) au lieu de « aucun index » (100).

Résultat mesuré : `movq %r12, 0x20(%rsp,%rbp)` = écriture à
`rsp + rbp + 32` (≈ le DOUBLE de l'adresse de pile) :

```
140002e89: 4c 89 a4 2c 20 00 00 00   movq %r12,0x20(%rsp,%rbp)
```

Or `x_stq_rsp` sert pour le 5e argument et au-delà de CHAQUE appel
(`x_charger_args`) et pour l'argument `lpOverlapped` de `WriteFile`
(`print`, `ecrire_std`, `ecrire_file`). Sur Windows, l'adresse doublée tombe
hors de la pile mappée → violation d'accès au premier appel ≥5 arguments
ou à la première écriture. Sous wine, l'espace d'adressage étant différent,
l'écriture n'a pas planté : elle a corrompu la pile et bloqué.

Correctif (patch 08) :

```diff
-  xb(148 + (($reg % 8) * 8))
-  xb(44)                            # SIB: index=aucun, base=RSP
+  xb(128 + (($reg % 8) * 8) + 4)
+  xb(36)                            # SIB: index=aucun(100), base=RSP(100)
```

Preuve wine (`ecrire_bytes("/dev/stdout","Y\n")` puis `>> 1`) :
avant : rc=137 (timeout, rien) ; après : rc=0, `1` affiché.
Régression complète après correctif : `1049`, `5vrai7faux`, `abc2`,
`301298298`, `4308111`, sonde primitives rc=0.

## Analyse de $principal (initialisation)

Les ops 0..131 (avant dispatch) sont de la DONNÉE pure : listes, tables,
boucle `joindre` de 256 tables (ops 36-39), grosses concaténations (ops 30,
31), arguments (124-127) et `sc_horloge_secondes` (128). Aucun
registre / GetTempPathA / CreateDirectoryA / GetCurrentDirectoryA dans
l'initialisation : l'AV ne vient pas d'un appel Windows de démarrage mais
des helpers du runtime (joindre/concat/table/...) ou de `x_stq_rsp`.

## PE tracé prêt pour le runner

`/tmp/opencode/wine_dbg/moteur_trace.rir` = RIR complet avec 8 traces
`afficher_abstrait entier N` insérées dans `$principal` (les cibles de saut
sont renumérotées ; 438 sauts vérifiés, 0 erreur) :

| marqueur | op d'origine | signification |
|---|---|---|
| 9100 | 0 | entrée de $principal |
| 9101 | 64 | après le premier bloc d'init |
| 9102 | 124 | avant la mise en place des arguments |
| 9103 | 132 | début du dispatch de commande |
| 9104 | 133 | branche `aide` |
| 9105 | 136 | branche `version` |
| 9106 | 156 | branche `info` |
| 9107 | 1591 | fin de $principal |

`/tmp/opencode/wine_dbg/rose_trace.exe` est généré avec l'émetteur corrigé
(compilation longue). À tester sur le runner Windows :

```
rose_trace.exe version
```

Le dernier marqueur affiché sur stdout avant l'AV localise la zone :
9103 sans 9105 = AV dans le dispatch ; 9105 sans sortie = AV dans
`cli_banniere`/`ecrire_bytes` ; 9100 seul = AV dans l'initialisation.

Sous wine, un PE de niveau 0 (seul $principal réel, tout le reste en stubs)
a affiché `9100` puis s'est arrêté (rc=29) : la trace d'entrée fonctionne.

## Limites

- L'AV n'est PAS reproduite sous wine ; le mécanisme `x_stq_rsp` est fortement
  suspecté mais la preuve finale est le runner Windows.
- Le PE tracé est compilé avec l'émetteur incluant le correctif 08 : s'il ne
  plante plus sur Windows, c'est que 08 suffisait ; s'il plante, les
  marqueurs localisent.
- Les marqueurs s'affichent sans saut de ligne (`>>` du PE).

---

# Suite 7 du 10/12/2026 : incohérence du md5 56a9fa, et bugs de cadre de pile

## L'émetteur md5 56a9fa était compilé depuis une source sans les patches

Recompiler la source du dépôt (!) par `fix23 rir` + `aot-rir` a redonné
exactement `56a9fa08280245121b8a70f977c96953`. Ce n'est donc ni (a) (les
preuves ne venaient pas de l'oracle : elles utilisaient la même chaîne
self-host) ni (b) (formes RIR non couvertes) : à ce moment-là la source
n'avait pas encore les 7 correctifs.

État actuel : la source du dépôt (`5c2ce50`, 7 correctifs + `x_stq_rsp`)
recompilée par self-host donne `md5 1b906091228427af7a5297456dc387cc`, et
la sonde :

```
$a = "a"
$b = "b"
>> $a + $b
```

produit sous wine `ab`, rc=0. Avant (source non patchée, md5 56a9fa) :
`illegal instruction à 0x14000182B`, rc=29, aucune sortie (dans `concat`,
`movq %r10,(%rax)` juste après `callq alloc`, taille calculée depuis
`rax = r8` non initialisé).

## Nouveaux défauts trouvés en traçant l'AV (patchs 09 et 10)

Tracé dense de `$principal` : une trace `afficher_abstrait entier 92NN`
après chaque op. Résultat : boucle 36-39 correcte (255 tours), puis
plantage à l'op 51.

- **Cadre de pile fixe (688 o)** : `x_slot_off(k) = -(16+8k)` ; pour
  `$principal` (281 slots) le slot 280 tombe à -2256, SOUS `rsp`
  (`sub rsp, 688`) → les appels écrasent les slots. Mesuré avec
  `n_slots 100` : `affect slot 99 = 7 ; ecrire_bytes(…) ; afficher slot 99`
  → `6` au lieu de `7`. Correctif : `x_frame_fn($f) = max(8*n_slots+48, 2048)`.
- **Scratch de liste** : `x_bin_off(d) = -(144+64d)` et les éléments de liste
  s'empilaient VERS le haut (`+8k`) : au-delà de 18 éléments on traversait
  `rbp` (literal de 50 éléments dans l'init). Correctif : réserve de 1024 o
  (`x_bin_off(d) = -(144+1024+64d)`). Mesuré : `[1..50]` → `$l[0]=1`,
  `$l[49]=50`, `longueur=50`.
- **`h_free`** : `x_mov(2, 0)` = `mov rdx, rax` : `dwFlags` recevait le
  pointeur de tas au lieu de 0. Correctif : `xor rdx, rdx`.

Effet mesuré sur le moteur réduit (niveau 0, `$principal` seul réel, tout le
reste en stubs) : avant, plantage après l'op 50 ; avec 09+10, il traverse
l'initialisation jusqu'à la mise en place des arguments (op 124) puis
dépasse le temps imparti (lenteur d'émulation), sans plantage.

## Diffs prêts à appliquer (sur `5c2ce50`)

1. `patch_runtime_09_free_flags.diff`
2. `patch_runtime_10_cadre_et_scratch.diff`

Vérifiés : appliqués dans l'ordre sur une copie vierge, ils redonnent
`emetteur6_final.rose` ; régression complète repassée sous wine avec ce
build (`1049`, `5vrai7faux`, `abc2`, `301298298`, `4308111`, `bcd`, `78`,
`111`, `222`).

## Limites

- La réserve de 1024 o est une constante : elle couvre des listes jusqu'à
  ~128 éléments et une profondeur d'expression raisonnable, pas un schéma
  général d'allocation du scratch.
- L'AV du runner Windows n'est toujours pas reproduite sous wine ; ces
  défauts de pile en sont des causes plausibles supplémentaires.

---

# Suite 10 du 10/12/2026 : AV à -1 dans ntdll — cause trouvée (prim_lbl)

ProcDump (runner) : LECTURE à `0xffffffffffffffff` dans ntdll, appelée depuis
le code Rose. Pile : +0x8be0c, +0x15aa5, +0x2a351b, +0x2a1c29, +0x2a232f,
+0x2a4d6d.

## Corrélation sur la vraie exe (18:21, /tmp/opencode/win_build/rose.exe)

- +0x8be0c : fin de la fonction Rose contenant
  `expr (app ecrire_bytes (s "/dev/stderr") (bin + (v msg) (s "\n")))`
  (ligne 4230 de moteur_complet.rir, un loggeur d'erreurs).
- +0x2a4d5d : petit wrapper qui appelle +0x2a34a0, lequel fait
  `CreateFileA(chemin, GENERIC_READ=0x80000000, FILE_SHARE_READ,
  OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL)` puis `GetFileSize` et `ReadFile`
  (IAT vérifiée : 0x2a6138=CreateFileA, 0x2a6150=GetFileSize,
  0x2a6140=ReadFile). C'est le chemin LECTURE pour une opération
  d'ÉCRITURE.

## Cause exacte

`x_prim_lbl` renvoyait :

```
si ($nom == "lire_texte")   { retour $prim_lire_lbl }     # jamais affecté -> 0
si ($nom == "ecrire_bytes") { retour $prim_ecrire_lbl }   # jamais affecté -> 0
```

alors que `main` crée `$prim_lire_texte_lbl` et `$prim_ecrire_bytes_lbl`.
Les deux noms retombaient donc sur l'étiquette 0, marquée par accident au
premier des deux corps émis (le corps LECTURE) : tous les appels
`lire_texte` ET `ecrire_bytes` exécutaient le code de lecture de fichier.
Sur Windows, `ecrire_bytes("/dev/stderr", …)` ouvre donc un chemin
inexistant, récupère un handle invalide (-1) et les appels ntdll sur ce
handle lisent à `0xffffffffffffffff` → AV. Cela explique aussi l'absence
totale de sortie.

## Preuve wine (émetteur compilé par le self-host)

Sonde `ecrire_bytes("Z:\\tmp\\…\\out2.txt", "XYZ")` puis `>> 1` :

| | rc | stdout | out2.txt |
|---|---|---|---|
| avant | 0 | `1` | absent |
| après | 0 | `1` | `XYZ` |

`lire_texte("Z:\\tmp\\…\\tl.txt")` → `hello` (rc=0) après.

## Diff prêt à appliquer

`patch_runtime_12_prim_lbl.diff` (2 déclarations + 2 lignes de `x_prim_lbl`),
appliqué sur la source du dépôt actuelle et vérifié.

## Limites

- `ecrire_bytes("/dev/stdout"/"/dev/stderr", …)` échoue encore (rc=1, rien
  d'écrit) : défaut distinct dans `x_emit_write_std`, non corrigé ici.
- Le mécanisme AV est cohérent avec la pile et les registres du dump, mais
  la frame ntdll exacte n'est pas reconstruite ; la preuve finale reste le
  runner natif.

---

# Suite 11 du 11/12/2026 : helper à 0x2a4ce0 = `quitter`, pas `free`

Exe dumpté : `/tmp/opencode/win_build/rose.exe`, md5
`3ff96146133cad2b9a5df886e60cacde` (identique à celui du ProcDump).

## Identification

`1402a4ce0` : `mov -0x8(%rbp),%rcx ; sub $-0x8,%rcx ; mov %rax,%rcx ;
callq *0x1419(%rip)` → cible `0x1402a6118` = IAT[2] = **ExitProcess**
(ImportAddressTableRVA 0x2A6108 vérifiée par llvm-readobj). C'est le
wrapper de la primitive `quitter`, PAS `h_free`.

## (a), (b) ou (c) ? → (c) : l'exe reflète fidèlement la source

La source actuelle contient littéralement :

```
} sinon si ($nom == "quitter") {
    x_mem(139, 1, -8); xb(72); xb(131); xb(233); xb(248); x_mov(1, 0)
    x_call_iat(2)
```

`xb(233)` = 0xE9 = groupe 1 /5 = **SUB** (et non AND, /4 = 0xE1). Il n'y a
donc aucune méscompilation de C0 : le `sub $-8` du dump est l'octet écrit
par la source. Les deux bizarreries (`sub` sur `[rbp-8]` jamais écrit)
sont SANS effet : `x_mov(1, 0)` écrase rcx par rax juste après.

Preuve reproductible : émetteur recompilé depuis la source du dépôt par
fix23 (rir+aot-rir), puis PE produit sur `quitter(3)` :

- motif `48 8b 8d f8ffffff 48 83 e9 f8 48 8b c8 ff 15` présent ;
- wine : code de sortie **24** (= 3 << 3, valeur étiquetée).

## Correctif (patch 13)

`x_sar_rax(3)` avant `x_mov(1, 0)` : code de sortie dé-taggé.

Après : ancien motif absent, `48 c1 f8 03 48 8b c8 ff 15` présent, wine →
`quitter(3)` sort en **3**. Patch `patch_runtime_13_quitter.diff` (s'applique
sur la source actuelle).

## Où est l'AV, alors ?

Elle est DANS le nettoyage d'ExitProcess (lecture à -1 dans KERNELBASE,
registres rcx/r8/r9 = pointeurs de pile) : état corrompu à la sortie du
processus, pas dans la logique du wrapper `quitter`.

Stress sous wine avec l'émetteur corrigé :
- 300 `inserer`/`supprimer` dans une table → `299vraivrai`, rc=0 ;
- 500 concaténations + `joindre` (croissances et libérations) → `13501`,
  rc=0.

Aucune corruption de tas reproduite sous wine. L'AV de sortie n'est donc
toujours pas expliquée ; piste restante : un handle/une structure Win32
laissée invalide par le moteur (registre, threads) que wine libère
autrement.

## Limites

- Le correctif 13 répare le code de sortie, pas l'AV de sortie.
- L'exe complet n'a pas été reconstruit ici (≈90 min).

---

# Suite 12 du 11/12/2026 : audit des débordements et espace d'ombre

Contexte : patch 13 commité (61516aa) ; l'AV reste dans le nettoyage
d'ExitProcess.

## Audit des tailles (angle 1)

Vérifié helper par helper : allocation vs écriture maximale.
- chaîne : `make_str` (noct+31)&-8 ≥ 24+noct ; `concat` (24+n1+n2+7)&-8 ;
  `chaine_lit` (24+nb+7)/8*8 ; `sous` → make_str. Toutes cohérentes.
- liste : descripteur 32 o ; tableau capacité×8 ; `joindre` recopie len puis
  écrit à len ; croissance ×2. Cohérent.
- table : descripteur 32 o, tableau capacité×16 ; `inserer` croissance ×2,
  recopie n, écrit la paire n. Cohérent.
- `pathbuf` alloue noct+1 et écrit noct+1 (NUL) ; `scan`/`argument` écrivent
  au plus strlen ; `print` et `chaine` restent au-dessus de leur zone d'ombre.
Aucun débordement résiduel identifié par cette lecture.

## Défaut restant trouvé : valeurs vivantes dans l'espace d'ombre

L'ABI Win64 réserve 32 octets à `[rsp, rsp+32)` que le CALLEE peut utiliser
pour déverser ses arguments. Quatre helpers y gardaient une valeur vivante
pendant un appel :
- `joindre` : −72 (nouveau tableau) pendant HeapFree (cadre 96 → ombre −96..−65) ;
- `inserer` : −104 (k) pendant strcmp (cadre 128) ;
- `cle_existe` : −72 (k) pendant strcmp (cadre 80) ;
- `supprimer` : −88 (k) pendant strcmp (cadre 112).

Sous wine les callees n'écrivent pas leur zone d'ombre, donc les tests
passent ; sous Windows ntdll peut y déverser ses arguments, ce qui écraserait
ces valeurs (compteur de boucle perdu, pointeur de tableau remplacé par du
garbage → corruption de tas). Correctif `patch_runtime_14_shadow.diff` :
cadres 96→128, 128→160, 80→112, 112→144.

Régression wine après correctif (émetteur recompilé par fix23) : `1049`,
`5vrai7faux`, `abc2`, `4308111`, `bcd`, `301298298`, `299vraivrai`,
`13501`, sonde primitives rc=0.

## Contournement TerminateProcess : NON fait (justifié)

L'IAT actuelle n'a ni GetCurrentProcess ni TerminateProcess. L'ajouter
impose de renuméroter une structure entièrement tassée et codée en dur :
ILT KERNEL32 96..232, ILT2 232..264, IAT 264..400, IAT2 400..432, table des
noms à 432 (19×24 → finit exactement à 888 = début des noms de DLL),
`$x_nkernel=16`, `$x_iat_size=168`, et les indices ADVAPI32 dérivés. Deux
imports de plus exigent de recalculer une dizaine de constantes
interdépendantes et de décaler les indices ADVAPI32. Trop invasif au regard
du risque ; non réalisé, comme la consigne le permet.

## Limites

- L'AV de sortie n'est toujours pas reproduite sous wine ; le correctif 14
  supprime une corruption latente réelle mais pas forcément l'AV.
- L'exe complet n'est pas reconstruit ici.

---

# Suite 13 du 11/12/2026 : info et exécution d'un programme

Runner (exe md5 fa67abce) : `version` et `aide` affichent puis AV à la
sortie ; `info` et `rose.exe essai.rose` n'affichent RIEN puis AV.

## Boucle wine sur PE réduit : info fonctionne sous wine

`red_after.exe` = `$principal` complet + `cli_info`, `cli_banniere`,
`cli_aide`, `sc_horloge_secondes` réels (1326 stubs), avec un marqueur
`afficher_abstrait entier` APRÈS chaque op 118..168 (donc jamais sauté par
une cible de saut).

- `version` : marqueurs 94118..94135, puis la bannière, puis 94136.
- `info` : marqueurs 94118..94128, 94155, puis le texte info complet, puis
  94156.

Les deux empruntent le MÊME helper d'écriture (0x140057320 dans ce PE) ;
les seuls appels différents sont `cli_banniere` (0x14004172f) contre
`cli_info` (0x140041b89), deux constructeurs de littéral. Sous wine, info
s'affiche donc parfaitement : l'échec est spécifique à Windows.

## Le descripteur de cli_info est exact

Littéral RIR de cli_info : 420 points de code, 432 octets UTF-8. Le texte
imprimé par le PE entre les marqueurs 94155 et 94156 fait 432 octets et est
IDENTIQUE octet pour octet au littéral. Aucun débordement de descripteur.

## Ce qui reste

L'AV de `info` (et de l'exécution) n'est pas discriminable sous wine : le
chemin complet passe. Deux AV restent possibles et non tranchées :
- l'AV de sortie (commune aux 4 commandes) : `info` et `essai` n'affichent
  rien peut-être parce que leur sortie est écrite puis perdue lors de l'AV de
  sortie, ou parce que l'AV est antérieure ;
- une cause Windows seulement (contenu, console, handle).

Expérience discriminante proposée (à builder par le demandeur) : une
variante où `cli_info` renvoie une chaîne courte (« INFO »). Si `info`
affiche « INFO » puis AV, l'AV est celle de la sortie ; s'il n'affiche
toujours rien, l'AV est dans le chemin de dispatch avant l'écriture.

## Limites

- Aucun diff prouvé pour ce point dans cette session : sous wine tout le
  chemin info (descripteur, écriture) est correct.
- L'exe complet n'est pas reconstruit ici.

---

# Suite 8 du 10/12/2026 : zone de l'AV entre 9102 et 9103

Runner Windows natif sur `rose_trace.exe` : `9100 9101 9102`, puis mort
(rc=8 = AV 0xC0000005).

## Correction du découpage : la zone est [op 124, op 136)

Le marqueur 9103 (posé avant l'op 132 d'origine) est INATTEIGNABLE : l'op 129
(`saut_si_faux 132`) saute justement à l'op 132, donc au-delà de la trace
insérée AVANT elle. Idem pour le cas sans argument (il part dans l'aide puis
`quitter`). La preuve du runner borne donc seulement : AV après 9102, et
avant 9105 (branche version). Zone réelle : ops 124..135 de $principal.

## Ce que fait la zone

```
0124 affect_ast slot 120 = (app nb_arguments)          # mc_n
0125 affect_ast slot 121 = (s "")                       # mc_cmd
0126 saut_si_faux_abstrait 128 (bin >= slot 120 entier 1)
0127 affect_ast slot 121 = (app argument (n 0))         # mc_cmd = argument(0)
0128 affect_ast slot 122 = (app sc_horloge_secondes)    # mc_t0
0129 saut_si_faux_abstrait 132 (bin == slot 120 entier 0)
0130 expr (app ecrire_bytes (s "/dev/stderr") (app cli_aide))
0131 expr (app quitter (n 1))
      132..135 : dispatch mc_cmd == "aide" / "version" / "help" / "info"
```

Accès mémoire : h_scan sur GetCommandLineA (deux fois), HeapAlloc +
make_str (argument(0)), GetTickCount64 + division (horloge), helpers
binaires `>=`/`==`, puis `strcmp(mc_cmd, littéral)`.

## Cause n°1: les slots 120-122 étaient SOUS rsp (patch 10)

`x_slot_off(120) = -(16+8*120) = -976`, alors que l'ancien cadre fixe était
688 o : les slots 120 à 280 étaient sous `rsp`. Or la zone elle-même appelle
`argument(0)` et `sc_horloge_secondes` : leurs cadres écrasent `mc_cmd`
(slot 121) et `mc_t0` (slot 122) ; le dispatch fait ensuite
`strcmp` sur un `mc_cmd` corrompu → AV.

Preuve (banc `iso_frame`, n_slots=100) : `affect slot 99 = 7 ;
ecrire_bytes(...) ; afficher slot 99` → `6` avant le patch 10, `7` après.
Si le PE testé sur le runner contient déjà le patch 10, cette cause est
écartée et il reste les autres.

## Ce qui a été écarté sous wine

- `h_scan` : testé avec des arguments pleins de barres obliques et de
  guillemets (`a\b`, `C:\x y`, `"q"`, `\\`, `x\"y`, `\`) et depuis un chemin
  d'exe contenant une espace (donc ligne de commande quotée avec des
  antislashs comme sous Windows) : résultats identiques à l'oracle natif.
- `argument(i)`, `nb_arguments()`, `chaine`, `entier`, `ordre`, `caractere`,
  `concat`, `joindre`, `sous_chaine`, tables : validés sous wine.

## RIR tracé plus fin, prêt à reconstruire

`/tmp/opencode/wine_dbg/moteur_trace2.rir` : marqueurs `93124`..`93135`
(5 chiffres : 93 + n° d'op) insérés AVANT CHACUNE des ops 124..135 (plus
`9100` à l'entrée). 438 sauts renumérotés et vérifiés indépendamment
(0 erreur). À reconstruire avec l'émetteur courant puis tester
`rose_trace2.exe version` sur le runner : le dernier marqueur affiché donne
l'op exacte de l'AV.

Mesure sous wine sur un PE réduit (niveau 0, $principal seul réel) :
`9100 93124 93125 93126 93127 93128 93129` puis poursuite lente sans AV en
90 s. Les ops 124..128 (nb_arguments, argument(0), horloge) s'exécutent donc
sans faute sous wine ; l'AV du runner n'y est pas reproduite.

## Limites

- L'AV n'est pas reproduite sous wine (GetCommandLineA, tas et adressage
  différents) ; le runner reste le juge.
- Le build complet du nouveau PE tracé n'est pas refait ici (≈90 min).

---

# Suite 9 du 10/12/2026 : blocage sous wine de la zone 129-132

Runner : `9100 93124 … 93129` puis AV. Sous wine, `rose_trace2.exe
version` affiche les mêmes marqueurs puis SE BLOQUE (600 s).

## Faits mesurés

- `(1 == 0)` → `faux` et `si (1 == 0)` → `222` : la comparaison de l'op 129 et
  son saut fonctionnent isolément.
- PE réduit `red_zone3.exe` ($principal complet + `cli_aide` +
  `sc_horloge_secondes` réels, 1328 stubs, marqueurs avant chaque op
  124..145) : `9100 93124 … 93129 93136 93137` puis blocage.
  Donc sous wine le flux dépasse l'op 129 (le saut EST pris), reconnaît la
  branche `version` (op 136) et atteint `quitter(0)` (op 137), puis se
  bloque dans la sortie du processus. Un PE minimal `>> 1 ; quitter(0)`
  sort proprement (rc=0) : le blocage vient de l'état accumulé/des threads
  à l'arrêt sous qemu, pas de `quitter` lui-même.
- `ecrire_bytes` et `quitter` ne sont donc pas bloquants en soi dans cette
  zone.

## Bug réel corrigé : opérandes de `et`/`ou`

Dans le helper binaire des opérateurs logiques, les opérandes étaient
chargés dans **RCX** avant `x_call_lbl($truth)`, alors que `truth` lit son
argument dans **RAX** : les deux appels testaient un registre arbitraire.

```diff
   x_mark($Llog)
-  x_mem(139, 1, -8)
+  x_mem(139, 0, -8)                        # truth attend son argument dans RAX
   x_call_lbl($truth)
   x_mem(137, 0, -56)
-  x_mem(139, 2, -16)
-  x_mem(139, 1, -8)
+  x_mem(139, 0, -16)
   x_call_lbl($truth)
```

Mesure : `si (vrai ou vrai) { >> 1 }` → `2` avant, `1` après. Patch
`patch_runtime_11_log_ops.diff` ; régressions repassées (`1049`,
`5vrai7faux`, `abc2`, `4308111`, `bcd`).

## Limites

- Un cas résiduel reste faux : `faux ou vrai` → faux (attendu vrai). Non
  expliqué à ce stade ; le chemin log émis est pourtant
  `truth(gauche) | truth(droite)` avec les bons slots.
- Le blocage réduit se produit à la sortie du processus (threads/synchro
  sous qemu), pas dans le code Rose de la zone ; l'AV Windows, elle, est
  antérieure au marqueur 9105. Le lien entre les deux n'est pas établi.
- Aucun fichier du dépôt modifié hors cette doc ; rien commité.









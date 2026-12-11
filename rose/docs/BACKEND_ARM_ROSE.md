# Backend ARM32/Thumb en Rose

_État daté du 11/12/2026, worktree `fork-rose-0198-release`. Aucun fichier du
dépôt modifié par ce chantier ; seul ce document est écrit dans le dépôt. Le
code vit dans `/tmp/opencode/arm_rose/` (volatil) : `arm_thumb.rose` (émetteur
autonome, 324 l.), `elf_nwa.rose` (conteneur `.nwa`, 258 l.),
`backend_universel_arm.patch` (229 l.) et les pilotes de test._

## 1. Ce qui est fait

| Livrable | État | Preuve |
|---|---|---|
| Famille `arm_thumb` (7) dans une COPIE de `backend_universel.rose` | fait | `git apply --check` OK sur le vrai fichier |
| 13 ops abstraites nouvelles (push/pop, cadre, cmp, sauts, movw/movt, svc, ldr/str sp) | fait | table d'encodeurs + `bu_arm_encode` |
| Encodeur Thumb 16 et 32 bits (Cortex-M7) | fait | octets IDENTIQUES à llvm-mc |
| Abaissement minimal à slots `[sp,#4k]` (prologue/épilogue, littéraux, add/sub, cmp, saut, svc) | fait | `at_demo`, `at_demo_exit` |
| Conteneur ELF32 ARM `ET_REL` `.nwa` écrit en Rose pur (7 sections, icône NWI LZ4) | fait | `nwlink nwa-name` → « Rose ARM », `nwlink nwa-bin` OK |
| Exécution réelle du Thumb émis | fait | qemu-arm : code de sortie 12 (calcul attendu) |

Ce qui n'est **pas** fait : aucun abaissement du RIR complet de Rose vers ARM,
aucun runtime Rose embarqué, aucune allocation de registres, aucune relocation
dans la couche backend. Voir §6.

## 2. Encodages Thumb couverts

Tous les encodages ont été recoupés avec `llvm-mc --triple=thumbv7
-show-encoding`, puis comparés octet pour octet aux assemblés Llvm.

| Instruction | Formulaire | Utilisation |
|---|---|---|
| `push {reglist, lr}` | `0xB400 + lr*256 + mask` | prologue |
| `pop {reglist, pc}` | `0xBC00 + pc*256 + mask` | épilogue |
| `sub sp, #n` / `add sp, #n` | `0xB080 + n/4` / `0xB000 + n/4` | cadre |
| `movs rd, #imm8` | `0x2000 + rd*256 + imm8` | petit littéral |
| `mov rd, rm` | `0x4600 + D + rm*8 + rd` | affectation |
| `adds/subs rd, rn, rm` | `0x1800`/`0x1A00 + rm*64 + rn*8 + rd` | addition, soustraction |
| `muls rd, rn, rd`, `ands`, `orrs`, `eors` | `0x4340`, `0x4000`, `0x4300`, `0x4040` | arithmétique/logique |
| `cmp rn, rm` | `0x4280 + rm*8 + rn` | comparaison |
| `ldr/str rt, [sp, #off]` | `0x9800`/`0x9000 + rt*256 + off/4` | slots |
| `ldr rt, [rn, #off]` / `str` | `0x6800`/`0x6000 + (off/4)*64 + rn*8 + rt` | mémoire générale |
| `b` / `beq` / `bne` | `0xE000 + imm11` / `0xD000` / `0xD100 + imm8` | sauts |
| `movw` / `movt rd, #imm16` | 32 bits, `0xF240`/`0xF2C0 + i*1024 + imm4` puis `imm3*4096 + rd*256 + imm8` | littéral 32 bits |
| `bl <off>` | 32 bits, `0xF000 + S*1024 + imm10` puis `0xD000 + J1*8192 + J2*2048 + imm11` | appel |
| `bx rm` / `blx rm` | `0x4700 + rm*8` / `0x4780 + rm*8` | retour / appel indirect |
| `svc #imm8` | `0xDF00 + imm8` | API EADK |

Le Cortex-M7 est Thumb uniquement : aucun encodage ARM (32 bits) n'est émis.

## 3. Preuves

### 3.1 Émetteur autonome = llvm-mc, octet pour octet

`at_demo()` (56 o) : prologue, cadre, 2 littéraux, add, sub, cmp, `beq`,
`svc #0x14`, épilogue.

```
Rose : f0b584b040f20204c0f20004009440f20304c0f200040194009c019d6419...
Llvm : f0b584b040f20204c0f20004009440f20304c0f200040194009c019d6419...
md5  : f646e11d370f2eb88852696aa0fdca5c  (les deux fichiers)
```

Désassemblage de la sortie Rose (GNU objdump, `force-thumb`) :

```
0: b5f0  push {r4, r5, r6, r7, lr}      1c: 1964  adds r4, r4, r5
2: b084  sub sp, #16                   1e: 9402  str r4, [sp, #8]
4: f240 0402  movw r4, #2              20: 9c02  ldr r4, [sp, #8]
8: f2c0 0400  movt r4, #0              22: 9d01  ldr r5, [sp, #4]
c: 9400  str r4, [sp, #0]              24: 1b64  subs r4, r4, r5
e: f240 0403  movw r4, #3              26: 9403  str r4, [sp, #12]
12: f2c0 0400 movt r4, #0              28: 9c03  ldr r4, [sp, #12]
16: 9401 str r4, [sp, #4]              2a: 9d02  ldr r5, [sp, #8]
18: 9c00 ldr r4, [sp, #0]              2c: 42ac  cmp r4, r5
1a: 9d01 ldr r5, [sp, #4]              2e: d002  beq 0x36
                                      30: df14  svc 20
                                      32: 2000  movs r0, #0
                                      34: b004  add sp, #16
                                      36: bdf0  pop {r4, r5, r6, r7, pc}
```

Littéral 32 bits `0x12345678` : `45f27864c1f234240094` =
`movw r4, #0x5678` ; `movt r4, #0x1234` ; `str r4, [sp, #0]`, identique à Llvm.
`bl +2` : `00f001f8`, identique à Llvm (`bl` de 4 octets, cible à +2).

### 3.2 Backend intégré = llvm-mc

`bu_traduire(bu_cible("arm_thumb"))` sur la même suite abstraite (62 o) :
md5 `d58fdb8e45ad31b6656578d8b3bcbe9a` des deux côtés (sortie Rose et
assemblé Llvm). Le profil passe par `bu_cible`, la disponibilité par
`$bu_encoder_table`, le dispatch par `bu_encode` : aucun nom d'architecture
dans `bu_traduire`.

### 3.3 Exécution réelle (qemu-arm)

Le code Thumb émis par Rose calcule `(2+3)-3 = 2` en slots, compare à
`slot0` (égal), saute ou non, ajoute 10, puis appelle `exit`. Lié comme
programme ARM Linux freestanding (`ld.lld`, `svc #0` avec `r7=1`) et exécuté
par `qemu-arm-static` :

```
qemu exit=12        # 2 + 10, valeur calculée par le code émis
```

Cela prouve la sémantique des octets émis (slots, `movw/movt`, add, sub,
ldr, cmp, branchement conditionnel, pile), pas seulement leur forme.

### 3.3 bis `main` d'app EADK

`at_main_nwa()` = `movw r2,#0xF800 ; movt r2,#0 ; movw r1,#320 ;
movt r1,#240 ; movs r0,#0 ; svc #0x14 ; b .` (20 o), identique à Llvm
(`4ff60002c0f2000240f24011c0f2f001002014dffee7`). `svc #0x14` est le
numéro mesuré de `eadk_display_push_rect_uniform` sur `eadk.o`. Le `b .`
final est obligatoire : le crt0 fait `b.w main`, un retour sauterait à une
LR invalide (même convention `void main` que l'exemple C officiel).

### 3.4 `.nwa` écrit en Rose, validé par l'outil officiel

`elf_nwa.rose` construit un ELF32 `ET_REL`, `EM_ARM` (40), drapeaux
`0x05000400` (EABI5, hard-float), sections `.text`, `.rodata.eadk_app_name`,
`.rodata.eadk_api_level`, `.rodata.eadk_app_icon`, `.symtab`, `.strtab`,
`.shstrtab`. L'icône est un NWI valide : RGB565 55×56 (rouge) empaqueté en un
bloc LZ4 littéral.

```
rose_arm.nwa : 6 832 o, sha256 f8ca4f2d2700124f6ea4db1bebd49bcdf27bf8fb147164c9b3423976b0134890
$ nwlink nwa-name rose_arm.nwa
Rose ARM
$ nwlink nwa-bin rose_arm.nwa rose_arm.bin
   (OK) rose_arm.bin : 6 320 o
en-tête .nwa : magie 0xDEC0BEBA | api 0 | nom 0x20 | icône 0x182A à 0x29
               | entrée 0x186C | taille 0x18B0 | magie de fin 0xDEC0BEBA
$ nwlink nwa-elf rose_arm.nwa rose_arm.elf
   _start (crt0) : b.w main ; main = les 20 octets émis en Rose
```

`nwa-bin` réussit parce que l'ELF fournit tout ce que le script de link
d'EADK réclame (`main`, nom, API, icône) ; le binaire est prêt à être
installé (`nwlink install-nwa`) ou déposé sur my.numworks.com. Aucune
calculatrice n'est branchée ici : la validation s'arrête à l'outil officiel
et au désassemblage.

## 4. Portabilité entre moteurs (mesurée, importante)

Les deux moteurs fournis ne partagent pas la sémantique des listes :

| Moteur | Mutation d'un paramètre liste | `$v = f($v, …)` | `$t = f($v, …) ; $v = $t` |
|---|---|---|---|
| oracle 0.1.93 | visible | **casse** | OK |
| C0 0.1.98 (`fix25.elf`) | **invisible** (copie) | OK | OK |

Conséquence : le style actuel de `backend_universel.rose` (mutations de
paramètres) tourne sur l'oracle mais pas sous C0 : mesure sur le fichier
d'origine, `bu_ajouter` + `bu_traduire` aarch64 → `ops=1 octets=4` (oracle)
contre `ops=0 octets=0` (C0). Ce n'est pas propre à ARM.

L'émetteur autonome de ce chantier est écrit pour les deux : les fonctions
ne mutent jamais un paramètre, elles rendent une liste neuve (`at_cat`), et
l'appelant fait l'affectation en deux temps. Sa sortie est identique sous
les deux moteurs (diff des stdout vide). C0 vérifie aussi la compilation AOT :
`fix25.elf aot prog.rose -o binaire` puis exécution du binaire reproduit
octet pour octet le `.nwa` et les binaires de l'oracle.

Autre piège mesuré : `ecrire_bytes(caractere(v))` écrit l'octet brut sous
l'oracle mais son UTF-8 sous C0 en mode interprété. Toute écriture binaire
passe donc par une fonction nommée `octet_brut` (nom intercepté par le
backend G5/AOT), et la preuve C0 se fait par `aot` ; l'interprétation C0
directe encode les octets ≥ 128 en deux octets.

## 5. Limites du backend ARM livré

- **Pas de relocations** : `bu_traduire` n'émet que des octets ; les sauts
  et appels prennent un déplacement déjà calculé. Les labels sont la
  responsabilité d'une couche d'abaissement (non livrée ici au-delà de la
  démo).
- **Portée des sauts** : `beq/bne` ± 256 o, `b` ± 2 Kio. Au-delà il faut
  `b.w`/`bl` (le `bl` 32 bits est implémenté, le `b.w` non).
- **Registres bas seulement** pour `adds/subs/muls/ands/orrs/eors/cmp/ldr/str`
  (r0–r7) ; `mov/movw/movt/bx/blx` acceptent r0–r15.
- **Pas de blocs `IT`** : pas de conditionnement d'une instruction
  arbitraire (on compare puis on saute).
- **Pas d'allocation de registres** : le pilote de démo utilise r4/r5 comme
  temps et les slots de pile pour les variables.
- **Pas de helpers 64 bits** (`__aeabi_ldivmod`, multiplication 64 bits) que
  le bigint de Rose exigerait.
- **Pas d'`.ARM.exidx`** ni de tables d'unwind.

## 6. Chemin restant vers Rose complet sur la calculatrice

Faits dimensionnants : Cortex-M7, Thumb, **256 Kio de SRAM** dont **32 Kio
de pile**, **≈ 220 Kio** utilisables pour une app `.nwa`, flash externe de
8 Mio (une app : quelques Mio). Mesures du dépôt : l'interpréteur Rose
arithmétique en C déjà produit pèse **1 966 o de `.text` et 123 o de `.bss`** ;
l'émetteur ARM de ce chantier produit un `.nwa` de **6 832 o de flash** et
n'utilise aucun tas à l'exécution.

Ce qui est fait : la couche d'instructions Thumb en Rose, le profil de cible,
le conteneur `.nwa`, et l'exécution vérifiée du sous-ensemble calculatoire.

Ce qui est possible à court terme (semaines) :

1. abaisser le RIR entier de Rose (arithmétique entière, variables, appels)
   vers les ops ARM : convention d'appel AAPCS, prologue avec alignement de
   pile 8, allocation de registres simple, labels/patch de sauts ;
2. ajouter les relocations ARM (`R_ARM_THM_CALL`, `R_ARM_ABS32`) à
   l'écrivain ELF pour référencer les stubs EADK par leur nom plutôt qu'un
   `svc` littéral ;
3. écrire une petite bibliothèque d'exécution (affichage, clavier) au-dessus
   d'EADK.

Ce qui demande des mois :

4. le runtime complet dans 220 Kio : valeurs (entier/rationnel/bigint),
   listes, chaînes, fonctions, et un GC sûr (`gc_rose.rose` fait déjà 243 l.
   en Rose, mais c'est un GC pour l'interpréteur hôte) ;
5. le bigint en précision arbitraire et les opérations rationnelles exactes
   (division longue, normalisation) : c'est le vrai mur mémoire, chaque
   valeur pouvant peser plusieurs centaines d'octets ;
6. la sémantique complète de `moteur_complet.rose` (≈ 27 900 l. pour le
   calcul formel multi-variables) : l'AST et les temporaires d'un calcul
   formel dépassent facilement 220 Kio ;
7. la validation matérielle : aucun simulateur Epsilon n'est construit ici
   (Qt ou emscripten requis), donc chaque étape ne se prouve que par
   désassemblage jusqu'à ce qu'une calculatrice soit branchée.

Verdict : le backend Thumb en Rose est un **début réel et prouvé** (octets
corrects, exécution qemu, `.nwa` accepté par l'outil officiel). Un Rose
complet sur calculatrice reste un chantier de plusieurs mois dominé par le
runtime bigint/GC dans 220 Kio, pas par l'encodeur ARM.

## 7. Reproduire

```sh
cd /tmp/opencode/arm_rose
# émetteur autonome (identique sous les deux moteurs)
cat arm_thumb.rose tests_arm.rose > prog_arm.rose && rose prog_arm.rose
# .nwa écrit en Rose
cat arm_thumb.rose elf_nwa.rose tests_elf.rose > prog_elf.rose && rose prog_elf.rose
/tmp/opencode/nwa/nwlink/bin/nwlink nwa-name rose_arm.nwa
# backend universel : appliquer la copie
cat backend_orig.rose tests_backend_arm.rose ... # voir prog_backend_arm.rose
# preuves Llvm
llvm-mc --triple=thumbv7 -filetype=obj attendu.s -o attendu.o
```

## 8. Extension du 11/12/2026 (soir) : mémoire étiquetée, liens, conditions multiples

_Portée : `compilateur/emetteur_thumb_arm.rose` et `compilateur/emetteur_nwa.rose`
étendus dans une COPIE (`/tmp/opencode/arm2/`, 599 et 299 lignes). Diffs prêts :
`/tmp/opencode/arm2/emetteur_thumb_arm.patch` et `emetteur_nwa.patch`
(`git apply --check` OK sur les vrais fichiers). Aucun fichier du dépôt modifié
hormis ce document. Moteur : C0 0.1.98 (`fix25.elf`), exécution par `aot`._

### 8.1 Ce qui est ajouté à l'émetteur

| Groupe | Nouvelles fonctions | Encodage |
|---|---|---|
| Mémoire immédiate | `at_ldr_imm`, `at_str_imm`, `at_ldrb_imm`, `at_strb_imm`, `at_ldrh_imm`, `at_strh_imm` | `0110x`/`0111x`/`1000x` imm5 rn rt |
| Mémoire indexée | `at_ldr_reg`, `at_str_reg`, `at_ldrb_reg`, `at_strb_reg`, `at_ldrh_reg`, `at_strh_reg` | `0101xxx` rm rn rt |
| ALU immédiate | `at_adds_imm`, `at_subs_imm` (T2 `imm3`, ou T1 `imm8` quand rd = rn), `at_adds_imm8`, `at_subs_imm8`, `at_cmp_imm` | `0001 110/111`, `0011 0/1`, `0010 1` |
| Décalages | `at_lsl_imm`, `at_lsr_imm`, `at_asr_imm` | `00000`/`00001`/`00010` imm5 rm rd |
| Divers | `at_adr`, `at_negs`, `at_bkpt`, `at_nop`, `at_mov_imm32` | `1010 0`, `0100 0010 0100`, `1011 1110`, `1011 1111` |
| Conditions | `at_bcs`, `at_bcc`, `at_bmi`, `at_bpl`, `at_bvs`, `at_bvc`, `at_bhi`, `at_bls`, `at_bge`, `at_blt`, `at_bgt`, `at_ble`, `at_bal` | `1101 cond imm8` |
| Saut long | `at_b_wide` | 32 bits `11110 S imm10` / `10 J1 1 J2 imm11` |
| Étiquettes | `at_pos`, `at_etiq`, `at_etiq_pos` | table de positions |
| Corrections | `at_ecrit_hw`, `at_patch`, `at_patch_un`, `at_patchs`, `at_align` | fixups `b`/`bcond`/`bl`/`adr`/`ldr` littéral |

Le correctif (`fixup`) tient dans UN entier — le langage n'a pas de tuple :
`p = type*10^7 + etiquette*10^5 + position*10 + condition`, et la correction rend
une liste NEUVE (`at_ecrit_hw`) : aucune mutation de liste, donc la règle de
portabilité mesurée en §4 s'applique (ici tout est exécuté sous C0 par `aot`).

### 8.2 Preuves d'encodage : octet pour octet avec llvm-mc

Cinq groupes assemblés par Llvm (`llvm-mc --triple=thumbv7`) et émis par Rose
sont IDENTIQUES (`cmp` = 0) :

| Groupe | Contenu | Taille | md5 |
|---|---|---|---|
| `mem.bin` | 6 accès immédiats + 6 accès indexés | 24 o | `b9462c8417746555ac7ef7cb25204eba` |
| `alu.bin` | adds/subs imm, cmp imm, lsl/lsr/asr, adr, negs, bkpt | 18 o | `24b859444a887008aa2db124ec85d96a` |
| `cond.bin` | les 14 conditions, même cible | 28 o | `3a8a529875b4a5565b6e75de52efee5f` |
| `bw.bin` | `b.w` 32 bits + 30 nops | 64 o | `807c884b2e40e7d9879b47903608bd1b` |
| `func.bin` | push/pop, `bl`, `bx lr`, `blx` | 16 o | `dc4dd346a8bbc14e31fa60322c0e8c46` |

### 8.3 Mini-programme : boucle + fonction liée + texte + svc EADK

`tests_mini.rose` assemble un vrai programme : `main` appelle `somme(10)` par
`bl`, `somme` fait une boucle (`cmp`/`beq`/`b`) et retourne par `pop {r4, pc}` ;
`main` copie un préfixe par `adr` + `ldrb`/`strb`, formate la valeur en décimal
par une boucle de soustractions, puis appelle `draw_string` EADK par la table
trampoline (`blx`) et termine par `svc #0x14` (affichage).

- Séquence : **68 instructions**, exactement la même que l'assemblage Llvm
  équivalent (`mini_hote.s`), instruction par instruction. Seule différence
  d'encodage : `adr` 16 bits (Rose) contre `add.w` (Llvm) pour la même adresse ;
  les cibles de branches diffèrent donc de 2 octets, et `ldr` littéral reste
  16 bits côté Rose parce que le pool est aligné sur 4 (voir 8.5).
- Exécution qemu-arm (ELF freestanding lié par `ld.lld`, stub de trampoline qui
  écrit la chaîne reçue) :
  `qemu-arm-static ./mini_hote.elf` → `somme = 55`, **code de sortie 55**
  (55 = 1+2+…+10 calculé par la boucle, sortie `exit(55)`).

### 8.4 `.nwa` régénéré en Rose, avec une vraie relocation

`emetteur_nwa.rose` accepte maintenant une relocation `R_ARM_ABS32` optionnelle
(`at_elf_nwa_rel`) : un symbole `_userland_trampoline_address` GLOBAL NOTYPE
indéfini, une section `.rel.text` (`SHT_REL`, `sh_link` = symtab, `sh_info` =
.text). Le littéral du `ldr` qui charge l'adresse de la trampoline est relogé.

```
$ nwlink nwa-name mini_eadk.nwa
Mini
$ nwlink nwa-bin mini_eadk.nwa mini_eadk.bin        (OK, 6 440 o, déterministe)
$ nwlink nwa-elf mini_eadk.nwa mini_eadk.elf        (OK)
$ llvm-readelf -r mini_eadk.nwa
00000070  00000502 R_ARM_ABS32  _userland_trampoline_address
$ llvm-objdump -d mini_eadk.elf   # littéral à 0x900018C0
   900018c0: 30 00 01 90    .word 0x90010030     # = _userland_trampoline_address
```

En-tête du binaire produit : magie `0xDEC0BEBA`, api 0, nom au décalage 32,
icône (taille 6 186 o, décalage 37), entrée 6 372, fin 6 440, magie de fin
`0xDEC0BEBA`.
`mini_eadk.nwa` : 7 052 o, sha256 `06b58b89c3c5622b38e0b0b34485984db034bb2d02414c956e1895ba07576a6c`.

Le MÊME fichier `.nwa` (mêmes octets validés par nwlink) exécuté sous qemu avec
un stub de trampoline affiche `somme = 55` puis boucle (code 124 = timeout,
attendu : `main` EADK finit par `b .`).

Honnêteté EADK : `eadk_display_draw_string` n'est PAS un `svc` mais la
trampoline d'index 0 (`epsilon/eadk/src/trampoline.cpp`) ; le seul svc
d'affichage est `svc #0x14` = `eadk_display_push_rect_uniform`
(`shared/ion/src/device/shared/drivers/svcall.h` : `SVC_DISPLAY_PUSH_RECT_UNIFORM 20`).
Le programme fait les deux.

### 8.5 Deux bugs réels trouvés par le désassemblage (et corrigés)

1. **Pool littéral non aligné** : `ldr rt, [pc, #imm8*4]` exige un déplacement
   multiple de 4 depuis PC aligné. Le littéral placé après un `b .`/`exit`
   tombait à `0x72` alors que PC valait `0x48` : `imm8 = 0x2A/4` tronqué → le
   `ldr` chargeait `0x990000DF` au lieu de l'adresse de la trampoline
   (segfault qemu). Corrigé en alignant le pool (`at_align`) avant le mot.
2. **`adds/subs #imm3` limité à 0..7** : la forme ALU T2 n'encode que 3 bits ;
   `subs r0, #10` devenait `subs r0, #2` et `adds r2, #48` devenait `adds r2, #0`
   (chiffres faux). `at_adds_imm`/`at_subs_imm` préfèrent désormais la forme
   courte T1 `imm8` quand rd = rn, et les formes `at_*_imm8` sont explicites.

Régression : `demo.bin` garde md5 `f646e11d370f2eb88852696aa0fdca5c`, et
`rose_arm.nwa` régénéré garde sha256
`f8ca4f2d2700124f6ea4db1bebd49bcdf27bf8fb147164c9b3423976b0134890`
(chemin sans relocation inchangé).

### 8.6 Le reste, chiffré honnêtement

- **Abaissement RIR** : le jeu abstrait compte **67 opérations**
  (`bu_noms_ops`) ; la famille 7 en porte **28** (15 communes + 13 spécifiques
  ARM), donc **39 sans encodeur ARM**. Mesure sur ce chantier :
  `fix25.elf rir prog_mini.rose` rend **110 fonctions, 756 opérations RIR,
  45 slots au maximum**, en 9 formes (`affect` 265, `affect_ast` 239,
  `retour` 82, `expr` 62, `saut_si_faux_abstrait` 36, `retour_abstrait` 29,
  `saut` 19, `saut_si_faux` 15, `afficher` 9) : c'est le volume réel qu'un
  abaissement ARM devrait couvrir pour CE mini-programme. L'abaissement RIR → opérations existe
  (`abaisser_nu.rose`, 979 l.) et couvre ~30 familles de mots-clés RIR
  (`affect`, `app`, `bin`, `saut`, `saut_si_faux`, `retour`, `param`, `slot`,
  `n_slots`, `globaux`, `lire_mem`, `ecrire_mem`, …). Ce qui manque n'est plus
  l'encodeur Thumb mais : convention d'appel AAPCS (prologue 8 octets alignés,
  r0-r3 pour les arguments, sauvegarde callee-saved), table de slots par
  fonction, et le runtime des valeurs taguées. Non chiffrable en octets tant
  que le runtime n'existe pas.
- **Allocation de registres** : aucune aujourd'hui (r4/r5 comme temps, le reste
  en slots `[sp,#4k]`). Un allocateur linéaire simple disposerait de r0-r12
  moins r9 (plate-forme) et r11 (FP), soit ~11 registres. Mais chaque valeur
  Rose est taguée (entier, rationnel, chaîne, liste, bigint) : le gain de
  l'allocateur restera marginal devant le coût du runtime.
- **Runtime dans 220 Kio** : mesures disponibles : `.text` du mini-programme
  **145 o** ; interpréteur arithmétique en C déjà mesuré **1 966 o `.text` +
  123 o `.bss`** ; `bigint_rose.rose` **795 l.** ; `gc_rose.rose` **243 l.** ;
  `moteur_complet.rose` **27 912 l.** ; le moteur complet `fix25.elf` pèse
  **3 944 589 o** (aarch64 Linux), soit ~18× le budget de 220 Kio. Aucun de ces
  morceaux n'est compilé en ARM32 aujourd'hui : on ne sait donc pas si le
  runtime tient, et la seule affirmation honnête est que la marge est très
  serrée : il faudra se limiter aux entiers machine + listes + un GC compact,
  pas au calcul formel multi-variables complet.

Verdict de cette extension : le Thumb émis en Rose couvre maintenant les
accès mémoire étiquetés, les appels liés et toutes les conditions, avec
identité octet pour octet à llvm-mc, exécution qemu vérifiée, et un `.nwa`
relocalisé accepté par nwlink. Le mur restant n'est pas l'ISA mais le
runtime de valeurs dans 220 Kio.

### 8.7 Reproduire

```sh
cd /tmp/opencode/arm2
# encodeurs (5 groupes identiques à llvm-mc)
cat arm_thumb.rose tests_enc.rose > prog_enc.rose
/home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf aot prog_enc.rose -o prog_enc_aot && ./prog_enc_aot
# mini-programme + .nwa (EADK et hôte)
cat arm_thumb.rose elf_nwa.rose tests_mini.rose > prog_mini.rose
/home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf aot prog_mini.rose -o prog_mini_aot && ./prog_mini_aot
# exécution qemu du programme hôte
llvm-mc --triple=thumbv7 -filetype=obj stub.s -o stub.o
ld.lld -Ttext=0x10000 -e main mini_hote.nwa stub.o -o mini_hote.elf
qemu-arm-static ./mini_hote.elf ; echo $?        # somme = 55, rc 55
# validation officielle du .nwa
/tmp/opencode/nwa/nwlink/bin/nwlink nwa-name mini_eadk.nwa
/tmp/opencode/nwa/nwlink/bin/nwlink nwa-bin  mini_eadk.nwa mini_eadk.bin
```

## 9. Extension du 11/12/2026 (nuit) : ops RIR fréquentes et abaissement RIR → ARM

_Portée : `compilateur/emetteur_thumb_arm.rose` étendu dans une COPIE
(`/tmp/opencode/arm3/`, 736 l. contre 599) + un NOUVEL abaissement
`rir_arm.rose` (600 l.). Diffs prêts : `/tmp/opencode/arm3/emetteur_thumb_arm.patch`
(`git apply --check` OK sur le vrai fichier). Aucun fichier du dépôt modifié
hormis ce document. Moteur : C0 0.1.98 (`fix25.elf`), exécution par `aot`._

### 9.1 Ce qui est ajouté à l'émetteur

| Groupe | Fonctions | Encodage |
|---|---|---|
| Saut conditionnel long | `at_bcond_wide` | 32 bits `11110 S cond imm6` / `10 J1 0 J2 imm11` (±1 Mo) |
| Division | `at_sdiv`, `at_udiv`, `at_mls` | 32 bits `1111 1011 1001/1011 Rn` / `1111 Rd 1111 Rm` ; `mls` = `Ra Rd 001 Rm` |
| Comparaison à zéro | `at_tst` | `0100 0010 0000 rm rn` |
| Saut si nul | `at_cbz`, `at_cbnz` | `1011 0/1 i 1 imm5 rn` |
| Cadre AAPCS | `at_cadre`, `at_prologue`, `at_epilogue` | `push {r4-r7,lr}` ; `sub sp,#n` avec `n ≡ 4 (mod 8)` ; `pop {r4-r7,pc}` |
| Ops RIR | `at_rir_affect_slot`, `at_rir_affect_lit`, `at_rir_bin` (op 0 +, 1 -, 2 *, 3 /, 4 %), `at_rir_cond_slot` (==, !=, <, <=, >, >=), `at_rir_saut_si_faux`, `at_rir_saut`, `at_rir_appel`, `at_rir_retour` | compositions des encodeurs ci-dessus et de §2 |

La forme 16 bits de `b<cond>` reste la forme par défaut ; `at_bcond_wide`
sert quand la taille du corps n'est pas connue avant émission (abaissement
RIR, §9.5).

### 9.2 Bug réel trouvé et corrigé dans la copie

`at_patch` rangeait la condition de saut dans **une seule décimale**
(`p = type*10^7 + etiq*10^5 + pos*10 + cond`). Or `blt/bgt/ble/bge` valent
10 à 13 : `cond=11` débordait sur la position (`pos*10+11`), la correction
s'écrivait **un octet trop loin** avec `cond=1` (bne) et le programme partait
en saut mi-décalé. Trouvé en abaissant un `si` du RIR de `fib`.
Correction : `p = type*10^8 + etiq*10^6 + pos*100 + cond` (deux décimales).
Régression : `at_demo()` garde md5 `f646e11d370f2eb88852696aa0fdca5c`
(56 o, identique à l'original avant modification).

### 9.3 Preuves d'encodage : octet pour octet avec llvm-mc

Groupes assemblés par Llvm (`llvm-mc --triple=thumbv7`, `.arch armv7e-m`) et
émis par Rose : `cmp` = 0 pour chaque groupe.

| Groupe | Contenu | Taille | md5 |
|---|---|---|---|
| `bw_nouveau.bin` | `bgt.w #0x40`, `ble.w #-8`, `bhs.w #0x20`, `bne.w #0x100` | 16 o | `3e104cdba1d47ec7dc338a826494c225` |
| `div_nouveau.bin` | `sdiv r2,r3,r4`, `udiv r5,r6,r7`, `mls r0,r1,r2,r3` | 12 o | `b8698ab8b3c4c12f542dedd1a2fd7f60` |
| `cbz_nouveau.bin` | `cbz r0,#16`, `cbnz r1,#6`, `cbz r7,#0`, `tst r2,r3` | 8 o | `1a8d9465d3473c6347c511ed3aa38b42` |

Détail mesuré du `b.w` conditionnel (T3) : contrairement à `bl`/`b.w`
inconditionnel (T4), les bits `J1/J2` sont **les bits 19/18 de l'offset
sans complémentation**. Exemple : `bgt.w #0x40` = `F300 8020` (llvm-mc).
La division exige `.arch armv7e-m` (feature `divide`) : le Cortex-M7 la
fournit.

### 9.4 Mini-programme étendu : 4 fonctions, boucle, récursion, comparaisons

`tests_prog.rose` construit par concaténation (`at_cat` + étiquettes +
corrections) un programme de **96 octets** : `somme(10)` (boucle,
`cmp`/`beq`), `fib(7)` (récursif, `blt`, deux `bl`), `pgcd(48,36)` (boucle,
`beq`/`bgt`), `main` qui somme les trois résultats et sort.

- Séquence de **43 instructions IDENTIQUE** à l'assemblage Llvm du même
  programme (`prog_ref.s`), comparée par désassemblage normalisé
  (`llvm-objdump -d --triple=thumbv7` des deux ELF liés à `0x10000`).
- Exécution qemu : `qemu-arm-static ./prog.elf` → **code de sortie 80**,
  exactement la valeur calculée par Rose : `somme(10)+fib(7)+pgcd(48,36)`
  = 55+13+12 = **80** (`>>` du pilote Rose).

### 9.5 Abaissement RIR → ARM réel (`rir_arm.rose`)

`rir_arm.rose` lit le RIR textuel de `rose rir F.rose` (même format que
`abaisser_nu.rose`), le tokenise, et abaisse chaque op en Thumb. Modèle :
`r0..r3` arguments/retour, `r4..r6` temps, slots `[sp,#4k]`, cadre
`at_prologue`. Les expressions binaires sont évaluées en pile d'expressions
dans des slots de grattoir (jamais de mutation de paramètre) ; les appels
RIR utilisent `bl` et la convention AAPCS (r0-r3).

Preuve de bout en bout sur `mini2.rose` (6 fonctions : `carre`, `fib`,
`impair`, `somme_carres`, `somme_impairs`, `$principal` ; boucle, `et`,
`%`, `==`, `<`, `<=`, `>`, récursion) :

```
$ fix25.elf mini2.rose                 # 93
$ fix25.elf rir mini2.rose              # 21 ops dans 6 fonctions
$ cat emetteur_thumb_arm.rose rir_arm.rose tests_rir.rose > prog_rir.rose
$ fix25.elf aot prog_rir.rose -o prog_rir_aot && ./prog_rir_aot
fonctions : 6   ops : 21 (abaissees : 21)   taille : 534   diag : (vide)
$ qemu-arm-static ./rir_prog.elf ; echo $?
93
```

Le code ARM exécuté par qemu rend **93**, la même valeur que le moteur Rose
qui exécute `mini2.rose`. Les 21 ops passent sans aucun diagnostic.

### 9.6 Couverture sur un vrai programme, et ce qui reste

RIR de l'émetteur lui-même (`fix25.elf rir emetteur_thumb_arm.rose`) passé dans
le même abaissement : **96 fonctions, 305 ops**, 11 824 o de Thumb émis,
**76 ops sur 305 (25 %) ont au moins un trou**, tous de MÊME nature : appels à
des primitives du langage (`longueur`, `joindre`, `partie_entiere`,
`caractere`), littéral de liste `[...]`, indexation `x[i]` et littéral de
chaîne. Ce ne sont pas des ops RIR mais des VALEURS d'exécution : elles
demandent une bibliothèque d'exécution, pas un encodeur.

Vocabulaire d'ops RIR de la version 0.1.98 (`cli_rose.rose`) : **11 formes**
(`affect`, `affect_ast`, `afficher`, `afficher_abstrait`, `expr`, `lire`,
`retour`, `retour_abstrait`, `saut`, `saut_si_faux`, `saut_si_faux_abstrait`).
L'abaissement en couvre **10 sur 11** ; seule `lire` manque (entrée : exige un
appel système ou EADK).

Chiffrage des murs restants :

- **Encodeur ARM** : la table du backend universel n'a pas changé ici. Elle
  porte toujours **67 ops abstraites, 28 disponibles en famille 7**, donc
  **39 ops sans encodeur ARM** (§8.6). Les encodeurs ajoutés en §9.1 sont au
  niveau de l'émetteur autonome (`emetteur_thumb_arm.rose`), pas de
  `$bu_encoder_table`.
- **Runtime des valeurs** : le vrai mur. L'abaissement ne connaît que des
  entiers machine dans des slots. Il faudrait : valeurs taguées
  (entier/rationnel/chaîne/liste/bigint), tas, GC, `lire`, les primitives
  ci-dessus. Mesures de taille existantes : interpréteur arithmétique en C
  1 966 o de `.text`, `bigint_rose.rose` 795 l., `gc_rose.rose` 243 l.,
  `moteur_complet.rose` 27 912 l. ; le moteur complet `fix25.elf` pèse
  3 944 589 o (aarch64), ~18× le budget de 220 Kio de l'app.
- **Allocation de registres** : toujours aucune (slots + r4-r6). Un
  allocateur linéaire disposerait de ~11 registres (r0-r12 moins r9/r11),
  mais chaque valeur Rose restant taguée, le gain reste marginal devant le
  runtime.
- **Convention d'appel** : le squelette AAPCS (r0-r3, callee-saved, pile 8)
  est en place ; il manque les arguments au-delà de 4 (signalés par
  diagnostic) et les valeurs flottantes (VFP), non supportées.

Quirk mesuré : l'AOT 0.1.98 **tronque les littéraux de chaîne longs** (un
littéral de 5 722 o est rendu à la bonne longueur mais rempli de NUL à partir
de l'octet 4 080). Le RIR embarqué est donc découpé en morceaux de 3 000 o
concaténés à l'exécution (11 morceaux pour 32 204 o).

### 9.7 Reproduire

```sh
cd /tmp/opencode/arm3
FIX=/home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf
SCOPE="systemd-run --user --scope -q -p MemoryMax=4G -p MemorySwapMax=0"
# encodeurs nouveaux (identique à llvm-mc)
cat emetteur_thumb_arm.rose tests_nouveaux.rose > prog_nouveaux.rose
$SCOPE $FIX aot prog_nouveaux.rose -o prog_nouveaux_aot && ./prog_nouveaux_aot
llvm-mc --triple=thumbv7 -filetype=obj bw_nouveau.s -o bw_nouveau.o
llvm-objcopy -O binary --only-section=.text bw_nouveau.o bw_nouveau.att.bin
cmp bw_nouveau.bin bw_nouveau.att.bin
# mini-programme ARM étendu (4 fonctions) -> qemu 80
cat emetteur_thumb_arm.rose tests_prog.rose > prog_prog.rose
$SCOPE $FIX aot prog_prog.rose -o prog_prog_aot && ./prog_prog_aot
llvm-mc --triple=thumbv7 -filetype=obj prog_inc.s -o prog_inc.o
ld.lld -Ttext=0x10000 -e main prog_inc.o -o prog.elf && qemu-arm-static ./prog.elf ; echo $?
# RIR réel -> ARM -> qemu (93)
cat emetteur_thumb_arm.rose rir_arm.rose tests_rir.rose > prog_rir.rose
$SCOPE $FIX aot prog_rir.rose -o prog_rir_aot && ./prog_rir_aot
llvm-mc --triple=thumbv7 -filetype=obj rir_inc.s -o rir_inc.o
ld.lld -Ttext=0x10000 -e main rir_inc.o -o rir_prog.elf && qemu-arm-static ./rir_prog.elf ; echo $?
```

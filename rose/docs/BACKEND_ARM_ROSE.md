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

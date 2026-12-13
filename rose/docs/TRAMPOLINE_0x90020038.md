# Trampoline userland `0x90020038` (N0120, firmware 26.4.2)

_État daté du 13/12/2026, worktree `fork-rose-0198-release`. Constat mesuré sur
`stable.dfu` fourni par l'utilisateur ; aucun appareil branché ici._

## 1. Ce que contient le `.dfu`

Fichier analysé : `stable.dfu` (N0120), 3 768 013 o, sha256
`9b9033a05f9795a1f1773f5f001dbdea9d7d7a213de470f20466b0eccc3c2bbb`
(lecture seule, jamais modifié). Conteneur DfuSe, une cible `alt 0`, cinq
éléments :

| Élément | Adresse | Taille |
|---|---|---|
| 0 | `0x08000000` | `0x7fc38` |
| 1 | `0x90000000` | `0x17c0a0` (slot A) |
| 2 | `0x90400000` | `0x17c0a0` (slot B) |
| 3 | `0x903f0000` | `0x10000` |
| 4 | `0x907f0000` | `0x10000` |

L'élément 1 couvre `0x90000000…0x9017c0a0` : l'en-tête userland à `0x90020000`
est donc bien PRÉSENT dans le fichier `.dfu`, même s'il est hors de la fenêtre
DFU exposée à l'exécution (la carte mémoire runtime commence à `0x90030000`).

En-tête userland slot A (`0x90020000`, structure `UserlandHeader` de
`shared/ion/src/device/shared/drivers/userland_header.h`, 48 octets) :

| Offset | Valeur | Sens |
|---|---|---|
| +0 | `0xDEC0EDFE` (`FEEDC0DE` en octets) | magie d'en-tête |
| +4 | `26.4.2` | version attendue |
| +12 | `0x2400657C` / `0xA800` | stockage RAM + taille |
| +20 | `0x90180000` / `0x903F0000` | apps externes en flash |
| +28 | `0x240118A4` / `0x24037000` | apps externes en RAM |
| +36 | `0x903F0000` / `0x903F0400` | nom de l'appareil |
| +44 | `0xDEC0EDFE` | magie de pied |
| +48 | `0x2403EFF8`, `0x90087EB9` | vecteur d'init : pile, point d'entrée |
| **+56** | **`0x900F45A9`** | **table trampoline EADK, entrée 0 = `draw_string`** |
| +60 | `0` | entrée 1 inutilisée (`draw_string` est la seule fonction EADK de la trampoline) |

L'adresse `0x90020038` = en-tête + 56 est donc le début de la table
trampoline. Le pointeur `0x900F45A9` est impair (Thumb) et vise une vraie
fonction de l'userland (`0x900F45A8` : `push {r4, r5, lr}` ; `sub sp, #0x1c`…).

Slot B (en-tête `0x90420000`) : même structure, `[0x90420038] = 0x904F45A9`.

**L'ancienne constante de nwlink 1.0.0 est morte** : `[0x90010030] = 0`
(mesuré ; la région `0x90010000` contient le vecteur du noyau,
`0x2403FFF8`/`0x08009395`…, pas une table trampoline). Le chemin
`ldr r6,[0x90010030] ; ldr r6,[r6] ; orrs r6,#1 ; blx r6` charge donc `0`,
puis `1`, et `blx 1` déclenche le défaut qui remet la calculatrice à zéro.

## 2. Variantes construites

Ajoutées au générateur `calculatrice/mini_rose_texte.rose` (section 1c) :

| Variante | Fichier | Mode |
|---|---|---|
| `Mini Rose TR` | `mini_rose_tr.nwa` | adresse FIXE `0x90020038` (slot A, 26.4.2) |
| `Mini Rose TRD` | `mini_rose_trd.nwa` | adresse LUE à l'exécution, repli `0x90010030` |
| `Mini` (harnais) | `mini_rose_trq.nwa` | stub relogé par `ld.lld` pour qemu |

Livrables committés : `calculatrice/mini_rose_tr.nwa`,
`calculatrice/mini_rose_trd.nwa`, `calculatrice/trampoline_qemu/mini_rose_trq.nwa`.

Chacune affiche deux lignes par `draw_string` (titre en grande police blanche,
sous-titre en police normale lime), puis boucle sur `eadk_event_get` :
ON_OFF, HOME et BACK rendent la main (politique 0, la seule prouvée sans
reset).

### 2.1 Séquences Thumb (vérifiées par `llvm-mc --disassemble --triple=thumbv7`)

TR (adresse fixe) :

```
adr  r0, texte          @ offset multiple de 4
movw r1, #0x0008 ; movt r1, #0x0008     @ point (x=8, y=8) = x|y<<16
movs r2, #1                            @ grande police
movw r3, #65535                        @ couleur du texte (blanc)
movw r4, #0 ; movt r4, #0               @ couleur de fond (noir)
str  r4, [sp]                          @ 5e argument AAPCS
ldr  r6, [pc, #pool]                    @ r6 = &mot du pool
ldr  r6, [r6]                          @ r6 = 0x90020038 (table)
ldr  r6, [r6]                          @ r6 = [0x90020038] = draw_string
movs r7, #1
orrs r6, r7                            @ bit Thumb
blx  r6
add  sp, #8 ; pop {r4, pc}
texte: "Mini Rose TR", 0
pool:  .word 0x90020038
```

TRD (lecture à l'exécution) : le premier `ldr` est remplacé par

```
adr  r0, ici                   @ PC courant (dans la région apps du slot)
movw r1, #0x0000 ; movt r1, #0x9040   @ 0x90400000
cmp  r0, r1 ; blo slot_a        @ apps slot A < 0x90400000 <= apps slot B
  movw r6, #0x0000 ; movt r6, #0x9042    @ en-tête slot B
  b saute
slot_a:
  movw r6, #0x0000 ; movt r6, #0x9002    @ en-tête slot A
saute:
ldr  r0, [r6]                  @ magie FEEDC0DE
movw r1, #0xEDFE ; movt r1, #0xDEC0
cmp  r0, r1 ; beq ok
  movw r6, #0x0030 ; movt r6, #0x9001    @ repli 0x90010030
  b fin
ok:  adds r6, #56               @ table = en-tête + 56
fin:
ldr  r6, [r6] ; movs r7, #1 ; orrs r6, r7 ; blx r6
```

Le slot est déduit du PC, jamais par une sonde mémoire : lire une adresse hors
de la région autorisée par le MPU est justement ce qui reset. La seule lecture
de flash ajoutée est celle de la magie de l'en-tête, dans la même région que
la trampoline à appeler.

## 3. Reproduction et validations

Depuis la racine du dépôt (`mkdir -p /tmp/opencode/mini_rose_tr` d'abord) :

```
cat compilateur/emetteur_thumb_arm.rose compilateur/emetteur_nwa.rose \
    calculatrice/mini_rose_texte.rose > /tmp/opencode/mini_rose_tr/prog.rose
fix25.elf aot /tmp/opencode/mini_rose_tr/prog.rose -o /tmp/opencode/mini_rose_tr/prog
/tmp/opencode/mini_rose_tr/prog
```

(`fix25.elf` = C0 0.1.98 de `rose-release-0198-build`, lancé sous
`systemd-run --user --scope -q -p MemoryMax=4G -p MemorySwapMax=0` ; AOT en
35 s, exécution du programme en 1,5 s.)

| Élément | Mesure |
|---|---|
| `mini_rose_tr.nwa` | 3 660 o (code Thumb 172 o), sha256 `a77351c03833691a414ababb18c2c27997085becbb004ae144674b7524ea76b0` |
| `mini_rose_trd.nwa` | 3 768 o (code Thumb 280 o), sha256 `5c9d24eaf2e8df0e221b4a523878cf83dd431657df5530cf1741364524a88696` |
| `mini_rose_trq.nwa` | 3 660 o (code Thumb 90 o), sha256 `3a7b4eeadc7cdebb2dcbc2d59dc3c0b54a71e1a3d0f3090af89dd62be975be59` |
| `nwlink nwa-name` | `Mini Rose TR` / `Mini Rose TRD` |
| `nwlink nwa-bin` | OK, 3 148 o / 3 256 o |
| `nwlink nwa-elf` | OK pour les deux |

Harnais qemu de la TRQ (`stub_draw_table` = variable contenant le pointeur,
comme la table EADK ; le pool est relogé `R_ARM_ABS32` dessus) - reproductible
depuis le dépôt :

```
calculatrice/trampoline_qemu/harnais.sh
```

(les sources du harnais : `stub_draw.c`, `mini_rose_trq.nwa` ; il lie par
`ld.lld -Ttext=0x10000 -e main` puis exécute sous `qemu-arm-static`.)

Sortie mesurée (code 0) :
`D Mini Rose TR point=0x00080008 grand=1 coul=65535 fond=0`

= la séquence `ldr/ldr/orrs/blx` atteint bien la fonction pointée et les
arguments AAPCS sont posés (r0 = texte, r1 = point, r2 = police, r3 = couleur,
`[sp]` = fond).

Le bloc dynamique du TRD a aussi été exécuté en isolation sous qemu (le
`.text` complet copié à `0x90180000` puis `0x90580000`, en-têtes simulés en
mémoire) : il rend `0x11111111` pour le slot A et `0x22222222` pour le slot B,
c.-à-d. l'entrée de table de chaque en-tête. Le chemin de repli n'a été vérifié
qu'au désassemblage (le harnais MAP_FIXED s'est montré instable au-delà).

## 4. Ce qu'il faut tester sur la machine

1. Installer `mini_rose_tr.nwa` sur la N0120 en 26.4.2 (slot A) et la lancer :
   les deux lignes doivent s'afficher **sans reset**. Si l'écran reste noir
   mais que l'app rend la main, la table n'était pas celle attendue.
2. Installer `mini_rose_trd.nwa` : mêmes lignes, doit fonctionner dans le slot
   A comme dans le slot B (le sous-titre affiché est « via en-tete »).
3. ON_OFF / HOME / BACK doivent rendre la main au menu sans reset (politique
   prouvée de Mini Rose).
4. Si TR reset mais TRD non (ou l'inverse), noter le slot actif : c'est la
   preuve directe du bon adressage.

## 5. Limites

- `0x900F45A9` est lu dans `stable.dfu` 26.4.2 : une autre version peut le
  changer, d'où la TRD qui lit l'en-tête à l'exécution.
- Le repli `0x90010030` du TRD est la valeur nwlink 1.0.0. Sur 26.4.2 elle
  vaut 0 et mène au reset : le repli n'est qu'un filet pour l'ancien câblage.
- La preuve `draw_string` s'arrête à la table et au pointeur Thumb : aucun
  appel EADK réel n'a été exécuté ici (qemu n'a que le stub).

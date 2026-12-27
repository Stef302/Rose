# Rose sur NumWorks (.nwa) — faits mesurés

_État daté du 11/12/2026, worktree `fork-rose-0198-release`. Toutes les
mesures ci-dessous ont été refaites ce jour ; les sources NumWorks ont été
clonées dans `/tmp/opencode/nwa/epsilon` (commit `ea4d93b`, 12/10/2026)._

## 1. La plateforme réelle

### Matériel (source : dépôt Epsilon officiel)

| Fait | Valeur | Source |
|---|---|---|
| Cœur ciblé par le SDK d'apps externes | **ARM Cortex-M7**, Thumb uniquement | `nwlink 1.0.0`, sortie de `eadk-cflags-device` : `-mthumb -mfloat-abi=hard -mcpu=cortex-m7 -mfpu=fpv5-sp-d16` |
| SRAM | **256 Kio** (`0x40000`) | `epsilon/shared/ion/src/device/include/n0110/config/board.h` (idem n0115/n0120) |
| Flash interne | 64 Kio | même fichier |
| Flash externe (QSPI, XIP) | **8 Mio** à `0x90000000` | même fichier |
| Slots firmware A/B | 4 Mio chacun (double slot) | même fichier |
| Secteur d'app externe | **64 Kio** | `ExternalAppsSectorUnit = 0x10000` |
| Écran | **320 × 240**, RGB565 | `epsilon/eadk/include/eadk/eadk.h` |
| Pile userland | **32 Kio** | `userland_shared.ld` + `board.h` |
| Noyau (pile + data/bss) | 4 Kio | `board.h` |

Les trois modèles du dépôt (`n0110`, `n0115`, `n0120`) déclarent la même
quantité de SRAM ; les adresses diffèrent (`0x20000000` pour n0110/n0115,
`0x24000000` pour n0120), ce qui indique des familles de MCU différentes mais
toutes Cortex-M7 pour l'ABI des apps externes. Le dépôt public ne contient pas
les en-têtes des MCU : je ne nomme donc pas le STM32 exact.

### Mémoire réellement disponible pour une app `.nwa`

- **Flash** : une app vit dans la région `.external_apps` de la userland
  (`userland_shared.ld`), secteur de 64 Kio. Le slot userland fait
  `4 Mio − 64 Kio (noyau) − 64 Kio (persistance) − [64 Kio de données extra]`
  = **≈ 3,9 Mio** au total, occupant userland + signature (1 Kio) + apps
  externes. Une app pèse donc au plus quelques Mio, par multiples de 64 Kio.
- **RAM** : l'app tourne en mode non privilégié dans la userland Epsilon.
  Sa plage est `_external_apps_RAM_start … _external_apps_RAM_end`, c.-à-d. le
  heap entre la fin du bss de la userland et la pile de 32 Kio. **Au plus
  220 Kio** (`252 − 32`), moins les data/bss de la userland Epsilon. C'est la
  contrainte dure.
- Les apps sont masquées en mode examen, et un reset les efface
  (`external_apps/README.md`).

### API du SDK et format `.nwa`

- L'API C s'appelle **EADK** : écran, clavier/événements, temps, batterie,
  rétro-éclairage, USB, aléatoire, données externes (`eadk.h`, 290 lignes).
- L'app est **non privilégiée** : les fonctions EADK sont des stubs `svc #N`.
  Mesuré sur mon binaire : `eadk_display_push_rect_uniform` = `svc #0x14`,
  `eadk_event_get` = `svc #0x17`.
- Point d'entrée : `typedef void (*ExternalAppMain)()` — un `void main(void)`
  sans argument (`apps_container.cpp`), appelé via un crt0 `_start` qui copie
  `.data` et zéroïse `.bss`.
- Une app est d'abord un **ELF ARM relogeable** (`ET_REL`, `-Wl,--relocatable
  -nostartfiles`) ; `nwlink` le lie avec son `eadk.o` et un script de link, puis
  le convertit en `.nwa`/`.bin`.
- En-tête `.nwa` : 8 `uint32` = magie `0xDEC0BEBA`, niveau d'API, offset du
  nom, taille de l'icône, offset de l'icône, offset du point d'entrée, taille
  de l'app, magie de fin (`external_apps.h`).
- Le niveau d'API est vérifié à l'égalité par le firmware ; l'exemple officiel
  déclare `eadk_api_level = 0`. La valeur du firmware (`EXTERNAL_APPS_API_LEVEL`)
  est injectée au build et n'est pas dans le dépôt public.
- Icône : PNG 55 × 56, convertie en NWI (RGB565 compressé LZ4).

## 2. Les trois chemins, chiffrés

### (a) Un interpréteur Rose en C contre l'API EADK

**Fait ici** : voir §3. Un interpréteur du sous-ensemble arithmétique exact
pèse **1 966 octets de `.text` et 123 octets de `.bss`** (mesuré `llvm-size`),
sans libc ni helper libgcc.

Échelle du langage Rose complet (lignes de source Rose du dépôt) :

| Brique | Lignes |
|---|---|
| `lexeur.rose` | 451 |
| `analyseur.rose` | 1 281 |
| `moteur_valeurs.rose` | 971 |
| `moteur_ops.rose` | 650 |
| `bigint_rose.rose` | 795 |
| `gc_rose.rose` | 243 |
| `interpreteur_rir.rose` | 1 594 |

Ce qui tient facilement dans les 220 Kio de heap : entiers/ratios 32 bits,
variables, expressions, listes courtes, fonctions récursives simples. Ce qui
coince : bigint arbitraire + GC + AST + pool de calcul formel. Le calcul
formel multi-variables est le vrai mur (le `moteur_complet.rose` fait à lui
seul 27 869 lignes).

### (b) Émettre directement du binaire ARM32/Thumb depuis Rose

Mesuré dans ce dépôt : `backend_universel.rose` (1 380 lignes) ne connaît
**aucune cible ARM**. Ses familles sont `aarch64`, `x86_64`, `wasm`,
`x86_16`, `x86_32`, `x86_64_nu`. L'émetteur ELF fait 7 815 lignes.

Travail nécessaire pour une cible `arm_thumb` :

1. un profil `bu_cible("arm_thumb")` (registres, ABI, boutisme, largeurs
   d'instruction, portée des sauts) ;
2. un encodeur Thumb-2 pour les ops utilisées : `movw/movt`, `add/sub`,
   `ldr/str`, `cmp`, `b.cond`, `bl`, `push/pop`, `svc` ; contraintes de
   littéraux et d'immédiats, blocs `IT` pour le conditionnel ;
3. des relocations ARM (`R_ARM_THM_CALL`…) dans l'émetteur ELF ;
4. l'empaquetage `.nwa` (AppInfo + icône) et le respect du crt0/ABI EADK.

Estimation honnête : démo fonctionnelle en **2 à 6 semaines**, cible
utilisable en production en **3 à 6 mois** (un backend neuf, pas un
branchement).

### (c) Transpiler Rose → Python et l'exécuter dans le MicroPython de la calculatrice

**Preuve faite aujourd'hui** : `rose transpile prog.rose --cible py` produit du
Python 3 exécutable (1 638 octets, 117 lignes pour un programme de 4 lignes,
avec `from fractions import Fraction`) et `python3` l'exécute correctement :
`carre(7)+2 = 51`, `1/3+1/6 = 0.5`.

La calculatrice embarque bien **MicroPython** : `apps/code` d'Epsilon
(`ScriptStore : public MicroPython::ScriptProvider`,
`MicroPython::ExecutionEnvironment`). Mais ce n'est pas un `.nwa` : on reste
dans l'app Python, sans accès EADK. Et le préambule généré importe
`fractions`, module probablement absent de MicroPython → il faudrait un
préambule sans `fractions` (couple num/den). Effort : **quelques jours** pour
adapter et tester, pas des mois.

## 3. Prototype `.nwa` produit

Chaîne prouvée sur un hôte **aarch64**, sans `arm-none-eabi-gcc` :
`clang 18.1.3 --target=arm-none-eabi` + `ld.lld 18.1.3` + `nwlink 1.0.0`
(Node 26.12.1, son objcopy/linker WASM embarqués). `-fshort-enums` est
obligatoire (ABI ARM).

Artefacts (dans `/tmp/opencode/nwa/work`, volatil) :

| Fichier | Taille | Validité |
|---|---|---|
| `rose_mini.nwa` | **13 408 o** | ELF ARM `ET_REL`, relu par `nwlink nwa-name` → **« Rose Mini »** |
| `rose_mini.bin` | **7 404 o** | magie début/fin `0xDEC0BEBA`, API 0, nom à `0x20`, icône 5 345 o, `AppSize` 7 394 |
| `rose_mini.elf` | 73 180 o | `EXEC`, `Machine: ARM`, point d'entrée `0x9000150D` (bit Thumb), `_start` à `0x9000150d`, `main` à `0x900017a9` |
| `mini.o` | `.text` 1 966 o, `.bss` 123 o | aucune dépendance hors `eadk_*` |

L'interpréteur (`mini.c`) accepte `+ − × ÷ ^` et les parenthèses sur des
ratios exacts 32 bits, avec saisie au clavier, `EXE` pour calculer et `BACK`
pour quitter. Tests hôte (même source, UI désactivée) :

```
2+2               -> 4
1/3 + 1/6         -> 1/2
7/2 * 2/7         -> 1
2^10              -> 1024
(1+2)*3           -> 9
10/4              -> 5/2
-5+2              -> -3
1/0               -> erreur
2+                -> erreur
99999999*99999999 -> erreur (débordement détecté)
1-2-3             -> -4
```

**Ce qui bloque pour l'exécuter** : aucune calculatrice physique n'est
connectée ici, et aucun simulateur Epsilon n'est construit (il faudrait Qt
pour le simulateur natif, ou emscripten pour le web). Le `.nwa` est prêt à
être installé par `nwlink install-nwa rose_mini.nwa` (USB) ou déposé sur
`my.numworks.com/apps`.

## 4. Verdict chiffré

- **Possible maintenant** : produire des `.nwa` valides sur cet hôte, et y
  embarquer un interpréteur Rose arithmétique de ~2 Kio. Format validé par
  l'outil officiel NumWorks.
- **À court terme (jours à semaines)** : un interpréteur plus riche
  (variables, listes, fonctions, bigint compact), un chargeur de programme
  Rose via `--external-data` (données installées avec l'app, lues par
  `eadk_external_data`), et un émetteur Python sans `fractions` pour l'app
  MicroPython. Nécessite une calculatrice pour la validation finale.
- **Demande des mois** : Rose complet sur calculatrice (formel, GC, bigint
  arbitraire dans 220 Kio), ou un backend ARM Thumb dans Rose (nouvel
  encodeur + relocations + `.nwa`, 3 à 6 mois réalistes).

## Sources

- Dépôt Epsilon : <https://github.com/numworks/epsilon>, commit `ea4d93b`
  (12/10/2026), cf. `external_apps/README.md`, `eadk/include/eadk/eadk.h`,
  `shared/ion/include/ion/external_apps.h`,
  `shared/ion/src/device/include/n0110/config/board.h`,
  `shared/ion/src/device/userland/flash/userland_shared.ld`,
  `epsilon/apps/apps_container.cpp`.
- `nwlink` 1.0.0 : <https://www.npmjs.com/package/nwlink> (outil officiel
  d'empaquetage du SDK).
- NumWorks : <https://www.numworks.com> ; installation d'apps :
  <https://my.numworks.com/apps>.
- Rose : ce dépôt (`compilateur/backend_universel.rose`,
  `compilateur/emetteur_py.rose`, `rose/docs/ABAISSER_NU.md`).

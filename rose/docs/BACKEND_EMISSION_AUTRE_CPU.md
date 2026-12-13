# Un backend d'émission pour un autre processeur que l'ARM Thumb

_Constat daté du 13/12/2026, worktree `fork-rose-0198-release`. Ce document
instruit la suite du chantier HAL : il ne promet rien, il chiffre ce qui
existe et ce qu'il resterait à faire. Les estimations d'effort sont
explicitement des ESTIMATIONS, pas des mesures._

## 1. Le chemin actuel (mesuré)

Mini Rose est abaissé en ARM Thumb par deux fichiers Rose :

| Étage | Fichier | Lignes |
|---|---|---|
| RIR → instructions ARM Thumb (registres, cadre, sauts, externes) | `compilateur/abaissement_rir_arm.rose` | 656 |
| Encodeur Thumb 16/32 bits (Cortex-M7) | `compilateur/emetteur_thumb_arm.rose` | 736 |

soit **1 392 lignes** de Rose, plus le runtime C (`runtime_app5.c`,
`runtime_valeurs5.c`) et la HAL (`hal_eadk.c` 210 l., `hal_hote.c` 245 l.).

## 2. Ce que le dépôt a déjà pour d'autres processeurs (mesuré)

- `compilateur/backend_universel.rose` (1 563 l.) : IR abstrait → octets,
  avec l'architecture comme **donnée**. Profils existants : `aarch64`
  (famille 1, registres 64 bits, 31 registres, petit-boutiste, mots de 4 o,
  sauts par registre, E/S `svc`), `x86_64`, `wasm`, `x86_16`, `x86_32`,
  `x86_64_nu`. Preuve aarch64 citée dans `BACKEND_UNIVERSEL.md` :
  `mov x0,#2 ; mov x1,#3 ; add x0,x0,x1 ; ret` = `400080d2 610080d2
  0000018b c0035fd6`, vérifiée par `objdump`.
- `compilateur/emetteur_elf.rose` (7 815 l., tous formats) : ELF64 AArch64
  complet ; `emetteur_x64.rose` et `emetteur_pe.rose` existent aussi.
- Le **moteur Rose complet tourne déjà nativement sur cette machine**
  (`uname -m` = `aarch64` ; `fix25.elf` est un ELF aarch64) : l'outillage de
  test hôte existe.
- La **HAL** rend la partie « appareil » portable : un nouveau backend ne fait
  qu'implémenter les 11 primitives de `hal.h` (~200-250 lignes mesurées pour
  les deux backends actuels), et `ui6.c`/le runtime sont du C standard.

## 3. Les cinq couches à fournir pour une nouvelle cible

| Couche | Pour ARM Thumb aujourd'hui | Pour une autre cible |
|---|---|---|
| 1. Profil de cible | `bu_cible("arm_thumb")` dans `backend_universel.rose` | **existe déjà** pour aarch64, x86_64, wasm |
| 2. Abaissement RIR → ISA | `abaissement_rir_arm.rose` (656 l.) | **le gros morceau** : à réécrire (registres, cadre, appel de fonctions, sauts, littéraux, ABI des externes) |
| 3. Encodeur | `emetteur_thumb_arm.rose` (736 l.) | réutilisable via `backend_universel.rose` pour aarch64/x86_64/wasm ; à écrire pour RISC-V |
| 4. Runtime + HAL | `runtime_*.c` + `hal_eadk.c`/`hal_hote.c` | runtime C recompilé tel quel ; un backend HAL neuf (écran, clavier, stockage, temps) |
| 5. Preuves | parité des backends, 128 touches, 36 tests, `.nwa` | mêmes bancs, avec le harnais de `calculatrice/tests_hal` et `clavier_qemu` |

Le point dur est la couche 2 : l'ABI (arguments, retours, pile alignée,
registres callee-saved), les relocations des appels externes et le pool de
littéraux. C'est exactement ce que fait l'étage ARM actuel ; le refaire pour
une ISA est un chantier comparable.

## 4. Estimations par cible

| Cible | Intérêt | Ce qui existe | Effort ESTIMÉ |
|---|---|---|---|
| **aarch64** (recommandée) | tests NATIFS sur cette machine, sans qemu ; ELF émetteur complet | profil encodeur, `emetteur_elf.rose`, moteur hôte | démo 3-5 j ; moteur utilisable 3-6 sem. ; app complète 2-4 mois |
| **x86_64** | PC x86, Windows/Linux | profil encodeur, émetteurs PE/ELF partiels | idem aarch64 + 20-40 % (pas de machine de test native ici : qemu-x86_64) |
| **wasm** | démo navigateur, pas de matériel | famille wasm dans `backend_universel.rose`, transpileur WASM | 2-4 mois : modèle mémoire linéaire (pas de pointeurs bruts), ABI des externes à définir |
| **RISC-V** | matériel libre | rien | 3-6 mois : famille d'encodeurs à écrire (comme le travail Thumb) + abaissement |

Ces chiffres se déduisent de la taille de l'étage ARM existant (1 392 l.),
du fait que l'encodeur aarch64 existe déjà, et du coût de la validation
(les bancs sont prêts). Ils restent des estimations.

## 5. Recommandation

**Commencer par aarch64.** C'est la seule cible où l'on peut tout tester
nativement sur cette machine : le moteur Rose y tourne déjà, `backend_universel`
y encode déjà les instructions, et `emetteur_elf.rose` produit déjà de
l'ELF64 AArch64. Le livrable minimal serait : abaisser `app5.rose + hal.rose`
en aarch64, lier le runtime C natif avec un backend HAL hôte utilisant la
libc standard, et rejouer les mêmes bancs (parité, 36 tests) sans
`qemu-arm-static`.

Le backend HAL hôte pourra alors se simplifier : sur un hôte natif avec
libc, `hal_hote.c` n'a plus besoin de ses appels système assembleur
(`sys4`), il appelle `write`/`read`/`open`.

## 6. Ce qui n'est pas fait

Aucune des couches 1-5 n'est livrée ici pour une autre ISA : ce document est
l'instruction du chantier, pas sa réalisation. Le seul backend d'émission
appareil prouvé reste ARM Thumb (`.nwa` NumWorks), et la seule autre
exécution prouvée est le moteur Rose hôte aarch64 fourni par `fix25.elf`.

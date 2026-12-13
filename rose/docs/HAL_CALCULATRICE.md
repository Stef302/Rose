# HAL de Mini Rose : rendre le moteur indépendant de NumWorks

_État daté du 13/12/2026, worktree `fork-rose-0198-release`. Mesures refaites
ce jour par `calculatrice/tests_hal/build_parite.sh`._

## 1. Pourquoi

Mini Rose est le moteur Rose embarqué dans l'app calculatrice
(`calculatrice/app5.rose` + runtimes C). Avant cette étape, le dernier maillon
parlait directement à l'EADK NumWorks : `rg_rect` → `svc #20`,
`eadk_event_get`, `eadk_timing_msleep`, etc. Le but est qu'un seul fichier par
backend nomme le matériel, et que le moteur ne nomme plus que des primitives
neutres.

```
scripts Rose ── app5.rose (moteur)
                    │  hal_rect3, hal_evenement, hal_glyphe3, …
                    ▼
              hal.rose  (contrat, aucun matériel nommé)
               │                         │
        hal_eadk.c                 hal_hote.c
      (NumWorks EADK)          (hôte Linux terminal)
```

`ui6.c` (l'interface) est porté sur cette HAL (§6) : plus aucun `eadk.h` hors
de `hal_eadk.c` dans le chemin de l'app. `ui6_v3plus.c` (variante V3+) n'est
pas porté : un autre agent l'éditait encore au moment de la livraison
(mtime du 13/12 16:37, +416 lignes non commitées), et la règle du dépôt
interdit d'éditer le fichier d'un autre agent.

## 2. Le contrat (`calculatrice/hal.h`, `calculatrice/hal.rose`)

Le contrat existe en deux exemplaires qui doivent rester d'accord : `hal.h`
(C) et `hal.rose` (Rose). Les codes et les noms sont identiques.

### Primitives

| Primitive | Arguments | Rôle |
|---|---|---|
| `hal_init()` | — | initialise le backend ; 1 = prêt |
| `hal_efface(couleur)` | RGB565 | remplit l'écran |
| `hal_rect3(xy, lh, couleur)` | paquets (§3) | rectangle plein rogné à l'écran |
| `hal_glyphe3(xy, code, couleurs)` | `couleurs = fg + bg*65536` | un caractère |
| `hal_evenement(attendre)` | 1 = bloquant | prochaine touche NEUTRE |
| `hal_temps()` | — | millisecondes du backend |
| `hal_veille(ms)` | ms | attente (rend la main au noyau sur l'appareil) |
| `hal_donnee_taille()` | — | octets de données externes (script installé) |
| `hal_donnee_lit(i)` | index | octet, -1 hors bornes |
| `hal_sortie(v)` | valeur | journal de sortie du backend |
| `hal_erreur(e)` | code | journal d'erreur du backend |

### Touches neutres

| Plage | Sens |
|---|---|
| `0` | aucun événement (délai expiré) |
| `1..22` | touches nommées : haut, bas, gauche, droite, ok, retour, effacer, exe, maj, alpha, toolbox, couper, copier, coller, vider, accueil, marche, maj+gauche/haut/bas/droite, alpha verrouillé |
| `32..126` | caractère ASCII imprimable (chiffres, opérateurs, lettres, ponctuation) |
| `128..144` | touches de fonction : pi, racine, carré, imaginaire, ×10^x, x,n,t, var, ans, e^x, ln, log, sin, cos, tan, asin, acos, atan |
| `255` | fin de scénario de rejeu |

Les noms sont dans `hal.h` (`HAL_TOUCHE_*`) et `hal.rose`
(`hal_touche_*()`).

### Aides Rose

`hal.rose` fournit `hal_point(a, b)`, `hal_couleurs(fg, bg)`, `hal_rect(...)`
(raccourci non appelable depuis Rose : 5 arguments) et `hal_est_texte(c)`.
`hal_extras.rose` (hôte seulement) fournit l'affichage de chaîne par glyphes et
`hal_charge_script()` : ils utilisent `chaine`/`longueur`/`sous_chaine`/
`ordre`/`joindre`, que l'abaissement ARM du moteur ne couvre pas.

## 3. Contrainte d'ABI : trois arguments

L'émetteur ARM de Rose ne passe que **trois** arguments aux fonctions externes
(`r0..r2` ; `r3` porte l'adresse de la fonction). Les primitives appelables
depuis Rose prennent donc au plus 3 entiers. Les paires sont empaquetées :

```
hal_point(a, b)   = a + 512 + b * 1024
a = (p % 1024) - 512        b = p / 1024 (plancher)
```

valable pour `a` dans `[-512, 511]` et `b` dans `[0, 1023]`, ce qui couvre un
écran 320×240 avec des coordonnées négatives (rognage). Deux couleurs tiennent
dans un entier : `fg + bg * 65536`.

La HAL ne reçoit que des entiers ORDINAIRES : le moteur désétiquette ses
valeurs avant l'appel avec `rc_brut(v) = v >> 1` (`runtime_app5.c`), car
l'encodage étiqueté est une affaire de runtime, pas de matériel.

Le côté C de confort (`hal_rect`, `hal_glyphe`, `hal_texte`) n'est pas appelable
depuis Rose (4 ou 5 arguments) ; il est réservé aux fichiers C (`ui6.c`, runtimes).

## 4. Les deux backends

### (a) `hal_eadk.c` : NumWorks EADK

- écran : `eadk_display_push_rect_uniform` / `eadk_display_draw_string` ;
- clavier : `eadk_event_get`, traduit en codes neutres (table complète des
  événements `eadk.h`, plus `home`, `on/off` et la sentinelle de rejeu
  `0xFFFC → 255`) ;
- temps : `eadk_timing_millis` / `eadk_timing_msleep` ;
- stockage : `eadk_external_data` / `eadk_external_data_size` (le script
  embarqué par le flasheur) ;
- sortie/erreur : no-op (l'app les affiche déjà par `rc_emit`/`ui6.c`).

C'est le seul fichier de l'app qui inclut `eadk.h`.

### (b) `hal_hote.c` : hôte Linux terminal

- framebuffer RGB565 de 320×240 en mémoire + grille de texte ;
- chaque appel est journalisé au **même format** que l'EADK simulée
  (`R x y w h couleur`, `S x y large fg bg texte`) : les journaux des deux
  backends sont donc comparables par `diff` ;
- clavier : rejeu d'événements neutres (tableau fourni par le harnais) ou flux
  2 octets little-endian sur l'entrée standard ;
- temps : compteur déterministe (une lecture d'événement = 1 ms, veille = ms) ;
- stockage : tampon fourni par `hal_hote_pose_donnees` ;
- `hal_hote_ppm(chemin)` écrit l'écran en PPM P6 (vue image).
- aucun appel système par libc : `sys4` est une fonction `naked` assembleur
  (`svc 0`), car `r7` est réservé (pointeur de cadre) chez clang Thumb.

Le même binaire ARM tourne sous `qemu-arm-static` : c'est le « PC sans
calculatrice ». Aucune dépendance EADK.

## 5. Ce qui est porté

| Fichier | Avant | Après |
|---|---|---|
| `app5.rose` | `dessine_rect` → `rg_rect` | `dessine_rect` → `hal_rect3` (empaquetage `rv_add`/`rv_mul` conservé : valeurs étiquetées) |
| `externes_calc5.rose` | déclarait `rg_rect` | ne déclare plus aucune primitive EADK (`hal.rose` déclare `hal_rect3`) |
| `calculatrice_runtime_graph6.c` | `#include <eadk.h>`, `eadk_display_push_rect_uniform` | `#include "hal.h"`, `hal_rect`/`hal_efface` |
| `runtime_app5.c`, `runtime_valeurs5.c` | aucun appel EADK | inchangés |

La sémantique du langage ne change pas : les tests de référence rendent
exactement pareil avant/après (§6).

## 6. Preuves

### Parité des deux backends

`calculatrice/tests_hal/build_parite.sh` (travail dans `/tmp/opencode/hal_parite`)
construit **le même** `rose_app5.o` et le même runtime, puis deux exécutables :
`harnais_eadk.elf` (HAL EADK + EADK simulée) et `harnais_hote.elf` (HAL hôte).
Le pilote exerce :

- rectangles, rognage (négatif, hors écran, largeur nulle), texte, glyphe ;
- toute la table d'événements (128 événements, des deux côtés : la même table
  `outils/evenements.txt` produit un rejeu EADK et un rejeu neutre) ;
- temps, stockage (taille, octets, hors bornes) ;
- 4 scripts Rose exécutés par le moteur (dessin par `dessine_rect`, boucle,
  sorties) et les primitives historiques `rg_*`.

Résultat mesuré :

```
PARITE OK : journaux identiques (ff63be2b53035bfe0062e1298993d3d6)
```

220 lignes de journal, identiques à l'octet près.

### Non-régression des tests de référence

Le même banc rejoue les 27 scripts de `calculatrice/tests/*.rose` (plus deux
scripts de dessin) avec le moteur **d'avant** (commit de référence, avant
l'introduction de `hal.rose`) et le moteur **d'après** :

```
avant : 25/36 sans erreur
apres : 25/36 sans erreur
NON-REGRESSION OK : les 36 tests rendent exactement pareil
```

Les 4 scripts qui rendent une erreur sont ceux qui la provoquent
volontairement : `boucle_infinie` (budget, erreur 4), `eval_profonde`
(profondeur, 7), `non_div` (division par zéro, 2), `recursion` (16 cadres, 5).
Ils rendent la même erreur avant et après.

Le banc rejoue aussi deux scripts de dessin et lie le moteur d'après à
`hal_eadk.c` + EADK simulée, pour comparer les **captures EADK** de l'ancien
chemin direct (`rg_rect` → EADK) et du nouveau (`hal_rect3` → `hal_eadk.c` →
EADK) :

```
CAPTURES EADK OK : ancien chemin direct et nouveau chemin HAL identiques
```

### Banc clavier et captures de l'UI

`calculatrice/clavier_qemu` rejoue les 128 événements de `eadk.h` dans l'UI
**réelle portée** (`ui6.c`), liée à l'EADK simulée et au moteur construit par
la même chaîne que ci-dessus :

```
128 touches testees, 0 echec(s)
```

`captures_ui.py` compare en plus 4 captures brutes (suite exacte des appels
d'écran) entre l'UI d'avant (commit de référence) et l'UI portée :

```
capture menu      : IDENTIQUE (14 lignes)
capture edition   : IDENTIQUE (695 lignes)
capture exemples  : IDENTIQUE (191 lignes)
capture symboles  : IDENTIQUE (162 lignes)
4 capture(s) sur 4 identiques
```

Les métadonnées `.nwa` ont quitté l'UI pour `calculatrice/app_metadata.c`
(exigence du paquet NumWorks), et le stockage des scripts installés passe par
`hal_donnee_adresse`/`hal_donnee_taille` (`externes_embarques.c`).

### `.nwa` NumWorks du backend EADK

Le banc construit une app réelle `Mini Rose HAL` :
`nwa_main.o + rose_app5.o + runtime_app5.o + runtime_valeurs5.o +
hal_eadk_device.o + icon.o`, liée par `nwlink` contre la **vraie** EADK.

```
nom : Mini Rose HAL
.nwa 62944 o, .bin 38936 o
```

`nwlink nwa-name`, `nwa-bin` et `nwa-elf` passent : le format est valide, avec
`--external-data` (le backend exposant `eadk_external_data`, nwlink exige un
fichier de données externes). Aucune calculatrice n'est branchée : l'app n'est
pas exécutée sur matériel.

Le **`.nwa` complet de Rose Studio** (UI portée + moteur + HAL EADK +
`app_metadata.c`) est aussi produit par `calculatrice/clavier_qemu/build_clavier.sh` :

```
.nwa complet : Rose Studio
.nwa 95172 o, .bin 60240 o
```

validé par `nwlink nwa-name`, `nwa-bin` et `nwa-elf`.

## 7. Limites et suite

- **UI restante** : `ui6_v3plus.c` (variante V3+, redessin différentiel
  `dl_*`, 1 360+ lignes) appelle encore l'EADK. Fichier d'un autre agent
  (mtime 13/12 16:40, commité, mais cet agent a encore poussé des variantes
  ce jour), donc non touché. Son portage suit la même table §7 ; il lui faut
  en plus son propre banc de captures, car son redessin différentiel change
  la suite des appels d'écran par rapport à `ui6.c` : le banc 128 touches
  actuel ne le couvre pas. Tout le reste de l'app est porté.
- **Portage de l'UI (guide appliqué à `ui6.c`)** : chaque appel matériel avait
  son remplaçant HAL :

  | `ui6.c` (EADK) | HAL |
  |---|---|
  | `eadk_display_push_rect_uniform(r, c)` | `hal_rect(r.x, r.y, r.width, r.height, c)` |
  | `eadk_display_draw_string(s, p, false, fg, bg)` | `hal_texte(p.x, p.y, s, fg, bg)` |
  | `eadk_event_get(&timeout)` | `hal_evenement(attendre)` (0 = non bloquant) |
  | `eadk_timing_millis()` | `hal_temps()` |
  | `eadk_timing_msleep(ms)` | `hal_veille(ms)` |
  | `eadk_event_*` | `HAL_TOUCHE_*` (la table complète est dans `hal_eadk.c`) |

  Les touches de texte sont l'ASCII imprimable : `event_vers_caractere` se
  réduit à `if (e >= 32 && e <= 126) return e;`, et seules les touches nommées
  (flèches, OK, EXE, BACK, BACKSPACE, MAJ, TOOLBOX, presse-papier) et de
  fonction (`HAL_TOUCHE_PI`…) ont un traitement particulier.
- **Autres appareils** : le contrat ne suppose qu'un écran RGB565 par rectangles
  pleins, un clavier d'événements entiers, un stockage en lecture et une horloge.
  Un backend MicroPython (`framebuf`, `machine`), un backend SDL/terminal natif
  ou un autre MCU n'ont qu'à implémenter les 11 primitives de §2. Le vrai coût
  hors NumWorks n'est pas la HAL mais le moteur : il est abaissé en ARM Thumb
  par Rose ; un autre processeur demande un backend d'émission. Faisabilité et
  effort par cible (aarch64 recommandée, x86_64, wasm, RISC-V) :
  `rose/docs/BACKEND_EMISSION_AUTRE_CPU.md`.

## 8. Reproduction

```sh
FIX=/tmp/opencode/fix25/opt.elf \
EADK_INC=/tmp/opencode/nwa/epsilon/epsilon/eadk/include/eadk \
NWL=/tmp/opencode/nwa/nwlink/bin/nwlink \
  calculatrice/tests_hal/build_parite.sh
```

Prérequis : `fix25.elf` (C0 0.1.98), les sources NumWorks `epsilon` (eadk.h),
`nwlink` + `node`, `clang`, `ld.lld`, `llvm-mc`, `qemu-arm-static`, `python3`.
Les AOT tournent sous
`systemd-run --user --scope -q -p MemoryMax=4G -p MemorySwapMax=0`, et le banc
refuse de démarrer si un `build_shards` tourne (jamais deux compilations C0 en
parallèle).

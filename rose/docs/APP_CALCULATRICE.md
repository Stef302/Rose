# Rose Studio sur NumWorks — l'app calculatrice pilotée par Rose

_État daté du 11/12/2026, worktree `fork-rose-0198-release`. Aucun fichier du
dépôt n'est modifié par ce chantier : tout le code vit dans
`/tmp/opencode/app_rose/` (volatil) et seuls deux diffs prêts à appliquer
concernent `compilateur/`. Ce document est le seul ajout au dépôt._

## 1. Ce qui est livré

Une vraie app `.nwa` **« Rose Studio »** pour NumWorks : un éditeur de scripts
Rose avec curseur et coloration syntaxique, une boucle clavier EADK, et
l'exécution du script par un **mini-interpréteur écrit en Rose**, lui-même
**abaissé en Thumb par l'émetteur ARM de Rose** (`compilateur/emetteur_thumb_arm.rose`
+ `compilateur/abaissement_rir_arm.rose`).

| Livrable | Fichier (dans `/tmp/opencode/app_rose/`) | Taille |
|---|---|---|
| Interpréteur Rose | `app.rose` | 6,7 Kio |
| Déclarations externes (runtime) | `externes_calc.rose` | 706 o |
| UI NumWorks (C/Thumb) | `ui.c` | ~14 Kio |
| Runtime `rc_*` (état de l'interpréteur) | `runtime_app.c` | ~2 Kio |
| EADK simulée + rejeu clavier (hôte qemu) | `stub_eadk.c`, `replay.c`, `crt_test.c` | |
| Diffs prêts | `diffs/emetteur_thumb_arm.rose.patch`, `diffs/abaissement_rir_arm.rose.patch` | |
| `.nwa` validé | `rose_studio.nwa` → `rose_studio.bin` | 19 028 o → 14 120 o |
| Captures | `ecran_edition_030.png`, `ecran_execution_029.png`, `ecran_erreur_009.png` | |

Chaîne complète reproductible : `./build.sh` (à la racine de
`/tmp/opencode/app_rose`), sous
`systemd-run --user --scope -q -p MemoryMax=4G -p MemorySwapMax=0` pour les AOT.

## 2. Architecture

```
app.rose (Rose)                 ui.c (C/Thumb)          runtime_app.c (C/Thumb)
   |  fix25.elf rir               |  clang --target=arm   |  rc_pos, rc_set,
   v                              |                       |  rc_var_get/set,
RIR textuel                       |                       |  rc_emit, rc_err, rc_tick
   |  emetteur_thumb_arm.rose     |                       |
   |  + abaissement_rir_arm.rose  v                       v
   v                          ui.o + runtime_app.o + rose_app.o
rose_app.o (Thumb, 5 250 o)  ────────┬───────────────┬──────────────┐
                                   v               v              v
                        app_qemu.elf            rose_studio.nwa (ld.lld -r)
                        (EADK simulée,              │ nwlink nwa-bin
                         qemu-arm-static)           v
                                             rose_studio.bin (NumWorks)
```

L'appel C ↔ Rose se fait par un symbole ordinaire : `ui.c` déclare
`extern int rose_executer(int *script, int n)` et le code Thumb émis par Rose
le définit ; `ld.lld -r` résout le symbole avant `nwlink`.

ABI de `executer` : `script` est une **liste Rose** d'entiers 32 bits
(index 0 = porteuse, index 1..n = codes de caractères), `n` = dernier index.
C'est exactement la disposition mémoire d'une liste Rose, donc le même source
tourne sur le moteur Rose (oracle hôte) et sur ARM (`script[i]` = `ldr [base + i*4]`).

## 3. Étape 1 — écran éditeur, coloration syntaxique

`ui.c` dessine sur 320×240 (RGB565) :

- en-tête bleu foncé (16 px) : « ROSE STUDIO » et le numéro de ligne ;
- zone d'édition : 7 lignes visibles (défilement automatique), 44 colonnes,
  police EADK petite (glyphe 7×14) ;
- curseur : barre verticale noire d'1 px sur 13 px ;
- zone de résultats (5 lignes) et pied de page « EXE:executer BACK:quitter ».

Coloration, caractère par caractère, par une machine à états (`colorer`) :
mots-clés Rose (`si`, `sinon`, `tant_que`, `fn`, `retour`, `pour`, `vrai`,
`faux`, `et`, `ou`, `non`) en **rouge** (`0xF800`), nombres en **bleu**
(`0x001F`), chaînes entre guillemets en **vert** (`0x07E0`), reste en **noir**.
Chaque caractère est dessiné par `eadk_display_draw_string` avec la couleur
voulue (le fond est blanc), ce qui passe par la table trampoline
(`_userland_trampoline_address + index*4`, index 0 = `draw_string`).

Preuve (capture texte des appels EADK, `capture_edition.txt`, dernière trame) :

```
S 4 20 0 0 65535 x          # x = 12  -> « 12 » en bleu
S 32 20 0 31 65535 1
S 39 20 0 31 65535 2
S 4 35 0 63488 65535 s     # si  -> rouge
S 11 35 0 63488 65535 i
S 53 35 0 31 65535 3       # 3 -> bleu
S 102 35 0 2016 65535 "    # "grand" -> vert (0x07E0)
...
R 165 35 1 13 0            # curseur
```

Image : `ecran_edition_030.png`.

## 4. Étape 2 — boucle clavier

Boucle `eadk_event_get(&timeout)` (`svc #23` sur la machine). Les événements
EADK (`eadk.h`) sont traduits en caractères : chiffres, opérateurs,
`= > < { }` espace, ponctuation, et **toutes** les lettres (`lower_*` et
`upper_*` via un `switch` explicite — les codes des lettres ne sont pas
contigus). `EXE` exécute puis ouvre une nouvelle ligne (comportement REPL),
`BACKSPACE` efface (et fusionne les lignes), les flèches déplacent le curseur,
`BACK` quitte.

Sous qemu, `stub_eadk.c` rejoue `replay.c` (généré par `gen_replay.py`) et
capture chaque appel. Un `EXE` sur `x = 12` puis la saisie de
`si x > 3 { >> x * 2 }` puis `EXE` produit bien l'affichage et le résultat.

## 5. Étape 3 — mini-interpréteur Rose

`app.rose` implémente, en Rose pur :

- littéraux entiers, variables `a`..`z`, `+ - * /`, parenthèses ;
- `>> expr` (sortie), `x = expr` (affectation) ;
- `si expr { … }` et `tant_que expr { … }` imbriqués ;
- comparaisons `< <= > >= == !=` (les `si`/`tant_que` en ont besoin).

Structure : `instruction` (une instruction), `bloc` (jusqu'au `}`),
`expr_p` (précédence par redescendance : comparaisons < `+ -` < `* /`),
`facteur`, `nombre`, `sauter_bloc`. L'état mutable (position, table des
variables, sorties, erreurs, garde-fou) est fourni par le runtime C `rc_*` :
Rose 0.1.98 n'a pas d'affectation par index, donc une liste Rose ne peut pas
servir de table de variables.

### Oracle hôte

La même `app.rose` exécutée par le moteur Rose sur l'hôte (`rose aot`,
`aideurs_hote.rose` implémente `rc_*` en Rose, `test_hote.rose` orchestre) :

```
x = 2 ; >> x*3+1   (attendu 7)       sortie 7
boucle               (attendu 0 1 2)  sortie 0 1 2
si puis suite        (attendu 42 9)   sortie 42 9
division             (attendu 2)      sortie 2
```

### Preuve qemu

`test_interp.c` lance quatre scripts sur le Thumb abaissé et compare :

| Script | Attendu | Résultat |
|---|---|---|
| `x = 2` / `>> x * 3 + 1` | `7` | OK |
| `i = 0` / `tant_que i < 3 { >> i i = i + 1 }` | `0 1 2` | OK |
| `si 1 < 2 { >> 42 }` / `>> (1+2)*3` | `42 9` | OK |
| `>> 10 / 4` | `2` | OK |

`qemu-arm-static ./test_interp.elf` → code de sortie **0**.

## 6. Preuves d'intégration

- `qemu-arm-static ./app_qemu.elf` (EADK simulée) : capture complète,
  `= 24` après `x = 12` puis `si x > 3 { >> x * 2 }`, et `erreur 2` pour
  `>> 5 / 0` (`ecran_execution_029.png`, `ecran_erreur_009.png`).
- Le `.nwa` est validé par l'outil officiel :

```
$ nwlink nwa-name rose_studio.nwa
Rose Studio
$ nwlink nwa-bin rose_studio.nwa rose_studio.bin      # OK, 14 120 o
$ nwlink nwa-elf rose_studio.nwa rose_studio.elf      # OK
```

- Dans l'ELF final, les seuls `svc` sont `#0x14` (`display_push_rect_uniform`)
  et `#0x17` (`events_get_event` = 23), conformes à `svcall.h` ;
  `draw_string` passe par la trampoline (index 0), et
  `_userland_trampoline_address` vaut `0x90010030`.
- `rose_studio.nwa` : sha256 `f82827c1e2219de3a487cfda3ba6728663afb8e8de8b1817e02a3267874659de`
  ; `rose_studio.bin` : sha256 `105b189c88a0e60f936852e9e827696b23487de49477941502f3edd4be63c556`.

## 7. Deux extensions de l'abaissement RIR → ARM

Le diff `diffs/abaissement_rir_arm.rose.patch` (55 lignes ajoutées, 4
retirées) ajoute :

1. **Appels externes** : une fonction déclarée sans corps
   (`@dll/@sym fn rc_emit(…)`, RIR « fonction rc_emit (sans RIR) ») est
   appelée par `movw r3, #:lower16:sym ; movt r3, #:upper16:sym ; blx r3`.
   Les deux demi-mots portent des relocations `R_ARM_MOVW_ABS_NC` /
   `R_ARM_MOVT_ABS` (le bit Thumb est inclus dans la valeur résolue).
2. **`idx`** : `script[i]` d'une liste d'entiers se lit
   `lsls r1, r0, #2 ; ldr r0, [base, r1]`.
3. `partie_entiere(x)` sur un entier machine est l'identité (`sdiv` tronque
   déjà), ce qui permet d'écrire le même source pour l'hôte et ARM.

Le driver `pilote_arm.rose` imprime le manifeste (point d'entrée, symboles
externes, positions des `movw` à reloger) et écrit `code.bin` ;
`gen_s.py` en déduit un `.s` llvm-mc (`movw r3, #:lower16:rc_emit` …).

## 8. Vrai bug trouvé dans l'émetteur Thumb

`diffs/emetteur_thumb_arm.rose.patch` : dans `at_bl` et `at_b_wide`,
`imm10` était calculé par `x / 2048 % 1024` (bits 20..11) au lieu de
`x / 4096 % 1024` (bits 21..12). Les petits déplacements testés jusqu'ici
tombaient par chance sur les mêmes bits ; un saut arrière de −2514 o dans
l'interpréteur a produit `f7fe fb17` au lieu de `f7ff fb17` et a fait
diverger le programme. Correction d'une ligne dans chaque fonction ; le
programme de test `t_ops` et l'interpréteur passent après correction.

## 9. Ce qui reste

- **Validation matérielle** : aucune calculatrice n'est branchée ici ; le
  `.nwa` est validé par `nwlink` et le même code tourne sous qemu avec une
  EADK simulée. Il reste à l'installer (`nwlink install-nwa`) et à vérifier
  la vitesse de rafraîchissement (un `draw_string` par caractère).
- **Interpréteur** : `sinon`, `%`, `^`, fonctions utilisateur, chaînes de
  l'interprété ; les valeurs sont des entiers 32 bits (division tronquée,
  modulo non exposé).
- **Éditeur** : coupes/colle, sélection, défilement horizontal, clignotement
  du curseur, sauvegarde du script (flash externe / données externes).
- **Mémoire** : 220 Kio de tas, non consommés ici (l'app n'alloue pas) ;
  l'interpréteur travaille sur la pile (profondeur d'imbrication × cadre).
- **Backend** : l'abaissement reste limité aux entiers machine ; les valeurs
  Rose complètes (rationnels, bigint, listes, chaînes) demandent le runtime
  décrit dans `BACKEND_ARM_ROSE.md` §9.6.

## 10. Rose Studio v2 (état du 12/12/2026)

_Sources de ce chantier : `/tmp/opencode/app_rose2/` (volatil). Aucun fichier
du dépôt n'est modifié, hors cette section. Chaine reproductible :
`build2.sh` (interpréteur → Thumb, oracle hôte, UI, captures, `.nwa`), les
étapes Rose sous `systemd-run --user --scope -p MemoryMax=4G -p MemorySwapMax=0`._

### 10.1 Palette : rouge vif + lime, aucun bleu

| Usage | RGB565 | Rendu |
|---|---|---|
| fond | `0x0000` | noir |
| texte courant | `0xFFFF` | blanc |
| en-têtes | `0xF800` | barre rouge, texte blanc, « v2 » en lime clair |
| mots-clés | `0xF800` | rouge vif |
| opérateurs | `0xA000` | rouge sombre |
| nombres | `0x07E0` | lime |
| chaînes | `0xB7E0` | lime clair |
| curseur | `0x07E0` | barre lime 2×13 px |
| sélection | `0x07E0` + `0x0000` | fond lime, texte noir |
| commentaires | `0x8410` | gris |
| erreurs | `0xF800` | rouge |
| résultats `= n` | `0x07E0` | lime |

Vérification sur l'ensemble des captures : les seules couleurs émises sont
`{0x0000, 0x4208, 0x07E0, 0x8410, 0xA000, 0xB7E0, 0xF800, 0xFFFF}` et aucune
n'a un composant bleu dominant (`b > max(r,g)+4` : 0 occurrence).

### 10.2 Fonctionnalités ajoutées

- **Menu principal** : Éditeur / Exemples / Aide / À propos (`HAUT`/`BAS` choix,
  `OK` validation, `BACK` quitter).
- **Exemples intégrés** (5) : factorielle, fibonacci, boucle, si/sinon,
  tant_que ; `OK` charge l'exemple dans l'éditeur.
- **Exécution** (`EXE`) avec panneau de sortie : résultats `= n` en lime,
  erreur `erreur n` en rouge ; les 6 dernières valeurs sont affichées avec un
  marqueur `...` en cas de troncature.
- **Défilement vertical** de l'éditeur (7 lignes visibles, suivi du curseur).
- **Curseur clignotant** : `eadk_event_get` avec un délai de 400 ms ; sous qemu,
  un événement `TIC` du rejeu alterne curseur affiché / masqué (deux captures).
- **Sélection** : `MAJ+GAUCHE/DROITE` étend la sélection sur la ligne, effacée
  par `BACKSPACE` ou remplacée à la saisie ; rendu fond lime / texte noir.
- **Mémoire douce** : le script est sauvegardé en quittant l'éditeur et
  restauré en y revenant (mémoire statique de l'app). Une relance *froide* ne
  peut pas le conserver : l'API EADK n'offre que des données externes en
  lecture seule (`extern const char* eadk_external_data`) et pas de stockage
  inscriptible ; le runtime ne le permet donc pas (voir 10.6).
- **Aide** : écran listant la syntaxe réellement supportée.
- **Interpréteur** (`app.rose`, toujours écrit en Rose et abaissé en Thumb) :
  ajout de `si … sinon …`, de `%`, de `et`/`ou` et des commentaires `#` ;
  `>> expr` n'affiche plus rien après une erreur (ex. `>> 5 / 0` → `erreur 2`).

### 10.3 Captures par écran (qemu ARM, EADK simulée)

Toutes dans `/tmp/opencode/app_rose2/` (PNG 640×480, rendu du rejeu EADK) :

| Écran | Capture | Contenu clé |
|---|---|---|
| Menu principal | `ecran_menu_000.png` | 4 entrées, « Editeur » sélectionné |
| Exemples | `ecran_exemples_002.png` | 5 exemples + descriptions |
| Aide | `ecran_aide_003.png` | syntaxe supportée |
| À propos | `ecran_apropos_004.png` | « ROSE STUDIO v2 », palette |
| Éditeur coloré | `ecran_edition_019.png` | `si x > 3 { >> 12 }` |
| Couleurs (chaîne) | `ecran_couleurs_022.png` | mot-clé, nombres, opérateurs, chaîne |
| Sélection | `ecran_selection_006.png` | `bc` en fond lime |
| Curseur affiché / masqué | `ecran_curseur_003.png` / `ecran_curseur_002.png` | barre lime présente / absente |
| Défilement | `ecran_defilement_011.png` | « ligne 9 », script défilé |
| Mémoire douce | `ecran_sauvegarde_008.png` | `a = 7` restauré après menu → éditeur |
| Exéc. factorielle | `ecran_exec_factorielle_004.png` | `= 120` |
| Exéc. fibonacci | `ecran_exec_fibonacci_005.png` | `= 0 1 1 2 3 5` |
| Exéc. boucle | `ecran_exec_boucle_006.png` | `= 0 1 4 9 16` |
| Exéc. si/sinon | `ecran_exec_si_sinon_007.png` | `= 200` puis `= 7` |
| Exéc. tant_que | `ecran_exec_tant_que_008.png` | `= 3 2 1` |
| Erreur | `ecran_erreur_010.png` | `erreur 2` (division par zéro) |

Les sorties des exemples sont produites par le même interpréteur Rose abaissé
en Thumb, exécuté sous qemu ; elles sont relues dans le texte des trames
(`capture_exec_*.txt`). `test_interp.elf` (4 scripts, comparaisons incluses)
sort avec le code 0, et l'oracle hôte (`h_aot`, même `app.rose` sur le moteur
Rose) redonne `7`, `0 1 2`, `42 9`, `2`.

### 10.4 `.nwa` final

```
$ nwlink nwa-name rose_studio.nwa
Rose Studio
$ nwlink nwa-bin rose_studio.nwa rose_studio.bin    # OK, 17 008 o
$ nwlink nwa-elf rose_studio.nwa rose_studio.elf    # OK
```

- `rose_studio.nwa` : 25 004 o, sha256 `08ab4b13fe76fae2b7ef002ef6c7c297198104e73fb0f0bb43e9dcc3a18172e5`
- `rose_studio.bin` : 17 008 o, sha256 `a9b3dfc2875cd6701d0168188ee5c98fcc715f15f4d9dce2a1822c07a66eea15`
- code Thumb de l'interpréteur : `rose_app.o` = 8 428 o (code 7 046 o)
- dans l'ELF final, les seuls `svc` sont `#0x14` (affichage) et `#0x17`
  (événements) ; `_userland_trampoline_address` = `0x90010030`.

### 10.5 Diffs d'encodeurs

**Aucun nouveau diff.** Les deux correctifs du v1 sont déjà dans le dépôt :
`diff compilateur/emetteur_thumb_arm.rose /tmp/opencode/app_rose2/…` et idem
pour `abaissement_rir_arm.rose` sont vides. Les ajouts de la v2 (`sinon`, `%`,
`et`/`ou`, commentaires) n'utilisent que des abaissements existants
(`sdiv`+`mls`, `ands`/`orrs`, `cmp`/`cs`, sauts déjà couverts).

### 10.6 Ce qui reste

- **Matériel** : toujours aucune calculatrice branchée ; validation `nwlink`
  + qemu/EADK simulée seulement (`nwlink install-nwa` à faire).
- **Persistance froide** : impossible avec l'API EADK actuelle (données
  externes en lecture seule) ; la mémoire douce ne survit qu'à la session.
  Un `.noinit` ou un stockage inscriptible d'un futur runtime pourrait s'y
  brancher sans changer l'UI (`sauvegarder_script`/`restaurer_script`).
- **Interpréteur** : `^`, fonctions utilisateur, chaînes interprétées ;
  valeurs entières 32 bits seulement.
- **Éditeur** : défilement horizontal, couper/coller, multi-lignes pour la
  sélection.
- **Performance** : un `draw_string` par caractère ; à mesurer sur l'appareil.

## 11. Élargir ce qui tourne : mesures, goulots, plan et étape 1 prouvée (12/12/2026)

_État daté. Sources, manifestes et captures : `/tmp/opencode/arm4/` (volatil).
Aucun fichier du dépôt modifié hors cette section ; les diffs sont des copies
prêtes à appliquer. Outils : C0 0.1.98 (`fix25.elf`), `qemu-arm-static`,
`llvm-mc`/`llvm-objdump`, `nwlink`. Les AOT tournent sous
`systemd-run --user --scope -p MemoryMax=4G -p MemorySwapMax=0`._

Question posée : un programme Rose CLASSIQUE (chaînes, grands nombres, tables,
fonctions) tournera-t-il sur la calculatrice ? Réponse mesurée : **pas avec le
moteur complet actuel** (§11.4), **oui pour un sous-ensemble classique borné**
avec un runtime compact reconstruit par étapes (§11.5), dont **l'étape 1 est
implémentée et prouvée sous qemu** (§11.6).

### 11.1 Empreinte mesurée

App de base (Rose Studio v2, §10, reproduite à l'identique dans `arm4/` :
mêmes sha256) :

| Élément | Mesure |
|---|---|
| `rose_studio.nwa` / `.bin` | 25 004 o / 17 008 o |
| `.text` final (ELF `.nwa`) | 14 314 o |
| `.rodata` / `.data` | 1 538 o / 12 o |
| `.bss` / `.heap` | 6 088 o / 256 044 o (+ 12 o de `.data` = 262 144 o = 256 Kio de SRAM) |
| `rose_app.o` (interpréteur Thumb) | 7 090 o de `.text` |
| `ui.o` | 6 878 o `.text` + 5 840 o `.bss` |
| `runtime_app.o` (état `rc_*`) | 362 o `.text` + 248 o `.bss` |
| Interpréteur, RIR source | 26 fonctions, 263 ops, 16 347 o de RIR |
| Tas consommé par les programmes | **0 o** (aucun `malloc` dans les objets ARM ; l'app n'alloue pas) |
| Pile (qemu, peinture 0xA5) | 948 o (factorielle, fibonacci, boucle, tant_que), 852 o (si/sinon) |

Le tas reste donc **entièrement disponible** aujourd'hui : 256 044 o mesurés
dans l'ELF (soit la SRAM restante après `.bss`/`.data`), à comparer au budget
de travail de ~220 Kio cité pour l'app. C'est la contrainte à répartir, pas une
ressource consommée.

Moteur complet sur PC (même programme, exécution froide : le cache RIR de
`/tmp/opencode/rircache_*` est clé sur le contenu, chaque essai est donc
repayé) :

| Programme | maxrss médiane |
|---|---|
| `>> 0` (base) | 752 Ko |
| factorielle 5 | 2 480 Ko |
| fibonacci | 4 496 Ko |
| boucle | 3 856 Ko |
| si/sinon | 4 176 Ko |
| tant_que | 3 696 Ko |
| classique (chaîne + table + fonction + 30!) | 5 616 Ko |

Contraste : < 1 Kio de pile et 0 tas sur ARM, contre 2,5–5,6 Mo de RSS pour le
même petit programme sur le moteur complet (dont ~0,75 Mo de base).

### 11.2 Où passe le code ARM de l'interpréteur (RIR abaissé)

Un instrument de mesure a été ajouté à une COPIE de
`abaissement_rir_arm.rose` (`arm4/abaissement_mesure.rose`) : chaque op et
chaque nœud d'expression est imputé de ses octets Thumb émis (coût propre par
reconstruction de l'arbre post-ordre). Le code total est inchangé (7 090 o).

Par forme d'op RIR (263 ops, 6 884 o hors prologue/épilogue = 206 o) :

| Forme | Octets | Ops | o/op |
|---|---|---|---|
| `saut_si_faux_abstrait` | 3 034 | 64 | 47,4 |
| `saut_si_faux` | 1 162 | 11 | 105,6 |
| `expr` | 1 042 | 49 | 21,3 |
| `affect` | 1 030 | 68 | 15,1 |
| `retour_abstrait` | 224 | 22 | 10,2 |
| `affect_ast` | 186 | 18 | 10,3 |
| `saut` | 104 | 26 | 4,0 |
| `retour` | 102 | 5 | 20,4 |

Par nœud d'expression (coût propre, 845 nœuds, 6 050 o) :

| Primitive | Octets | Nœuds | o/nœud |
|---|---|---|---|
| `(bin …)` (arithmétique, comparaisons, `et`/`ou`) | **2 440** | 194 | 12,6 |
| `entier` (littéral, `movw`+`movt`) | 1 096 | 137 | 8,0 |
| `(app ch …)` = `script[i]` | 512 | 32 | 16,0 |
| `(n …)` | 472 | 59 | 8,0 |
| `(v …)` variable | 416 | 208 | 2,0 |
| `slot` (paramètre) | 238 | 119 | 2,0 |
| `(app avance …)` | 200 | 25 | 8,0 |

Par fonction : `expr_p` 2 566 o (98 ops), `instruction` 1 890 o (69),
`facteur` 486 o, `saute_blanc_depuis` 390 o, `est_sinon` 356 o.

Classement des goulots de CODE : 1) l'évaluation d'expressions (`bin` +
littéraux = 3 536 o, 58 % des nœuds mesurés) ; 2) les sauts conditionnels
(`saut_si_faux*` = 4 196 o, 61 % du code des ops) ; 3) l'accès `script[i]` et
les appels (16 o et 8–18 o chacun) ; 4) la lecture de variables (2 o, marginal).
Le code suit le nombre d'expressions, pas les types : une valeur étiquetée
coûte le même encodage qu'un entier.

### 11.3 Le programme classique : fait par le moteur complet, pas par l'ARM actuel

`arm4/prog/classique.rose` (chaîne, table, fonction, grand nombre) :

```
$ fix25.elf prog/classique.rose
7
20
265252859812191058636308480000000      # 30! : 33 chiffres, dépasse 64 bits
49
bonjour !
```

Son RIR tient en 13 ops `$principal` (5 sorties : 4 `afficher` + 1
`afficher_abstrait` ; 6 affectations : 4 `affect` + 2 `affect_ast` ; 1
`saut_si_faux_abstrait` ; 1 `saut`) + `carre`. Passé dans l'abaissement ARM :
**202 o émis** et 4 trous :

```
DIAG expr_non_abaisee:s | appel_non_resolu:longueur | expr_non_abaisee:lst | expr_non_abaisee:s |
```

Autrement dit : le squelette entier est abaissable, mais **chaque valeur non
entière manque** (littéral chaîne, littéral liste, `longueur`, concaténation).
Tailles de la représentation de valeurs documentée par `moteur_valeurs.rose`
(`liste<entier>` plate, 1 mot = 4 o en ARM32) :

| Valeur | Mots | Octets ARM32 |
|---|---|---|
| entier `[1, n]` | 2 | 8 |
| chaîne de n caractères `[3, c…]` | n+1 | 4n+4 |
| liste de n éléments `[4, e…]` | n+1 | 4n+4 |
| table de m paires `[5, k, v…]` | 2m+1 | 8m+4 |
| grand nombre de c chiffres `[6, s, cnt, d…]` | c+3 | 4c+12 |

Exemples : « bonjour » 32 o ; 30! (33 chiffres) 144 o ; 300! (615 chiffres)
2 472 o ; une liste de 1 000 éléments 4 004 o.

Classement des goulots de RUNTIME pour un programme classique :
1) **grands nombres** (aucun encodage ARM, et l'entier étiqueté 30 bits déborde
dès 13! = 6 227 020 800) ; 2) **chaînes** (littéral + concaténation + affichage) ;
3) **tables/listes** (littéral, indexation) ; 4) **fonctions utilisateur**
(`fn`, cadres, retour) ; 5) l'appel `longueur`.

### 11.4 Le mur mémoire du moteur complet, chiffré

Mesures froides du moteur complet en construisant des valeurs (maxrss) :

| Programme | maxrss | Élément |
|---|---|---|
| base `>> 0` | 752 Ko | plancher du moteur |
| liste de 100 éléments | 4 976 Ko | |
| liste de 1 000 | 30 576 Ko | |
| liste de 2 000 | 91 056 Ko | |
| liste de 4 000 | 317 296 Ko | |
| liste de 10 000 | 1 838 576 Ko | |
| chaîne de 2 000 caractères | 22 896 Ko | |
| 300! (615 chiffres) | 17 088 Ko | |

La croissance est **quadratique** en N : `joindre` recopie la liste et les
versions intermédiaires ne sont pas récupérées (4 000 éléments = 317 Mo). Un
interposeur `malloc` (`arm4/heap_compte.c`) ne voit que 472 o : le moteur
alloue par sa propre arène, le maxrss est la seule mesure disponible. Avec la
même stratégie, 220 Kio plafonneraient autour de **quelques dizaines
d'éléments** de liste. C'est ce mur-là, pas le budget de code, qui interdit le
moteur complet sur la calculatrice (`fix25.elf` = 3 944 589 o de code,
~18× le budget).

### 11.5 Plan architectural incrémental (chiffré)

Principe : valeurs étiquetées dans un mot (bit 0 = 0 entier 30 bits, 1 = poignée
d'objet), objets dans une **arène statique** de mots 32 bits, runtime en C court
comme `runtime_app.c`. Le budget se répartit ainsi : SRAM 256 Kio = pile 32 Kio
+ `.bss` de l'app (UI, descripteurs, arène) + `.heap` EADK restant.

| Étape | Ce qu'elle débloque | Coût mesuré / estimé | État |
|---|---|---|---|
| 0. entiers machine, variables a..z | les 5 exemples actuels | 7 090 o Thumb, 0 o tas, ≤ 948 o pile | fait (§10) |
| 1. valeurs étiquetées + chaînes courtes + tables fixes en arène | `"…"`, `longueur`, concaténation, `[a,b,c]`, `t[i]` | **mesuré** : +1 980 o Thumb (interpréteur 7 090 → 9 070), +2 258 o runtime C, +17 940 o `.bss` (arène 16 Kio) | **fait et prouvé** (§11.6) |
| 2. arène à récupération (remise à zéro par instruction + racines) | boucles longues sans saturer | mesuré : 600 chaînes saturent l'arène sans récupération ; estimé +1–2 Kio de code, pic = jeu vivant (~8 mots) | à faire |
| 3. fonctions utilisateur (`fn`, cadres, récursion) | appels, retour, variables locales | estimé +2 Kio Thumb (l'ABI AAPCS est déjà abaissée) ; ~48 o de pile par niveau | à faire |
| 4. grands nombres (signe + chiffres décimaux, `mul` O(d²)) | 30!, 100!, factorielles exactes | estimé +2–4 Kio Thumb ; 4 o par chiffre (30! = 144 o, 300! = 2 472 o, 1 000! = 10 272 o) | à faire |
| 5. GC mark-sweep sur l'arène | programmes longs, valeurs partagées | estimé +1–2 Kio Thumb, tas inchangé | à faire |
| 6. chaînes UTF-8, tables hachées, rationnels | confort, au-delà du classique | non chiffré | plus tard |

Le tout (étapes 1–5) reste estimé à **~16–21 Kio de Thumb** et un jeu vivant de
quelques dizaines de Kio : la calculatrice peut tenir un sous-ensemble
classique. Ce qui ne tient pas : le moteur complet et le calcul formel
multi-variables (`moteur_complet.rose` = 28 330 l., `fix25.elf` 3,9 Mo).

### 11.6 Étape 1 testée sous qemu, comparée à l'oracle

Sources dans `/arm4/` : `app4.rose` (interpréteur élargi, 10 255 o),
`runtime_valeurs.c` (runtime C, 2 258 o `.text`), `externes_calc4.rose`
(déclarations `rv_*`), `bench_valeurs.c` (harnais qemu), `build_valeurs.sh`,
`build_nwa4.sh`.

Conception : un mot 32 bits, bit 0 = 0 → entier `v >> 1` (±2^30), bit 0 = 1 →
poignée d'objet (chaîne ou table) dans une arène de 4 096 mots (16 Kio) + 128
descripteurs. Le runtime expose `rv_add/sub/mul/div/mod`, comparaisons,
`rv_truth`, `rv_str_*`, `rv_tab_*`, `rv_index`, `rv_longueur`. L'interpréteur
(`expr_p`, `facteur`, `instruction`) route arithmétique et conditions par ces
primitives ; **aucun littéral de chaîne ni de liste n'est introduit dans
`app4.rose`** (l'abaissement ARM ne les couvre pas encore : §11.3).

Mesure de l'app élargie :

| Élément | Base | Élargie |
|---|---|---|
| interpréteur Thumb | 7 090 o | 9 070 o |
| runtime C des valeurs | 362 o (`rc_*`) | 362 + 2 258 o |
| `.nwa` / `.bin` | 25 004 / 17 008 o | **33 752 / 21 004 o** |
| `.text` final | 14 314 o | 18 310 o |
| `.bss` / `.heap` | 6 088 / 256 044 o | 24 028 / 238 104 o |

Le `.nwa` élargi est validé par `nwlink nwa-name` (« Rose Studio ») et
`nwa-bin` (21 004 o), et il reste **238 Kio de tas EADK** après l'arène.

Capture qemu (`qemu-arm-static ./bench_valeurs.elf`, extrait de
`arm4/captures_valeurs.txt`) :

```
PROG entiers          pile=876  arene_pic=0    objets=0   erreur=0 : 7
PROG chaine           pile=996  arene_pic=7    objets=1   erreur=0 : bonjour 7
PROG table            pile=1228 arene_pic=3    objets=1   erreur=0 : 20 40
PROG mixte            pile=1228 arene_pic=17   objets=4   erreur=0 : bonjour 4
PROG comparaisons     pile=876  arene_pic=6    objets=2   erreur=0 : 1 1 1
PROG factorielle10    pile=1036 arene_pic=0    objets=0   erreur=0 : 3628800
PROG debordement13    pile=1036 arene_pic=0    objets=0   erreur=3            (13! > 2^30)
PROG factorielle      pile=1036 arene_pic=0    objets=0   erreur=0 : 120
PROG fibonacci        pile=1036 arene_pic=0    objets=0   erreur=0 : 0 1 1 2 3 5
PROG si_sinon         pile=940  arene_pic=0    objets=0   erreur=0 : 200 7
PROG arene_100        pile=1036 arene_pic=800  objets=100 erreur=0 : 100
PROG arene_600        pile=1036 arene_pic=4096 objets=128 erreur=4            (arène pleine)
```

Comparaison à l'oracle `fix25.elf` sur les mêmes scripts :

| Script | Oracle moteur complet | ARM élargie |
|---|---|---|
| `x = 2 ; >> x*3+1` | 7 | 7 |
| `s = "bonjour" ; >> s ; >> longueur(s)` | bonjour, 7 | bonjour, 7 |
| `t = [10,20,30] ; >> t[1] ; >> t[0]+t[2]` | 20, 40 | 20, 40 |
| `s = "bon" ; >> s + "jour"` | bonjour | bonjour |
| `>> 3 < 4 ; >> "abc" < "abd" ; >> 2 == 2` | vrai vrai vrai | 1 1 1 (même valeur ; le moteur affiche `vrai`) |
| factorielle 10 | 3 628 800 | 3 628 800 |
| factorielle 13 | 6 227 020 800 | **erreur 3** (débordement signalé, pas de bouclage silencieux) |
| `t = [1,2,3] ; >> t[0]*t[1]+t[2]` | 5 | 5 |
| les 5 exemples de l'app | (identiques, §10) | identiques : 120 ; 0 1 1 2 3 5 ; 0 1 4 9 16 ; 200 7 ; 3 2 1 |

Tout est identique à l'oracle sauf le débordement entier (le mur §11.5 étape 4)
et l'affichage booléen (`vrai` vs `1`). `arene_600` prouve que l'étape 2 est
nécessaire : l'arène croît linéairement (800 mots pour 100 chaînes) et sature
sans récupération.

### 11.7 Ce qui reste

- Étape 2 (récupération d'arène) : racines = variables a..z, sorties, valeurs
  en cours ; remise à zéro sûre entre instructions.
- Étape 3 (fonctions), étape 4 (grands nombres), étape 5 (GC) : voir §11.5.
- L'affichage des chaînes dans l'UI est branché (`rv_texte` dans `ui.c` de la
  copie), mais aucune capture d'écran de l'app élargie n'a été refaite ici :
  la preuve de l'étape 1 est l'exécution qemu de l'interpréteur + runtime.
- Validation matérielle toujours impossible ici (pas de calculatrice
  branchée) : `nwlink` + qemu/EADK simulée seulement.
- Le programme classique COMPLET (§11.3) ne tourne pas encore : il manque `fn`
  (étape 3) et les grands nombres au-delà de 2^30 (étape 4).

## 12. Étapes 2 et 3 : arène à récupération, fonctions utilisateur, captures (12/12/2026)

_État daté. Sources finales, diffs, captures et `.nwa` : `/tmp/opencode/arm5/`
(volatil). Aucun fichier du dépôt modifié hors cette section : les deux diffs
sont des copies prêtes à appliquer sur `calculatrice/app4.rose` et
`calculatrice/runtime_valeurs.c`. Outils : C0 0.1.98 (`fix25.elf`),
`qemu-arm-static`, `llvm-mc`/`llvm-objdump`, `nwlink`. Les AOT tournent sous
`systemd-run --user --scope -p MemoryMax=4G -p MemorySwapMax=0`._

L'étape 1 (§11.6) saturait l'arène de 4 096 mots / 128 objets : `arene_600`
finissait en `erreur 4`. Cette section livre **l'étape 2** (arène à
récupération), **l'étape 3** (fonctions utilisateur `fn`), et les **captures
d'écran réelles** de Rose Studio avec ces deux étapes.

### 12.1 Étape 2 : récupération par marquage + compactage

Principe (dans `runtime_valeurs5.c`, copie de `runtime_valeurs.c`) :

- **Points sûrs** : entre deux instructions de *premier niveau* seulement
  (`rc_profondeur() == 0`), c'est-à-dire quand aucune valeur n'est en vol dans
  l'interpréteur. Une boucle de premier niveau récupère donc à *chaque*
  itération.
- **Racines** : les 26 variables `a..z` du cadre courant + les sorties
  (`rc_racines`/`rc_racines_pose` dans `runtime_app5.c`).
- **Marquage** des objets atteignables depuis les racines (pile explicite,
  sans récursion), en suivant les éléments des tables.
- **Compactage** des descripteurs et des mots d'arène dans l'ordre des anciens
  indices : la destination d'un objet est toujours ≤ sa source, donc la copie
  sur place est sûre ; les poignées contenues dans les tables et dans les
  racines sont traduites (`ancien indice → nouvel indice`).

Le coût vivant est celui du jeu de racines, pas de l'historique : le pic
mesuré retombe à **24 mots / 3 objets** quel que soit le nombre d'itérations.

Mesures qemu (`bench_valeurs5.elf`, extrait de `captures_valeurs5.txt`) :

| Programme | Étape 1 (§11.6) | Étapes 2+3 |
|---|---|---|
| `arene_100` | pic 800 mots, 100 objets | **pic 24 mots, 3 objets**, 304 reprises |
| `arene_600` | **erreur 4** (pic 4096, 128 objets) | **600**, pic 24, 1 804 reprises |
| `arene_2000` | — | **2 000**, pic 24, 6 004 reprises |
| `arene_5000` | — | **5 000**, pic 24, 15 004 reprises |
| `arene_vivant` (`a="un"`, `b="deux"` vivants pendant 900 créations) | — | `undeux 900` |
| `arene_table2` (table `[k,"ab","cd"]` 600 fois) | — | `600` |
| `arene_imbrique` (`t=[[k,k+1],"xy"]` 400 fois puis `t[0][1]`) | — | `400` |

Un programme qui saturait passe donc, et bien au-delà de `arene_600` : 5 000
itérations avec un pic constant de 24 mots.

**Bug réel trouvé au passage** : le littéral de table de l'étape 1 écrivait ses
éléments dans l'arène *au fil de l'eau* ; un élément qui alloue (chaîne, table
imbriquée) écrasait les mots déjà écrits de la table en cours (`t = ["ab", 1]`
donnait `t[1]` faux, `[[1,2],"xy"]` était corrompu). Correction : les éléments
sont empilés dans une zone de transit (`g_stage`) et recopiés en bloc par
`rv_tab_cree` ; la pile de transit gère l'imbrication.

### 12.2 Étape 3 : fonctions utilisateur (`fn`)

Dans `app5.rose` (copie de `app4.rose`) et `runtime_app5.c` :

- **Déclaration** `fn c(x) { ... }` : le corps n'est pas exécuté, l'interpréteur
  enregistre le nom, le nombre de paramètres et le début du corps (`rc_fn_def`).
- **Appel** `c(expr, ...)` : les arguments sont évalués dans le cadre de
  l'appelant, empilés dans des emplacements C, puis un **cadre** est créé
  (copie du cadre courant : les globales restent lisibles, les affectations de
  la fonction restent locales), les paramètres sont liés, et le corps est
  exécuté par `bloc` (`rc_appel_entree`/`rc_appel_param`/`rc_appel_sortie`).
- **Retour** `retour expr` : drapeau + valeur (`rc_retour*`) ; `bloc`, `si` et
  `tant_que` s'arrêtent dès que le drapeau est posé. Récursion permise
  (`fn_fib` récursive rend 13 comme l'oracle).
- Noms de fonction et de paramètres : une lettre `a..z` (sous-ensemble du
  langage, comme les variables), 3 paramètres au plus, 16 cadres empilés au
  plus.

Résultats : `fn_carre` → `49 16` (appel imbriqué `c(c(2))`), `fn_deux` → `34`,
`fn_fib(7)` → `13`, `fn_locale` → `3 5` (la globale `g` n'est pas modifiée par
`h`, même sémantique que l'oracle), `fn_chaine` → `bonjour rose`.

### 12.3 Empreinte des deux étapes

| Élément | Étape 1 (§11.6) | Étapes 2+3 | Delta |
|---|---|---|---|
| interpréteur Thumb (`rose_app5.o`) | 9 070 o | **11 172 o** | +2 102 o |
| runtime des valeurs `.text` | 2 258 o | **3 100 o** | +842 o |
| runtime des valeurs `.bss` | 17 940 o | **36 612 o** | +18 672 o (arène 16 Kio + transit 16 Kio + marquage ~2,3 Kio) |
| runtime `rc_*` `.text` / `.bss` | 362 / 248 o | **1 372 / 2 568 o** | +1 010 / +2 320 o (cadres) |
| `.nwa` / `.bin` | 33 752 / 21 004 o | **41 272 / 24 820 o** | +7 520 / +3 816 o |
| `.text` final (ELF `.nwa`) | 18 310 o | **20 536 o** | +2 226 o |
| `.bss` / `.heap` | 24 028 / 238 104 o | **45 020 / 217 112 o** | −20 992 o de tas EADK |
| pile (qemu, peinture) | ≤ 1 228 o | **≤ 4 364 o** (récursion `fn_fib`) | ~1 100 o typique |

Le plan §11.5 estimait +1–2 Kio pour l'étape 2 et +2 Kio pour l'étape 3 : les
deux ensemble coûtent 2 102 o de Thumb. Il reste 212 Kio de tas EADK.

### 12.4 Captures d'écran (7 PNG, 320×240 rendus en 640×480)

Méthode : le script est **tapé dans l'éditeur** de l'app par rejeu clavier
EADK, `EXE` l'exécute ; les appels EADK de l'app (`eadk_display_draw_string`,
trampoline index 0 sur la calculatrice, `eadk_display_push_rect_uniform`,
`svc #0x14`) sont capturés par `stub_eadk.c` sous qemu, puis rendus par
`rendu5.py` avec la source du script en légende. Les écrans `avant` utilisent
l'interpréteur/runtime de l'étape 1, les écrans `apres` ceux des étapes 2–3 :
seule la paire `arene_*` change d'un coup.

| PNG (`/tmp/opencode/arm5/`) | Script tapé | Résultat à l'écran |
|---|---|---|
| `ecran5_chaines_035.png` | `s = "bonjour"` / `>> s` / `>> longueur(s)` | `= bonjour`, `= 7` |
| `ecran5_tables_041.png` | `t = [10, 20, 30]` / `>> t[1]` / `>> t[0] + t[2]` | `= 20`, `= 40` |
| `ecran5_boucle_045.png` | `i = 0` / `tant_que i < 5 {` / `>> i * i` / `i = i + 1` / `}` | `= 0`, `= 1`, `= 4`, `= 9`, `= 16` |
| `ecran5_si_sinon_049.png` | `x = 7` / `si x % 2 == 0 {` / `>> 100` / `} sinon {` / `>> 200` / `}` | `= 200` |
| `ecran5_fonction_045.png` | `fn c(x) {` / `retour x * x` / `}` / `>> c(7)` / `>> c(c(2))` | `= 49`, `= 16` |
| `ecran5_arene_avant_058.png` | `k = 0` / `tant_que k < 600 {` / `s = "abcdefgh"` / `k = k + 1` / `}` / `>> k` | **`erreur 4`** (étape 1) |
| `ecran5_arene_apres_058.png` | le même script | **`= 600`** (étape 2) |

### 12.5 Comparaison à l'oracle `fix25.elf`

Les 24 scripts du banc sont exécutés par le moteur complet
(`comparer_oracle.py`) : **21 identiques**, 1 écart attendu (`debordement13` :
l'oracle rend `6227020800`, l'ARM signale `erreur 3` au-delà de 2^30 = le mur
« grands nombres » de l'étape 4), et 2 scripts non comparables
(`arene_table2`, `arene_imbrique` : listes hétérogènes, que le Rose complet
refuse par typage « Liste hétérogène : entier puis chaine » alors que le
sous-ensemble ARM les accepte).

### 12.6 `.nwa` final

`rose_studio5.nwa` (41 272 o) → `rose_studio5.bin` (24 820 o),
sha256 `2569b2de…7e217dc` / `86a826b6…54e6276d`, validé par
`nwlink nwa-name` (« Rose Studio ») et `nwlink nwa-bin`.

### 12.7 Ce qui reste

- **Récupération suspendue pendant un appel de fonction** : les temporaires de
  l'appelant vivent dans des variables locales Rose, invisibles du collecteur ;
  une boucle *dans un corps de fonction* qui créerait 600 chaînes saturerait
  encore. Levée possible en déversant ces temporaires dans des racines C.
- **Grands nombres** (étape 4) : toujours 2^30 maximum ; `30!` et au-delà
  restent l'étape suivante.
- **GC mark-sweep partageant** (étape 5) : le compactage récupère déjà à chaque
  instruction ; un GC réduirait les copies quand les valeurs sont partagées.
- Fonctions : une lettre, 3 paramètres, 16 cadres, pas de fermetures ;
  `retour` hors fonction arrête le script.
- Validation matérielle toujours impossible ici (pas de calculatrice branchée).

## 13. Graphiques dans le langage : un jardin partagé, une seule primitive hôte (12/12/2026)

_État daté. Sources finales, diffs, captures et `.nwa` : `/tmp/opencode/app_rose3/`
(volatil). Aucun fichier du dépôt modifié hors cette section : les diffs sont
des copies prêtes à appliquer. Outils : C0 0.1.98 (`fix25.elf`),
`qemu-arm-static`, `llvm-mc`/`llvm-objdump`/`llvm-size`, `nwlink`. Les AOT
tournent sous `systemd-run --user --scope -p MemoryMax=4G -p MemorySwapMax=0`._

La calculatrice sait dessiner l'interface (éditeur, menus) mais le **langage**
n'avait aucune primitive de dessin. Cette étape ajoute au langage interprété
les formes `efface`, `rectangle`, `cercle`, `ligne` (plus `triangle`, `motif`,
`degrade`) et les constantes de couleur, et les rend utilisables **sur les deux
cibles** : la calculatrice (Mini Rose, qemu + EADK simulée) et le Rose standard
0.1.98 sur PC.

### 13.1 Principe : le moteur garde la brique, le jardin garde les formes

| Couche | Contenu |
|---|---|
| Moteur (Mini Rose) | la **seule** primitive hôte `dessine_rect(x, y, l, h, couleur)` liée à l'EADK (`eadk_display_push_rect_uniform`, `svc #20`), et les **10 constantes** `NOIR BLANC ROUGE VERT JAUNE CYAN MAGENTA ORANGE LIME GRIS` (RGB565) |
| Jardin (`jardins/graphique.rose`) | tous les algorithmes en Rose pur : `efface`, `rectangle`, `cercle` (disque par lignes horizontales), `ligne` (Bresenham), `triangle`, `motif` (damier), `degrade` (mélange RGB565), `racine`, `div_ent`, `canal_*`, `compose`, `melange` |
| Hôte PC | `dessine_rect` fourni par le programme : la mire mémoire des tests (aucune primitive pixel n'existe dans le moteur PC ; `jardins/gui_native.rose` gère des fenêtres et des widgets, pas des pixels) |

Le jardin est écrit dans le **sous-ensemble commun** aux deux interpréteurs
(voir l'en-tête de `jardins/graphique.rose`) : fonctions sans annotation de type, variables
d'une lettre (locales préfixées `$`), `si`/`sinon`, `tant_que`, `et`/`ou`.
Recette de portabilité mesurée : parenthéser la condition ENTIÈRE (Rose refuse
`(a * b) <= v` mais accepte `(a * b <= v)`), ne jamais utiliser `%` sur une
valeur de type `?` (Rose exige deux entiers), et ne jamais mettre un appel à
arguments dans une liste d'arguments (`f(1, g(2))` clobbe les arguments posés :
limite PRÉEXISTANTE de Mini Rose, contournée dans le jardin par une variable).

Sur PC : `importer "jardins/graphique.rose"` puis un hôte qui définit
`dessine_rect`. Sur calculatrice : l'app Rose Studio **embarque le même
fichier** et l'exécute en préambule (avant le script de l'éditeur) dans le
même tampon.

### 13.2 Extensions de Mini Rose nécessaires (`app6.rose`)

- **Noms de fonction de longueur libre** : un identifiant minuscule (lettres
  et `_`) est haché par `(h * 119 + c) % 128` et le code `hachage * 32 +
  longueur` indexe les tables `g_fn_*` (128 emplacements) ; plus de limite à
  une lettre. Un nom qui n'est pas un mot minuscule (ex. `NOIR`) n'est pas
  défini : le corps est ignoré, ce qui laisse le jardin commun aux cibles.
- **Jusqu'à 8 paramètres** (l'appel les pose un par un, `rc_fn_param`).
- **Syntaxe `$x`** : le préfixe `$` de Rose est accepté devant une variable.
- **Appel en instruction** : `efface(...)` sans affectation.
- **Constantes de couleur** en majuscules, avec `()` facultatif (`NOIR` ou
  `NOIR()`).
- **ABI ARM étendue de 4 à 7 arguments** (`compilateur/abaissement_rir_arm.rose`) :
  r0..r3 comme avant, puis r4..r6 ; le prologue pousse déjà `r4-r7`, donc le
  callee relit les arguments 5..7 avant de réutiliser les registres. Les
  appels EXTERNES restent limités à 3 arguments (r3 porte l'adresse).
  Preuve : `params5` = 54 321, `params7` = 7 654 321 au banc qemu.

### 13.3 Empreinte mesurée

| Élément | v5 (§12) | v6 graphique | Delta |
|---|---|---|---|
| interpréteur Thumb (`rose_app6.o`) | 11 172 o | **14 350 o** | +3 178 o |
| runtime `rc_*` `.text` / `.bss` | 1 372 / 2 568 o | **1 470 / 7 488 o** | +98 / +4 920 o (table de 128 noms) |
| runtime des valeurs `.text` | 3 100 o | **3 190 o** | +90 o (gardes de poignées) |
| runtime graphique (nouveau) | — | **716 o** `.text`, 36 o `.bss` | liaison EADK, cercle, Bresenham |
| UI (`ui6.o`) `.text` / `.bss` | 6 904 / 5 840 o | **15 625 / 34 516 o** | exemples + jardin embarqué + tampon de 8 192 mots |
| `.nwa` / `.bin` | 41 272 / 24 820 o | **56 364 / 37 468 o** | +15 092 / +12 648 o |
| `.text` final | 20 536 o | **24 032 o** | +3 496 o |
| `.bss` / `.heap` EADK | 45 020 / 217 112 o | **78 652 / 183 480 o** | −33 632 o de tas |

Le `.nwa` final `rose_studio6.nwa` est validé `nwlink nwa-name` (« Rose Studio »),
`nwa-bin` (37 468 o) et `nwa-elf` ; sha256 `f8b1cc51…3b26e0f104` /
`4994cde5…004448e0`.

### 13.4 Captures (qemu ARM, EADK simulée, 320×240 rendus en 640×480)

Même harnais que §12.4 : rejeu clavier dans l'app réelle, chaque
`push_rect_uniform` / `draw_string` capturé par `stub_eadk.c` puis rendu par
`rendu5.py`. Les scénarios visuels **chargent l'exemple par le menu** (DOWN,
OK, DOWN × k, OK) puis EXE ; l'app garde le dessin à l'écran (elle ne repeint
pas l'éditeur par-dessus). Chaque PNG est vérifié par sondes de pixels, pas à
l'œil.

| PNG (`/tmp/opencode/app_rose3/captures/`) | Exemple | Résultat |
|---|---|---|
| `ecran6_menu_exemples_002.png` | menu | les 8 exemples, dont maison / drapeau / fractale |
| `ecran6_maison_009.png` | maison | éffacé cyan, sol vert, mur jaune, toit rouge (2 lignes), porte orange, fenêtre cyan, soleil (cercle jaune) |
| `ecran6_drapeau_010.png` | drapeau | fond blanc, mât gris, dégradé rouge→orange, damier jaune/vert, triangle lime, soleil |
| `ecran6_fractale_011.png` | fractale | arbre récursif lime sur noir (1 744 rectangles) |
| `ecran6_factorielle_004.png` | factorielle | non-régression texte : `= 120` |

Sondes (trames rejouées) : 16/16 pixels attendus pour les trois dessins,
`= 120` retrouvé pour le texte, les trois noms présents dans le menu.

Les mêmes exemples sont exécutés par le **Rose standard 0.1.98** (oracle) :
`importer "jardins/graphique.rose"` + une mire `dessine_rect` qui imprime
`R x y l h couleur`, 2 299 rectangles, rendus en
`captures/hote_{maison,drapeau,fractale}.png`.

### 13.5 Banc qemu des primitives (`bench_graph6.elf`)

Les scripts passent par l'interpréteur abaissé, l'EADK est simulée par une
trame mémoire et des sondes de pixels vérifient le résultat (`TOUTES LES
SONDES PASSENT`) : rectangle plein et rogné (coordonnées négatives), cercle
(centre, bords, extérieur), rayon nul, lignes horizontale / verticale /
diagonale / à pente négative, triangle, damier, dégradé, 5 et 7 paramètres,
et les trois exemples complets. Non-régression des valeurs : chaînes, tables,
`fn` récursive, arène à récupération (600 itérations) inchangés.

### 13.6 Limites connues

- **Un appel à arguments dans une liste d'arguments** (`f(1, g(2))`) donne un
  résultat faux : les arguments sont posés dans une table globale partagée
  (bug préexistant de Mini Rose, non corrigé ici ; le jardin l'évite).
- **Noms de fonction hachés sur 128 emplacements** : une collision entre deux
  noms définis dans la même session écrase le premier (le jeu livré est
  vérifié sans collision avec le multiplicateur 119).
- 16 cadres d'appel, 26 variables par cadre, `$` = une lettre.
- Les constantes de couleur sont paires après étiquetage ; les valeurs brutes
  impaires qui traîneraient dans une variable seraient prises pour des
  poignées : `runtime_valeurs6.c` ajoute des gardes de bornes (une poignée
  invalide devient 0 au lieu de lire hors bornes).
- Validation matérielle toujours impossible ici (pas de calculatrice
  branchée) : `nwlink` + qemu/EADK simulée seulement.

## 16. Texte à l'écran sans trampoline EADK : police 5x7 en rectangles `svc #20` (12/12/2026)

_État daté, worktree `fork-rose-0198-release`. Livrables au dépôt :
`calculatrice/mini_rose_texte.rose` (source), `calculatrice/mini_rose_texte.nwi`
(icône NWI) et `calculatrice/mini_rose_texte.nwa` (app validée). Sorties
intermédiaires : `/tmp/opencode/mini_rose/`._

### 16.1 Pourquoi cette voie

La bissection du reset (maillons A/B/B2/B3) a montré sur le firmware 26.3.0 que :

- une app vide (`bx lr`) rend la main proprement ;
- `svc #20` (`SVC_DISPLAY_PUSH_RECT_UNIFORM`) seul fonctionne (rectangle rouge) ;
- l'app « Mini Rose » par le trampoline `_userland_trampoline_address` et la
  lecture de `[0x90010030]` réinitialisent la calculatrice.

C'est donc l'ACCÈS à `0x90010030` qui est fatal, pas l'affichage. `nwlink` 1.0.0
code en dur `trampolineStart = 0x90010030` ; le source Epsilon public ne connaît
que la trampoline ITCM `0x0020E000`.

### 16.2 Le programme

`mini_rose_texte.rose` se concatène après `emetteur_thumb_arm.rose` et
`emetteur_nwa.rose` et n'utilise que leurs encodeurs Thumb et leurs utilitaires
ELF (`en_pad`, `en_sym`, `en_sh`, …) ; il assemble le conteneur `.nwa` lui-même
(`mr_elf_nwa`, 8 sections, icône lue par `lire_octets`). Aucune référence au
trampoline, aucun appel `draw_string`.

- police bitmap 5x7 : un masque de 5 bits par ligne de glyphe ;
- chaque plage de pixels allumés devient une barre horizontale :
  `r0 = x | y<<16`, `r1 = w | h<<16`, `r2 = couleur`, puis `svc #20` ;
- écran 320x240 : fond noir plein écran, « Mini Rose » en blanc échelle 2
  (y=8), filet rouge (8, 26, 108, 2), « sans trampoline » en lime échelle 1
  (y=34) ;
- l'app se termine par `pop {r4, r5, r6, pc}` (retour au menu).

Trois variantes sont émises par le même générateur :

1. `mini_rose.nwa` : l'app livrée (`svc #20` puis retour) ;
2. `mini_svc.nwa` : `svc #20` puis `exit(0)` (qemu) ;
3. `mini_hote.nwa` : le même dessin ENREGISTRE `(r0, r1, r2)` en mémoire et
   l'écrit sur stdout (qemu) - preuve exacte des rectangles.

### 16.3 Icône

Source : `docs/assets/img/logorose.svg` (nouveau logo officiel fourni le 12/12,
rose seule avec tige et feuilles, sans wordmark ; les PNG dérivés ont été
ré-rérendus depuis). Rendu `rsvg-convert` 2048x2048, recadrage sur l'alpha,
réduction Lanczos dans 55x56, fond noir, coins arrondis (rayon 10) peints en
blanc uni - le RGB565 n'a pas de transparence. `nwlink png-nwi` donne
`mini_rose_texte.nwi` (2 861 o) ; l'icône embarquée se vérifie par md5 contre
ce fichier.

### 16.4 Mesures et preuves

| Élément | Mesure |
|---|---|
| `mini_rose.nwa` | 6 028 o, sha256 `8bab410c7411a4d8f4c1d939504e938dfc6b5ab900e33ab94a131441ca91cf1b` |
| `mini_rose.bin` (`nwlink nwa-bin`) | 5 516 o, sha256 `d05efc7b035eea3c9eda570c1f064314d319e06d1f2c098314a89a40b932f28b` |
| code Thumb de l'app | 2 544 o |
| icône NWI | 2 861 o, md5 `b13a85a5476de894ecc29ef75889d249` (identique à `mini_rose_texte.nwi` et à la section `.rodata.eadk_app_icon` de l'ELF) |
| rectangles peints | 182 (1 fond + 69 blancs + 111 lime + 1 rouge) |
| `svc #20` dans `.text` | 182, exactement (désassemblé par `llvm-mc --triple=thumbv7`) |

Chaîne reproductible, depuis la racine du dépôt :

```
cat compilateur/emetteur_thumb_arm.rose compilateur/emetteur_nwa.rose \
    calculatrice/mini_rose_texte.rose > /tmp/opencode/mini_rose/prog.rose
fix25.elf aot /tmp/opencode/mini_rose/prog.rose -o /tmp/opencode/mini_rose/prog
/tmp/opencode/mini_rose/prog
```

(`fix25.elf` = C0 0.1.98 de `rose-release-0198-build`, sous
`systemd-run --user --scope -p MemoryMax=4G -p MemorySwapMax=0`).

Validations :

```
$ nwlink nwa-name mini_rose.nwa
Mini Rose
$ nwlink nwa-bin mini_rose.nwa mini_rose.bin      # OK, 5 516 o
$ nwlink nwa-elf mini_rose.nwa mini_rose.elf      # OK
$ qemu-arm-static ./mini_hote.elf > rects.bin     # 182 rectangles, code de sortie 0
$ qemu-arm-static ./mini_svc.elf                  # svc #20 exécuté, code de sortie 0
```

Les 182 rectangles enregistrés par qemu sont IDENTIQUES à la référence
(calcul indépendant sur la même table de glyphes) : mêmes coordonnées, tailles
et couleurs, 0 écart. L'écran reconstitué est
`/tmp/opencode/mini_rose/ecran_mini_rose.png`.

### 16.5 Ce qui reste

- **Matériel** : aucune calculatrice branchée ici ; le `.nwa` est validé par
  `nwlink` et le code tourne sous qemu. Il reste `nwlink install-nwa` puis une
  vérification visuelle sur l'appareil (firmware 26.3.0).
- **Police** : 14 glyphes utiles (M R a e i l m n o p r s t + espace) ; les
  autres caractères retombent sur un cadre. Étendre la table pour du texte libre.
- **Performance sur l'appareil** : 182 `svc #20` par écran, à mesurer.

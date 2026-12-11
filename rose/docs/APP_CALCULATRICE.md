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

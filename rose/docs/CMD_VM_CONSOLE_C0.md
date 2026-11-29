# Commandes VM / console / diagnostic dans le moteur Rose/C0

**Constat daté : 28–29/11/2026.** Worktree `v25cmd1`, HEAD `9b96812`.
Fichier modifié : `compilateur/moteur_complet.rose` (patch post-génération).
Aucun commit, aucune publication, aucun binaire livré.

> Chaque mesure ci-dessous est un **constat daté**, pas une consigne.

---

## 1. Pourquoi

L'agent v24bin a comparé `cli_aide()` (Rust) et `cli_aide()` (C0) : huit
commandes annoncées dans l'aide n'étaient pas reconnues par le dispatch du
moteur C0 et tombaient dans le chemin « argument(0) = SOURCE.rose »
(`rose: fichier introuvable : rvm`, rc=1). Ce chantier les câble dans le
moteur, en Rose pur, sans comportement spécifique à un projet.

---

## 2. Ce qui est couvert

| Commande | Traitement C0 | Preuve |
|---|---|---|
| `rvm FICHIER.rosebc …` | Module `vm_rose.rose` concaténé dans le composé (chargeur ROSEBC v3 + boucle d'exécution). `rvm_run(argument(1))` dans le dispatch. | voir §6 |
| `console FICHIER` / `repl FICHIER` | Module `repl_rose.rose` déjà présent : `rep_run(lire_texte(script))`, transcription complète sur stdout. | voir §6 |
| `debug-lenteur [-n N] [prog.rose]` / `lenteur` | Ventilation démarrage / analyse / préparation-exécution, N répétitions, horloge sysfs RTC (résolution 1 s). | voir §6 |
| `aide` | Alias de `--help` : `cli_aide()`, rc=0, quel que soit argc. | voir §6 |
| `help console\\|repl\\|debug-lenteur\\|lenteur\\|--methode\\|interprété\\|interpreté` | Aides détaillées ajoutées à `cli_aide_pour()` (texte Rust miroir pour console). | voir §6 |
| `--methode` | Alias de `methode` (menu + valeur du RIR, rc=0). | voir §6 |
| `interprété` / `interpreté` | Alias de `interprete` (consommation du mot-clé, exécution par le chemin interprété). | voir §6 |

Le moteur C0 interprétant déjà tout le RIR, `interprété`, `interpreté` et
`--methode` ne changent pas de backend : ils rendent le même résultat que
`interprete`, exactement comme le font ces alias dans `main.rs` une fois
`ROSE_SANS_JIT` posé.

---

## 3. Ce qui est refusé, et pourquoi

Refus **explicite**, rc=3, message sur stderr, aucun résultat fantôme sur
stdout :

1. **`rvm` sur un snapshot v1/v2** (machine à classes/méthodes). Le module
   `vm_rose.rose` est un port de la partie 3 de `rosevm.rs` : il ne lit que
   le snapshot AST v3. Le moteur C0 n'embarque ni la machine à classes v1/v2
   ni leurs descripteurs ; simuler « Principal.<principal> » renverrait un
   faux 0. Message :
   `rose rvm : snapshot ROSEBC vN non couvert par le moteur C0 (v3 seulement ; machine à classes v1/v2 indisponible)`.
2. **`console` / `repl` sans fichier script** (REPL vraiment interactif).
   Le module `repl_rose.rose` expose `rep_run(script)` : il lit un TEXTE complet
   et rend la transcription. C0 n'a pas d'éditeur de ligne, d'historique
   `↑/↓`, de complétion `Tab`, ni de couleurs ANSI ; une entrée clavier
   devrait être lue octet par octet. Message :
   `rose console : REPL interactif (saisie clavier, historique, complétion) non couvert par le moteur C0 : fournir un fichier script`.
   Un fichier illisible reste un rc=1 (erreur d'entrée, pas une limitation).

Limites **documentées dans le rapport**, sans rc=3 car la commande reste
utile :

- `debug-lenteur` ne lance pas de sous-processus (aucune primitive C0 pour
  `CreateProcess`/`fork+exec`) : la mesure du démarrage *du processus*, la
  médiane sur N lancements et le scanner antivirus ne sont pas reproductibles
  ici. L'horloge `temps()` est stubée à 0 sous G5 ; on lit donc
  `/sys/class/rtc/rtc0/since_epoch` (1 s de résolution) via le shim
  `sc_horloge_secondes()` déjà présent. Le rapport affiche des secondes
  entières et l'effectif N, jamais des microsecondes inventées.
- `debug-lenteur` ne ré-exécute pas le programme de l'utilisateur (ses effets
  de bord seraient dupliqués) : il mesure l'analyse du programme, la
  préparation du RIR (`parse_rir`) et, si un fichier est fourni, son analyse.
- `console` lit un fichier régulier. Une entrée standard tubée a `st_size = 0`
  sous G5 (`lire_texte` lit jusqu'à `st_size`) et est donc traitée comme vide
  → rc=3 ci-dessus, pas comme un REPL muet.

---

## 4. Détail d'implémentation

- Le module `vm_rose.rose` est inséré **avant le point d'entrée unique** du
  composé (`# ── module : vm_rose.rose (câblé pour \`rose rvm\`) ──`). C0 ne
  compile qu'un seul fichier ; il n'existe pas de `include` en Rose. Les
  noms `rvm_*` (fonctions et globales `$rvm_*`) n'existaient pas dans le
  composé : aucun conflit. Le module utilise `u_bytes`/`u_points`/`u_texte`
  (déjà dans `unicode_rose.rose`) et `vi`/`vs`/`vf`/`vb`/`call_prim`/`show`
  (déjà dans `interpreteur_rir.rose`).
- Le bloc de dispatch VM/console/diagnostic est inséré après `bc` et avant
  `comp_nu_backend`, donc avant le chemin par défaut qui prendrait la
  commande pour un nom de fichier.
- `$mc_t0 = sc_horloge_secondes()` est posé une fois à l'entrée du dispatch
  pour la phase « démarrage ».
- `moteur_complet.rose` est un fichier **généré** par
  `scripts/build_moteur_sans_rust.sh`; ce patch est *post-génération*. Le
  harnais de parité le conserve tant qu'on ne passe pas `--regen-source`.

---

## 5. Blocage C0 préexistant (cause exacte)

Le C0 partagé `/tmp/opencode/C0_h.elf` (23/11, md5 `2db168b9…`) est
**antérieur à `d8c263b`** (28/11), qui a ajouté la primitive `lire_octets`
au compilateur auto-hébergé. Il ne connaît donc pas cette primitive et
échoue sur **n'importe quelle source qui l'appelle**, y compris un programme
de deux lignes. Preuves croisées (bisection v25cmd2, 28/11, sous `flock`) :

```
C0 --verif tiny_lireoct.rose  → « Fonction 'lire_octets' inconnue » (71 o stderr)
C0 tiny_ctrl.rose             → ELF 9 768 o  (rc=0, programme témoin sans lire_octets)
C0 tiny_lireoct.rose          → ELF 0 o      (même programme + un appel lire_octets)
C0 moteur_complet@0e53335     → ELF 3 003 684 o (avant d8c263b, rc=0)
C0 moteur_complet@d8c263b     → ELF 0 o          (après d8c263b, rc=1 silencieux)
C0 moteur_complet@9b96812     → ELF 0 o          (rc=1 silencieux)
```

Ce n'est **ni** le patch VM/console (ajout de 36 fonctions), **ni** une
limite de globales G5 : le `$principal` passe de 205 globales (HEAD) à 231
(après patch), très sous la borne 512.

Voie de régénération (documentée dans `rose/docs/EVAL_EXPR_SELFHOST.md` §4,
Tentative 2) : `rose rir compilateur/rose_natif.rose > rnat2.rir` puis
`rose compilateur/emetteur_elf.rose rnat2.rir > C0_new.elf`. La voie naïve
`rose rose_natif.rose rose_natif.rose` est **connue pour timeout** (boucles
de chaînes O(n²)) et n'est pas à relancer. Toutes ces étapes sont sérialisées
par `flock -x /tmp/opencode/c0-build.lock` et le garde-fou 12 Go.

## 6. Preuves

Artefacts obtenus par la voie RIR → `emetteur_elf.rose` (29/11, sous verrou) :

| Artefact | Taille | md5 | magic / machine |
|---|---|---|---|
| `rnat2.rir` | 923 940 o | `ac9f42456c1dd30d04ed05f02a72937d` | — |
| `C0_new.elf` | 2 186 884 o | `c2ffa60ddb0ffca5c060ee5d49e95304` | `7f454c46` / 183 (rc=0, 55 s) |
| `moteur.elf` (patché) | 3 144 396 o | `8d98398803e901dfd281430a2b35551d` | `7f454c46` / 183 (rc=0, 2 897 s) |

Tests des commandes (`/tmp/opencode/v25cmd1_build/tests_cmd.log`, ELF ci-dessus) :

```
aide                   rc=0   3074 o    (usage complet)
help console           rc=0    558 o    (aide détaillée)
help debug-lenteur     rc=0    498 o
rvm (v2)               rc=3      0 o    stderr : « snapshot ROSEBC v2 non couvert … v3 seulement »
console script         rc=0   1131 o    (bannière + transcription, sans corruption)
repl script            rc=0   1131 o    (idempotent)
console sans script    rc=3      0 o    stderr : « REPL interactif … non couvert … fournir un fichier script »
debug-lenteur -n 2     rc=0    839 o    (démarrage / analyse / préparation RIR)
lenteur -n 1           rc=0    839 o    (alias)
--methode prog.rose    rc=0    570 o    (menu + 42)
interprété prog.rose   rc=0      3 o    (42)
interpreté prog.rose   rc=0      3 o    (42)
rvm prog_c0.rosebc     rc=0      3 o    (42, snapshot écrit par le moteur C0)
rvm prog_rust.rosebc   rc=0      3 o    (42, snapshot écrit par l'oracle Rust)
cmp rvm Rust / C0      = 0 (parité octet pour octet)
```

Parité self-host (`scripts/verifier_parite_selfhost.sh`, 29/11, 4 s) :

```
tests=141  CONFORMES=139  DIVERGENTS=0  BLOQUES=2
BLOQUES = t107_hof_var, t55_liste_imbriquee (refus des DEUX moteurs, cas historiques)
ERREURS self-host sur programme accepté par Rust = 0
VERDICT : RC=0
```

Point fixe (oracle Rust `rose/target/release/rose`, mesuré le 28/11) :

```
rose rir compilateur/emetteur.rose                    → b3ed9262dd54776a6dbd07bc12368d0e
rose compilateur/emetteur.rose compilateur/emetteur.rose → b3ed9262dd54776a6dbd07bc12368d0e
cmp des deux fichiers = 0, 263 520 octets chacun, stderr 0 octet
```

Les autres preuves (`rose verif`, C0 → ELF, parité 141/141, commandes) sont
consignées dans le rapport final de la mission, dans
`/tmp/opencode/v25cmd1_build/`.

# Rose Studio A — méthode de redessin officielle

La variante **A** (redessin différentiel par lignes / rectangles modifiés) a été
choisie par l'utilisateur après essai sur la N0120. Elle est **promue** :

- `.nwa` officiel : `docs/outils/flasher/apps/rose-studio.nwa` (et
  `calculatrice/icones/rose_studio.nwa`), nom d'app **« Rose Studio »**,
  icône tuile noire + rose ;
- source : `calculatrice/ui6_v3plus.c`, méthode par défaut
  (`ROSE_REDRAW=1`).

Les variantes **B, C et D sont supprimées** (« bye bye ») : fichiers `.nwa`,
entrées de ce tableau et références retirées. Le code des méthodes reste
disponible dans `ui6_v3plus.c` (`-DROSE_REDRAW=2..4`) pour un futur essai,
mais aucun `.nwa` n'est livré.

## Mesures (qemu ARM, EADK simulée, trames comparées pixel à pixel)

| Méthode | Rect./flèche menu | Rect./flèche éditeur | Au repos (Idle) | Après ON_OFF | Taille `.nwa` | SHA-256 |
|---|---|---|---|---|---|---|
| Réf. ancienne V3+ (`ROSE_REDRAW=0`) | 4 | 4 | 4 | 4 | 87 496 o | `e2637522…` |
| **A** (officielle) | **2** | **1–2** | **0** | 4 puis 0 | **93 044 o** | `c32a405cc9a0a15914c20034aa96081fbfe4c89ba857c2da307e00b25972daaf` |

Lien raw : [apps/rose-studio.nwa](https://raw.githubusercontent.com/Stef302/Rose/fork/rose-0198-release/docs/outils/flasher/apps/rose-studio.nwa)

- Trames finales identiques pixel à pixel à la référence (hash et RLE, 5
  scénarios × 5 méthodes), ON_OFF compris.
- Validé `nwlink nwa-name` (« Rose Studio »), `nwa-bin -d script.bin` et
  `nwa-bin -d lot_vide.bin` (script optionnel : lot `ROSEPK01` vide).

## Variante de test « Rose Studio - tas »

Même code, **tampon de script réduit à 12 288 mots** (`-DSCRIPT_MOTS=12288`),
pour essayer sur la N0120 l'hypothèse d'un manque de tas EADK au lancement.

| | Rose Studio (officielle) | Rose Studio - tas |
|---|---|---|
| tampon de script | 16 384 mots | 12 288 mots |
| `.bss` (elf lié) | 115 480 o | **99 096 o** |
| `.heap` EADK (vue 256 Kio) | 146 644 o | **163 028 o** |
| `.nwa` | 99 772 o | 99 780 o |
| SHA-256 | `8f202674…` | `065618fe98763c70a4d5471daf3dc2899e4f5bce7aa1a38934ad88824e6e0376` |

Un script de 2 000 o tient toujours (jardin ~7,5 K + 2 000 = 9,5 K < 12 284).
Sous qemu, ouverture sans script et console (`ans`, logo) donnent des trames
identiques à l'officielle. Lien raw :
https://raw.githubusercontent.com/Stef302/Rose/fork/rose-0198-release/calculatrice/variantes_redraw/rose_studio_tas.nwa

## Variante de test « Rose Studio - journal »

Instrumentation visible pour le reset « au bout d'un moment » : la console
affiche la dernière action (`derniere: ...`) et une rose **vectorielle** en
rectangles (aucun glyphe de police, donc jamais de carré) avec `ans`.

- `.nwa` : 99 964 o, SHA-256
  `01bc0b414e55c390ec71cc303ee56e58e844a318bd0bb128ee68ed2adabd9ae5`
- Lien raw :
  https://raw.githubusercontent.com/Stef302/Rose/fork/rose-0198-release/calculatrice/variantes_redraw/rose_studio_journal.nwa
- Piste chien de garde : le runtime appelle `rc_yield_app()` tous les 8192
  tours (`rc_tick`) et l'UI le definit en `eadk_timing_msleep(1)` ; l'attente
  d'événement est elle-même un `svc`. Rien ne prouve encore que le chien de
  garde est la cause.

## Variante de test « Rose Studio - premier »

Pour le reset UNIQUE du premier lancement après installation : tout l'état
mutable est initialisé explicitement au début de `main` (écran, sélections,
scripts embarqués, console, `ans`, historique, curseur, résultats), et le
journal affiche `lancement 1` (compteur RAM).

- `.nwa` : 101 068 o, SHA-256
  `c763e5af7a2e75ca4ad22fbf897b3ab5ceacd2e829299967c2a7fedb0411eca5`
- Lien raw :
  https://raw.githubusercontent.com/Stef302/Rose/fork/rose-0198-release/calculatrice/variantes_redraw/rose_studio_premier.nwa
- À observer sur la N0120 : si l'écran/journal `lancement 1` s'affiche AVANT
  le reset, celui-ci se produit après le démarrage de l'app ; s'il ne
  s'affiche jamais, le reset est dans le chemin de premier lancement du
  firmware (clearance level / marqueur d'app installée), pas dans l'app.

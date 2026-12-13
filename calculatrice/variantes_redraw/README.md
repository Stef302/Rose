# Rose Studio A — méthode de redessin officielle

La variante **A** (redessin différentiel par lignes / rectangles modifiés) a été
choisie par l'utilisateur après essai sur la N0120. Elle est **promue** :

- `.nwa` officiel : `docs/outils/flasher/apps/rose-studio.nwa` (et
  `calculatrice/icones/v3plus_noire.nwa`), nom d'app **« Rose Studio »**,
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
| **A** (officielle) | **2** | **1–2** | **0** | 4 puis 0 | **92 928 o** | `31dbe93d4c4313ec9629e487f8390cc7a2fe0490cdb3867a0087d95ed4efd8f6` |

Lien raw : [apps/rose-studio.nwa](https://raw.githubusercontent.com/Stef302/Rose/fork/rose-0198-release/docs/outils/flasher/apps/rose-studio.nwa)

- Trames finales identiques pixel à pixel à la référence (hash et RLE, 5
  scénarios × 5 méthodes), ON_OFF compris.
- Validé `nwlink nwa-name` (« Rose Studio »), `nwa-bin -d script.bin` et
  `nwa-bin -d lot_vide.bin` (script optionnel : lot `ROSEPK01` vide).

# Brique #3 — Exécuter un bloc calculatoire avec mesure de cadence

**État : ✅ brique Rose pure livrée.** Formulation générique de `av_run` :
aucun pilote vidéo, aucune fréquence d'écran, aucun tampon d'image.

## Brique

`briques/cadence/av_run.rose` :

- `av_bloc(id, n)` — exécute `n` fois un bloc calculatoire pur identifié par
  `id` (0 = neutre, 1 = somme de carrés, 2 = somme alternée ; identifiant
  inconnu → 0) ; le registre est ouvert : ajouter un bloc = ajouter une branche ;
- `av_duree_us(debut, fin)` — différence d'instants, 0 si l'ordre est inversé ;
- `av_cadence_hz(n, debut, fin)` — `n × 1 000 000 ÷ duree_us`, **division
  entière plancher**, 0 si la durée est nulle ;
- `av_executer(id, n, debut, fin)` — rend `[travail, duree_us, hz]`.

Le calcul et la mesure sont séparés : les instants sont fournis par
l'appelant (voir `briques/temps/horloge.rose`). Deux mesures avec les mêmes
instants rendent exactement les mêmes octets, indépendamment du JIT et de
l'horloge réelle. Aucun flottant.

## Preuve

```
$ ROSE_SANS_JIT=1 rose verif briques/tests_cadence.rose
vérifié
$ ROSE_SANS_JIT=1 rose briques/tests_cadence.rose
TESTS CADENCE VERTS : 14 contrôles, mesure reproductible
```

Contrôles : blocs 0/1/2 → `n`, bloc inconnu → 0, durée nulle/inversée → 0,
100 itérations en 500 µs → 200 000 Hz, 1 itération en 3 µs → 333 333 Hz
(plancher documenté), rejeu identique. `÷` n'est pas émis par le backend
C0/G5 : la cadence utilise `partie_entiere(n * 1e6 / d)`.

Validation C0 : `$C0 briques/tests_cadence.rose > c.elf && ./c.elf` rend
`TESTS CADENCE VERTS : 14 contrôles, mesure reproductible` (rc=0), sortie
identique à l'oracle.

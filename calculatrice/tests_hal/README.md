# Banc de la HAL de Mini Rose

Preuves de la couche matérielle (`calculatrice/hal.h`, `hal.rose`) : le même
moteur Rose exécuté sur deux backends doit produire les mêmes sorties, et les
tests de référence doivent rendre exactement pareil avant/après le portage.

## Lancer

```sh
FIX=/tmp/opencode/fix25/opt.elf \
EADK_INC=/tmp/opencode/nwa/epsilon/epsilon/eadk/include/eadk \
NWL=/tmp/opencode/nwa/nwlink/bin/nwlink \
  ./build_parite.sh            # travail dans /tmp/opencode/hal_parite
```

`build_parite.sh` fait tout dans un dossier hors du dépôt :

1. génère les deux rejeux d'événements depuis `outils/evenements.txt` ;
2. abaisse `app5.rose + hal.rose + externes_calc5.rose` en Thumb
   (`fix25.elf rir`, puis l'émetteur ARM du dépôt) ;
3. lie le même moteur à `hal_eadk.c` (EADK simulée) et à `hal_hote.c`
   (hôte terminal), exécute les deux sous `qemu-arm-static` et **diffe** leurs
   journaux ;
4. rejoue les 27 scripts de `calculatrice/tests/*.rose` (+ 2 scripts de
   dessin) avec le moteur d'avant (commit de référence) et d'après, et diffe ;
5. construit un `.nwa` NumWorks minimal du backend EADK et le valide avec
   `nwlink`.

Résultats attendus (mesurés le 13/12/2026) :

```
PARITE OK : journaux identiques (ff63be2b53035bfe0062e1298993d3d6)
NON-REGRESSION OK : les 36 tests rendent exactement pareil
CAPTURES EADK OK : ancien chemin direct et nouveau chemin HAL identiques
nom : Mini Rose HAL
.nwa 62944 o, .bin 38936 o
```

## Fichiers

| Fichier | Rôle |
|---|---|
| `harnais_hal.c` | pilote commun : écran, texte, clavier rejoué, temps, stockage, scripts Rose |
| `harnais_tests.c` | rejoue les scripts de `calculatrice/tests/` et imprime un résultat normalisé |
| `stub_eadk_hal.c` | EADK simulée sous qemu (capture `R`/`S`, temps, données externes) |
| `nwa_main.c` | `main` d'une app `.nwa` minimale qui exerce la HAL sur l'appareil |
| `crt_test.c` | entrée Linux minimale pour `qemu-arm-static` |
| `outils/evenements.txt` | table unique des 128 événements (EADK ↔ code neutre) |
| `outils/gen_replay.py` | en tire `replay_eadk.c` et `replay_hote.c` |
| `outils/gen_tests.py` | embarque les scripts de tests en en-tête C |
| `outils/rir_litteral.py`, `outils/gen_s.py`, `outils/pilote_arm.rose` | chaîne RIR → Thumb → objet ARM |

Le journal texte (`R`/`S`) est la vue canonique de l'écran : il est identique
pour les deux backends. Côté hôte, `hal_hote.c` tient aussi un framebuffer
RGB565 et sait écrire une image PPM (`hal_hote_ppm`).

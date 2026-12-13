# Reset de la N0120 avec un script « lourd » (~2000 o) — cause et correctif

Mesuré sous qemu ARM avec l'outillage du dépôt, **pile userland de 32 Kio**
(`crt_pile.s` : la pile réelle de l'appareil, `UserlandStackLength = 0x8000`),
interpréteur Thumb + runtimes de la V3 (les objets de l'app officielle).

## Reproduction

Un script de ~2000 octets était exécuté par l'app. Trois défauts mesurables :

| Défaut | Mesure avant |
|---|---|
| **Tampon de script trop petit** : le jardin (~6,7 Ko de source) + le script dans `script[8192]`, `SCRIPT_MAX = 8188` | seuls **656 octets** du script chargeaient : `tronque=1`, un script de 2 000 o perdait les deux tiers (`err=3` sur un script sain) |
| **Profondeur d'évaluation trop grande** : `RC_MAX_EVAL = 64`, ~474 o de pile par niveau `expr_p` | expression de 999 parenthèses : **30 368 o de pile** / 32 768 ; blocs imbriqués : 19 896 o. Avec l'UI et les cadres, débordement → hardfault → **reset** |
| **Récursions non comptées** : `-` unaire rappelle `facteur` et les chaînes `sinon si` se rappellent sans passer par `rc_entre_eval` | 1 200 `-` : **segfault** garanti ; chaîne `sinon si` non testée avant |

## Correctifs

1. `calculatrice/ui6_v3plus.c` : `script[16384]`, `SCRIPT_MAX = 16380`
   (+32 Kio de `.bss`, couverts par le tas restant). Un script de 2 000 o
   charge entièrement (`charge ≈ 9 300–10 000`, `tronque=0`).
2. `RC_MAX_EVAL` : 64 → **32**. À 16, le banc graphique et `fib(7)` échouaient
   (`err=7` injustifié) ; à 32, les 19 tests de référence et toutes les sondes
   graphiques passent.
3. `app5.rose` : `-` unaire et les récursions de `sinon si` (`sauter_si` et
   l'exécution de la branche) passent par `rc_entre_eval` / `rc_sortie_eval` :
   au-delà de la borne, erreur 7 propre, jamais un débordement.

Les mêmes trois correctifs ont été appliqués aux objets V3 de l'app officielle
(rebuild exact depuis `e64f448`, vérifié objet par objet avant correctif :
`runtime_app.o`, `runtime_valeurs.o` et `rose_app.o` reconstruits à l'octet
près) et aux sources courantes (`calculatrice/app5.rose`,
`calculatrice/runtime_app5.c`).

## Mesures après correctif (pile userland 32 Kio)

| Script (~2 000 o) | Pile avant | Pile après | Erreur |
|---|---|---|---|
| 999 parenthèses | 30 368 | **15 520** | 7 (borne) |
| blocs `si` imbriqués (2 705 o) | 19 896 | **10 424** | 7 (borne) |
| 1 200 `-` unaires | segfault | **7 832** | 7 (borne) |
| récursion de fonction | 17 704 | **12 184** | 7 (borne) |
| chaîne `sinon si` (1 893 o) | non mesuré | **7 200** | 7 (borne) |
| liste de 700 éléments | 1 712 | 1 712 | 0 |
| chaîne de 1 900 caractères | 1 136 | 1 624 | 0 |
| 300 affectations | 1 248 | 1 248 | 0 |
| script réaliste bouclé | 1 160 | 1 696 | 0 |

Pire cas mesuré : 15 520 o sur 32 768, plus l'UI (~2 Kio) : marge > 14 Kio.
Arène : pic 1 900 mots pour la chaîne de 1 900 caractères (arène 4 096),
erreur 4 propre au-delà. Cadres : bornés à 16 (`err=5`) et désormais aussi
par le budget d'évaluation.

## Limites connues (pas des resets)

- Arène de 4 096 mots : une valeur plus grosse rend l'erreur 4.
- 16 cadres, 8 paramètres, 128 noms de fonction : erreurs 5/3.
- Le moteur V3 a des collisions de noms de fonction (corrigé dans la branche) :
  un script qui en heurte une peut rendre l'erreur 3.

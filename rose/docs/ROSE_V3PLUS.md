# Rose V3+ — la V3 avec les greffes utiles, sans les correctifs de redessin (13/12/2026)

_État daté. Source UI : `calculatrice/ui6_v3plus.c` ; artefact :
`calculatrice/echelle/rose_v3plus.nwa`._

## Pourquoi

Sur la vraie calculatrice, la V3 (`calculatrice/echelle/rose_v3.nwa`, source
`e64f448`) survit à la veille sans reset ni bouillie d'écran, alors que la
chaîne `rose_studio7` (qui contient les correctifs de redessin/repaint/ON_OFF)
affiche une bouillie au réveil. Rose V3+ reprend donc la V3 telle quelle et
n'y greffe que ce qui ne touche pas au redessin.

## Base

- `ui6.c` tel qu'à `e64f448` (renommé « Rose V3 » dans la V3), repris dans
  `calculatrice/ui6_v3plus.c` sous le nom « Rose V3+ ».
- Interpréteur et runtimes de la V3 (`rose_app.o`, `runtime_app.o`,
  `runtime_valeurs.o`, `runtime_graph.o` construits depuis les sources
  d'`e64f448`) : le langage de la V3 est conservé (pas d'itération de dict,
  pas de correctif de collision de noms de fonction, ajoutés après).

## Greffes (ce que Rose V3+ contient en plus de la V3)

| Greffe | Preuve |
|---|---|
| Éditeur UTF-8 conscient : une séquence de 1 à 3 octets est dessinée d'un bloc ; curseur, flèches et retour arrière travaillent sur des séquences entières | `ui6_v3plus.c` (mêmes aides que `ui6.c` : `utf8_len`, `cellules`, `debut_precedent`, `fin_suivante`, `borne`, `glyphe`) |
| Palette TOOLBOX étendue : 35 symboles sur 5 rangées de 7 (tout ce que Rose accepte d'après `exemples/symboles.rose` et les alias Unicode du lexeur : `× ⋅ · ÷ ≤ ≥ ≠ ≈ ← → √ π ² ³ φ`, plus les classiques `+ - ^ % ! = < > ( ) [ ] { } , . : ; " _ ± ∞`) | capture qemu `palette_tout` : 35 glyphes affichés, sélection déplacée sur les 35 |
| Touches √ et π de la calculatrice : insertion des séquences UTF-8 complètes `√` (E2 88 9A) et `π` (CF 80) dans l'éditeur | capture qemu `palette_insert` : après OK TOOLBOX, la ligne de l'éditeur contient les glyphes insérés |
| Icône historique de la rose (tuile rouge à coins arrondis, sans « RI »), NWI md5 `66cd6030…` | section `.rodata.eadk_app_icon` du `.nwa` : 5 345 o, md5 `66cd603080f3ddc0bef89147eb0177ca`, identique à l'icône du premier Rose Studio publié (`Rose-Studio.nwa` de `4baa217`) |

## Correctifs explicitement EXCLUS (ils restent dans `ui6.c`/`rose_studio7.nwa`)

- correctif du tremblement (`6dbde79`) : ne plus repeindre au repos ;
- repeint après ON_OFF par trou de temps > 2 s (`06f1b12`) ;
- repeint sur l'événement ON_OFF 8 (`5354c80`).

La boucle de Rose V3+ repeint à chaque événement, comme la V3.

## Mesures (qemu, EADK simulée, mêmes objets V3 d'un côté et V3+ de l'autre)

Scénarios de `compare_ui.py`, écran final reconstruit depuis les appels EADK
et comparé pixel à pixel :

| Scénario | Écran final identique V3↔V3+ | R (push_rect_uniform) V3 / V3+ |
|---|---|---|
| navigation menu | oui | 20 / 20 |
| menu vers le haut | oui | 12 / 12 |
| navigation exemples | oui | 20 / 20 |
| menu → exemples | oui | 11 / 11 |
| exemple langage | oui | 34 / 34 |
| exemple maison | oui | 251 / 251 |
| exemple factorielle | oui | 19 / 19 |
| repos, 6× Idle | oui | 28 / 28 (repeint à chaque Idle, comportement V3 conservé) |

Les scénarios de palette diffèrent volontairement (nouvelle fonction). Le
nombre d'appels graphiques au repos est identique à la V3 : Rose V3+ n'hérite
d'aucun des correctifs de redessin.

## Artefact

- `calculatrice/echelle/rose_v3plus.nwa` : 86 460 o, sha256
  `31d00a6b75d174ee7dc29beca621b093fd8310182af397429158a18c46e47c1c`.
- `.bin` : 57 980 o, sha256
  `7e4d5ed3520307a96f2bc4ef6a6c4081014ccedd760c491ab50e4f44651aea9e`.
- Validé `nwlink nwa-name` (« Rose V3+ »), `nwa-bin` et `nwa-elf`.
- ELF : `.text` 52 618 o, `.data` 5 357 o, `.bss` 262 132 o, `.heap`
  181 268 o.

## Rose V3+ face à la branche (`rose_studio7.nwa`)

| | Rose V3+ | rose_studio7 (branche) |
|---|---|---|
| Langage Mini Rose | V3 (`e64f448`) | courant (itération de dict, collisions corrigées, …) |
| Éditeur UTF-8 | oui | oui |
| Palette TOOLBOX | oui (35) | oui (35) |
| Touches √/π | oui | oui |
| Icône | rose historique | rose historique |
| Repeint au repos | à chaque événement (V3) | seulement le curseur |
| Repeint après ON_OFF | aucun | trou de temps + événement 8 |

## Reproduction

```sh
# UI de la V3+, liée aux objets V3 (e64f448) et à l'icône historique
clang --target=arm-none-eabi -mcpu=cortex-m7 -mthumb -ffreestanding -fno-builtin \
  -Os -fshort-enums -mfloat-abi=hard -mfpu=fpv5-sp-d16 -DPLATFORM_DEVICE=1 \
  -I<eadk>/include/eadk -I. -c calculatrice/ui6_v3plus.c -o ui6_v3plus.o
ld.lld -r ui6_v3plus.o runtime_app.o runtime_valeurs.o runtime_graph.o \
  rose_app.o icon_rose_ancienne.o -o rose_v3plus.nwa
node <nwlink> nwa-bin rose_v3plus.nwa rose_v3plus.bin
```

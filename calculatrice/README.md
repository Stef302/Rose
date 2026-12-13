# Sources de l'app calculatrice (Rose Studio)

Artefacts de l'étape 1 « Rose classique sur NumWorks » - les mesures et le plan
sont dans `rose/docs/APP_CALCULATRICE.md` §11.

| Fichier | Rôle |
|---|---|
| `app4.rose` | Interpréteur Rose élargi (valeurs étiquetées, chaînes courtes, tables fixes en arène statique). |
| `app5.rose` | Interpréteur Mini Rose de l'app (état étape 5 : décimaux exacts, chaînes, listes, dict, `pour`, `sinon si`, `^` ; fichier nommé d'après l'étape 1, contenu v7). |
| `externes_calc5.rose` | Déclarations des externes `rc_*`/`rv_*` fournies par les runtimes C. |
| `runtime_app5.c` | Runtime des cadres d'appel, variables, boucles `pour`, arguments. |
| `runtime_valeurs5.c` | Runtime des valeurs (arène, rationnels, chaînes, listes, dict). |
| `calculatrice_runtime_graph6.c` | Primitives graphiques `rg_*` historiques, désormais branchées sur la HAL (`hal_rect`/`hal_efface`), plus aucun appel EADK. |
| `hal.h` / `hal.rose` | Contrat matériel (HAL) de Mini Rose en C et en Rose : écran, texte, clavier à codes neutres, stockage en lecture, temps, sortie. |
| `hal_eadk.c` | Backend HAL NumWorks : le seul fichier de l'app qui inclut `eadk.h`. |
| `hal_hote.c` | Backend HAL hôte Linux terminal : framebuffer RGB565, rejeu d'événements, journal texte identique à l'EADK simulée. |
| `hal_extras.rose` | Aides HAL en Rose pour l'hôte (`hal_affiche_texte`, `hal_charge_script`) : primitives non couvertes par l'abaissement ARM. |
| `tests_hal/` | Banc de parité des deux backends, non-régression des 27 scripts de `tests/` et `.nwa` minimal du backend EADK : voir `tests_hal/README.md`. |
| `runtime_valeurs.c` | Runtime de valeurs côté hôte (arène statique 16 Kio). |
| `ui6.c` | Interface Rose Studio (éditeur, menu, exemples, aide, clavier complet, sélection multi-lignes, presse-papier), portée sur la HAL (`hal.h`). |
| `externes_embarques.c` / `.h` | Lecture des scripts `.rose` embarqués dans le `.nwa` par le flasheur (données externes de la HAL, lot `ROSEPK01` ou script brut) : pointeurs en flash, aucune copie. |
| `exemples_dessin.rose` | Les 3 exemples visuels, source unique embarquée par `ui6.c`. |
| `tests/*.rose` | Suite du langage Mini Rose rejouée par le banc qemu (19 tests historiques + `nid_arg2`). |
| `rose_studio4.nwa` | Application `.nwa` produite (33 752 o, validée `nwlink`). |
| `rose_studio7.nwa` | Application `.nwa` étape 5 corrigée (95 920 o, validée `nwlink` ; icône rose rouge, clavier complet, lecture des scripts embarqués). |
| `rose_studio.nwi` | Icône NWI par défaut (tuile rouge vif à coins arrondis, rose officielle, 2 484 o, md5 `e0a56ca3…`) embarquée dans `rose_studio7.nwa`. |
| `icones/` | Variantes d'icône (rouge, noire, silhouette blanche, historiques, V3+) en `.nwi`/`.nwa` avec noms d'app distincts : voir `icones/README.md`. |
| `clavier_qemu/` | Banc qemu qui rejoue CHAQUE événement de `eadk.h` et vérifie l'effet (128 tests, tableau touche → effet) : voir `clavier_qemu/README.md`. |
| `echelle/rose_v3plus.nwa` | Variante « Rose V3+ » : la V3 (`e64f448`) + éditeur UTF-8, palette TOOLBOX étendue, touches √/π, icône de la rose, SANS les correctifs de redessin (cf. `rose/docs/ROSE_V3PLUS.md`). |
| `mini_rose_texte.rose` | Mini Rose NumWorks en texte par `svc #20` (police 5x7, sans trampoline) et générateur du TRACEUR pas à pas (section 6). |
| `mini_trace.nwa` | Traceur pas à pas : avant chaque `svc`, panneau (étape, svc, r0-r3, sp) ; le svc part après OK. 17 884 o. |
| `traceur_qemu/` | Harnais qemu (EADK simulée) qui prouve la machine à états du traceur : `./harnais.sh`. |

Reproduction : voir §11 de la documentation. Limites connues : arène saturable
(étape 2 nécessaire), grands nombres absents, `13!` signale un débordement.

## f64 (`racine`, trigonométrie) : non porté, mesuré le 13/12/2026

- **Rien à porter de l'oracle** : Rose 0.1.98 n'a pas d'IEEE f64. Ses décimaux
  sont des rationnels EXACTS (`1.0 / 3.0` rend `0.[3]`, `0.1 + 0.2` rend `0.3`,
  déjà le cas de Mini Rose) et `>> racine(n)` rend une LIGNE VIDE pour tout n
  essayé (0, 1, 2, 4, 9, 100) : le type « irrationnel » n'est jamais affichable,
  et les opérations mixtes sont refusées à la compilation (« Opération
  irrationnel * irrationnel impossible »).
- **ABI** : la n0110 se construit en fpv5-sp-d16 (simple précision,
  `arm-gcc-m7f`) ; les instructions double (`fpv5-d16`, profil `m7h` de la
  n0120) ne sont pas garanties dans une app externe tournant sous ce noyau.
- **Coût d'un double logiciel** (libgcc nofp, ABI sûr, mesuré) : 3 064 o de
  `.text` pour `+ - * /`, comparaisons et conversions seuls - avant `racine`,
  trigonométrie et formatage décimal.
- **Le tas n'est pas le facteur limitant** : `.heap` 181 176 o dans la vue
  256 Kio de l'ELF local ; sur l'appareil, 0x37000 (~220 Kio) moins
  `.data`/`.bss` (80 968 o) laisse 144 312 o de tas sous la pile userland de
  32 Kio.

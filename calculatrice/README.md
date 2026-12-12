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
| `calculatrice_runtime_graph6.c` | Seule primitive graphique hôte (`rg_rect` → `svc #20`). |
| `runtime_valeurs.c` | Runtime de valeurs côté hôte (arène statique 16 Kio). |
| `ui6.c` | Interface Rose Studio (éditeur, menu, exemples, aide). |
| `exemples_dessin.rose` | Les 3 exemples visuels, source unique embarquée par `ui6.c`. |
| `tests/*.rose` | Suite du langage Mini Rose rejouée par le banc qemu (19 tests historiques + `nid_arg2`). |
| `rose_studio4.nwa` | Application `.nwa` produite (33 752 o, validée `nwlink`). |
| `rose_studio7.nwa` | Application `.nwa` étape 5 corrigée (75 500 o, validée `nwlink`). |
| `mini_rose_texte.rose` | Mini Rose NumWorks en texte par `svc #20` (police 5x7, sans trampoline) et générateur du TRACEUR pas à pas (section 6). |
| `mini_trace.nwa` | Traceur pas à pas : avant chaque `svc`, panneau (étape, svc, r0-r3, sp) ; le svc part après OK. 17 884 o. |
| `traceur_qemu/` | Harnais qemu (EADK simulée) qui prouve la machine à états du traceur : `./harnais.sh`. |

Reproduction : voir §11 de la documentation. Limites connues : arène saturable
(étape 2 nécessaire), grands nombres absents, `13!` signale un débordement.

# Sources de l'app calculatrice (Rose Studio)

Artefacts de l'étape 1 « Rose classique sur NumWorks » - les mesures et le plan
sont dans `rose/docs/APP_CALCULATRICE.md` §11.

| Fichier | Rôle |
|---|---|
| `app4.rose` | Interpréteur Rose élargi (valeurs étiquetées, chaînes courtes, tables fixes en arène statique). |
| `runtime_valeurs.c` | Runtime de valeurs côté hôte (arène statique 16 Kio). |
| `rose_studio4.nwa` | Application `.nwa` produite (33 752 o, validée `nwlink`). |

Reproduction : voir §11 de la documentation. Limites connues : arène saturable
(étape 2 nécessaire), grands nombres absents, `13!` signale un débordement.

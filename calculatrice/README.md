# Sources de l'app calculatrice (Rose Studio)

Artefacts de l'étape 1 « Rose classique sur NumWorks » - les mesures et le plan
sont dans `rose/docs/APP_CALCULATRICE.md` §11.

| Fichier | Rôle |
|---|---|
| `app4.rose` | Interpréteur Rose élargi (valeurs étiquetées, chaînes courtes, tables fixes en arène statique). |
| `runtime_valeurs.c` | Runtime de valeurs côté hôte (arène statique 16 Kio). |
| `rose_studio4.nwa` | Application `.nwa` produite (33 752 o, validée `nwlink`). |
| `mini_rose_texte.rose` | Mini Rose NumWorks en texte par `svc #20` (police 5x7, sans trampoline) et générateur du TRACEUR pas à pas (section 6). |
| `mini_trace.nwa` | Traceur pas à pas : avant chaque `svc`, panneau (étape, svc, r0-r3, sp) ; le svc part après OK. 17 884 o. |
| `traceur_qemu/` | Harnais qemu (EADK simulée) qui prouve la machine à états du traceur : `./harnais.sh`. |

Reproduction : voir §11 de la documentation. Limites connues : arène saturable
(étape 2 nécessaire), grands nombres absents, `13!` signale un débordement.

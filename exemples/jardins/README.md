# Exemples avec les jardins

Les jardins sont les bibliothèques Rose : un programme les charge avec
`importer "jardins/<nom>.rose"`. Le moteur ne garde que les briques
élémentaires ; factorielle, premiers, formel, hachage... vivent ici.

Exécutés avec le moteur 0.1.98 (fix25) :

| Fichier | Sortie |
|---|---|
| `00_factorielle.rose` | `3628800`, `2432902008176640000`, `610` |
| `01_premiers.rose` | `vrai`, `101`, `[2, 2, 2, 3, 3, 5]`, `6` |
| `02_formel.rose` | `6`, `12`, `[6, 2]` |

Attention : l'ancien moteur Rust 0.1.93 plante sur certains de ces programmes
(par exemple `facteurs_premiers`) - utiliser le moteur 0.1.98.

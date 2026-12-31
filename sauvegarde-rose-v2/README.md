# Self-host Rose — chaîne Pollen → ELF aarch64

## Objectif

Compiler le moteur Rose complet (`pollen_fusionne_final2.rose`, 35 897 lignes,
1 656 fonctions, 309 instructions globales) en un ELF aarch64 autonome qui
exécute le **vrai code global** (pas de `$principal` factice), puis fermer la
boucle : cet ELF compile du code Rose, y compris son propre source.

## Chaîne

```
pollen_fusionne_final2.rose  ──[ rose2c_v2_selfhost.py ]──>  pollen_v2.c
                             ──[ aarch64-linux-gnu-gcc ]──>  pollen_v2.elf
pollen_v2.elf elf <prog.rose> ──[ lsrc → mc_aot_soutenable → ea_rir_vers_elf ]──> ELF aarch64
```

`rose2c_v2_selfhost.py` est le compilateur Rose → C (amorçage temporaire,
remplaçable dès que `pollen_v2.elf` s'auto-recompile). Le runtime C utilise un
type de valeur unifié `RV*` (tags `RV_ENT`, `RV_STR`, `RV_LST`, `RV_TAB`,
`RV_BOOL`) avec `slen` explicite pour les chaînes binaires contenant des NUL.

## Corrections sémantiques Rose décisives

| Correction | Effet |
|---|---|
| `[0 : type]` = **liste vide typée** (`Expr::ListeVideTypee` Rust), pas une liste à 1 élément | Supprime « op non couverte : » et « étiquette marquée deux fois : 0 » (12 erreurs → 1) |
| **Ombre locale** sur `$g = ...` dans une fonction (Rose 0.1.99 : `read_var` résout local d'abord) | `$g5_next_tab = table()` dans `g5_emit_bigmul` ne réinitialise plus le compteur d'étiquettes global |
| **Chaînes indexées en points de code UTF-8** (`longueur`, `sous_chaine`, `ordre`, `s[i]`) | `lsrc_uni(247)` reconnaît « ÷ » (U+00F7) → `div` |
| `caractere(cp)` encode un codepoint Unicode en UTF-8 (1..4 octets) | Préserve les symboles `÷`, `×`, `π`, flèches, etc. |
| `rv_supprimer` gère `RV_TAB` | `supprimer($g5_next_tab, "ctr")` dans `g5_next` |
| `rv_caractere`/`rv_octet_brut`/`u16le`/`u32le`/`u64le` | Primitives binaires pour l'émission ELF |
| `g5_parse` : condition directe dans le `tant_que` imbriqué (au lieu de `$fin_bloc`) | `$i` avance correctement à la frontière entre fonctions |

## Preuves vérifiées

- `./pollen_v2.elf version` → bannière Rose 0.1.99, rc=0
- `./pollen_v2.elf tokens test_div.rose` → `÷` → `div`, rc=0
- `./pollen_v2.elf verif test_principal.rose` → `vérifié`, rc=0
- `./pollen_v2.elf rir test_principal.rose` → RIR correct, rc=0
- `./pollen_v2.elf elf test_min.rose` → ELF64 AArch64 EXEC, 12 216 octets, rc=0
- `./test_min_cli5.elf` → s'exécute avec rc=0

## État

Voir le dernier commit de la branche `fork/rose-0199-release` pour l'état du
self-host complet (compilation de `pollen_fusionne_final2.rose` par
`pollen_v2.elf elf`).

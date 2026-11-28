# Briques universelles du langage/moteur Rose — rapport récapitulatif

**Date : 28/11/2026. Worktree exclusif `/tmp/opencode/v22prime`, HEAD `1abd996`. Aucun commit, aucun push.**

## Résultat par brique (ordre demandé)

| # | Brique | État | Module | Test |
|---|--------|------|--------|------|
| 1 | JIT déterministe / sélecteur de mode | ✅ sélecteur + cause documentée (JIT non réparé) | `briques/execution/mode.rose` | `briques/tests_mode.rose` |
| 2 | Vecteurs `vadd/vmul/vdot` + vrai vecteur fractionnaire mutable | ✅ | `briques/maths/vecteur.rose` | `briques/tests_vecteur.rose` |
| 3 | `av_run` générique = bloc calculatoire + cadence | ✅ | `briques/cadence/av_run.rose` | `briques/tests_cadence.rose` |
| 4 | Type `octets` + écriture binaire exacte | ✅ (lecture = source injectée, limitation documentée) | `briques/io/octets.rose` | `briques/tests_octets.rose` |
| 5 | Backend SIMD générique appelable depuis Rose | ✅ | `compilateur/backend_universel.rose` (+ `.bud`) | `briques/tests_simd.rose` |
| 6 | Horloge microseconde native + simulée | ✅ | `briques/temps/horloge.rose` | `briques/tests_horloge.rose` |
| 7 | File d'événements non bloquante (poll / try-read) | ✅ | `briques/evenements/file.rose` | `briques/tests_file.rose` |

Aucune brique bloquée. Aucune référence à DONUT, à un jeu, à un OS, à un
contrôleur ou à un appareil spécifique dans le code des briques. Les exemples
sont génériques : vecteurs de fractions, octets, cadences, files d'événements.

## Contraintes respectées

- **Un seul build C0 à la fois** : aucune compilation C0 de ce chantier n'a
  été lancée tant que le build de l'agent `v21setup` était en cours. Il s'est
  terminé avec `rose_complet.exe` (2,1 Mio) produit ; les validations C0
  ci-dessous ont ensuite été faites **une par une**, avec le garde-fou
  `bash scripts/garde_fou_mem.sh 12000000 …`.
- `compilateur/moteur_complet.rose` **non modifié** : aucune brique n'a exigé
  d'intégration au dispatch. Les briques sont des modules autonomes (import
  ou concaténation), sans changement du moteur.
- Un seul fichier existant modifié : `compilateur/backend_universel.rose`
  (+79/-5 lignes), pour la brique #5.
- Sortie C0 maximale : 153 648 octets (ELF du test SIMD) < 50 Mo.

## Preuves — interpréteur Rust puis ELF C0

`C0` = `/tmp/opencode/C0_h.elf`, md5 `2db168b907b4a874712857d3957fd078`.
Oracle = `/home/clausake/Stefan/ROSE/rose/rose`, md5 `7614a534b9411917ef9cd49a834014a8`.

| Test | `rose verif` | Oracle (`ROSE_SANS_JIT=1`) | ELF C0 | Comparaison |
|---|---|---|---|---|
| `tests_mode` | vérifié | 14 contrôles verts | rc=0, 14 contrôles verts | identique |
| `tests_vecteur` | vérifié | 15 contrôles verts | rc=0, 15 contrôles verts | identique |
| `tests_cadence` | vérifié | 14 contrôles verts | rc=0, 14 contrôles verts | identique |
| `tests_octets` | vérifié | 14 contrôles verts | rc=0, 14 contrôles verts | identique |
| `tests_horloge` | vérifié | 10 contrôles verts | rc=0, 10 contrôles verts | identique |
| `tests_file` | vérifié | 11 contrôles verts | rc=0, 11 contrôles verts | identique |
| `tests_simd` (concatenation) | vérifié | 10 contrôles verts | rc=0, 10 contrôles verts | identique |

`cmp` octet pour octet : **7/7 identiques**. Le module WASM réécrit par
l'ELF C0 est validé par `WebAssembly.validate` (`valid true`) et exécuté sans
trap (`f() = 3`). Le banc historique du backend reste à **30/30**.

Détail important : le backend G5 n'émet pas `afficher("…")` (sortie vide),
mais émet `>> "…"`. Les messages de réussite des tests utilisent donc `>>`,
ce qui rend la comparaison interpréteur ↔ ELF possible.

## Parité 141/141 et point fixe

```
$ bash scripts/verifier_parite_selfhost.sh --moteur /tmp/opencode/moteur_141.elf \
    --rose-bin /home/clausake/Stefan/ROSE/rose/rose --workdir /tmp/opencode/v22tmp/parite2
tests=141  CONFORMES=141  DIVERGENTS=0  BLOQUES=0
ERREURS self-host sur programme accepté par Rust = 0
VERDICT : RC=0

$ ROSE_SANS_JIT=1 rose rir compilateur/emetteur.rose | md5sum
b3ed9262dd54776a6dbd07bc12368d0e  -
$ ROSE_SANS_JIT=1 rose compilateur/emetteur.rose compilateur/emetteur.rose | md5sum
b3ed9262dd54776a6dbd07bc12368d0e  -
```

Le moteur self-hosté n'a pas été recompilé : seules des briques autonomes ont
été ajoutées, donc la parité 141/141 et le point fixe sont préservés par
construction, et re-mesurés après toutes les modifications.

## Cause JIT (brique #1)

133/141 programmes JIT = interpréteur ; 8 divergent **uniquement** par
l'affichage des booléens (`1`/`0` au lieu de `vrai`/`faux`), aucun écart
arithmétique. Rejeu : `bash briques/tests_jit_parite.sh <binaire_rose>` →
`JIT vs INTERPRETE: ok=133 diverg=8 ignore=0`. Voir `BRIQUE_JIT.md` pour les
fichiers:lignes. Le harnais garde `ROSE_SANS_JIT=1` comme oracle canonique ;
le sélecteur `briques/execution/mode.rose` formalise ce choix.

## Limitations documentées (pas des briques bloquées)

- Lecture binaire **exacte** depuis un fichier arbitraire : `lire_texte`
  remplace les octets UTF-8 invalides (`rose/src/run.rs:455-510`). La brique
  fournit le type `octets` exact et le point d'injection `oct_exact(source)` ;
  le lecteur brut reste à fournir par le backend/appelant.
- Horloge native : résolution réelle 1 ms (`millisecondes() × 1000`) ; 0 sous
  le stub G5/C0, signalé par `clk_native_disponible() = faux`.
- JIT : non réparé, sélecteur livré et cause mesurée.

## Espace disque utilisé

- Artefacts temporaires (ELF, `.out`, `.err`, TSV de parité, modules
  concaténés) : **3,5 Mio** dans `/tmp/opencode/v22tmp`, supprimés en fin de
  chantier après relevé des preuves.
- Fichiers ajoutés dans le worktree : ~92 Kio (7 modules, 7 tests, 7 `.bud`,
  8 documents) ; une seule modification d'un fichier existant (+79/-5 lignes).
- Espace disque global mesuré après validation : **138 Go libres** sur `/`
  (139 Go au début), aucun build C0 concurrent, aucun artefact > 154 Ko.

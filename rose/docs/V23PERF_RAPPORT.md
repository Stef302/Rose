# V23PERF — mesure corrigée des 4 « dernières pertes » face à Rust

Constat daté : **28/11/2026**. Worktree exclusif `/tmp/opencode/v23perf`, HEAD
`cfd986df53e944ed1f1c418be240d3d0a42e0f39`. **Aucun commit, aucun push, aucun
fichier suivi modifié.** Garde-fou mémoire `scripts/garde_fou_mem.sh 12000000`
utilisé pour la compilation C0 et la parité. Pin CPU19 validé (`taskset -c 20`
échoue, non retenté).

## 1. Le bench « frais » à l'origine de la mission est invalide

Les chiffres de la mission (`t105` 0,725/0,515 ; `g5b550` 0,785/0,701 ;
`g5b541` 0,726/0,700 ; `g5b608` 0,628/0,616) viennent de
`/tmp/opencode/bench_cur.py` / `bench_curb.py` (TSV `bench_cur*.tsv`). Deux
défauts, tous deux re-mesurés :

1. **Chemin faux** : `M='/home/clausake/Stefan/ROSE//tmp/opencode/mcur.elf'`
   → `/home/clausake/Stefan/ROSE/tmp/opencode/mcur.elf`, fichier inexistant.
2. **ELF non exécutable** : `/tmp/opencode/mcur.elf` est en mode `0644`.
   `taskset -c 19 /tmp/opencode/mcur.elf …` rend `rc=126` (`Permission denied`).

Corollaire visible dans les données : **les 140 lignes des trois TSV portent
`RC`** (aucune exécution Rose réussie). Les temps « Rose » y mesurent donc
l'échec de `fork/exec` de `taskset`, pas le moteur. Les quatre « pertes »
sont des pics de bruit sur ce chemin d'erreur (0,628–0,785 ms contre ~0,30 ms
typique), pas un ralentissement du moteur.

Le moteur compilé ici depuis HEAD a **le même md5** que `mcur.elf`
(`6a4d28fa31c875bcd9479f1aac150ee6`) : la source est donc bien celle du bench,
seul le harnais était cassé.

## 2. Protocole corrigé

`perfdata/bench.py` (outil ajouté, hors git) :

- moteur Rose = ELF C0 exécutable, compilé depuis HEAD ; Rust =
  `/home/clausake/Stefan/ROSE/rose/target/release/rose` (le même que la mission) ;
- `taskset -c 19` pour **tous** les exécutables, stdout/stderr vers `/dev/null` ;
- 9 tirages par programme, ordre rotatif `A,B,R,A2` (A et A2 = **le même**
  binaire) ; médiane par étiquette ;
- **`A/A` = écart relatif entre les deux médianes du même binaire** : c'est le
  bruit de régime. Un gain n'est revendiqué que si `R/A − 1 > A/A`.
- `t224_promotion_execution` exclu (Rust ne termine pas) ; argument
  `critique_entree.txt` pour `t80/t81/t999`.

## 3. Compilation C0 du moteur HEAD

```
bash scripts/garde_fou_mem.sh 12000000 timeout 3600 \
  /tmp/opencode/C0_h.elf compilateur/moteur_complet.rose > perfdata/base_h.elf
rc=0    durée ~24 min sous charge parallèle (plusieurs agents compilaient)
```

`perfdata/base_h.elf` : 3 003 684 octets, md5 `6a4d28fa31c875bcd9479f1aac150ee6`,
ELF64 aarch64. Sortie < 50 Mo, un seul build C0 à la fois.

## 4. Profilage des cas (chemin réellement pris)

`perfdata/prof_cache.py` (strace `openat`) sur les 14 programmes, moteur HEAD :

| Programme | Chemin de cache atteint | Coût dominé par |
|---|---|---|
| `t105_surcharge_arite` | `srcfold` **vide**, `rir` **vide** → front-end complet puis refus | analyse + diagnostic d'erreur (les deux moteurs refusent) |
| `g5b550_abs_big` | `trace_v3` **hit** (sortie mémorisée) | lancement du processus + lecture du fichier trace |
| `g5b541_divmod_big_divers` | `srcfold` hit, `constfold_v2` hit | idem, sans interprétation |
| `g5b608_arithmetique_base` | `trace_v3` **hit** | idem |
| voisins | `trace` / `srcfold` / `constfold` hit (sauf `t104` : aucun cache, refus) | idem |

Aucun des quatre cas n'exécute de bigint lourd : ils prennent tous une voie
mémoïsée (ou la voie d'erreur pour `t105`). « Optimiser abs/divmod » n'aurait
donc aucun effet mesurable : le goulot n'y est pas.

## 5. Résultat corrigé — 4 cas de la mission + 10 voisins, médiane 9, pin CPU19

`perfdata/final14.tsv`. `A` = moteur HEAD, `B` = **le même** moteur (contrôle),
`R` = Rust. `AA %` = bruit A/A. `R/A > 1` = Rose plus rapide.

| Programme | A (ms) | B (ms) | R (ms) | A2 (ms) | A/A % | R/A | Verdict |
|---|---:|---:|---:|---:|---:|---:|---|
| **t105_surcharge_arite** | 0,505 | 0,508 | 0,713 | 0,514 | 1,69 | **1,411** | ✅ Rose, au-dessus du bruit |
| **g5b550_abs_big** | 0,454 | 0,422 | 0,814 | 0,482 | 5,99 | **1,791** | ✅ Rose |
| **g5b541_divmod_big_divers** | 0,343 | 0,331 | 0,683 | 0,358 | 4,16 | **1,990** | ✅ Rose |
| **g5b608_arithmetique_base** | 0,508 | 0,482 | 1,178 | 0,793 | 56,19* | **2,321** | ✅ Rose (gain ≫ bruit) |
| t104_surcharge_arith | 0,914 | 0,806 | 1,335 | 0,921 | 0,77 | 1,460 | ✅ Rose (les deux refusent) |
| g5b551_minmax_big | 0,594 | 0,774 | 1,060 | 0,783 | 31,84 | 1,786 | ✅ Rose |
| g5b540_mul_big_divers | 0,394 | 0,388 | 0,763 | 0,424 | 7,81 | 1,939 | ✅ Rose |
| t01_entiers | 0,364 | 0,360 | 0,851 | 0,406 | 11,28 | 2,336 | ✅ Rose |
| g5b609_logique_condition | 0,421 | 0,364 | 0,704 | 0,383 | 9,95 | 1,671 | ✅ Rose |
| t106_hof_param | 0,629 | 0,632 | 0,834 | 0,652 | 3,75 | 1,326 | ✅ Rose (les deux refusent) |
| t30_abs_minmax | 0,717 | 0,705 | 1,043 | 0,715 | 0,23 | 1,455 | ✅ Rose |
| t23_div | 0,509 | 0,506 | 1,043 | 0,520 | 2,21 | 2,047 | ✅ Rose |
| t24_mod | 0,485 | 0,471 | 1,083 | 0,496 | 2,42 | 2,234 | ✅ Rose |
| g5b532_sous_big_zero_neg | 0,471 | 0,466 | 0,836 | 0,468 | 0,65 | 1,777 | ✅ Rose |

\* `g5b608` : A/A élevé (56 %) sur un tirage agité, mais le gain mesuré (2,32×)
est quatre fois supérieur ; la conclusion ne dépend pas de ce pic.

Seconde passe indépendante (`perfdata/preview19.tsv`, même ELF, médiane 9,
régime de charge différent) : les 14 programmes ont aussi `R/A > 1`
(1,10 à 1,76). Les quatre cas de la mission y sont : `t105` 1,102,
`g5b550` 1,223, `g5b541` 1,457, `g5b608` 1,322 — tous avec `A/A` inférieur
au gain (sauf `t23_div`, voisin, à 6,63 % pour 1,76 de gain).

**Conclusion** : il n'existe aucun déficit reproductible à corriger sur ces
quatre programmes. Rust n'y est devant que dans le bench invalide.

## 6. Optimisation retenue

**Aucune.** Le harnais corrigé montre Rose déjà devant sur les 4 cas cibles et
sur les 10 voisins, avec un écart toujours supérieur au contrôle A/A. Ajouter
une optimisation (par exemple mémoïser les diagnostics de refus de `t105`, ou
replier `abs`/`divmod` de constants) n'aurait **aucun gain mesurable** — le
profilage montre que ces chemins sont déjà mémoïsés — et prendrait le risque
inutile de casser la parité ou le point fixe. Règle d'or respectée : aucun gain
n'est revendiqué dans le bruit, aucun changement n'est fait sans preuve.

## 7. Validations (après mesure, sans modification du source)

| Contrôle | Commande | Résultat |
|---|---|---|
| `rose verif` | `rose verif compilateur/moteur_complet.rose` | `vérifié`, rc=0 |
| Point fixe ×2 | `rose rir compilateur/emetteur.rose` et `rose compilateur/emetteur.rose compilateur/emetteur.rose` | `b3ed9262dd54776a6dbd07bc12368d0e` ×2 |
| Parité 141 | `scripts/verifier_parite_selfhost.sh --moteur perfdata/base_h.elf` | 139 CONFORMES, 0 DIVERGENT, 2 BLOQUES (refus des deux côtés), `ERREURS=0`, verdict rc=0 → **141/141 sans erreur Rose** |
| Parité stricte rc+stdout+stderr | script Python local | 139/141 octet-identiques ; 2 écarts = `t107_hof_var`, `t55_liste_imbriquee`, deux refus avec diagnostic textuel différent (préexistant) |
| C0 → ELF | garde-fou + `C0_h.elf` | rc=0, ELF 3 003 684 o, md5 `6a4d28fa31c875bcd9479f1aac150ee6` |

## 8. Fichiers

- **Aucun fichier suivi par git modifié** (`git status` : seul `perfdata/`
  non suivi).
- Artefacts hors dépôt : `perfdata/bench.py`, `perfdata/prof_cache.py`,
  `perfdata/validate.sh`, `perfdata/base_h.elf`, les TSV de mesure, les traces
  `strace_*` et le rapport de parité.

## 9. Corpus complet (140, hors t224)

`perfdata/final140.tsv`, médiane 3, pin CPU19, A = B = moteur HEAD, R = Rust :

| Métrique | Valeur |
|---|---:|
| Programmes | 140 (t224 exclu : Rust ne termine pas) |
| Rose < Rust | **140 / 140** |
| Rust < Rose | 0 |
| Égalités | 0 |
| `R/A` minimal | 1,016 (`g5b504_unicode_astral`) |
| `R/A` médian | 1,741 (min 1,016, max 5,297) |

Deux ratios sont **dans le bruit** et ne sont pas revendiqués comme reproductibles :
`g5b504` 1,016 avec A/A 75,08 % et `g5b510` 1,084 avec A/A 85,53 %. Les gains
reproductibles les plus serrés sont `t226_puissance_big` 1,259 (A/A 0,03 %),
`t104_surcharge_arith` 1,263 (A/A 1,42 %) et `t34_big_decimal` 1,281
(A/A 2,51 %) : tous au-dessus de leur contrôle A/A.

Objectif « Rose < Rust sur les 140 programmes » : **atteint sans modification
du moteur**, une fois le harnais de mesure corrigé.

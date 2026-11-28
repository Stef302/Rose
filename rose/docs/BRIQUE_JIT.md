# Brique #1 — JIT déterministe / sélecteur de mode fiable

**État : ✅ sélecteur livré, cause documentée. Le JIT lui-même n'est pas « réparé » : le harnais de parité garde l'oracle interprète.**

## Cause mesurée (28/11/2026)

Commande : script `briques/tests_jit_parite.sh` (mêmes 141 sources que
`scripts/verifier_parite_selfhost.sh`, mêmes fixtures, sortie normalisée comme
`bench/suite/run_parite_jit.sh`), oracle binaire
`/home/clausake/Stefan/ROSE/rose/rose`, md5 `7614a534b9411917ef9cd49a834014a8`,
daté du 21/11/2026.

```
JIT vs INTERPRETE: ok=133 diverg=8 ignore=0
DIVERG t02_bool / t28_bool_ops / t76_rec_mutuelle /
       g5b601_cmp_big_litteraux / g5b603_add_big_boucle /
       t200_cmp_big_litteraux / t225_accumulation_boucle / (1 autre booléen)
```

Diff type (extrait de `t02_bool`) :

```
< 1        (JIT)
> vrai     (interpréteur)
```

**Les 8 divergences sont toutes des booléens affichés `1`/`0` par le JIT au
lieu de `vrai`/`faux`. Aucun écart de calcul n'a été mesuré.**

Localisation exacte :

- `rose/src/run.rs:1616` — `Valeur::Booleen(b) => "vrai"/"faux"` (voie canonique) ;
- `rose/src/jit.rs:9770-9781` — le JIT n'appelle `rose_affiche_bool` **que**
  quand `ty_statique(e, types) == Some(TyKind::Booleen)` ; sinon il appelle
  `rose_affiche_ent` (d'où `1`/`0`) ;
- `rose/src/jit.rs:10677` — helper `rose_affiche_bool` présent dans le binaire
  (`strings … | grep -c rose_affiche_bool` → 1), mais non atteint pour ces
  expressions ;
- `scripts/verifier_parite_selfhost.sh` — l'oracle est bien
  `ROSE_SANS_JIT=1 rose/rose` et le verdict porte sur `rc` + stdout octet pour
  octet : utiliser le JIT comme oracle casserait la parité 141/141.

## Brique livrée

`briques/execution/mode.rose` : modes abstraits `jit | interprete | aot | auto`,
normalisation, `mode_pour_parite() = "interprete"`, predicate
`mode_sortie_canonique`, et `mode_commande(mode, chemin)` qui rend la commande
à lancer (`ROSE_SANS_JIT=1 rose …`, `rose jit …`, …).

Aucun nom de moteur externe n'est écrit dans la logique de sélection : ce sont
des données de mode. Le JIT reste le mode **chronométré** ; l'interprète reste
le mode **canonique**.

## Preuve

```
$ ROSE_SANS_JIT=1 rose verif briques/tests_mode.rose
vérifié
$ ROSE_SANS_JIT=1 rose briques/tests_mode.rose
TESTS MODE VERTS : 14 contrôles, mode canonique = interprète
```

Validation C0 (`C0` md5 `2db168b907b4a874712857d3957fd078`) :

```
$ $C0 briques/tests_mode.rose > mode.elf && ./mode.elf
TESTS MODE VERTS : 14 contrôles, mode canonique = interprète   (rc=0)
```

Sortie identique à l'oracle, octet pour octet.

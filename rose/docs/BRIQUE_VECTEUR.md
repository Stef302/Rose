# Brique #2 — Vecteurs fractionnaires exacts (`vadd`, `vmul`, `vdot`)

**État : ✅ brique Rose pure livrée, verte sous l'interpréteur Rust et sous un ELF C0.**

## Problème

Le `tableau` natif Rose stocke des entiers machine :
`rose/src/run.rs:298` — `pub struct Tableau(pub Rc<RefCell<Vec<i64>>>)`.
Écrire `1,5` dans un `tableau` tronque en `1`. Le backend C0/G5 n'a pas de
format flottant (`compilateur/emetteur_elf.rose:1807` : « G5 n'a pas de
flottants », `:2189` idem).

Deux limitations C0 supplémentaires **mesurées** pendant ce chantier :

- une `liste<rationnel>` tronque ses éléments (stockage i64) ;
- une division de VARIABLES `n / d` tronque aussi :
  `fn r(n,d) -> rationnel { retour n/d }`, `r(3,2)` → `1` (alors que le
  littéral `3/2` → `1.5`). De même `fraction(3,2)` → `0`.

## Brique

`briques/maths/vecteur.rose` : chaque nombre est une PAIRE d'entiers exacts
`(numérateur, dénominateur)`, stockée dans une `liste<entier>` avec le
layout `[n, num0, den0, num1, den1, …]`. Aucune division à l'exécution,
aucun flottant, aucune primitive Rust : portable sur tous les backends.

- `vec_creer(n)`, `vec_longueur(v)`, `vec_lire_num/den(v,i)`,
  `vec_poser(v,i,num,den)`, `vec_depuis_entiers(l)` ;
- `vadd(a,b)`, `vmul(a,b)` (terme à terme) et `vdot(a,b)` (produit scalaire
  rendu sous forme de paire `[num, den]`) ;
- `vr_egale(paire,num,den)` et `vec_valeur_egale(v,i,num,den)` comparent
  **par produit croisé**, sans division ;
- longueurs incompatibles : `vadd`/`vmul` rendent `a`, `vdot` rend `[0,1]`.

**Précision documentée** : exacte. Les paires ne sont pas réduites (pas de
division), le dénominateur est normalisé positif et le signe porté par le
numérateur. Aucune notion graphique : longueur quelconque, aucune dimension
imposée.

## Preuve

```
$ ROSE_SANS_JIT=1 rose verif briques/tests_vecteur.rose
vérifié
$ ROSE_SANS_JIT=1 rose briques/tests_vecteur.rose
TESTS VECTEUR VERTS : 15 contrôles, précision fractionnelle exacte
$ C0=2db168b907b4a874712857d3957fd078 ; $C0 briques/tests_vecteur.rose > v.elf
$ ./v.elf
TESTS VECTEUR VERTS : 15 contrôles, précision fractionnelle exacte   (rc=0)
```

Sortie interpréteur et sortie ELF **octet pour octet identiques**.
Valeurs contrôlées : `3/2` non tronqué, `[3/2,1/4,2] + [1,2,-1] = [5/2,9/4,1]`,
`vmul = [3/2,1/2,-2]`, `vdot = 0`, `vdot([3/2,1/4,2],[2,4,1]) = 6`.

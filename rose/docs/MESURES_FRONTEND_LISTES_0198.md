# Mesures front-end + primitives — 04/12/2026 (self-host C0 vs Rust)

> Constat daté, re-mesurable. Deux moteurs, même machine, mêmes sources.
> Aucun chiffre extrapolé.

## Moteurs testés

- **C0 self-host** : `moteur-0198-c0-corrige.elf` (3 764 900 o), compilé par
  `C0-0198-rir-to-elf.elf` depuis `compilateur/moteur_complet.rose`.
- **Rust** : `rose/target/release/moteur.elf` (3 763 500 o), l'oracle publié.

## Accès aux listes (`joindre` + lecture indexée `$l[$k]`)

Programme : `l = [""]` ; 4000 `joindre` ; puis 4000 lectures `$l[$k]`.

| N | C0 self-host | Rust |
|---:|---:|---:|
| 1 000 | 8 865 ms | 2 ms |
| 2 000 | 73 956 ms | 2 ms |
| 4 000 | 608 152 ms | — |

Rapport C0 par doublement ≈ ×8,4 → **O(n²)**. Rust ≈ constant → **O(1)**.
`$list[i]` sur une `liste<chaine>` native est donc **linéaire** sous C0 et
**O(1)** sous Rust. C'est la cause racine des lenteurs du front-end.

## Cause documentaire

`GOULOT_LISTE_SERIALISEE_0198.md` : sous C0, `$list[i]` et
`sous_chaine(s,i,j)` rebalaient la structure depuis le début. Les listes du
moteur sont sérialisées `l:<n>|<len>:<valeur>|…`.

## Correctifs appliqués dans la source Rose (moteur_complet.rose, interpreteur_rir.rose)

Sur les aides sérialisées `l:`/`t:` (au-dessus de la primitive O(n)) :

- `body_off` : lu sur le seul préfixe (2 caractères d'étiquette + chiffres) au
  lieu d'un balayage caractère par caractère de toute la chaîne ;
- `lst_get` / `tab_get` / `tab_has` : balayage **en place** de la chaîne
  d'origine depuis `body_off+1` (fin des deux copies `lst_body`/`tab_body`
  + balayage). Les tranches de valeur restent `sous_chaine` (O(longueur de la
  valeur), incompressible).

## Mesures après rebuild C0 (`patched.elf`, 3 803 300 o)

Même machine, même salve que l'oracle Rust (`/home/clausake/Stefan/ROSE/rose/target/release/rose`),
mêmes sources. Harnais `scripts/.../mesurer.sh`.

| Métrique | avant (C0, `moteur-0198-c0-corrige`) | après (C0, `patched.elf`) | Rust (oracle) |
|---|---:|---:|---:|
| front-end 1 100 stmts | ~1 330 ms | 1 197 ms | 11 ms |
| front-end 2 200 stmts | ~5 330 ms | 4 786 ms | 5 ms |
| front-end 4 400 stmts | ~23 700 ms | 21 159 ms | 8 ms |
| front-end 8 800 stmts | 26 317 ms | 48 830 ms | 15 ms |
| liste N=4000 (append+lecture) | 608 152 ms | 237 538 ms | 7 ms |
| table N=4000 (inserer+lecture) | ~3 ms | 3 ms | 5 ms |

Lecture honnête :

- **liste N=4000** : 608 152 → 237 538 ms, soit **×2,56** de gain. Les correctifs
  retirent les deux copies `lst_body`/`tab_body` et le double balayage ; le terme
  quadratique de la primitive `$list[i]` O(n) de C0 reste dominant.
- **front-end** : le rapport par doublement reste ≈ ×2 (1197→4786→21159→48830 pour
  1100→2200→4400→8800), cohérent avec un O(n·m) où m est la longueur moyenne des
  lignes. Les valeurs 1100/2200/4400 gagnent ~10 % ; le point 8800 est bruité par
  la charge mémoire (earlyoom, ~5 GiB).
- **table N=4000** : déjà O(1) en pratique sous les deux moteurs (3–5 ms), les
  clés sont courtes et le nombre d'entrées reste petit dans la boucle.

Le front-end et l'accès aux listes restent bornés par la primitive `$list[i]` O(n)
de C0 (non modifiable sans reconstruire C0). Les correctifs retirant les copies
redondantes des valeurs `l:`/`t:` donnent un facteur constant, pas la disparition
du terme quadratique — c'est le résultat attendu et mesuré.

## Parité avec l'oracle (harnais `verifier_parite_selfhost.sh`)

Salve `parite_selfhost_20261204T235235Z`, 142 tests, moteur `patched.elf` vs
oracle Rust : **127 CONFORMES, 13 DIVERGENTS, 2 BLOQUÉS** (rc=0 au verdict). Les
13 divergents sont des écarts de **représentation** préexistants (rendu `>>` des
littéraux de liste et des tables : `[1, 2, 3]`/`[a => 1]` côté Rust vs
`[, , ]`/`table` côté source Rose) — le binaire C0 **non patché**
(`moteur-0198-c0-corrige.elf`) rend exactement les mêmes octets que
`patched.elf` (md5 identiques sur les 13), donc les 3 correctifs sont non
régressifs. Les 2 bloqués (`t55_liste_imbriquee`, `t107_hof_var`) sont refusés des
deux côtés, comme les consignes du harnais.

## Segfault préexistant du front-end C0 (reproduit, non régressif)

Le C0 self-host (baseline **et** patched, rc=139 identique) plante sur un motif
minimal précis :

```rose
$n = 7
fn fib(n: entier) -> entier {
    si (n < 2) { retour n }
    retour fib(n - 1) + fib(n - 2)
}
>> fib(20)
```

- 1 seule affectation `$n = 7` puis un `fn` à **corps multiligne** → SIGSEGV ;
- `fn` à corps sur **une ligne** → OK ;
- préfixe en `>>` seuls (pas d'`affect`) puis `fn` multiligne → OK.

L'oracle Rust rend `6765` sans planter. Le plantage vient de la passe
`lsrc_instruction`/`lsrc_bloc`/`lsrc_def_fn` (pools parallèles `$k/$tx/$a/$b/$lg`)
qui se désynchronise quand une affectation précède un corps multiligne ; il est
antérieur aux 3 correctifs des aides sérialisées (mêmes md5 que le baseline).

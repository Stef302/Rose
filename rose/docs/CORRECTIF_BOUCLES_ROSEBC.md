# Correctif ROSEBC : boucles et `si` (04/12/2026)

## Défaut mesuré avant correction

```rose
$i = 0
tant_que ($i < 3) {
  ecrire_bytes("/dev/stdout", "i=" + chaine($i) + "\n")
  $i = $i + 1
}
```

| Étape | v0.1.98 avant | Attendu |
|---|---|---|
| `rose rir` | 5 opérations correctes | idem |
| `rose bc` | 214 octets, `n_ins=3`, **sans les sauts** | 3 instructions dont la boucle |
| `rose rvm` | `i=0` **seul** | `i=0 i=1 i=2` |

Le défaut avait été décrit à tort comme « `show()` puis `ecrire_bytes` ne rend
que le second ». Vérification : `show()` **n'existe pas** dans le langage
(`Fonction 'show' inconnue`). Le vrai défaut : le sérialiseur ignore les sauts,
donc une boucle ne tourne jamais plus d'une fois.

En-tête réel du `.rosebc` v3 (mesuré) : magic 6 octets, puis `u32` version,
`u32` n_imports, `u32` n_signatures, `u32` n_ins — soit `n_ins` à l'offset
**0x12** (et non 0x0C : lecture erronée antérieure, corrigée ici).

## Quatre causes, toutes mesurées

1. **Sauts jamais sérialisés.** `sb_instrs` n'émettait que les tags 1
   (afficher), 8 (retour), 3 (affect), 9 (expr). `saut` et
   `saut_si_faux_abstrait` tombaient dans le vide, `sb_compte` ne les comptait
   pas. Ajout de la reconstruction des structures de contrôle :
   - `saut_si_faux` suivi d'un `saut` de retour → **tag 6** (`tant_que`) ;
   - `saut_si_faux` sans retour → **tag 5** (`si` sans sinon).

2. **Cibles de saut = numéros d'instruction, pas indices de ligne.** Le RIR
   numérote ses opérations `0000`, `0001`, … alors que `sb_lignes` donne des
   index de lignes décalés. Nouvelle fonction `sb_ligne_de_instr` ; le numéro
   se compte **toujours** depuis la première ligne d'ops (`$ops0`), jamais
   depuis le début d'un corps imbriqué. Confondre les deux provoquait une
   récursion infinie mesurée : `ENTER sb_instrs deb=10 fin=5` répété.

3. **`sb_chaine` rend une chaîne vide à profondeur ≥ 2.** Mesure :
   `sb_chaine("i")` appelé depuis `sb_expr` récursif rend **0 octet**, alors que
   le même appel au niveau supérieur rend 5 octets. Contournement : préfixe
   inline `sb_u32le(longueur($v)) + $v`. Après correction, `sb_expr` rend
   `pos=000012` au lieu de `0/1`.

4. **Ordre des champs du tag 5.** Le corps doit venir **avant** le booléen
   `has_else` ; l'ordre inverse produisait `then n=1` suivi d'un octet 0 et
   d'un corps vide.

## Mesures avant / après (même binaire de référence, même machine)

| Cas | Avant | Après |
|---|---|---|
| boucle 3 tours | `i=0` | `i=0 i=1 i=2` |
| boucle 0 tour | (corps exécuté) | `fin` |
| somme 1..5 | `s=0` | `s=15` |
| boucles imbriquées 3×2 | segfault | `n=6` |
| `si` vrai | — | `grand apres` |
| programme sans boucle | `A B C` | `A B C` (inchangé) |
| `exemple_fonctions.rose` (1re valeur) | `1` | **`45`** (correct) |
| `morpion.rose` | segfault | **`Morpio Entre`** |
| `t_mid.rose` (boucle + si) | — | `acc=110` (identique au mode interprété) |

## Parité et non-régression

- Harnais `scripts/verifier_parite_selfhost.sh` : **142 tests, 140 CONFORMES,
  0 DIVERGENTS, 2 BLOQUÉS**, `VERDICT RC=0` — identique à l'état d'avant le
  correctif.
- `patched.elf` : 3 802 384 octets, `BL=58 489 broken=0`, `--version` annonce
  Rose 0.1.98.
- Le source compacté du dépôt est **octet pour octet identique** à celui qui a
  produit le binaire testé (md5 `be9c0cc8…`).

## Limites qui SUBSISTENT (pas des régressions)

- **Les fonctions ne sont pas sérialisées** dans ROSEBC (seul `$principal`
  l'est). `fib(10)` rend donc `34` au lieu de `55` par `rvm`, avant **comme
  après**. `tour.rose` et `signature.rose` segfaultaient déjà avant et
  segfaultent encore.
- L'émétteur G5 (`rose comp`) produit un binaire cassé sur ce module
  (`Attendu ')' de appel, trouvé ':'`). Sans effet sur `bc`/`rvm`, qui passent
  par l'interpréteur.
- `comp`/`aot` sur la source complète (26 752 lignes) dépasse 15 min.

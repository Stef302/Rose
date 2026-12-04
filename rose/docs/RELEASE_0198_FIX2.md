# Release `v0.1.98-fix2` (04/12/2026)

Version interne inchangée : **0.1.98**. Correctif de la machine virtuelle
ROSEBC. Les releases `v0.1.98` (tag `758ade3a`, 9 assets) et `v0.1.98-fix1`
(tag `0998022`, 9 assets) sont **intactes et non modifiées**.

## Contenu publié

- URL : https://github.com/Stef302/Rose/releases/tag/v0.1.98-fix2
- Tag : `v0.1.98-fix2` (créé sur `c4f6279`)
- Asset unique : `rose-aarch64-linux-fix2`
  - 3 803 468 octets, md5 `f6ca89c3f523230ea7308f852b70918c`
  - `BL=58 488 broken=0`, `--version` → Rose 0.1.98
- Compte vérifié avant publication : `gh api user -q .login` → **Stef302**

Les autres binaires de `fix1` (APK, VSIX, exe Windows, wasm) ne sont pas
republiés : ce correctif ne touche que le chemin `bc`/`rvm` du moteur Linux.

## Preuve de téléchargement (re-mesurée)

```sh
curl -sL https://github.com/Stef302/Rose/releases/download/v0.1.98-fix2/rose-aarch64-linux-fix2 -o rose
chmod +x rose
md5sum rose      # f6ca89c3f523230ea7308f852b70918c  (= binaire local)
./rose --version # Rose 0.1.98 — langage de programmation en français (…)
```

Tests exécutés **sur l'asset téléchargé**, pas sur la copie locale :

| Cas | Résultat |
|---|---|
| boucle 3 tours | `i=0 i=1 i=2` |
| boucle 0 tour | `fin` |
| somme 1..5 | `s=15` |
| boucles imbriquées 3×2 | `n=6` |
| `si` vrai | `grand apres` |
| programme sans boucle | `A B C` |
| `exemple_fonctions.rose` | `45 / 34 / 8 / 15` |
| `morpion.rose` | `Morpio / Entre` |

6/6 sur `scripts/verifier_boucles_rosebc.sh`.

## Détail du correctif

Voir `CORRECTIF_BOUCLES_ROSEBC.md` : quatre causes (sauts jamais sérialisés,
cibles prises pour des index de ligne, `sb_chaine` vide à profondeur ≥ 2,
ordre des champs du `si`), avec les mesures avant/après.

## Limites qui subsistent (pas des régressions)

- Les **fonctions** ne sont pas sérialisées dans ROSEBC : `fib(10)` rend 34
  au lieu de 55, avant comme après. `tour.rose` et `signature.rose`
  plantaient déjà avant et plantent encore.
- `rose comp` échoue sur certains modules (émétteur natif).
- Front-end quadratique en nombre d'instructions (voir
  `FRONTEND_MESURES_20261204.md` : gain de 10 % obtenu, goulot non résolu).

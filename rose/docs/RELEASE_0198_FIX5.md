# Release `v0.1.98-fix5` (06/12/2026)

Version interne inchangée : **0.1.98** (seul le suffixe de release change).
Moteur auto-hébergé Linux arm64 recompilé depuis `fork/rose-0198-release`
(HEAD `41e587e`) par **Rose/C0** (`C0-0198-rir-to-elf.elf`), sans JIT, sans
LLVM, sans Cargo. Compte vérifié avant publication :
`gh api user -q .login` → **Stef302**.

URL : https://github.com/Stef302/Rose/releases/tag/v0.1.98-fix5

Les releases `v0.1.98`, `-fix1`, `-fix2`, `-fix3`, `-fix4` sont intactes.

## 1. Contenu publié (3 assets)

| Asset | Octets | MD5 | SHA-256 |
|---|---|---|---|
| `rose-aarch64-linux-fix5` | 3 811 176 | `7bdbd79340a93dbdeeb3120696333db2` | `76b6d724038ea32dfdfddd3ac9e17464329049edbcaa19ec6fbdc0c9be98d054` |
| `rose-0.1.98-fix5.vsix` | 74 759 | `927481a4122b77c0647820fa9f482451` | `f713d9789b559cd3aeca2e462b85d279b4c08ee9b08cd1f37713b3d7c3854f4c` |
| `SHA256SUMS` | 293 | `1dfd9a766f7cc53b7f6c843020fc3fe2` | — (contient les md5 **et** sha256 des deux fichiers ci-dessus) |

Le VSIX est la copie conforme (octet pour octet) du VSIX publié en fix4 : le
contenu `.rose` de l'extension est inchangé, d'où le même md5
`927481a4122b77c0647820fa9f482451`.

## 2. Ce qui change par rapport à fix4

- **Correctif D2** : l'indexation sur table rend un `Dyn` (`?|vide`) au lieu
  d'une simple « valeur ».
- **Émetteurs C99 / JavaScript / Python complétés** : les branches
  `afficher` sont émises dans les trois cibles, typo `$args` corrigée.
- **Émetteur macOS** : le `.dmg` embarque un **vrai volume HFS+** (en-tête +
  données HFS+ réels), le `.pkg` xar reste valide.

Le binaire diffère bien de fix4 : 3 811 176 o contre 3 806 472 o
(md5 `7bdbd793…` contre `f1e321d4…` / sha256 `7605c64f…`).

## 3. Parité self-host (mesure re-jouée le 06/12/2026)

`tests=142  CONFORMES=140  DIVERGENTS=0  BLOQUES=2` → **140/0/2 sur 142**,
aucune erreur self-host sur un programme accepté par l'oracle.
Les 2 bloqués sont refusés par les **deux** moteurs : `t107_hof_var`
(fonction comme valeur dans une table) et `t55_liste_imbriquee`
(listes de listes). Moteur de la passe : `fix5/opt.elf`
(md5 `94a740e98e3af8059b7c18a522b2c19c`), oracle `rose/rose`
(md5 `7614a534b9411917ef9cd49a834014a8`).
Horodatage : `2026-12-06T08:55:40Z`, durée 1 s.

## 4. Preuves de contrôle (re-mesurées sur l'asset)

```sh
file rose-aarch64-linux-fix5
# ELF 64-bit LSB executable, ARM aarch64, version 1 (SYSV), statically linked, no section header
./rose-aarch64-linux-fix5 version
# Rose 0.1.98 — langage de programmation en français (maths exactes, JIT, AOT, compilation autonome)
./rose-aarch64-linux-fix5 run tc2.rose      # fn carre($n) -> entier { retour $n * $n } / >> carre(5)
# 25      rc=0
```

Dans la même salve, l'asset de `fix4` rend la même bannière et le même `25`.
Contre-tests : `>> 42` → `42`, `fib(15)` → `610`.

## 5. Coût de la compilation C0 (`/usr/bin/time -v`)

Temps mural **37 min 13,59 s**, `user` 2231,07 s, pic RSS **3 801 312 Kio**,
`Exit status: 0`.

## 6. Mise à jour du dépôt

- `docs/index.html` : entrée V0.1.98 du changelog complétée (D2, émetteurs,
  HFS+, parité 140/0/2 sur 142) ; deux boutons d'assets fix5 ajoutés dans la
  page Releases (9 artefacts).
- `docs/telechargements/SHA256SUMS` : lignes fix5 ajoutées (moteur + VSIX),
  les empreintes de fix4 conservées.
- `docs/telechargements/releases.json` : nouvelle entrée `v0.1.98-fix5` en
  tête, `genere` passé à `2026-12-06`.
- `docs/telechargements/rose-aarch64-linux-fix5` et
  `docs/telechargements/rose-0.1.98-fix5.vsix` : copies du serveur.

## 7. Limites honnêtes

- Les 2 cas bloqués ci-dessus restent refusés par les deux moteurs.
- x86_64 : seul l'éméteur ELF minimal existe
  (`ARCHITECTURES_ARM64_X86_64.md`).
- Les chiffres de perf des journaux antérieurs restent des constats datés.

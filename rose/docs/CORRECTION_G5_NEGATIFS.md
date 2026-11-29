# CORRECTION_G5_NEGATIFS — deux bugs réels du moteur C0 (29/11/2026)

**Constat daté.** Worktree exclusif `/tmp/opencode/v29bugs`, HEAD `755ead7`,
branche `v29bugs`, sans push. ELF intégré observé :
`/tmp/opencode/final_integre.elf`, 3 633 532 octets,
md5 `45bfdd511535790d1a3733a009ff5a47`, compilé depuis
`compilateur/moteur_complet.rose` avec le C0 auto-hébergé
`/tmp/opencode/selfhost_os/C0.elf` (md5 `c2ffa60ddb0ffca5c060ee5d49e95304`).

## 1. Mesures AVANT correction (ELF intégré)

```
$ /tmp/opencode/final_integre.elf formel "3x-7x" simplifier
288230376151711740x                         # attendu : -4x

$ /tmp/opencode/final_integre.elf formel "(x+1)*(x-1)" simplifier
288230376151711743 + 288230376151711744x + x²    # attendu : -1 + x²

$ /tmp/opencode/final_integre.elf formel "3x-7x" evaluer x=5
288230376151711724                          # attendu : -20

$ /tmp/opencode/final_integre.elf formel "x^2+2x" deriver x
rose formel deriver : variable attendue      # rc=1, attendu : 2 + 2x
```

Les valeurs positives étaient correctes (`2x+3x` → `5x`, `x²+2x²` → `3x²`).
Le brique formel elle-même est saine : elle rend 36/36 sur l'ELF antérieur
aux sources concaténées, et `/tmp/opencode/final_integre.elf interprete`
sur un programme utilisant `[-7,1]` et `[3,-7]` rend `-7 / -4 / -21`
(chemin interprété, sans code machine G5). Le défaut est donc bien dans
l'émetteur natif, pas dans `briques/maths/formel.rose`.

## 2. Cause exacte du bug 1 — décalage LOGIQUE au lieu d'ARITHMÉTIQUE

Rose G5 représente un entier **taggé** `n << 3` (3 bits de tag, bit de signe
conservé dans le mot 64 bits). Dans la fonction `g5_eval`, branche `*` :

```
} sinon si ($op == "*") { g5_emit(mulr(0, 1, 0)); g5_emit(g5_lsr3(0, 0))
```

Le produit de deux valeurs taggées vaut `(a << 3) * (b << 3) = (a*b) << 6`.
Pour retirer trois bits de tag **en préservant le signe**, il faut un `ASR #3`
(`g5_asr3`, encoding `0x9343FC00`). L'émetteur utilisait `LSR #3`
(`g5_lsr3`, encoding `0xD343FC00`), qui remplit les bits hauts avec des zéros.
Dès que `a*b < 0` :

```
(a*b)<<6 = 2^64 - 32      pour a*b = -4     (tag de -4 = -32)
LSR #3   = 2^61 - 32
(re-lecture /8) = 2^58 - 4 = 288230376151711740
```

Ce nombre `2^58 - n` est exactement la signature des trois mesures
(`2^58-4`, `2^58-1`, `2^58-20`). Le chemin formel qui le déclenche est
`fm_term_add` : `$n = a[0] * b[1] + b[0] * a[1]` avec `b[0] = -7` lu depuis
la liste de coefficients (`t[0]`). Ce n'est donc **pas** `mc_const_rir` :
cette fonction ne lit que des chiffres décimaux positifs dans un dump RIR
et n'intervient pas dans le calcul formel.

Corrigé en Rose pur dans les quatre émetteurs qui portent le même defect :
`compilateur/moteur_complet.rose` (module JIT autonome),
`compilateur/rose_natif.rose` et `compilateur/emetteur_elf.rose` (les deux
sources dont dérive le C0 auto-hébergé) et `compilateur/cli_rose.rose`
(copie CLI). Aucun `.rs` n'a été modifié.

## 3. Cause exacte du bug 2 — off-by-one du dispatch `formel`

`rose formel "x^2+2x" deriver x` a exactement **4** arguments :
`argument(0)="formel"`, `argument(1)=expression`, `argument(2)="deriver"`,
`argument(3)="x"`. Le garde-fou testait `si ($mc_n < 5)`, donc il refusait
la variable pourtant présente. Idem pour `integrer`. Bornes corrigées à
`< 4` dans `compilateur/moteur_complet.rose`.

## 4. Après correction — preuves re-mesurées

Chaîne de reconstruction (sous `flock -x /tmp/opencode/c0-build.lock`, garde-fou
12 Go, **aucun `.rs` modifié**) :

```
$ R rir compilateur/rose_natif.rose > rnat2_fixed.rir      # 923 940 o, rc=0
$ R compilateur/emetteur_elf.rose rnat2_fixed.rir > C0_fixed.elf
  # 2 186 884 o, md5 169a71da71553da254f7b7772232332c, magic 7f454c46 / 183, rc=0
$ C0_fixed.elf negmul_c0.rose > negmul_c0.elf && ./negmul_c0.elf
-7                                                       # produit négatif native OK
$ C0_fixed.elf compilateur/moteur_complet.rose > moteur_complet.elf
  # 3 633 532 o, md5 12895fef3f5f96ee534c5eea1c4d215d, magic 7f454c46 / 183,
  # rc=0, stderr 0 octet, 1841 s
```

Nota : reconstruire le C0 était **indispensable** — l'ancien C0 `c2ffa60d…`
porte le défaut dans son propre émetteur G5 ; compiler seulement le composé
patché avec lui n'aurait pas corrigé le calcul formel contenu dans l'ELF.
Les patchs Rose correspondants sont dans `rose_natif.rose` et
`emetteur_elf.rose`, sources dont dérive le C0.

Commandes rejouées sur le nouvel ELF
`/tmp/opencode/v29bugs-work/moteur_complet.elf` :

```
$ M formel "3x-7x" simplifier                -> -4x
$ M formel "(x+1)*(x-1)" simplifier          -> -1 + x²
$ M formel "3x-7x" evaluer x=5               -> -20
$ M formel "x^2+2x" deriver x                -> 2 + 2x          (rc=0)
$ M formel "x^2+2x" integrer x               -> x² + 1/3x³      (rc=0)
$ M formel "2x" integrer x                   -> x²              (rc=0)
$ M formel "2x+3x" simplifier                -> 5x              (inchangé)
$ M formel "x²+2x²" simplifier               -> 3x²             (inchangé)
```

Parité self-host rejouée (`scripts/verifier_parite_selfhost.sh --moteur M`,
jeu épuré de 141 sources, aucun `zz_simple`) :
`tests=141 CONFORMES=139 DIVERGENTS=0 BLOQUES=2`, `ERREURS=0`, `VERDICT RC=0`.
Les deux BLOQUES sont les refus historiques communs (`t107_hof_var`,
`t55_liste_imbriquee`). TSV :
`/tmp/opencode/v29bugs-work/parite/parite_20261129T151146Z.tsv`.

Point fixe (deux voies, 263 520 octets, `cmp = 0`, stderr 0 octet) :

```
$ R rir compilateur/emetteur.rose | md5sum   -> b3ed9262dd54776a6dbd07bc12368d0e
$ M rir compilateur/emetteur.rose | md5sum   -> b3ed9262dd54776a6dbd07bc12368d0e
```

Artefacts : ELF intégré avant `45bfdd51…` (3 633 532 o) → après
`12895fef…` (3 633 532 o) ; C0 avant `c2ffa60d…` → après `169a71da…`
(2 186 884 o dans les deux cas).

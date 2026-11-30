# Calcul formel multivarié et préfixes `>>~` / `>>~*`

**Constat daté (30/11/2026).** Toutes les syntaxes et sorties ci-dessous ont été
**mesurées** avec `./rose/target/release/rose` (`ROSE_SANS_JIT=1` pour les
bancs) et, quand la compilation C0 a abouti, avec l'ELF auto-hébergé produit
par `/tmp/opencode/v25cmd1_build/C0_new.elf`. Aucune publication git, aucun
fichier `.rs` modifié, aucun WASM livré écrasé.

---

## 1. Le problème et la réponse

Avant ce chantier, le simplificateur léger de la commande `>>~`
(`compilateur/noyau_wasm.rose`, §9) accumulait **un seul** coefficient : toute
lettre était ajoutée au slot de `x`. Mesuré sur le WASM d'origine :

```
>>~ y 3y - 7y   -> -3x     (le y initial et les 3y/-7y étaient tous comptés comme x)
>>~ 3y          -> 3x
>>~ 3x + 2y - x -> 4x
```

C'est ce repli sur `x` qui garantissait la rigueur d'un polynôme **univarié**,
mais il rendait impossible le calcul sur plusieurs variables et transformait
silencieusement `y` en `x`.

Le moteur formel complet (`compilateur/moteur_complet.rose`, module
`formel.rose` inline) était déjà multivarié : `3x + 2y - x` y donnait
`2x + 2y`. La nouveauté est donc **une syntaxe explicite et partagée** pour
choisir une variable canonique, désactiver le repli, et exiger une erreur au
lieu d'une transformation silencieuse.

---

## 2. Syntaxe exacte retenue

| Forme | Rôle | Exemple mesuré | Sortie |
|---|---|---|---|
| `>>~ EXPR` | **multivarié implicite** — aucune lettre n'est transformée | `>>~ 3x + 2y - x` | `2x + 2y` |
| `>>~ VAR EXPR` | **canon univarié** — TOUTE lettre est ramenée à `VAR` | `>>~ y 3y - 7y` | `-4y` |
| `>>~* EXPR` | **erreur** : repli désactivé, aucune variable spécifiée | `>>~* 3x + 2y` | `Rose: erreur >>~* : aucune variable (ex: >>~* y 3x+2y)` |
| `>>~* VAR EXPR` | **strict** : repli désactivé, variable déclarée, chaque lettre garde son identité | `>>~* y 3x + 2y - x` | `2x + 2y` |

Rétrocompatibilité exigée : `>>~ 3x - 7x` rend **toujours** `-4x`.

Règle de désambiguïsation du mot après `>>~` : il est traité comme
**déclaration de variable** seulement s'il est immédiatement suivi (espaces
compris) d'un chiffre, d'une parenthèse ou d'une autre lettre. Ainsi
`>>~ y + 2x` commence bien l'expression par `y` et rend `2x + y`, alors que
`>>~ y 3y - 7y` déclare `y`. La même règle vaut pour `>>~*`.

Dans le moteur formel complet, la syntaxe est portée par `simplifier(chaine)`
elle-même : `simplifier(">>~ y 3y - 7y")` → `-4y`. Les appels sans préfixe
gardent leur comportement (`simplifier("3x-7x")` → `-4x`). Deux fonctions
d'API complètent la famille :

```rose
formel_canoniser(e: chaine, variable: chaine) -> chaine   # repli explicite
formel_normaliser(e)  -> chaine                            # alias de simplifier
```

`formel_canoniser("3x+2y", "x")` → `5x`. En canon, l'exposant d'une variable
dupliquée est la **somme** des exposants : `>>~ y 2x*y` → `2y²`.

La commande auto-hébergée `rose formel …` accepte les mêmes expressions :

```
rose compilateur/moteur_complet.rose formel "3x + 2y - x"     → 2x + 2y
rose compilateur/moteur_complet.rose formel ">>~ y 3y - 7y"   → -4y
rose compilateur/moteur_complet.rose formel ">>~* 3x + 2y"    → ERREUR formel : ... (rc=1)
```

Note de câblage : sous le moteur auto-hébergé, `argument(0)` est la commande
(le nom du fichier source n'est pas compté). Le garde-fou de `rose formel` est
donc `nb_arguments() < 2`, pas `< 3` : la commande était inutilisable sans
cette correction.

---

## 3. Ordre déterministe, coefficients, constantes

- **Ordre** : `noyau_wasm.rose` émet les lettres par code croissant `a…z`
  (les majuscules sont ramenées aux minuscules), puis la constante.
  `moteur_complet.rose` trie les termes par le nombre de variables puis par
  identifiant de variable (`fm_cmp`) : la constante vient donc **avant** les
  monômes (`3x+2` → `2 + 3x`).
- **Coefficients** : **entiers exacts** dans les deux moteurs pour les cas
  couverts par le banc. Le moteur complet garde en plus les rationnels exacts
  (`x/2 + x/2` → `x`). Aucune virgule fixe `E=100000` n'intervient : cette
  échelle n'est pas utilisée par le simplificateur, ni par le WASM (i64) ni
  par le moteur formel (BigInt/rationnels). L'ancien encodage à virgule fixe
  n'est donc **pas** une divergence à réconcilier.
- `3*x` et `3x` sont acceptés dans les deux moteurs ; `>>~ 3*x + 2*x` → `5x`.

---

## 4. Divergences documentées (noyau WASM vs moteur formel complet)

Le noyau WASM ne peut pas tout porter ; les écarts sont **explicites** :

| Point | `noyau_wasm.rose` (`>>~`) | `moteur_complet.rose` (`simplifier`) |
|---|---|---|
| Variables | **une lettre**, `a`–`z` (majuscules repliées) | identifiants multi-lettres, Unicode, exposants `² ³ …`, racines |
| Constante | après les monômes (`3x + 2`) | avant les monômes (`2 + 3x`) |
| Signes | `2x + 2y` (espaces ajoutés pour parité) | `2x + 2y` |
| Message d'erreur strict | `Rose: erreur >>~* : aucune variable (ex: >>~* y 3x+2y)`, ASCII | `ERREUR formel : >>~* : aucune variable specifiee (ex. >>~* y 3x + 2y)` |
| Sortie d'erreur | sur la sortie du programme (`rose_execute`) | `cli_err` + `quitter(1)` |
| Rationnels / racines / dérivation | non portés | portés (voir `CALCUL_FORMEL.md`) |
| **Linéarité** | le parseur est **linéaire** : ni distribution, ni produit de variables, ni exposant. `>>~ 2(x+y)` → `x + y + 2` ; `>>~ 2x*y` → `2x + y` | distribution `2(x+y)` → `2x + 2y`, produit `2x*y` → `2xy`, exposants `x²` |
| Déclaration stricte | une seule lettre après `>>~*` | un identifiant après `>>~*` (non utilisé pour fusionner) |

Ce qui est **identique** : les quatre formes du §2, le fait qu'aucune lettre
n'est transformée en `x` en mode multivarié/strict, le repli explicite en mode
canon, l'erreur explicite sans variable déclarée, l'ordre alphabétique des
lettres et l'acceptation de `3x` / `3*x`.

---

## 5. Fichiers et commandes

Fichiers modifiés / créés :

- `compilateur/moteur_complet.rose` — `fm_est_blanc`, `fm_prefixe`,
  `fm_plier_term`, `fm_plier_poly`, `simplifier`, `formel_canoniser`, correctif
  du garde-fou CLI et gestion de l'erreur ; plus `fm_mul_exact`,
  `fm_add_exact`, `fm_div_exact` (portabilité C0, voir §7).
- `compilateur/noyau_wasm.rose` — simplificateur `>>~` réécrit (§9), messages
  d'erreur ASCII, remise à zéro des 26 slots.
- `tests_selfhost/formel_multivar.rose` — banc de 38 cas.
- `rose/docs/FORMEL_MULTIVAR.md` — ce document.

Le banc appelle le module formel **inline** de `moteur_complet.rose`, extrait
par marqueurs puis concaténé (le moteur C0 ne porte pas `importer`) :

```bash
cd /home/clausake/Stefan/ROSE
awk 'index($0,"module : formel.rose"){f=1} \
     f && index($0,"POINT D"){exit} f' compilateur/moteur_complet.rose \
     > /tmp/formel_multivar_module.rose
cat /tmp/formel_multivar_module.rose tests_selfhost/formel_multivar.rose \
     > /tmp/formel_multivar_banc.rose
ROSE_SANS_JIT=1 ./rose/target/release/rose verif /tmp/formel_multivar_banc.rose
ROSE_SANS_JIT=1 ./rose/target/release/rose /tmp/formel_multivar_banc.rose
/tmp/opencode/v25cmd1_build/C0_new.elf /tmp/formel_multivar_banc.rose \
     > /tmp/formel_multivar_banc.elf && chmod +x /tmp/formel_multivar_banc.elf
/tmp/formel_multivar_banc.elf
```

`rose verif tests_selfhost/formel_multivar.rose` **seul** signale
`Fonction 'simplifier' inconnue` : c'est attendu, le banc n'est pas autonome,
il doit être concaténé au module (c'est la règle déjà utilisée par
`briques/tests_formel.rose` avec le C0).

---

## 6. Résultats mesurés (30/11/2026)

| Contrôle | Commande | Résultat réel |
|---|---|---|
| Vérification | `ROSE_SANS_JIT=1 rose verif compilateur/moteur_complet.rose` | `vérifié` (rc=0) |
| Vérification | `ROSE_SANS_JIT=1 rose verif compilateur/noyau_wasm.rose` | `vérifié` (rc=0) |
| Vérification banc concaténé | `ROSE_SANS_JIT=1 rose verif /tmp/formel_multivar_banc.rose` | `vérifié` (rc=0) |
| Banc 38 cas, moteur Rust | `ROSE_SANS_JIT=1 rose /tmp/formel_multivar_banc.rose` | `FORMEL MULTIVAR : 38/38 cas OK` (rc=0) |
| Banc 38 cas, C0 natif | `C0_new.elf /tmp/formel_multivar_banc.rose > /tmp/formel_multivar_banc.elf` puis `./formel_multivar_banc.elf` | ELF 135 220 o, magic `7f454c46`, `FORMEL MULTIVAR : 38/38 cas OK` (rc=0) |
| RIR + WASM | `rose rir compilateur/noyau_wasm.rose > /tmp/formel_multivar.rir` puis `rose compilateur/emetteur_wasm.rose /tmp/formel_multivar.rir -o /tmp/formel_multivar.wasm` | RIR 47 164 o ; WASM 8 347 o, md5 `5effea6d29b1af1ae332fe49f3af8d2d` (rc=0) |
| Banc WASM 30 cas | `node /tmp/formel_multivar_wasm_test.mjs /tmp/formel_multivar.wasm` (glue `rose/web/rose-wasm.js`) | `FORMEL WASM >>~ : 30/30 cas OK` (rc=0) |
| Régression | `ROSE_SANS_JIT=1 rose briques/tests_llm_mini.rose` | `TESTS LLM MINI VERTS : 57/57 cas` |
| Régression | `ROSE_SANS_JIT=1 rose briques/tests_llm_mots.rose` | `=== 76 cas OK \| perte 96357 -> 91691 \| val 10 -> 48/250 \| novelty 12 \| novelty_val 0 ===` |
| Régression | `ROSE_SANS_JIT=1 rose briques/tests_formel.rose` | `TOTAL 36/36` |
| CLI self-host | `ROSE_SANS_JIT=1 rose compilateur/moteur_complet.rose formel "…"` | `-4x`, `2x + 2y`, `-4y`, `2x + 2y` (rc=0) ; `>>~* 3x + 2y` → `ERREUR formel : …` (rc=1) |

Aucun WASM livré n'a été écrasé : `/tmp/formel_multivar.wasm` (md5
`5eff…`) est distinct de `docs/rose.wasm` (md5 `73050f2db15506723cb28a55fa40fd5d`).
Aucun commit, aucun push.

## 7. Portabilité C0 : un bug préexistant corrigé au passage

Mesuré en compilant le **module d'origine** (`git show HEAD:…`) avec
`C0_new.elf` :

```
simplifier("3x-7x")   -> 288230376151711740x     (attendu -4x)
simplifier("2x+3x")   -> 5x
simplifier("3x+2y-x") -> 288230376151711746x + 2y
```

Cause isolée sous C0 natif : `(0-4)*1` rend `288230376151711740` au lieu de
`-4`, et `partie_entiere((0-4)/1)` rend la même valeur étiquetée, alors que
`4*1` et `partie_entiere(4/1)` rendent `4`. Ce n'était **pas** une régression
du chantier (reproduit avec le code de `HEAD`), mais il empêchait le banc de
passer sous le second moteur. Les trois helpers purs Rose `fm_mul_exact`,
`fm_add_exact`, `fm_div_exact` rendent le signe explicite avant toute
multiplication/division ; ils sont utilisés dans `fm_terme_nb`,
`fm_set_coeff`, `fm_term_add`, `fm_term_mul`, `fm_div`, `fm_derive`,
`fm_pair_reduc` et `fm_evalue`. Après correction, l'ELF C0 compile et rend
`38/38`. Le moteur Rust reste inchangé functionally (`38/38` également).

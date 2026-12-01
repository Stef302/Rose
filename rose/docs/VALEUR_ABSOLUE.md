# VALEUR_ABSOLUE — la notation `|x|` en Rose

Constat daté : 29/11/2026, worktree `v33abs`, HEAD `3d6a59c`.
Moteur livré : ELF self-host produit par C0 depuis
`compilateur/moteur_complet.rose` (aucun cargo, aucun Rust dans la chaîne).

## Syntaxe

```
|x|              valeur absolue de l'expression x
| 3 - 7 |        = 4
| | -5 | - 8 |   = 3     (les barres s'imbriquent)
```

`|` est un **jeton autonome** du lexer (`absbar`), émis en position
d'expression. Le contenu entre barres est un `expr1` complet : `+ - * / %
div ^ et ou` et les comparaisons y sont acceptés. La barre fermante est
consommée par le parseur ; les barres intérieures sont consommées par
l'appel récursif, ce qui rend l'imbrication non ambiguë.

`abs(x)` reste disponible et donne exactement la même valeur : c'est un
alias de compatibilité. **`|x|` est la notation canonique** ; `abs(x)`
est conservé pour les programmes existants et pour les contextes où l'on
veut éviter d'écrire des barres.

## Types couverts

| Type | Résultat | Exemple |
|---|---|---|
| entier | entier exact, taille illimitée | `| -5 |` → `5` |
| rationnel | rationnel **exact** (num/den réduit) | `| -3/7 | == 3/7` → `vrai` |
| flottant | flottant exact (représentation `f:<num>/<den>` du moteur) | `| -2.5 | == 2.5` → `vrai` |
| complexe | **refusé** dans le moteur self-host (cause nommée) | voir § Refus |

Le moteur Rust historique (`reference/rust-oracle (retiré du dépôt 01/12/2026)/`) convertit le rationnel
en flottant pour `abs` ; le moteur self-host C0 garde le rationnel exact.
Les deux acceptent la notation `|x|` et les deux refusent le complexe.

## Abaissement interne (une seule primitive)

`|x|` est abaissé dès l'analyse syntaxique en `(app abs x)`, c'est-à-dire
exactement le même nœud RIR que `abs(x)` :

```
lexeur        : '|' -> jeton absbar
parseur       : absbar expr1 absbar -> noeud8("app", ";abs", argument=x)
vérificateur  : signature std de abs = "MIXTE|num" (nombre requis)
évaluateur    : call_prim("abs") -> val_abs (i: babs, r/f: |num|/den)
backend G5    : g5_fold() replie abs sur les constantes ; g5_emit_abs()
                émet l'appel primitif dans l'ELF et dans le PE
```

Il n'y a donc **aucune seconde primitive** à maintenir : l'évaluateur et le
backend G5 (ELF self-host + PE) sont ceux de `abs`, déjà validés par la
batterie 141. L'émetteur `compilateur/emetteur.rose` n'est PAS modifié : son
point fixe `b3ed9262dd54776a6dbd07bc12368d0e` reste intact.

## Refus — causes nommées

Le vérificateur rejette avant exécution, avec la cause exacte :

| Source | Diagnostic |
|---|---|
| `\| "abc" \|` | `Rose : erreur — [Ligne 1, Colonne 0] abs: un nombre est attendu, reçu chaine` |
| `\| 3 + 4i \|` | `Rose : erreur — [Ligne 1, Colonne 0] abs: un nombre est attendu, reçu complexe` |

Le refus complexe aligne le moteur self-host sur l'oracle Rust : avant
cette ajout, `abs(3 + 4i)` rendait `3` (la partie réelle) au lieu d'un refus.
Les booléens sont tolérés par la signature `MIXTE` et convertis en entier,
comme pour `abs`.

Les `|` des formats internes (`rev_enc`, traces `A|slot|ancien`, RIR,
sérialiseurs) ne sont **pas** des jetons : ils vivent dans des littéraux de
chaîne ou des commentaires, déjà consommés par le lexeur avant la règle
`absbar`. Aucun fichier `.rose` du dépôt n'a de `|` hors chaîne/commentaire
(contrôle : 0 occurrence après suppression des littéraux et des
commentaires). Aucune ambiguïté de grammaire n'a donc été introduite.

## Tests

`briques/tests_abs.rose` : 30 cas (entiers, rationnels, flottants,
imbrication, variables, fonction, grand entier, compatibilité `abs`,
typage) avec un score final `VALEUR_ABSOLUE 30/30`.

```bash
moteur_complet.elf verif briques/tests_abs.rose
moteur_complet.elf briques/tests_abs.rose | tail -1
```

Le refus sur chaîne et sur complexe se teste par `rose verif` sur un
fichier d'une ligne (le programme fautif ne peut évidemment pas être
inclus dans la batterie, qui serait refusée en entier) :

```bash
ROSE=/tmp/opencode/v33abs_out/moteur_new.elf bash briques/tests_abs_refus.sh
# OK chaine : Rose : erreur — [Ligne 1, Colonne 0] abs: un nombre est attendu, reçu chaine
# OK complexe : Rose : erreur — [Ligne 1, Colonne 0] abs: un nombre est attendu, reçu complexe
```

## Preuves avant / après

**AVANT** (binaire Rust préconstruit `/home/clausake/Stefan/ROSE/rose/rose`,
constat re-mesuré le 29/11 et confirmé par le coordinateur) :

```
$ printf '>> | -5 |\n' > /tmp/opencode/abs.rose
$ rose verif /tmp/opencode/abs.rose
Rose : erreur — [Ligne 1, Colonne 4] Caractère inattendu '|'
$ echo $?
1
```

**APRÈS — preuve front-end (avant même le build C0)** : le lecteur source
modifié, exécuté par l'interpréteur Rose existant sur des sources injectées
sans fichier disque, produit bien l'appel `abs` :

```
>> | -5 |        -> OK|rir … 0000 afficher (app abs (n --5))
>> | 3 - 7 |     -> OK|rir … 0000 afficher (app abs (n -4))
>> | -3/7 |      -> OK|rir … 0000 afficher (app abs (f -3/7))
>> | | -5 | - 8 | -> OK|rir … 0000 afficher (app abs (bin - (app abs (n --5)) (n 8)))
>> | "abc" |     -> ERR|Rose : erreur — [Ligne 1, Colonne 0] abs: un nombre est attendu, reçu chaine
>> | 3 + 4i |    -> ERR|Rose : erreur — [Ligne 1, Colonne 0] abs: un nombre est attendu, reçu complexe
>> abs(-5)       -> OK|rir … 0000 afficher (app abs (n --5))   (identique)
```

`compilateur/verifieur.rose` (vérificateur autonome) rend « vérifié » sur
`>> | -5 |` et le même refus sur chaîne.

**APRÈS — moteur self-host** (sorties réelles, 29/11/2026) :

```
$ MOTEUR=/tmp/opencode/v33abs_out/moteur_new.elf   # ELF self-host C0 (C0_new.elf)
$ file $MOTEUR
ELF 64-bit LSB executable, ARM aarch64, statically linked
$ md5sum $MOTEUR
ab9d41ac3c174f75634304d2bb619f5b  (3 704 204 octets)

$ $MOTEUR verif preuve.rose        # # commentaire unique + >> | -5 |
vérifié                            # rc=0
$ $MOTEUR preuve.rose
5                                  # rc=0

$ $MOTEUR verif briques/tests_abs.rose
vérifié
$ $MOTEUR briques/tests_abs.rose | tail -1
VALEUR_ABSOLUE 30/30

$ $MOTEUR verif refus_chaine.rose
Rose : erreur — [Ligne 1, Colonne 0] abs: un nombre est attendu, reçu chaine
$ $MOTEUR verif refus_complexe.rose
Rose : erreur — [Ligne 1, Colonne 0] abs: un nombre est attendu, reçu complexe
```

⚠ **Piège de mesure** : le moteur self-host a un cache RIR **persistant**,
clé par hachage du texte source (`/tmp/opencode/rircache_v2front2_*.rir`).
Un fichier `>> | -5 |` déjà exécuté avec l'ancien moteur (où `|` était
ignoré) rendait encore `-5` après la correction : c'était le CACHE, pas le
moteur. Toute preuve doit utiliser un texte source neuf (ajouter une ligne
de commentaire unique). Avec un texte neuf, `| -5 |` → `5`. De même,
l'affichage direct d'un flottant (`>> abs(-2.5)` → `0`) est une limitation
préexistante du moteur self-host ; les tests comparent les flottants par
`==` et obtiennent `vrai`.

### Validations croisées

| Contrôle | Résultat mesuré |
|---|---|
| RIR `|x|` vs `abs(x)` | octet-identique : `0000 afficher (app abs (n --5))`, `cmp rc=0` |
| Point fixe `emetteur.rose` (voie `rir`) | `b3ed9262dd54776a6dbd07bc12368d0e` (ELF C0) |
| Point fixe `emetteur.rose` (self-compilation) | `b3ed9262dd54776a6dbd07bc12368d0e` (oracle Rust, source non modifié) |
| Parité corpus 141 | `tests=141 CONFORMES=139 DIVERGENTS=0 BLOQUES=2`, `ERREURS self-host sur programme accepté par Rust = 0` |
| PE structurel | `PE32+ executable (console) Aarch64, 3 sections`, 3 584 o, `MZ`, `PE\0\0`, machine `0xaa64`, magic `0x20b` |

Deux réserves honnêtes, mesurées et préexistantes (ELF ancien **et** nouveau) :
la self-compilation `moteur_elf emetteur.rose emetteur.rose` segfault sous
C0 (l'oracle Rust rend le bon md5) ; aucun Windows n'est disponible ici,
donc le PE n'est validé que structurellement, jamais exécuté.

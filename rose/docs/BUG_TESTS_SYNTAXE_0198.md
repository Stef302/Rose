# Bug tests_syntaxe.rose — corruption d'état entre programmes (Rose 0.1.98)

**Constat daté : 15/12/2026.** Le fichier `thorn/tests_syntaxe.rose` ne peut
pas s'exécuter complet à cause d'une corruption d'état entre les programmes
de test.

## Symptôme

Le fichier `tests_syntaxe.rose` contient 8 programmes de test (P1-P8). Chacun
fonctionne **individuellement**, mais quand P1 est exécuté avant P2 dans le
même fichier, **P2 bloque** (boucle infinie ou temps infini).

### Reproductible

```rose
importer "src/analyse.rose"
>> "P1 debut"
$src1 = "théorème t : X\npreuve\n  par reflexivite\nfin\n"
$decls1 = analyser_fichier($src1)
>> "P1 fin"
>> "P2 debut"
$src2 = "théorème identite : pour_tout X : Type(0), pour_tout x : X, x = x\npreuve\n  soit X : Type(0)\n  montrer pour_tout _ : X, X\n  introduction\n  soit x : X\n  par reflexivite\nfin\n"
>> "avant analyser_fichier P2"
$decls2 = analyser_fichier($src2)
>> "P2 fin"
```

Sortie mesurée :
```
P1 debut
P1 fin
P2 debut
avant analyser_fichier P2
[bloque ici — P2 ne termine jamais]
```

**Mais** P2 seul (sans P1 avant) fonctionne :
```
P2 seul (sans P1)
avant analyser_fichier P2
P2 fin
```

## Cause racine

**Bug de listes partagées (Rose 0.1.98)** : toutes les listes vides `[""]`
partagent le même stockage sous-jacent (voir
`rose/docs/BUG_LISTES_PARTAGEES_0198.md`). P1 utilise des listes, et comme
elles partagent leur stockage, P2 hérite d'un état corrompu de P1.

Ce n'est **pas** un bug de Thorn, c'est un bug **moteur** de Rose 0.1.98.

## Impact

La CI Thorn ne peut pas passer tant que ce bug moteur n'est pas corrigé.
Les corrections Thorn (alpha-équivalence en chaînes, newline final,
contexte-liste) ont aidé pour `tests_noyau.rose`, mais `tests_syntaxe.rose`
reste bloqué par la corruption d'état entre programmes.

## Ce qui reste à faire

Corriger le bug de listes partagées dans le **moteur** (Rose 0.1.98), pas dans
Thorn. Voir `rose/docs/BUG_LISTES_PARTAGEES_0198.md` pour les options de
correction.

## Statut

**BLOQUANT pour la CI Thorn.** Le fichier `tests_syntaxe.rose` ne peut pas
s'exécuter complet à cause de la corruption d'état entre programmes (bug
moteur).

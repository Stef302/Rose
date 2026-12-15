# Bug de sémantique des listes partagées — Rose 0.1.98

**Constat daté : 15/12/2026.** Mesuré sur le moteur publié
`/tmp/rose-aarch64-test` (ELF aarch64 de la release `v0.1.98-fix6`,
3 944 589 octets) et comparé à l'oracle de référence 0.1.93
(`/home/clausake/Stefan/ROSE/bin/rose-0.1.93-cache.elf`).

## Symptôme

En Rose 0.1.98, **toutes les listes vides `[""]` partagent le même
stockage sous-jacent**, même lorsqu'elles sont créées séparément dans la
même fonction. Ajouter un élément à l'une ajoute le même élément à toutes.

### Reproductible (moteur 0.1.98)

```rose
fn teste() {
  $a = [""]
  $b = [""]
  >> "init: a.len=" + chaine(longueur($a)) + " b.len=" + chaine(longueur($b))
  joindre($a, "x")
  >> "apres: a.len=" + chaine(longueur($a)) + " b.len=" + chaine(longueur($b))
}
teste()
```

Sortie mesurée :
```
init: a.len=1 b.len=1
apres: a.len=2 b.len=2      ← b a aussi grandi !
```

### Oracle 0.1.93 (comportement attendu, indépendant)

Le même test sur l'oracle 0.1.93 rend :
```
init: a.len=1 b.len=1
apres: a.len=2 b.len=1      ← indépendant, correct
```

## Cause racine

Le moteur 0.1.98 a une sémantique **volontaire** de « liste globale
partagée » pour `joindre`, documentée dans `compilateur/moteur_complet.rose` :

- Ligne 5539-5540 : « Liste globale (et non chaîne) : sous le backend G5 une
  affectation dans une fonction est LOCALE, alors que `joindre` mute bien la
  liste globale. »
- Ligne 9879 : « DÉTACHEMENT DU CADRE (perf) : joindre() mute la liste
  PARTAGÉE ; chaque … »

Cette sémantique est utile pour le tracing et le cache de résultat
(`$mc_trace_buf`, `$mc_io_reads`, `$mc_io_writes`), mais **casse tout code
qui suppose des listes indépendantes** — comme le noyau de vérification Thorn.

## Impact sur Thorn

Le noyau Thorn (`thorn/src/noyau.rose`) implémente l'alpha-équivalence
(`noy_alpha`, ligne 1087) en empilant les lieurs dans des environnements
`ea`/`eb` (listes de chaînes). Pour chaque `lam`/`pi`, il fait :

```rose
$nx_nea = noy_copie_ch(ea)
joindre($nx_nea, noy_nom(a))
```

en supposant que `noy_copie_ch` produit une copie **indépendante**. Mais
comme toutes les listes `[""]` partagent en 0.1.98, la copie n'est pas
indépendante : le `joindre` sur la copie affecte l'original et les autres
listes, ce qui corrompt les environnements entre les branches de la
récursion.

**Résultat** : `convertible(noy_lam("x", …), noy_lam("y", …))` rend `faux`
au lieu de `vrai` (les lieurs `x` et `y` devraient être alpha-équivalents).

Ce test (`tests_noyau.rose:93` « alpha : x == y ») **n'a jamais été vert en
CI** : l'historique montre `a902185` (« 165 tests noyau ») → cancelled,
`7557d05` (« tous tests verts ») → cancelled. Le run Thorn `49486728767`
(commit `8a36fa9`) échoue de manière identique. Ce n'est donc **pas une
régression** introduite par les correctifs récents — c'est un bug
préexistant d'interaction Thorn / sémantique des listes 0.1.98.

## Options de correction

1. **Corriger le moteur** pour que les listes locales `[""]` soient
   indépendantes (comme en 0.1.93), tout en gardant la sémantique « liste
   globale partagée » pour le tracing/cache. Risqué : la sémantique actuelle
   est délibérée et utilisée par le cache ; il faudrait distinguer les listes
   de tracing (globales, partagées) des listes utilisateur (locales,
   indépendantes).

2. **Restructurer Thorn** pour ne pas dépendre de listes indépendantes :
   par exemple, passer les environnements d'alpha-équivalence comme chaînes
   encodées plutôt que comme listes, ou restructurer la récursion pour éviter
   la copie. Complexe mais contained dans Thorn.

3. **Contournement minimal dans Thorn** : si le partage ne se produit que sur
   les listes créées avec le sentinel `[""]`, utiliser une autre
   représentation pour les environnements (par exemple une chaîne avec un
   séparateur, ou une table). À vérifier si le partage est spécifique à
   `[""]` ou affecte toutes les listes.

## Statut

**BLOQUANT pour la CI Thorn** (le test alpha échoue, le job meurt en exit 143
avant le bilan). Non bloquant pour le reste du projet (CI verte, moteur
fonctionnel pour les programmes non-Thorn).

**Priorité** : moyenne. La CI Thorn est rouge depuis avant les correctifs
récents ; ce bug ne régresse rien de nouveau, mais il empêche Thorn d'avoir
une CI verte.

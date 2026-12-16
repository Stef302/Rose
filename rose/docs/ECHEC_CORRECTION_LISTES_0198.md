# Échec de la correction des listes partagées (commit 6dea249)

**Constat daté : 16/12/2026.** La correction du bug de listes partagées
(commit `6dea249`) a été testée après rebuild du moteur. Elle **fixe** les
listes indépendantes, mais introduit des **régressions multiples** qui cassent
l'analyse Thorn.

## Ce qui a été corrigé

La correction (commit `6dea249`) a :
- Ajouté `lst_id()` pour extraire l'identifiant unique d'une liste.
- Modifié le code de propagation pour utiliser les identifiants au lieu du
  contenu.

**Résultat** : les listes créées séparément sont maintenant indépendantes
(`a.len=2`, `b.len=1` après `joindre($a, "x")`), comme en 0.1.93.

## Ce qui a été cassé (régressions)

Après rebuild du moteur avec la correction, les tests suivants **échouent** :

### 1. `analyser_fichier` bloque

`analyser_fichier` (qui analyse un programme Thorn complet) **bloque** avec le
moteur corrigé, alors qu'il fonctionne avec le moteur publié (fix6).

```rose
$src = "théorème t : X\npreuve\n  par reflexivite\nfin\n"
$decls = analyser_fichier(src)  # ← bloque avec le moteur corrigé
```

### 2. `syl_tactiques` bloque

`syl_tactiques` (qui analyse les tactiques d'une preuve) **bloque** avec le
moteur corrigé sur un programme simple :

```rose
$src = "par reflexivite\n"
$T = lexer_table(src)
$S = syl_etat($T["j"], entier(chaine($T["n"])))
$tab = syl_tactiques(S, faux)  # ← bloque avec le moteur corrigé
```

### 3. `syl_courant` rend une chaîne vide

`syl_courant` rend une chaîne **vide** avec le moteur corrigé, même quand
`S["p"] < S["n"]` (il y a des jetons). Cela fait que la boucle `tant_que` de
`syl_tactiques` ne se termine pas.

### 4. `lexer_table` rend `T["j"]` vide

`lexer_table` (qui lexe un programme Thorn) rend une table où `T["j"]` est
**vide**, alors que `T["n"] = 2` (il y a 2 jetons). Cela semble être un
comportement existant (le moteur publié aussi a `T["j"]` vide), mais
`syl_etat` ne parvient pas à le gérer avec le moteur corrigé.

### 5. `syl_etat` échoue avec des jetons non-vides

`syl_etat` échoue (erreur E104) quand on lui passe une liste de jetons
non-vide avec le moteur corrigé.

## Cause probable

La correction parcourt **toute la mémoire** (`mem_sp($m)`) à chaque mutation de
liste pour trouver les alias avec le même identifiant. Cela est :
1. **Très lent** (parcours de toute la mémoire à chaque mutation).
2. **Bugué** : la condition `lst_id($m[$z]) == $old_id` pourrait matcher des
   listes qui ne sont pas des alias, ou le parcours pourrait corrompre l'état.

## Verdict

**La correction n'est pas viable en l'état.** Elle fixe les listes
indépendantes, mais casse l'analyse Thorn (régressions multiples).

## Recommandation

**Revertir le commit `6dea249`** et revenir à la situation précédente (bug de
listes partagées, mais analyse Thorn fonctionnelle).

Le bug de listes partagées doit être corrigé avec une **approche différente** :
- Soit corriger le moteur sans parcourir toute la mémoire à chaque mutation.
- Soit contourné le bug dans Thorn (comme fait pour l'alpha-équivalence, commit
  `7bba34c`).
- Soit attendre une version future de Rose qui corrige la sémantique des listes.

## Statut

**BLOQUANT** : la correction du bug de listes partagées casse l'analyse Thorn.
Le commit `6dea249` doit être reverté.

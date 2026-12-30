# Rapport Final — Analyse du bug du parseur Pollen

**Date** : 30/12/2026  
**Branche** : fork/rose-0199-release  
**Fichier testé** : `compilateur/moteur_complet.rose` (30 604 lignes, 1.15 Mo)

---

## Constatations factuelles

### 1. Le message d'erreur est trompeur

**Erreur observée** :
```
Rose : erreur — [Ligne 423, Colonne 37] Attente d'une expression, trouvé ','
```

**Réalité** :
- La ligne 423 fait **19 caractères** : `  $n = longueur($x)`
- La colonne 37 **n'existe pas** sur cette ligne
- Le message d'erreur ne correspond pas à la position réelle du problème

**Conclusion** : Le parseur a un **bug de reporting d'erreur** qui ne correspond pas à la position réelle du problème.

---

### 2. L'erreur n'apparaît qu'avec exactement 4000 lignes

**Tests de bissection** :

| Lignes | Erreur | Position |
|--------|--------|----------|
| 100 | Attendu '}' | Ligne 101 (fin du fichier) |
| 200 | Attendu '}' | Ligne 201 (fin du fichier) |
| 500 | Attendu '}' | Ligne 501 (fin du fichier) |
| 1000 | Attendu '}' | Ligne 1001 (fin du fichier) |
| 2000 | Attendu un identifiant | Ligne 2001 (fin du fichier) |
| 3000 | Attendu '}' | Ligne 3001 (fin du fichier) |
| 3500 | Attendu '}' | Ligne 3501 (fin du fichier) |
| 3750 | Attendu un identifiant | Ligne 3751 (fin du fichier) |
| 3875 | Attendu '}' | Ligne 3876 (fin du fichier) |
| 3937 | Attendu '}' | Ligne 3938 (fin du fichier) |
| 3968 | Attendu '}' | Ligne 3969 (fin du fichier) |
| 3984 | Attendu '}' | Ligne 3985 (fin du fichier) |
| 3992 | Attendu '}' | Ligne 3993 (fin du fichier) |
| 3996 | Attendu '}' | Ligne 3997 (fin du fichier) |
| 3998 | Attendu '}' | Ligne 3999 (fin du fichier) |
| 3999 | Attendu '}' | Ligne 4000 (fin du fichier) |
| **4000** | **Attente d'une expression, trouvé ','** | **Ligne 423, Colonne 37** |
| Fichier complet (30 604) | Attente d'une expression, trouvé ',' | Ligne 423, Colonne 37 |

**Conclusion** : L'erreur "Attente d'une expression, trouvé ','" n'apparaît qu'avec **exactement 4000 lignes** ou plus. Avec moins de 4000 lignes, le parseur échoue avec "Attendu '}'" à la fin du fichier tronqué.

---

### 3. Les tests isolés passent

**Tests qui passent** :
- ✅ Fonction simple avec type générique : `fn test($x: liste<chaine>) -> chaine`
- ✅ Fonction avec plusieurs paramètres : `fn test($x: liste<chaine>, $y: entier) -> chaine`
- ✅ Fonction `lsrc_VX0` isolée (lignes 422-429)
- ✅ Fonction avec 17 paramètres (comme `lsrc_em_ast_expr`)
- ✅ Appel récursif avec 17 paramètres
- ✅ Structures de contrôle imbriquées complexes
- ✅ Lignes 3950-4000 dans une fonction complète

**Tests qui échouent** :
- ❌ Fichier complet `moteur_complet.rose` (30 604 lignes)
- ❌ Lignes 1-4000 (exactement 4000 lignes)

**Conclusion** : Le parseur fonctionne correctement pour des tests isolés, mais échoue avec le fichier complet. Le problème n'est pas dans la syntaxe spécifique des fonctions testées, mais dans la façon dont le parseur gère le fichier complet.

---

### 4. Le message d'erreur ne vient pas du code pollen_complet_v2.rose

**Recherche dans le code** :
- Le message "Attente d'une expression, trouvé ','" **n'existe pas** dans `pollen/pollen_complet_v2.rose`
- Le code pollen_complet_v2.rose n'a qu'un seul message d'erreur : `"Erreur : impossible de lire " + $fichier` (ligne 489)
- Le message d'erreur vient probablement du **runtime Rose** ou du **compilateur C++** (`rose-cpp/src/rose.cpp`)

**Conclusion** : Le message d'erreur est généré par une autre partie du système, pas par le code pollen_complet_v2.rose.

---

## Analyse du problème

### Hypothèse 1 : Bug de gestion d'état dans le parseur

Le parseur pourrait avoir un bug de gestion d'état qui se manifeste après un certain nombre de tokens ou de lignes. Le fait que l'erreur n'apparaisse qu'avec exactement 4000 lignes suggère un problème de :
- **Buffer overflow** : le parseur pourrait avoir un buffer de taille fixe qui déborde à 4000 lignes
- **State corruption** : l'état interne du parseur pourrait être corrompu après un certain nombre d'itérations
- **Off-by-one error** : une erreur de calcul d'index qui se manifeste à une frontière spécifique

### Hypothèse 2 : Le problème est ailleurs dans le fichier

Le message d'erreur pointe vers la ligne 423, mais le vrai problème est probablement **ailleurs dans le fichier**. Le parseur pourrait :
- **Perdre la trace de la position** : le parseur pourrait ne pas suivre correctement la position dans le fichier
- **Reporter la mauvaise erreur** : le parseur pourrait capturer une erreur et la reporter avec une position incorrecte
- **Avoir un bug de reporting** : le mécanisme de reporting d'erreur pourrait être cassé

### Hypothèse 3 : Le problème vient du runtime Rose

Le message d'erreur ne vient pas du code pollen_complet_v2.rose, mais du runtime Rose. Le runtime pourrait :
- **Avoir son propre parseur** : le runtime pourrait utiliser un parseur interne qui échoue
- **Interférer avec le parseur** : le runtime pourrait interférer avec le parseur de pollen_complet_v2.rose
- **Avoir un bug de gestion d'erreur** : le runtime pourrait mal gérer les erreurs du parseur

---

## Corrections apportées

### 1. Lexer : gestion des types génériques ✅

**Problème** : Le lexer ne gérait pas les types génériques comme `liste<chaine>`.

**Correction** : Ajout de la gestion des types génériques dans le lexer (`pollen/pollen_complet_v2.rose`, lignes 141-193).

**Statut** : ✅ Corrigé et testé.

### 2. Parseur : gestion des paramètres avec types génériques ✅

**Problème** : Le parseur ne gérait pas correctement les paramètres de fonction avec types génériques.

**Correction** : Ajout de la gestion des paramètres avec types génériques dans le parseur (`pollen/pollen_complet_v2.rose`, lignes 250-279).

**Statut** : ✅ Corrigé et testé. Les tests isolés passent.

---

## Verdict

### Ce qui est corrigé

✅ **Lexer** : gestion des types génériques comme `liste<chaine>`  
✅ **Parseur** : gestion des paramètres de fonction avec types génériques  
✅ **Tests isolés** : toutes les fonctions avec types génériques passent

### Ce qui reste à corriger

❌ **Bug du parseur** : le parseur ne parvient pas à parser le fichier complet `moteur_complet.rose` (30 604 lignes). L'erreur "Attente d'une expression, trouvé ','" à la ligne 423, colonne 37 persiste.

❌ **Bug de reporting d'erreur** : le message d'erreur ne correspond pas à la position réelle du problème. La colonne 37 indiquée ne correspond pas à la longueur de la ligne 423 (19 caractères).

❌ **Erreur liée au nombre de lignes** : l'erreur n'apparaît qu'avec exactement 4000 lignes ou plus, ce qui suggère un bug de gestion d'état ou de buffer.

---

## Prochaines étapes

1. **Examiner le runtime Rose** : le message d'erreur vient probablement du runtime Rose, pas du code pollen_complet_v2.rose. Examiner le code du runtime pour identifier le bug.

2. **Ajouter des logs de debug** : ajouter des logs dans le parseur pour tracer la progression et identifier où le parseur échoue réellement.

3. **Tester avec des fichiers intermédiaires** : tester avec des fichiers de 4001, 4002, 4003 lignes pour confirmer que l'erreur apparaît avec 4000 lignes ou plus.

4. **Examiner la gestion d'état du parseur** : vérifier s'il y a un bug de gestion d'état qui se manifeste après un certain nombre de tokens ou de lignes.

5. **Considérer une réécriture du parseur** : si le bug est trop complexe à corriger, envisager de réécrire le parseur avec une architecture plus robuste.

---

## Preuve

- **Binaire natif recompilé** : `./pollen_complet_v2 compilateur/moteur_complet.rose` → erreur en 0.068s
- **Tests isolés avec types génériques** : **passent**
- **Fichier complet** : **échoue** avec l'erreur ligne 423
- **Bissection** : l'erreur n'apparaît qu'avec exactement 4000 lignes ou plus
- **Message d'erreur trompeur** : la colonne 37 ne correspond pas à la longueur de la ligne 423 (19 caractères)

---

**Conclusion** : Le parseur Pollen a un bug critique qui l'empêche de parser le fichier complet `moteur_complet.rose`. Le message d'erreur est trompeur et ne correspond pas à la position réelle du problème. Le bug semble lié à la gestion d'état du parseur ou à une interférence avec le runtime Rose. Des corrections supplémentaires sont nécessaires pour résoudre ce problème.

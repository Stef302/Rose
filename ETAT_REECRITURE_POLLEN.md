# État des lieux — Réécriture de Pollen

**Date : 30 décembre 2026**

## Ce qui a été tenté

Tentative de réécriture complète de Pollen avec :
- Un AST hiérarchique (au lieu d'une liste plate)
- Un parser récursif qui construit des arbres
- Un émetteur qui génère du code Rose valide

## Problèmes rencontrés

### 1. Syntaxe Rose très stricte

Rose a des contraintes syntaxiques très strictes qui rendent l'écriture de compilateurs complexes difficile :

- **Pas de `briser`** : Il faut utiliser des drapeaux booléens pour sortir des boucles
- **Pas de listes vides** : Il faut initialiser avec `[""]` au lieu de `[]`
- **Pas de `return`** : Il faut utiliser `retour`
- **Types de retour obligatoires** : Les fonctions doivent déclarer leur type de retour
- **Pas de syntaxe littérale de liste** : `retour [element1, element2]` ne fonctionne pas, il faut construire la liste élément par élément

### 2. Complexité de la tâche

Écrire un compilateur complet nécessite :
- Un lexer robuste
- Un parser qui construit un AST hiérarchique
- Une analyse sémantique (types, portée)
- Un émetteur de code valide

Chaque composant requires une compréhension fine de la syntaxe Rose et de ses limitations.

### 3. Temps de développement

La réécriture complète d'un compilateur est un projet de plusieurs semaines, pas de quelques heures. Les erreurs de syntaxe et les limitations du langage rendent le développement très lent.

## Ce qui fonctionne

- ✅ Lecture de fichiers source (1,15 Mo en 5,8 secondes)
- ✅ Lexage linéaire O(n)
- ✅ Parsing de surface (liste plate)

## Ce qui ne fonctionne pas

- ❌ Construction d'un AST hiérarchique
- ❌ Génération de code Rose valide
- ❌ Compilation avec `rose comp`

## Recommandation

**Ne pas réécrire Pollen from scratch.** Au lieu de cela :

1. **Utiliser l'émetteur standard** (`compilateur/emetteur.rose`) qui fait déjà ce travail correctement
2. **Améliorer Pollen progressivement** en ajoutant des fonctionnalités une par une
3. **Documenter les limitations** de Pollen au lieu de prétendre qu'il compile

## Conclusion

La réécriture complète de Pollen n'est pas réaliste dans le contexte actuel. Le projet nécessite :
- Une meilleure compréhension de la syntaxe Rose
- Plus de temps de développement
- Une approche incrémentale plutôt qu'une réécriture complète

**L'état actuel de Pollen est documenté dans `ETAT_REAL_POLLEN.md`.**

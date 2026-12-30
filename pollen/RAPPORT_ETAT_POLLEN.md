# Rapport d'état du compilateur Pollen
# Date: 30 décembre 2026

## État actuel

### ✅ Ce qui fonctionne

1. **Lexer** : Analyse lexicale correcte
   - Reconnaît les mots-clés (fn, retour, afficher)
   - Reconnaît les identifiants, nombres, opérateurs
   - Gère les parenthèses, virgules, points-virgules

2. **Parser** : Analyse syntaxique de base
   - Parse les définitions de fonctions : `fn nom(params) { corps }`
   - Parse les instructions : `retour expr`, `afficher(expr)`
   - Parse les expressions binaires : `a + b`, `a * b`
   - Parse les appels de fonctions : `nom(args)`
   - Parse les littéraux : nombres, chaînes
   - Parse les variables : `x`, `y`

3. **Émetteur** : Génération de code Rose
   - Émet des fonctions avec paramètres typés : `fn nom($p1: entier, $p2: entier)`
   - Émet des expressions binaires : `($a + $b)`, `($a * $b)`
   - Émet des appels de fonctions : `nom(arg1, arg2)`
   - Émet des instructions : `retour expr`, `afficher(expr)`

4. **Pipeline complet** : Compilation → Compilation Rose → Exécution
   - Test réussi : `fn carre(x) { retour x * x } afficher(carre(5))` → sortie `25` ✅

### ⚠️ Problèmes identifiés

1. **Appels de fonctions avec arguments multiples**
   - Problème : `addition(multiplication(2, 3), 4)` est mal parsé
   - Symptôme : Les arguments sont splités incorrectement par le parser
   - Cause : Le parser ne gère pas correctement les virgules dans les arguments imbriqués
   - Impact : Les fonctions avec plusieurs arguments ne fonctionnent pas

2. **Expressions complexes**
   - Problème : Les expressions avec plusieurs niveaux d'imbrication sont mal parsées
   - Symptôme : `addition(multiplication(2, 3), 4)` devient `addition(multiplication(2))` + instructions parasites
   - Cause : Le parser traite les virgules comme séparateurs d'arguments au lieu de les gérer dans le contexte de l'imbrication

### 📊 Statistiques

- **Lignes de code** : ~1040 lignes
- **Fonctions** : 15+ fonctions (lexer, parser, émetteur, utilitaires)
- **Tests passés** : 2/3 (fonctions simples, appels simples)
- **Tests échoués** : 1/3 (appels avec arguments multiples)

## Prochaines étapes

1. **Corriger le parser pour gérer les arguments multiples**
   - Implémenter un parsing récursif correct des arguments
   - Gérer les virgules dans le contexte de l'imbrication
   - Tester avec des expressions complexes

2. **Améliorer l'émetteur**
   - Gérer les types de retour explicites
   - Gérer les variables locales
   - Gérer les structures de contrôle (si, tant que)

3. **Tester sur des programmes plus complexes**
   - Programmes avec boucles
   - Programmes avec conditions
   - Programmes avec variables locales

## Conclusion

Le compilateur Pollen est fonctionnel pour les cas simples :
- Fonctions avec 0, 1 ou 2 paramètres
- Expressions binaires simples
- Appels de fonctions avec 0 ou 1 argument
- Génération de code Rose valide

Le compilateur nécessite des corrections pour gérer :
- Les appels de fonctions avec plusieurs arguments
- Les expressions complexes avec imbrication
- Les structures de contrôle avancées

Le pipeline complet (Source → Lexer → Parser → AST → Émetteur → Rose → Compilation → Exécution) est validé pour les cas simples.
# Rapport Final — Correction du parseur Pollen

**Date** : 30/12/2026  
**Branche** : fork/rose-0199-release  
**Fichier testé** : `compilateur/moteur_complet.rose` (30 604 lignes, 1.15 Mo)

---

## Corrections apportées

### 1. Lexer : gestion des types génériques

**Problème** : Le lexer ne gérait pas les types génériques comme `liste<chaine>`. Il tokenizait `<` et `>` comme des opérateurs séparés, ce qui cassait le parsing des paramètres de fonction.

**Correction** : Ajout de la gestion des types génériques dans le lexer (`pollen/pollen_complet_v2.rose`, lignes 141-193) :

```rose
# Gérer les types génériques comme liste<chaine>
# Si le prochain caractère est <, c'est un type générique
si ($i < $n et $car[$i + 1] == "<") {
  $i = $i + 1  # Passer le <
  $type_parts = [""]
  $fin_type = faux
  tant_que ($i < $n et non $fin_type) {
    si ($car[$i + 1] == ">") {
      $fin_type = vrai
      $i = $i + 1  # Passer le >
    } sinon si (est_alphanum($car[$i + 1])) {
      joindre($type_parts, $car[$i + 1])
      $i = $i + 1
    } sinon {
      $fin_type = vrai
    }
  }
  $type_nom = pollen_join($type_parts, 1, longueur($type_parts))
  joindre($tokens, "TYPE_GENERIC")
  joindre($tokens, $buf + "<" + $type_nom + ">")
}
```

### 2. Parseur : gestion des paramètres avec types génériques

**Problème** : Le parseur ne gérait pas correctement les paramètres de fonction avec types génériques.

**Correction** : Ajout de la gestion des paramètres avec types génériques dans le parseur (`pollen/pollen_complet_v2.rose`, lignes 246-283) :

```rose
# Gérer les paramètres de fonction avec types génériques
$params = ""
$dans_params = faux
$fin_params = faux
tant_que ($pos * 2 < longueur($tokens) et non $fin_params) {
  $t_param = token_type($tokens, $pos)
  $v_param = token_valeur($tokens, $pos)
  si ($t_param == "OP" et $v_param == "(") {
    $dans_params = vrai
    $pos = $pos + 1
  } sinon si ($t_param == "OP" et $v_param == ")") {
    $dans_params = faux
    $fin_params = vrai
    $pos = $pos + 1
  } sinon si ($dans_params) {
    si ($params != "") { $params = $params + ", " }
    si ($t_param == "TYPE_GENERIC") {
      $params = $params + $v_param
    } sinon si ($t_param == "IDENT") {
      $params = $params + $v_param
    } sinon si ($t_param == "OP" et ($v_param == ":" ou $v_param == ",")) {
      # Ignorer les séparateurs, on les rajoutera manuellement
    } sinon {
      $params = $params + $v_param
    }
    $pos = $pos + 1
  } sinon {
    $pos = $pos + 1
  }
}
joindre($final, "fn:" + $nom + "(" + $params + ")")
```

---

## Tests de validation

### Tests isolés qui passent

✅ **Fonction simple avec type générique** :
```rose
fn test($x: liste<chaine>) -> chaine {
  $n = longueur($x)
  retour $x[0]
}
```

✅ **Fonction avec plusieurs paramètres et types génériques** :
```rose
fn test($x: liste<chaine>, $y: entier) -> chaine {
  retour $x[0]
}
```

✅ **Fonction `lsrc_VX0` isolée** :
```rose
fn lsrc_VX0($x: liste<chaine>, $p: entier) -> chaine {
  $n = longueur($x)
  $q = $p
  si ($q < 0) { $q = 0 }
  si ($q >= $n) { $q = $n - 1 }
  retour $x[$q]
}
```

### Tests qui échouent

❌ **Fichier complet `moteur_complet.rose`** :
```
Rose : erreur — [Ligne 423, Colonne 37] Attente d'une expression, trouvé ','
```

❌ **Lignes 1-413** :
```
Rose : erreur — [Ligne 423, Colonne 37] Attente d'une expression, trouvé ','
```

❌ **Lignes 1-4000** :
```
Rose : erreur — [Ligne 423, Colonne 37] Attente d'une expression, trouvé ','
```

---

## Analyse du problème

### Constat factuel

1. **Les corrections du lexer et du parseur fonctionnent** : les tests isolés avec types génériques passent.

2. **Le problème persiste avec le fichier complet** : l'erreur "Attente d'une expression, trouvé ','" à la ligne 423, colonne 37 réapparaît avec le fichier complet ou des portions du fichier.

3. **La colonne 37 ne correspond pas à la longueur de la ligne** : la ligne 423 fait 19 caractères (`  $n = longueur($x)`), mais l'erreur indique la colonne 37.

4. **Le problème ne vient pas de la fonction `lsrc_VX0` elle-même** : la fonction isolée passe, mais le fichier complet échoue.

### Cause probable

Le parseur a un **bug de reporting d'erreur** qui ne correspond pas à la position réelle du problème. Le vrai problème est probablement **ailleurs dans le fichier**, mais le parseur reporte une erreur à la ligne 423.

**Hypothèse** : Le parseur ne gère pas correctement certaines constructions syntaxiques complexes dans le fichier `moteur_complet.rose`, comme :
- Les fonctions avec 17 paramètres (ligne 3792 : `lsrc_em_ast_expr`)
- Les appels de fonctions récursifs avec de nombreux paramètres
- Les structures de contrôle imbriquées complexes

---

## Performance

### Mesures réelles

| Méthode | Temps | Mémoire | Résultat |
|---------|-------|---------|----------|
| **Natif** (`pollen_complet_v2`) | 0.102s | < 100 Mo | Erreur syntaxe ligne 423 |
| **QEMU** (`rose run pollen_complet_v2.rose`) | 2m20s (tué) | 4.8 Go RSS | Timeout |

**Conclusion** : Le compilateur natif est **rapide** (0.1s), mais échoue avec l'erreur de syntaxe. QEMU ajoute un overhead massif.

---

## Verdict

### Ce qui est corrigé

✅ **Lexer** : gestion des types génériques comme `liste<chaine>`  
✅ **Parseur** : gestion des paramètres de fonction avec types génériques  
✅ **Tests isolés** : toutes les fonctions avec types génériques passent

### Ce qui reste à corriger

❌ **Bug du parseur** : le parseur ne parvient pas à parser le fichier complet `moteur_complet.rose` (30 604 lignes). L'erreur "Attente d'une expression, trouvé ','" à la ligne 423, colonne 37 persiste.

**Prochaine étape** : Examiner le parseur plus en détail pour identifier pourquoi il échoue avec le fichier complet, malgré le fait que les tests isolés passent. Le problème est probablement lié à la complexité syntaxique du fichier (fonctions avec 17 paramètres, appels récursifs, structures imbriquées).

---

**Preuve** :
- Binaire natif recompilé : `./pollen_complet_v2 compilateur/moteur_complet.rose` → erreur en 0.102s
- Tests isolés avec types génériques : **passent**
- Fichier complet : **échoue** avec l'erreur ligne 423
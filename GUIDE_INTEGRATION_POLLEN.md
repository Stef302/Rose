# Guide d'intégration — Pollen v4

**Objectif** : Intégrer les composants créés par les agents en un compilateur complet

---

## Composants attendus

### 1. Lexer/Parser (`pollen_lexer_parser.rose`)

**Fonctions exportées** :
- `pollen_scan($source: chaine) -> liste<chaine>` : Lexer
- `parser_prog($tokens: liste<chaine>) -> liste<chaine>` : Parser

**Format de sortie** :
- Tokens : `["KW:fn", "ID:carre", "OP:(", ...]`
- AST : `["FN:carre:vide:x:N:1:RET:BIN:*:VAR:x:VAR:x"]`

### 2. Émetteur (`pollen_emetteur.rose`)

**Fonctions exportées** :
- `emettre_prog($ast: liste<chaine>) -> chaine` : Émetteur principal
- `emettre_fn($node: chaine) -> chaine` : Émetteur de fonction
- `emettre_instr($node: chaine) -> chaine` : Émetteur d'instruction

**Format de sortie** :
- Code Rose valide avec indentation correcte

### 3. Tests (`test_pollen_complet.sh`)

**Script de test** :
- Teste le lexer
- Teste le parser
- Teste l'émetteur
- Compile avec `rose comp`
- Exécute et vérifie la sortie

---

## Intégration

### Étape 1 : Vérifier les composants

```bash
# Vérifier que les fichiers existent
ls -lh pollen/pollen_lexer_parser.rose
ls -lh pollen/pollen_emetteur.rose
ls -lh pollen/test_pollen_complet.sh
```

### Étape 2 : Tester chaque composant isolément

```bash
# Tester le lexer/parser
rose interprete pollen/pollen_lexer_parser.rose

# Tester l'émetteur
rose interprete pollen/pollen_emetteur.rose

# Tester le script complet
./pollen/test_pollen_complet.sh
```

### Étape 3 : Intégrer dans pollen_v4.rose

Le fichier `pollen_v4.rose` doit importer les composants :

```rose
# Importer le lexer/parser
importer "pollen_lexer_parser.rose"

# Importer l'émetteur
importer "pollen_emetteur.rose"
```

**Note** : Rose ne supporte pas encore les imports, donc il faut copier-coller le code ou utiliser une autre approche.

### Étape 4 : Test complet

```bash
# Compiler un programme simple
rose interprete pollen/pollen_v4.rose test_programme.rose

# Vérifier le code généré
cat test_programme.rose.compiled.rose

# Compiler avec rose comp
rose comp test_programme.rose.compiled.rose

# Exécuter
./test_programme.rose.compiled
```

---

## Problèmes potentiels

### 1. Imports non supportés

Rose ne supporte pas encore `importer`. Solution : copier-coller le code des composants dans `pollen_v4.rose`.

### 2. Formats d'AST incompatibles

Le lexer/parser et l'émetteur doivent utiliser le même format d'AST. Vérifier que les formats sont cohérents.

### 3. Erreurs de syntaxe

Les composants doivent respecter les contraintes syntaxe Rose :
- Pas de `briser`
- Pas de listes vides `[]`
- Utiliser `retour` pas `return`

---

## Validation finale

Le compilateur est validé si :

1. ✅ Il compile un programme simple sans erreur
2. ✅ Le code généré compile avec `rose comp`
3. ✅ Le binaire produit la sortie attendue
4. ✅ Le temps de compilation est linéaire O(n)

---

## Programme de test complet

```rose
fn carre(x) {
  retour x * x
}

fn abs(x) {
  si (x < 0) {
    retour -x
  }
  retour x
}

fn somme(n) {
  $i = 0
  $s = 0
  tant_que ($i < n) {
    $s = $s + $i
    $i = $i + 1
  }
  retour $s
}

afficher(carre(5))
afficher(abs(-5))
afficher(somme(10))
```

**Sortie attendue** :
```
25
5
45
```

---

## Commandes de test

```bash
# Test complet
./pollen/test_pollen_complet.sh

# Test manuel
rose interprete pollen/pollen_v4.rose test_complet.rose
rose comp test_complet.rose.compiled.rose
./test_complet.rose.compiled
```

---

## Résumé

L'intégration est réussie si le compilateur :
1. Lit un fichier source Rose
2. Génère du code Rose valide
3. Le code généré compile avec `rose comp`
4. Le binaire produit la sortie attendue

**Objectif final** : Pollen v4 compile `moteur_complet.rose` en code Rose valide.

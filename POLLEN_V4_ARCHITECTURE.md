# Pollen v4 — Architecture du Compilateur Rose

**Objectif** : Compiler du code Rose en code Rose valide (self-hosting)

---

## Architecture

```
Source Rose
    ↓
[Lexer] → Tokens
    ↓
[Parser] → AST hiérarchique
    ↓
[Émetteur] → Code Rose valide
    ↓
[rose comp] → Binaire natif
```

---

## Composants

### 1. Lexer (`pollen_lexer_parser.rose`)

**Entrée** : Source Rose (chaine)  
**Sortie** : Liste de tokens typés

**Tokens** :
- `KW:fn`, `KW:retour`, `KW:si`, `KW:sinon`, `KW:tant_que`, `KW:afficher`
- `ID:nom` (identificateurs)
- `NUM:42` (nombres)
- `STR:"texte"` (chaînes)
- `OP:+`, `OP:-`, `OP:*`, `OP:/`, `OP:==`, etc.
- `EOF` (fin de fichier)

**Contraintes** :
- Linéaire O(n)
- Gère commentaires `#`
- Gère échappement dans les chaînes

### 2. Parser (`pollen_lexer_parser.rose`)

**Entrée** : Liste de tokens  
**Sortie** : AST encodé en chaînes

**Format AST** :
```
FN:nom:type_retour:param1:param2:N:nb_corps:corps1:corps2:...
SI:condition:NS:nb_si:instr1:instr2:NN:nb_sinon:instr3:instr4
RET:expression
AFF:expression
LIT:valeur
VAR:nom
BIN:op:gauche:droite
```

**Contraintes** :
- Récursif descendant
- Gère imbrication (fonctions dans fonctions, si dans si, etc.)
- Pas de liste plate

### 3. Émetteur (`pollen_emetteur.rose`)

**Entrée** : AST encodé  
**Sortie** : Code Rose valide

**Règles** :
- Indentation 2 espaces
- Fonctions avec paramètres typés : `fn nom($x: chaine) -> chaine { ... }`
- Structures de contrôle avec accolades
- Expressions binaires avec parenthèses si nécessaire

---

## Contraintes syntaxe Rose

### Interdit
- `briser` → utiliser drapeaux booléens
- `return` → utiliser `retour`
- Listes vides `[]` → initialiser avec `[""]`
- Syntaxe littérale `[a, b]` → construire avec `joindre()`

### Obligatoire
- Types de retour : `-> chaine`, `-> entier`, `-> liste<chaine>`
- Paramètres typés : `$x: chaine`
- Variables avec `$` : `$x`, `$nom`

---

## Tests

### Test 1 : Programme simple
```rose
fn carre(x) {
  retour x * x
}
afficher(carre(5))
```
**Sortie attendue** : `25`

### Test 2 : Structure conditionnelle
```rose
fn abs(x) {
  si (x < 0) {
    retour -x
  }
  retour x
}
afficher(abs(-5))
```
**Sortie attendue** : `5`

### Test 3 : Boucle
```rose
fn somme(n) {
  $i = 0
  $s = 0
  tant_que ($i < n) {
    $s = $s + $i
    $i = $i + 1
  }
  retour $s
}
afficher(somme(10))
```
**Sortie attendue** : `45`

---

## Intégration

Le compilateur complet sera dans `pollen/pollen_v4.rose` :

```bash
rose interprete pollen/pollen_v4.rose <fichier.rose>
```

**Sortie** :
- Code Rose valide dans `<fichier.rose>.compiled.rose`
- Compilation avec `rose comp` optionnelle

---

## État d'avancement

- [ ] Lexer : en cours (agent 1)
- [ ] Parser : en cours (agent 1)
- [ ] Émetteur : en cours (agent 2)
- [ ] Tests : en cours (agent 3)
- [ ] Intégration finale : à faire

---

## Références

- `compilateur/emetteur.rose` : Émetteur standard (référence)
- `compilateur/moteur_complet.rose` : Moteur complet (30 604 lignes)
- `ETAT_REAL_POLLEN.md` : État réel de Pollen v2

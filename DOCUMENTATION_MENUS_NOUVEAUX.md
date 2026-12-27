# Documentation des nouveaux ensembles d'items et fonctions de rendu

## Vue d'ensemble

Trois nouveaux ensembles d'items ont été ajoutés au fichier `jardins/menus.rose` pour étendre les capacités des menus ASCII animés :

1. **`mn_items_repl`** : commandes de la console interactive (REPL)
2. **`mn_items_help`** : commandes d'aide détaillées avec exemples
3. **`mn_items_config`** : réglages de configuration de la console

Chaque ensemble est accompagné de :
- Une fonction de rendu dédiée (`mn_rendu_*`)
- Une fonction d'écran d'intégration (`mn_ecran_*`)

## 1. Ensemble REPL (`mn_items_repl`)

### Description
Ensemble des commandes disponibles dans la console interactive Rose (REPL).

### Contenu
- **aide** : liste des commandes (`:help` ou `:aide`)
- **methode** : choisir le mode d'exécution (`:methode [interprete|jit|aot]`)
- **plus** : afficher 30 chiffres de plus (`:more [N]`)
- **quitter** : fermer la console (`:q` ou `:quit`)

### Fonction de rendu : `mn_rendu_repl`
```rose
fn mn_rendu_repl($items: liste<chaine>, $sel: entier, $t: entier,
                 $largeur: entier, $hauteur: entier) -> liste<chaine>
```

**Paramètres :**
- `$items` : liste des items (retournée par `mn_items_repl()`)
- `$sel` : index de l'item sélectionné (1-based)
- `$t` : compteur d'images pour l'animation
- `$largeur` : largeur de l'écran en caractères
- `$hauteur` : hauteur de l'écran en lignes

**Retour :** liste de lignes ANSI (rembourrée à l'index 0, sentinelle vide)

**Caractéristiques :**
- En-tête avec marque animée et titre "CONSOLE"
- Gerbe d'étincelles en arrière-plan
- Item sélectionné affiché avec barre animée et détail de la commande
- Items non sélectionnés avec icônes colorées et descriptions tronquées
- Pied de page avec instructions de navigation

### Fonction d'écran : `mn_ecran_repl`
```rose
fn mn_ecran_repl($cles: liste<chaine>, $t: entier, $largeur: entier, $hauteur: entier) -> liste<chaine>
```

**Paramètres :**
- `$cles` : script de touches (une par ligne, ex. `"bas\nentree\n"`)
- `$t` : compteur d'images initial
- `$largeur` : largeur de l'écran
- `$hauteur` : hauteur de l'écran

**Retour :** `[transcript ANSI, choix]`
- `$transcript` : séquence ANSI complète pour l'animation
- `$choix` : clé de l'item sélectionné (ex. `"methode"`)

## 2. Ensemble Aide (`mn_items_help`)

### Description
Ensemble des commandes d'aide détaillées avec exemples concrets.

### Contenu
- **run** : exécuter un programme (`rose run prog.rose`)
- **comp** : créer un exécutable autonome (`rose comp prog.rose -o sortie`)
- **jit** : accélérer les boucles (`rose jit prog.rose`)
- **aot** : compilation native anticipée (`rose aot prog.rose -o sortie`)
- **transpile** : convertir en JS/Python/C/WASM (`rose transpile prog.rose --cible js`)
- **bc** : générer un fichier .rosebc (`rose bc prog.rose -o prog.rosebc`)
- **rvm** : exécuter un bytecode (`rose rvm prog.rosebc`)

### Fonction de rendu : `mn_rendu_help`
```rose
fn mn_rendu_help($items: liste<chaine>, $sel: entier, $t: entier,
                 $largeur: entier, $hauteur: entier) -> liste<chaine>
```

**Paramètres :** identiques à `mn_rendu_repl`

**Retour :** liste de lignes ANSI

**Caractéristiques :**
- En-tête avec titre "AIDE"
- Gerbe d'étincelles plus dense (12%)
- Item sélectionné avec exemple de commande en orange
- Items non sélectionnés avec descriptions tronquées
- Pied de page avec instructions

### Fonction d'écran : `mn_ecran_help`
```rose
fn mn_ecran_help($cles: liste<chaine>, $t: entier, $largeur: entier, $hauteur: entier) -> liste<chaine>
```

**Paramètres :** identiques à `mn_ecran_repl`

**Retour :** `[transcript ANSI, choix]`

**Différences avec `mn_ecran_repl` :**
- Boucle d'animation personnalisée (pas de `mn_jouer_menu`)
- Gestion explicite des touches pour plus de contrôle

## 3. Ensemble Configuration (`mn_items_config`)

### Description
Ensemble des réglages de configuration de la console.

### Contenu
- **couleur** : activer/désactiver les couleurs (`config couleur on|off`)
- **animation** : activer/désactiver les animations (`config animation on|off`)
- **largeur** : largeur de l'affichage (`config largeur N`)
- **hauteur** : hauteur de l'affichage (`config hauteur N`)

### Fonction de rendu : `mn_rendu_config`
```rose
fn mn_rendu_config($items: liste<chaine>, $sel: entier, $t: entier,
                   $largeur: entier, $hauteur: entier) -> liste<chaine>
```

**Paramètres :** identiques aux autres fonctions de rendu

**Retour :** liste de lignes ANSI

**Caractéristiques :**
- En-tête avec titre "CONFIGURATION"
- Gerbe d'étincelles discrète (8%)
- Item sélectionné avec commande de configuration en vert
- Items non sélectionnés avec descriptions tronquées
- Pied de page avec instructions

### Fonction d'écran : `mn_ecran_config`
```rose
fn mn_ecran_config($cles: liste<chaine>, $t: entier, $largeur: entier, $hauteur: entier) -> liste<chaine>
```

**Paramètres :** identiques aux autres fonctions d'écran

**Retour :** `[transcript ANSI, choix]`

**Différences :**
- Boucle d'animation personnalisée
- Gestion explicite des touches

## Utilisation

### Exemple d'utilisation de `mn_ecran_repl`

```rose
importer "jardins/menus.rose"

# Script de touches : descendre une fois, puis valider
$cles = mn_cles("bas\nentree\n")

# Jouer le menu REPL
$resultat = mn_ecran_repl($cles, 0, 80, 20)
$transcript = $resultat[1]
$choix = $resultat[2]

# $choix contient la clé de l'item sélectionné (ex. "methode")
# $transcript contient la séquence ANSI complète pour l'animation
```

### Exemple d'utilisation de `mn_rendu_help`

```rose
importer "jardins/menus.rose"

# Créer les items
$items = mn_items_help()

# Générer une image statique (sans animation)
$lignes = mn_rendu_help($items, 1, 0, 80, 20)

# Afficher les lignes (nécessite une fonction d'affichage)
# Note : la fonction d'affichage dépend du contexte d'exécution
```

## Intégration dans la CLI

Ces nouvelles fonctions peuvent être intégrées dans la CLI Rose pour :

1. **Menu REPL** : afficher les commandes disponibles dans la console interactive
2. **Menu d'aide** : fournir des exemples concrets pour chaque commande
3. **Menu de configuration** : permettre la configuration de la console

### Exemple d'intégration

```rose
# Dans cli_rose.rose ou repl_rose.rose
importer "jardins/menus.rose"

# Afficher le menu REPL
$cles = mn_cles("entree\n")
$resultat = mn_ecran_repl($cles, 0, 80, 24)
$choix = $resultat[2]

# Traiter le choix
si ($choix == "aide") {
  # Afficher l'aide
} sinon si ($choix == "methode") {
  # Afficher le menu de méthode
}
```

## Tests

Un fichier de test a été créé : `test_menus_nouveaux.rose`

Il vérifie :
1. La création correcte des ensembles d'items (nombre et contenu)
2. Le fonctionnement des fonctions de rendu (nombre de lignes)
3. Le fonctionnement des fonctions d'écran (transcript et choix)

**Exécution :**
```bash
./rose/target/release/rose verif test_menus_nouveaux.rose
./rose/target/release/rose test_menus_nouveaux.rose
```

**Note :** La fonction `afficher` de Rose ne produit pas de sortie visible par défaut dans le terminal. Pour voir la sortie, il faut utiliser une fonction d'affichage spécifique au contexte d'exécution (CLI, REPL, etc.).

## Compatibilité

Ces nouvelles fonctions sont compatibles avec :
- Le compilateur Rose 0.1.98
- Le système de menus ASCII animés existant
- Les conventions de codage Rose (listes rembourrées, sentinelle à l'index 0)

## Maintenance

Pour modifier ces ensembles :
1. Modifier les fonctions `mn_items_*` pour changer le contenu
2. Modifier les fonctions `mn_rendu_*` pour changer l'apparence
3. Modifier les fonctions `mn_ecran_*` pour changer le comportement d'interaction

**Attention :** Les listes doivent toujours être rembourrées à l'index 0 avec une sentinelle vide (`[""]`), conformément aux conventions du système de menus.

## Conclusion

Ces trois nouveaux ensembles étendent les capacités des menus ASCII animés de Rose en fournissant :
- Un menu REPL pour la console interactive
- Un menu d'aide avec exemples concrets
- Un menu de configuration pour personnaliser la console

Ils s'intègrent parfaitement avec l'infrastructure existante et respectent les conventions de codage Rose.

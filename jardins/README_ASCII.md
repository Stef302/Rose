# Jardin ASCII — Documentation complète

## Vue d'ensemble

Le **jardin ASCII** est une collection de bibliothèques Rose pour créer des interfaces en terminal (TUI) avec des animations ASCII artistiques. Il fait partie du projet Rose et fournit toutes les fonctionnalités nécessaires pour créer des TUI avancés avec :

- 🎨 Jardin ASCII animé (marque Rose)
- 🎬 Menus animés (navigation ↑↓, sélection ⏎)
- ✨ Effets visuels (scintillement, gerbes, ticker)
- 🌈 Couleurs 24-bit (palette rouge → vert)
- 📊 Écrans spécialisés (accueil, réglages, diagnostic)
- ⚙️ 9 réglages configurables

## Bibliothèques disponibles

### 1. `ascii.rose` — Rendu ASCII de base

**Fichier** : `jardins/ascii.rose` (4.1K)

**Fonctions exportées** :
- `ascii_donnees()` — Données ASCII de base
- `ascii_rendre()` — Rendu ASCII simple

**Import** :
```rose
importer "jardins/ascii.rose"
```

### 2. `ascii_exact.rose` — Rendu ASCII exact

**Fichier** : `jardins/ascii_exact.rose` (468 octets)

**Fonctions exportées** :
- `ascii_exact_rendre()` — Rendu ASCII exact

**Import** :
```rose
importer "jardins/ascii_exact.rose"
```

### 3. `ascii_legacy.rose` — Rendu ASCII legacy

**Fichier** : `jardins/ascii_legacy.rose` (4.1K)

**Fonctions exportées** :
- `ascii_legacy_rendre()` — Rendu ASCII legacy

**Import** :
```rose
importer "jardins/ascii_legacy.rose"
```

### 4. `ascii_ui.rose` — Interface utilisateur ASCII

**Fichier** : `jardins/ascii_ui.rose` (4.7K)

**Fonctions exportées** :
- `ascii_ui_rendre()` — Rendu ASCII UI
- `ascii_ui_menu()` — Menu ASCII UI

**Import** :
```rose
importer "jardins/ascii_ui.rose"
```

### 5. `asciiverse.rose` — Asciiverse complet

**Fichier** : `jardins/asciiverse.rose` (2.8K)

**Fonctions exportées** :
- `asciiverse_rendre()` — Rendu Asciiverse
- `asciiverse_scene()` — Scène Asciiverse

**Import** :
```rose
importer "jardins/asciiverse.rose"
```

### 6. `asciiverse_briques.rose` — Briques Asciiverse

**Fichier** : `jardins/asciiverse_briques.rose` (2.1K)

**Fonctions exportées** :
- `asciiverse_briques_rendre()` — Rendu briques Asciiverse
- `asciiverse_briques_scene()` — Scène briques Asciiverse

**Import** :
```rose
importer "jardins/asciiverse_briques.rose"
```

### 7. `asciiverse_donnees.rose` — Données Asciiverse

**Fichier** : `jardins/asciiverse_donnees.rose` (1.9K)

**Fonctions exportées** :
- `asciiverse_donnees_rendre()` — Rendu données Asciiverse
- `asciiverse_donnees_scene()` — Scène données Asciiverse

**Import** :
```rose
importer "jardins/asciiverse_donnees.rose"
```

### 8. `menus.rose` — Menus ASCII animés (62K, 1640 lignes)

**Fichier** : `jardins/menus.rose` (62K)

**Fonctions exportées** :

#### Ensembles d'items existants
- `mn_items_principal()` — Items du menu principal
- `mn_items_methode()` — Items du menu méthode
- `mn_items_aide()` — Items du menu aide

#### Fonctions de rendu
- `mn_rendu_menu()` — Rendu du menu
- `mn_rendu_reglages()` — Rendu des réglages
- `mn_rendu_info()` — Rendu de l'info
- `mn_rendu_diagnostic()` — Rendu du diagnostic

#### Fonctions de jeu
- `mn_jouer_menu()` — Jouer le menu (animation)
- `mn_jouer_reglages()` — Jouer les réglages (animation)

#### Écrans d'intégration CLI
- `mn_ecran_aide()` — Écran d'aide
- `mn_ecran_info()` — Écran d'info
- `mn_ecran_erreur()` — Écran d'erreur
- `mn_ecran_attente()` — Écran d'attente

**Import** :
```rose
importer "jardins/menus.rose"
```

## Comment utiliser le jardin ASCII

### Exemple basic : Menu ASCII animé

```rose
importer "jardins/menus.rose"

# Créer un menu avec les items du menu principal
$items = mn_items_principal()

# Jouer le menu (animation)
mn_jouer_menu($items)
```

### Exemple complet : TUI Rose

```rose
importer "jardins/menus.rose"
importer "jardins/ascii.rose"

# Créer un TUI avec le jardin ASCII
fn mon_tui() {
    # Afficher le jardin ASCII
    ascii_rendre()
    
    # Afficher le menu principal
    $items = mn_items_principal()
    mn_jouer_menu($items)
}

mon_tui()
```

### Exemple : Écran d'info

```rose
importer "jardins/menus.rose"

# Afficher l'écran d'info
mn_ecran_info()
```

### Exemple : Écran d'erreur

```rose
importer "jardins/menus.rose"

# Afficher l'écran d'erreur
mn_ecran_erreur()
```

## Intégration avec Rose Shell

Le jardin ASCII est déjà intégré dans **Rose Shell** :

1. **Rose Shell** délègue à `rose console`
2. **`rose console`** importe déjà `jardins/menus.rose`
3. **Le TUI avancé** est disponible via le mode TUI

### Lancer Rose Shell avec le TUI

```powershell
# Script PowerShell : scripts/rose-shell-tui.ps1
.\scripts\rose-shell-tui.ps1
```

### Configuration Windows Terminal

Pour une intégration optimale dans Windows Terminal :

1. **Profil "Rose Shell"** avec couleurs personnalisées
2. **Police Cascadia Code** (ou une police monospace)
3. **Transparence et padding** pour un rendu optimal

Voir `docs/WINDOWS_TERMINAL_CONFIG.md` pour la configuration complète.

## Création d'un nouveau jardin ASCII

Pour créer un nouveau jardin ASCII :

```sh
scripts/rose-jardin.sh init mon_jardin_ascii
```

Le script génère un squelette avec :
- Un `fn` d'exemple
- Les règles en commentaire
- Un en-tête « bibliothèque »

### Règles pour un jardin ASCII

1. **Fichier** : `jardins/<sujet>.rose`, en minuscules, `snake_case`, sans tiret
2. **Fonctions** : noms français en `snake_case` (`ascii_rendre`, `menu_jouer`)
3. **Paramètres** : noms simples (`n`, `s`, `m`), pas de préfixe `$`
4. **Variables locales** : préfixe `$` (`$h`, `$i`), comme dans le cœur
5. **En-tête** : chaque jardin commence par un commentaire indiquant qu'il est une bibliothèque
6. **Tests** : `jardins/tests/<sujet>.rose`, avec `verifier(nom, obtenu, attendu)`

### Vérifier un jardin ASCII

```sh
scripts/rose-jardin.sh verif mon_jardin_ascii
```

Le script contrôle :
- Présence du fichier
- Absence de marqueurs Rust/FFI
- Absence d'instruction `>>` (un jardin est une bibliothèque)
- Imports limités aux fichiers `.rose`
- `rose verif` dont la sortie doit être exactement `vérifié`

## Tests du jardin ASCII

Les tests du jardin ASCII vivent dans `jardins/tests/` :

```sh
# Tester les menus ASCII
./rose/rose jardins/tests/menus.rose

# Tester l'asciiverse
./rose/rose jardins/tests/asciiverse.rose

# Tester tous les jardins
scripts/rose-jardin.sh verif-tous
```

## Avantages du jardin ASCII

- **Calcul exact** : les entiers sont des BigInt natifs (zéro GMP)
- **Symboles Rose** : les fonctions sont des noms du langage, visibles dans `rose ast`, vérifiées par `rose verif`, composables par `importer`
- **Aucun runtime externe** : ni libc, ni wasmtime, ni DLL, ni GMP
- **Portabilité du source** : un jardin est un fichier texte lisible et modifiable avec un éditeur
- **Évolutivité** : le langage peut porter de nouveaux noms de fonctions sans toucher au cœur Rust

## Performance

Mesuré sur cette machine le **16/11/2026** (même algorithme : test de division jusqu'à √n, N = 50 000, nombres premiers < N) :

| Voie | Temps |
|---|---|
| boucle nue (aucun appel) | 26 ms |
| boucle + appel **natif** `est_premier` | 51 ms |
| boucle + appel **fonction Rose triviale** | 32 ms |
| boucle + **jardin Rose** `est_premier` | 102 ms |
| **C** `-O2` (même algorithme) | 4 ms |
| **C** `-O0` (sans optimisation) | 3 ms |
| **moteur C++ Rose** (interpréteur) | 3 212 ms |

**Conséquence** : un jardin Rose est fait pour l'algorithmique que le natif ne porte pas, pas pour remplacer une primitive chaude.

## Checklist pour ajouter un jardin ASCII

1. `scripts/rose-jardin.sh init mon_jardin_ascii`
2. remplacer le `fn` d'exemple par les vraies fonctions, documenter chaque fonction et sa complexité, garder l'en-tête « bibliothèque »
3. `scripts/rose-jardin.sh verif mon_jardin_ascii` (doit afficher `✓ JARDIN VALIDE`)
4. créer `jardins/tests/mon_jardin_ascii.rose` avec `verifier(...)` et un cross-check natif quand c'est possible
5. ajouter la ligne du jardin au tableau du catalogue

## Références

- **README principal** : `jardins/README.md`
- **Audit moteur** : `jardins/AUDIT_MOTEUR_JARDINS.md`
- **Tests** : `jardins/tests/`
- **Captures ANSI** : `jardins/tests/captures/`
- **Documentation TUI Rose Shell** : `docs/README_TUI_ROSE_SHELL.md`

## Conclusion

Le jardin ASCII est une collection puissante de bibliothèques Rose pour créer des TUI avancés avec des animations ASCII artistiques. Il est déjà intégré dans Rose Shell et peut être utilisé pour créer des interfaces en terminal élégantes et fonctionnelles.

Pour plus d'informations, consultez le `README.md` principal du jardin ASCII.
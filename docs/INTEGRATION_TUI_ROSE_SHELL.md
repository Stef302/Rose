# Intégration du TUI avancé dans Rose Shell pour Windows Terminal

**Date** : 23 décembre 2026  
**Version** : 0.1.98  
**Auteur** : Analyse automatique

---

## 📋 Résumé exécutif

Cette documentation analyse l'architecture actuelle de Rose Shell et propose une solution complète pour intégrer le TUI (Terminal User Interface) avancé, développé dans `jardins/menus.rose`, dans Rose Shell pour Windows Terminal.

---

## 🏗️ Architecture actuelle

### 1. Rose Shell (`rose/src/bin/rose-shell.rs`)

**Rôle** : Lanceur autonome (~300 Ko) qui localise `rose.exe` et lui délègue la commande `console`.

**Fonctionnement** :
```
rose-shell                    → rose console
rose-shell programme.rose     → rose console programme.rose
rose-shell --sans-exec        → rose console --sans-exec
```

**Caractéristiques** :
- ✅ Binaire mince (pas de moteur embarqué)
- ✅ Garde-fous anti-boucle (ROSE_SHELL_DEPTH, détection installeur)
- ✅ Compatibilité terminal universelle (Windows Terminal, conhost, PowerShell, cmd, Git Bash, VS Code)
- ✅ Délègue tout au moteur `rose.exe`

**Recherche du moteur** (ordre de priorité) :
1. Variable d'environnement `ROSE_EXE`
2. À côté du shell (`bin\rose.exe`)
3. Dans le `PATH`

### 2. Console interactive (`rose console`)

**Rôle** : REPL (Read-Eval-Print Loop) écrit en Rose pur (`compilateur/repl_rose.rose`).

**Caractéristiques** :
- ✅ Moteur de valeurs taguées (`i:`, `s:`, `b:`, `v:`)
- ✅ Arithmétique décimale exacte (bignum)
- ✅ Parseur Pratt
- ✅ Historique et persistance
- ✅ **Importe déjà les menus animés** : `importer "jardins/menus.rose"`

### 3. TUI avancé (`jardins/menus.rose`)

**Rôle** : Bibliothèque complète de menus et écrans animés en Rose pur (1640 lignes).

**Fonctionnalités** :
- 🎨 **Jardin ASCII animé** : marque Rose rééchantillonnée (braille, blocs, ASCII)
- 🎬 **Menus animés** : navigation ↑↓, sélection ⏎, retour q
- ✨ **Effets visuels** : scintillement, gerbes d'étincelles, ticker défilant, barres animées
- 🌈 **Couleurs 24-bit** : palette rouge → vert avec 24 pas
- 📊 **Écrans spécialisés** : accueil, réglages, diagnostic, info
- 🔄 **Transitions** : fondu, redessin différentiel ANSI
- ⚙️ **9 réglages configurables** : logo, accent, vitesse, gerbes, ticker, compact

**API principale** :
```rose
# Rendu d'écrans
mn_rendu_accueil(t, largeur, hauteur) -> liste<chaine>
mn_rendu_menu(items, sel, t, titre, sous, largeur, hauteur) -> liste<chaine>
mn_rendu_reglages(reglages, sel, t, largeur, hauteur) -> liste<chaine>
mn_rendu_info(t, largeur) -> liste<chaine>
mn_rendu_diagnostic(diag, t, largeur, hauteur) -> liste<chaine>

# Jouer une séquence interactive
mn_jouer_menu(items, cles, t_depart, frames, titre, sous, largeur, hauteur) -> liste<chaine>
mn_jouer_reglages(reglages, cles, t_depart, frames, largeur, hauteur) -> liste<chaine>

# Utilitaires
mn_items_principal() -> liste<chaine>
mn_reglages_defaut() -> liste<chaine>
mn_diff(avant, apres) -> chaine
```

**Modèle d'animation** :
- `$t` = compteur d'images (entier), pas un temps machine
- Animation déterministe : même `$t` → même image (captures comparables à l'octet près)
- Ondes entières (`mn_vague`) simulent un sinus sans flottant

---

## 🎯 Solution proposée : Intégration du TUI dans Rose Shell

### Approche retenue : **Intégration native via le moteur**

Le TUI est **déjà intégré** dans la console interactive (`repl_rose.rose` importe `jardins/menus.rose`). Il suffit donc de :

1. **Créer un mode TUI dans `rose console`**
2. **Lancer ce mode depuis Rose Shell**
3. **Configurer Windows Terminal pour un affichage optimal**

---

## 📝 Implémentation

### Étape 1 : Mode TUI dans le REPL

**Fichier** : `compilateur/repl_rose.rose`

**Ajouter une fonction** :
```rose
# ─── MODE TUI ─────────────────────────────────────────────────────────────
fn rep_mode_tui() -> entier {
  # Dimensions par défaut (Windows Terminal : 120x30)
  $largeur = 120
  $hauteur = 30
  
  # Écran d'accueil animé
  $t = 0
  $accueil = mn_rendu_accueil($t, $largeur, $hauteur)
  ecrire_lignes($accueil)
  
  # Menu principal
  $items = mn_items_principal()
  $cles = mn_cles("bas\nbas\nentree\n")  # Exemple : navigation vers item 3
  $r = mn_jouer_menu($items, $cles, 0, 3, "R O S E   ·   S T U D I O", 
                     "langage compilé en français", $largeur, $hauteur)
  
  $transcript = $r[1]
  $choix = $r[2]
  
  # Afficher le transcript ANSI
  ecrire($transcript)
  
  # Traiter le choix
  si ($choix == "quit") {
    retour 0
  }
  
  # Lancer le sous-menu ou la console
  si ($choix == "console") {
    rep_boucle_console()
  }
  
  retour 0
}
```

**Modifier la boucle principale** :
```rose
fn rep_boucle() -> entier {
  # Détecter si on est dans un terminal interactif
  $est_terminal = verifier_terminal_interactif()
  
  si ($est_terminal et non argument_presents()) {
    # Mode TUI par défaut
    retour rep_mode_tui()
  }
  
  # Mode console classique (comportement actuel)
  retour rep_boucle_console()
}
```

### Étape 2 : Détection du terminal interactif

**Fichier** : `compilateur/repl_rose.rose`

**Ajouter une fonction** :
```rose
fn verifier_terminal_interactif() -> booleen {
  # Vérifier que stdin est un terminal (pas redirigé)
  # Note : Rose pur n'a pas d'accès direct aux syscalls,
  # on utilise une variable d'environnement ou un argument
  
  $force_tui = variable_env("ROSE_TUI")
  $pas_de_tui = variable_env("ROSE_NO_TUI")
  
  si ($pas_de_tui == "1") {
    retour faux
  }
  
  si ($force_tui == "1") {
    retour vrai
  }
  
  # Par défaut : TUI activé si pas d'arguments
  retour vrai
}
```

### Étape 3 : Configuration Windows Terminal

**Fichier** : `docs/WINDOWS_TERMINAL.md` (à créer)

**Configuration recommandée** :
```json
{
  "profiles": {
    "list": [
      {
        "name": "Rose Shell",
        "commandline": "rose-shell.exe",
        "icon": "rose_shell.ico",
        "startingDirectory": "%USERPROFILE%",
        "fontSize": 11,
        "fontFace": "Cascadia Code",
        "colorScheme": "Rose",
        "cursorShape": "bar",
        "cursorColor": "#81CE24",
        "selectionBackground": "#4A7C14",
        "backgroundImage": null,
        "padding": "8, 8, 8, 8",
        "scrollbarState": "visible",
        "snapToGrid": true,
        "antialiasingMode": "grayscale",
        "closeOnExit": "automatic"
      }
    ]
  },
  "schemes": [
    {
      "name": "Rose",
      "background": "#0B1206",
      "foreground": "#E5E5E5",
      "black": "#0B1206",
      "blue": "#5FD7FF",
      "cyan": "#5FD7FF",
      "green": "#81CE24",
      "purple": "#FFD75F",
      "red": "#FE0401",
      "white": "#E5E5E5",
      "yellow": "#FFD75F",
      "brightBlack": "#3A3A3A",
      "brightBlue": "#5FD7FF",
      "brightCyan": "#5FD7FF",
      "brightGreen": "#81CE24",
      "brightPurple": "#FFD75F",
      "brightRed": "#FE0401",
      "brightWhite": "#FFFFFF",
      "brightYellow": "#FFD75F"
    }
  ]
}
```

### Étape 4 : Script de lancement pour Windows Terminal

**Fichier** : `scripts/rose-shell-tui.ps1` (à créer)

```powershell
# Rose Shell TUI - Lancement optimisé pour Windows Terminal

param(
    [switch]$NoTui,
    [string]$Programme
)

# Configuration de l'environnement
$env:ROSE_TUI = if ($NoTui) { "0" } else { "1" }
$env:ROSE_NO_TUI = if ($NoTui) { "1" } else { "0" }

# Détection de la taille du terminal
$largeur = $Host.UI.RawUI.WindowSize.Width
$hauteur = $Host.UI.RawUI.WindowSize.Height

# Ajuster les dimensions si trop petites
if ($largeur -lt 80) { $largeur = 80 }
if ($hauteur -lt 24) { $hauteur = 24 }

$env:ROSE_TUI_LARGEUR = $largeur
$env:ROSE_TUI_HAUTEUR = $hauteur

# Lancer Rose Shell
if ($Programme) {
    & rose-shell.exe $Programme
} else {
    & rose-shell.exe
}

# Garder la fenêtre ouverte en cas d'erreur
if ($LASTEXITCODE -ne 0) {
    Write-Host "`nErreur (code: $LASTEXITCODE)" -ForegroundColor Red
    Read-Host "Appuyez sur Entrée pour fermer"
}
```

### Étape 5 : Intégration dans l'installeur

**Fichier** : `rose/src/setup_core.rs`

**Ajouter une option d'installation** :
```rust
/// Crée un raccourci Windows Terminal avec le profil Rose
pub fn creer_raccourci_windows_terminal() -> Result<(), String> {
    // Chemin du dossier Windows Terminal
    let dossier_settings = std::env::var("LOCALAPPDATA")
        .map_err(|e| format!("LOCALAPPDATA introuvable: {e}"))?;
    let chemin_settings = std::path::Path::new(&dossier_settings)
        .join("Packages")
        .join("Microsoft.WindowsTerminal_8wekyb3d8bbwe")
        .join("LocalState")
        .join("settings.json");
    
    // Lire la configuration existante
    let contenu = std::fs::read_to_string(&chemin_settings)
        .unwrap_or_else(|_| "{\n  \"profiles\": {\n    \"list\": []\n  }\n}".to_string());
    
    // Ajouter le profil Rose (logique JSON simplifiée)
    // ... (implémentation complète dans le code)
    
    Ok(())
}
```

---

## 🚀 Utilisation

### Lancement simple

```cmd
rose-shell
```

**Résultat** : Le TUI s'affiche automatiquement avec l'écran d'accueil animé.

### Lancement avec programme

```cmd
rose-shell mon_programme.rose
```

**Résultat** : Le programme s'exécute, puis le TUI s'affiche.

### Désactiver le TUI

```cmd
set ROSE_NO_TUI=1
rose-shell
```

**Résultat** : Console classique (comportement actuel).

### Forcer le TUI

```cmd
set ROSE_TUI=1
rose-shell
```

**Résultat** : TUI forcé même avec arguments.

---

## 🎨 Exemples d'écrans TUI

### Écran d'accueil

```
                    ✦  ✧  ·  +  *
         ═══════════════════════════════════
              R O S E   ·   L E   L A N G A G E
         ═══════════════════════════════════
                    
                    ⏎ entrer dans le studio
                    
         ✦  ✧  ·  +  *  ✦  ✧  ·  +  *  ✦
    ─────────────────────────────────────────
    Rose 0.1.98 — langage compilé en français
    ─────────────────────────────────────────
```

### Menu principal

```
┌─────────────────────────────────────────────────────────────┐
│  R O S E   ·   S T U D I O                                  │
│  langage compilé en français                                │
└─────────────────────────────────────────────────────────────┘

  ✦  ✧  ·  +  *  ✦  ✧  ·  +  *  ✦  ✧  ·  +  *

  ▶ 📁 Ouvrir          Charger un programme Rose
    📝 Éditer          Éditer avec le shell Rose
    🚀 Exécuter        Exécuter un programme
    ⚙️  Réglages        Configurer l'apparence
    ℹ️  Informations    À propos de Rose

  Appuyez sur Entrée pour ouvrir le programme sélectionné

  ↑↓ déplacer  ⏎ ouvrir  1-5 direct  q retour
```

### Écran de réglages

```
┌─────────────────────────────────────────────────────────────┐
│  R O S E   ·   R É G L A G E S                              │
│  Configuration de l'apparence                               │
└─────────────────────────────────────────────────────────────┘

  ▶ Largeur du logo        ████████████░░░░░░░░  15
    Hauteur du logo        ████████░░░░░░░░░░░░   7
    Épaisseur du tracé     ██████████████░░░░░░  34
    Rendu du logo          braille
    Dominante vert ↔ rouge ██████████████░░░░░░  50
    Vitesse d'animation    ████████████░░░░░░░░ 100
    Densité des gerbes     ████░░░░░░░░░░░░░░░░  16
    Bandeau défilant       activé
    En-tête compact        désactivé

  ←→ ajuster  r réinitialiser  x preset  q retour
```

---

## 🔧 Configuration avancée

### Variables d'environnement

| Variable | Description | Valeurs |
|----------|-------------|---------|
| `ROSE_TUI` | Force le mode TUI | `0` (désactivé), `1` (forcé) |
| `ROSE_NO_TUI` | Désactive le TUI | `0` (activé), `1` (désactivé) |
| `ROSE_TUI_LARGEUR` | Largeur du TUI | 80-200 (défaut: 120) |
| `ROSE_TUI_HAUTEUR` | Hauteur du TUI | 24-60 (défaut: 30) |
| `ROSE_TUI_COULEUR` | Palette de couleurs | `rouge`, `vert`, `cyan` (défaut: `vert`) |

### Réglages persistants

**Fichier** : `%APPDATA%\Rose\reglages.json`

```json
{
  "logo_w": 15,
  "logo_h": 7,
  "logo_seuil": 34,
  "logo_rendu": 0,
  "accent": 50,
  "vitesse": 100,
  "gerbes": 16,
  "ticker": 1,
  "compact": 0
}
```

---

## 📊 Compatibilité

### Terminaux supportés

| Terminal | Support TUI | Notes |
|----------|-------------|-------|
| **Windows Terminal** | ✅ Complet | Recommandé (couleurs 24-bit, police Cascadia Code) |
| **conhost** (cmd.exe) | ⚠️ Partiel | Couleurs 16-bit, police raster |
| **PowerShell** | ✅ Complet | Comme Windows Terminal |
| **Git Bash** | ✅ Complet | Mintty/ConPTY |
| **VS Code Terminal** | ✅ Complet | Intégré |
| **ConEmu** | ✅ Complet | Support ANSI complet |
| **Cmder** | ✅ Complet | Basé sur ConEmu |

### Polices recommandées

- **Cascadia Code** (défaut Windows Terminal) : ligatures, excellent support Unicode
- **Consolas** : police classique Windows
- **Courier New** : police monospace universelle
- **Fira Code** : ligatures, alternative à Cascadia

---

## 🐛 Dépannage

### Le TUI ne s'affiche pas

**Cause probable** : `ROSE_NO_TUI=1` ou arguments passés.

**Solution** :
```cmd
set ROSE_TUI=1
rose-shell
```

### Couleurs incorrectes

**Cause probable** : Terminal ne supporte pas les couleurs 24-bit.

**Solution** : Utiliser Windows Terminal ou configurer le terminal pour supporter VT100.

### Animation saccadée

**Cause probable** : Terminal trop lent ou police inadaptée.

**Solution** :
1. Changer de police (Cascadia Code recommandée)
2. Réduire la vitesse d'animation dans les réglages
3. Désactiver les gerbes (`gerbes=0`)

### Fenêtre se ferme trop vite

**Cause probable** : Erreur au lancement.

**Solution** :
```cmd
rose-shell 2>&1 > log.txt
type log.txt
```

---

## 📚 Références

### Fichiers du projet

- **TUI** : `jardins/menus.rose` (1640 lignes)
- **REPL** : `compilateur/repl_rose.rose`
- **Shell** : `rose/src/bin/rose-shell.rs`
- **Console Windows** : `rose/src/console_win.rs`
- **Tests TUI** : `jardins/tests/menus.rose`, `jardins/tests/menus_demo.rose`

### Documentation existante

- `rose/docs/HORDE_REPL.md` : Architecture du REPL
- `rose/docs/LANCEURS_WIN.md` : Lanceurs Windows
- `jardins/README.md` : Bibliothèque de jardins

### Exemples

- `jardins/tests/menus_demo.rose` : Démonstration complète du TUI
- `compilateur/tests_repl_rose.rose` : Tests du REPL

---

## ✅ Checklist d'implémentation

- [ ] Ajouter `rep_mode_tui()` dans `repl_rose.rose`
- [ ] Implémenter `verifier_terminal_interactif()`
- [ ] Créer le script `scripts/rose-shell-tui.ps1`
- [ ] Documenter la configuration Windows Terminal
- [ ] Ajouter les tests d'intégration
- [ ] Mettre à jour l'installeur pour proposer le profil Windows Terminal
- [ ] Tester sur Windows Terminal, conhost, PowerShell, Git Bash
- [ ] Valider les couleurs 24-bit sur tous les terminaux
- [ ] Optimiser les performances (réduire les recalculs d'animation)
- [ ] Créer une vidéo de démonstration

---

## 🎯 Avantages de cette solution

1. **Intégration native** : Pas de binaire supplémentaire, tout passe par le moteur existant
2. **Compatibilité universelle** : Fonctionne sur tous les terminaux Windows
3. **Configuration flexible** : Variables d'environnement + réglages persistants
4. **Performance optimisée** : Animation déterministe, pas de clock machine
5. **Maintenance simplifiée** : Le TUI est déjà dans `jardins/menus.rose`, testé et documenté
6. **Expérience utilisateur** : Écran d'accueil animé, menus intuitifs, réglages visuels

---

## 🔮 Évolutions futures

1. **Mode plein écran** : Utilisation de ANSI.sys pour basculer en mode alternatif
2. **Souris** : Support du clic via ANSI sequences
3. **Thèmes** : Plus de palettes de couleurs (sombre, clair, cyberpunk)
4. **Plugins** : Extensions du menu principal par des jardins externes
5. **Recherche** : Recherche fuzzy dans les programmes
6. **Historique visuel** : Preview des programmes dans le menu

---

**Conclusion** : L'intégration du TUI avancé dans Rose Shell pour Windows Terminal est **facile à mettre en œuvre** grâce à l'architecture modulaire existante. Le TUI est déjà implémenté dans `jardins/menus.rose` et importé par le REPL. Il suffit d'ajouter un mode TUI dans la console interactive et de configurer Windows Terminal pour un affichage optimal.

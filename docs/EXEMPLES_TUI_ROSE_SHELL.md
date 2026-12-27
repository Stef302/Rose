# Exemple d'utilisation du TUI Rose Shell

**Date** : 23 décembre 2026  
**Version** : 0.1.98

---

## 🎯 Scénario 1 : Premier lancement

### Commande

```cmd
rose-shell
```

### Résultat attendu

```
╔════════════════════════════════════════════════════════════════╗
║                    ROSE SHELL - DÉMARRAGE                       ║
╚════════════════════════════════════════════════════════════════╝

Dimensions du TUI: 120x30
rose-shell.exe trouvé: C:\Program Files\Rose\rose-shell.exe
Windows Terminal détecté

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

### Navigation

1. **Appuyer sur ⏎ (Entrée)** pour entrer dans le studio
2. Le menu principal s'affiche :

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

3. **Utiliser ↑↓** pour naviguer
4. **Appuyer sur ⏎** pour ouvrir la sélection

---

## 🎯 Scénario 2 : Exécuter un programme

### Commande

```cmd
rose-shell mon_programme.rose
```

### Résultat attendu

```
╔════════════════════════════════════════════════════════════════╗
║                    ROSE SHELL - DÉMARRAGE                       ║
╚════════════════════════════════════════════════════════════════╝

Dimensions du TUI: 120x30
rose-shell.exe trouvé: C:\Program Files\Rose\rose-shell.exe
Windows Terminal détecté

Exécution du programme: mon_programme.rose

[Sortie du programme]

Passage au TUI...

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

---

## 🎯 Scénario 3 : Modifier les réglages

### Navigation

1. Depuis le menu principal, sélectionner **⚙️ Réglages**
2. L'écran de réglages s'affiche :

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

3. **Utiliser ←→** pour ajuster la valeur
4. **Appuyer sur r** pour réinitialiser
5. **Appuyer sur x** pour charger un preset
6. **Appuyer sur q** pour retour

### Exemple : Changer la largeur du logo

1. Sélectionner "Largeur du logo"
2. Appuyer sur **→** plusieurs fois pour augmenter
3. Le logo s'élargit en temps réel
4. Appuyer sur **q** pour sauvegarder et retour

---

## 🎯 Scénario 4 : Mode console classique

### Commande

```cmd
set ROSE_NO_TUI=1
rose-shell
```

### Résultat attendu

```
╔════════════════════════════════════════════════════════════════╗
║                    ROSE SHELL - DÉMARRAGE                       ║
╚════════════════════════════════════════════════════════════════╝

Dimensions du TUI: 120x30
rose-shell.exe trouvé: C:\Program Files\Rose\rose-shell.exe
Windows Terminal détecté
Mode console classique activé

Rose 0.1.98 — console interactive
Tapez 'aide' pour l'aide, 'quit' pour quitter.

>>> 
```

---

## 🎯 Scénario 5 : Forcer le TUI avec arguments

### Commande

```cmd
set ROSE_TUI=1
rose-shell mon_programme.rose
```

### Résultat attendu

```
╔════════════════════════════════════════════════════════════════╗
║                    ROSE SHELL - DÉMARRAGE                       ║
╚════════════════════════════════════════════════════════════════╝

Dimensions du TUI: 120x30
rose-shell.exe trouvé: C:\Program Files\Rose\rose-shell.exe
Windows Terminal détecté
Mode TUI avancé activé

Exécution du programme: mon_programme.rose

[Sortie du programme]

Passage au TUI...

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

---

## 🎯 Scénario 6 : Utilisation du script PowerShell

### Commande

```powershell
.\rose-shell-tui.ps1
```

### Résultat attendu

```
Mode TUI avancé activé
Dimensions du TUI: 120x30
rose-shell.exe trouvé: C:\Program Files\Rose\rose-shell.exe
Windows Terminal détecté

╔════════════════════════════════════════════════════════════════╗
║                    ROSE SHELL - DÉMARRAGE                       ║
╚════════════════════════════════════════════════════════════════╝

[Écran d'accueil animé]
[Menu principal]
```

### Avec un programme

```powershell
.\rose-shell-tui.ps1 -Programme mon_programme.rose
```

### Sans TUI

```powershell
.\rose-shell-tui.ps1 -NoTui
```

---

## 🎯 Scénario 7 : Diagnostic et dépannage

### Vérifier l'installation

```cmd
rose-shell --version
```

**Résultat attendu** :
```
Rose 0.1.98
```

### Vérifier le PATH

```cmd
where rose-shell.exe
```

**Résultat attendu** :
```
C:\Program Files\Rose\rose-shell.exe
```

### Tester le TUI manuellement

```cmd
set ROSE_TUI=1
rose-shell
```

### Logs détaillés

```cmd
rose-shell 2>&1 > log.txt
type log.txt
```

---

## 🎯 Scénario 8 : Intégration dans Windows Terminal

### Créer un raccourci

1. Ouvrir Windows Terminal
2. Ouvrir les paramètres (`Ctrl+,`)
3. Ajouter un nouveau profil "Rose Shell"
4. Configurer la commande : `rose-shell.exe`
5. Choisir le schéma de couleurs "Rose"
6. Sauvegarder

### Lancer depuis le menu Démarrer

1. Créer un raccourci vers `rose-shell-tui.ps1`
2. Propriétés → Raccourci → Options avancées → "Exécuter dans Windows Terminal"
3. Icône : `rose_shell.ico`

### Lancer depuis l'Explorateur

1. Clic droit sur un fichier `.rose`
2. "Ouvrir avec" → "Rose Shell"
3. Le TUI se lance automatiquement

---

## 🎯 Scénario 9 : Personnalisation avancée

### Changer les dimensions

```cmd
set ROSE_TUI_LARGEUR=160
set ROSE_TUI_HAUTEUR=40
rose-shell
```

### Changer la palette de couleurs

```cmd
set ROSE_TUI_COULEUR=cyan
rose-shell
```

**Palettes disponibles** :
- `vert` (défaut) : palette rouge → vert
- `rouge` : palette vert → rouge
- `cyan` : palette bleue

### Désactiver les animations

```cmd
set ROSE_TUI_VITESSE=0
rose-shell
```

---

## 🎯 Scénario 10 : Automatisation

### Script de batch

**Fichier** : `lancer_rose.bat`

```batch
@echo off
REM Lance Rose Shell avec le TUI
set ROSE_TUI=1
set ROSE_TUI_LARGEUR=120
set ROSE_TUI_HAUTEUR=30
rose-shell %*
```

### Script PowerShell avec paramètres

**Fichier** : `lancer_rose.ps1`

```powershell
param(
    [string]$Programme,
    [switch]$NoTui
)

if ($NoTui) {
    $env:ROSE_NO_TUI = "1"
} else {
    $env:ROSE_TUI = "1"
}

if ($Programme) {
    & rose-shell.exe $Programme
} else {
    & rose-shell.exe
}
```

### Raccourci clavier

1. Créer un raccourci vers `rose-shell-tui.ps1`
2. Propriétés → Raccourci → Touche de raccourci : `Ctrl+Alt+R`
3. Le TUI se lance avec `Ctrl+Alt+R`

---

## 📊 Tableau récapitulatif des commandes

| Commande | Description |
|----------|-------------|
| `rose-shell` | Lance le TUI (défaut) |
| `rose-shell prog.rose` | Exécute le programme puis le TUI |
| `set ROSE_NO_TUI=1 && rose-shell` | Console classique |
| `set ROSE_TUI=1 && rose-shell` | Force le TUI |
| `.\rose-shell-tui.ps1` | Script PowerShell avec détection auto |
| `.\rose-shell-tui.ps1 -NoTui` | Script PowerShell sans TUI |
| `.\rose-shell-tui.ps1 -Programme prog.rose` | Script PowerShell avec programme |

---

## 🎨 Exemples d'écrans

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

### Écran d'information

```
┌─────────────────────────────────────────────────────────────┐
│  R O S E   ·   I N F O R M A T I O N S                     │
│  À propos du langage                                       │
└─────────────────────────────────────────────────────────────┘

  Rose 0.1.98
  Langage compilé en français
  
  • Syntaxe française
  • Compilation native (C0)
  • Interpréteur REPL
  • TUI avancé
  • Arithmétique bignum
  • Types tagués (i:, s:, b:, v:)
  
  Licence MIT
  © 2026 Rose Project
  
  ↑↓ défiler  q retour
```

---

## ✅ Checklist de test

- [ ] Lancement simple : `rose-shell`
- [ ] Lancement avec programme : `rose-shell prog.rose`
- [ ] Mode console : `set ROSE_NO_TUI=1 && rose-shell`
- [ ] Mode TUI forcé : `set ROSE_TUI=1 && rose-shell`
- [ ] Script PowerShell : `.\rose-shell-tui.ps1`
- [ ] Navigation dans le menu (↑↓, ⏎, q)
- [ ] Modification des réglages (←→, r, x)
- [ ] Affichage des couleurs 24-bit
- [ ] Animations fluides
- [ ] Redimensionnement du terminal
- [ ] Intégration Windows Terminal
- [ ] Raccourci clavier
- [ ] Logs et dépannage

---

**Conclusion** : Le TUI Rose Shell offre une expérience utilisateur riche et interactive. Cette documentation couvre tous les scénarios d'utilisation, de la découverte aux cas avancés.

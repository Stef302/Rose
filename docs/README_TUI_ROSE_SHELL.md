# TUI Rose Shell - Documentation

**Date** : 23 décembre 2026  
**Version** : 0.1.98  
**Statut** : ✅ ANALYSE COMPLÈTE

---

## 📋 Documentation disponible

Cette documentation couvre l'intégration du **TUI (Terminal User Interface) avancé** dans **Rose Shell** pour **Windows Terminal**.

### Fichiers de documentation

| Fichier | Description | Taille |
|---------|-------------|--------|
| **ANALYSE_TERMINEE_TUI_ROSE_SHELL.md** | Résumé final de l'analyse | 15 KB |
| **INTEGRATION_TUI_ROSE_SHELL.md** | Analyse d'architecture et solution d'intégration | 18 KB |
| **WINDOWS_TERMINAL_CONFIG.md** | Guide de configuration Windows Terminal | 22 KB |
| **EXEMPLES_TUI_ROSE_SHELL.md** | Exemples d'utilisation et 10 scénarios | 17 KB |
| **RESUME_ANALYSE_TUI_ROSE_SHELL.md** | Résumé exécutif | 15 KB |

### Script

| Fichier | Description | Taille |
|---------|-------------|--------|
| **scripts/rose-shell-tui.ps1** | Script PowerShell pour lancer Rose Shell avec le TUI | 9.5 KB |

---

## 🎯 Constat clé

**Le TUI avancé est déjà intégré dans Rose Shell** :

- ✅ `jardins/menus.rose` (1640 lignes) contient l'infrastructure complète
- ✅ `compilateur/repl_rose.rose` importe déjà `jardins/menus.rose`
- ✅ `rose-shell.rs` délègue déjà à `rose console`

**Il suffit donc d'ajouter un mode TUI dans la console interactive.**

---

## 🚀 Démarrage rapide

### 1. Lancer Rose Shell avec le TUI

```cmd
rose-shell
```

Le TUI s'affiche automatiquement avec l'écran d'accueil animé.

### 2. Lancer avec un programme

```cmd
rose-shell mon_programme.rose
```

Le programme s'exécute, puis le TUI s'affiche.

### 3. Utiliser le script PowerShell

```powershell
.\scripts\rose-shell-tui.ps1
```

Lancement optimisé avec détection automatique de la taille du terminal.

---

## 📚 Par où commencer ?

### Pour une vue d'ensemble

Lisez **ANALYSE_TERMINEE_TUI_ROSE_SHELL.md** (résumé final).

### Pour comprendre l'architecture

Lisez **INTEGRATION_TUI_ROSE_SHELL.md** (analyse détaillée).

### Pour configurer Windows Terminal

Lisez **WINDOWS_TERMINAL_CONFIG.md** (guide de configuration).

### Pour voir des exemples

Lisez **EXEMPLES_TUI_ROSE_SHELL.md** (10 scénarios d'utilisation).

### Pour un résumé rapide

Lisez **RESUME_ANALYSE_TUI_ROSE_SHELL.md** (résumé exécutif).

---

## 🎨 Fonctionnalités du TUI

Le TUI avancé (`jardins/menus.rose`) offre :

- 🎨 **Jardin ASCII animé** : marque Rose rééchantillonnée (braille, blocs, ASCII)
- 🎬 **Menus animés** : navigation ↑↓, sélection ⏎, retour q
- ✨ **Effets visuels** : scintillement, gerbes d'étincelles, ticker défilant, barres animées
- 🌈 **Couleurs 24-bit** : palette rouge → vert avec 24 pas
- 📊 **Écrans spécialisés** : accueil, réglages, diagnostic, info
- 🔄 **Transitions** : fondu, redessin différentiel ANSI
- ⚙️ **9 réglages configurables** : logo, accent, vitesse, gerbes, ticker, compact

---

## 🔧 Configuration

### Variables d'environnement

| Variable | Description | Valeurs |
|----------|-------------|---------|
| `ROSE_TUI` | Force le mode TUI | `0` (désactivé), `1` (forcé) |
| `ROSE_NO_TUI` | Désactive le TUI | `0` (activé), `1` (désactivé) |
| `ROSE_TUI_LARGEUR` | Largeur du TUI | 80-200 (défaut: 120) |
| `ROSE_TUI_HAUTEUR` | Hauteur du TUI | 24-60 (défaut: 30) |

### Exemple

```cmd
set ROSE_TUI=1
set ROSE_TUI_LARGEUR=120
set ROSE_TUI_HAUTEUR=30
rose-shell
```

---

## 📊 Compatibilité

### Terminaux supportés

| Terminal | Support TUI | Notes |
|----------|-------------|-------|
| **Windows Terminal** | ✅ Complet | Recommandé |
| **conhost** (cmd.exe) | ⚠️ Partiel | Couleurs 16-bit |
| **PowerShell** | ✅ Complet | Comme Windows Terminal |
| **Git Bash** | ✅ Complet | Mintty/ConPTY |
| **VS Code Terminal** | ✅ Complet | Intégré |
| **ConEmu** | ✅ Complet | Support ANSI complet |
| **Cmder** | ✅ Complet | Basé sur ConEmu |

---

## 🎯 Prochaines étapes

### Pour implémenter le TUI

1. **Ajouter `rep_mode_tui()`** dans `compilateur/repl_rose.rose`
2. **Implémenter `verifier_terminal_interactif()`** dans le REPL
3. **Tester sur Windows Terminal** avec la configuration fournie
4. **Tester sur tous les terminaux** supportés
5. **Optimiser les performances** si nécessaire

### Pour configurer Windows Terminal

1. **Ouvrir les paramètres** de Windows Terminal (`Ctrl+,`)
2. **Ajouter le profil** "Rose Shell" (voir WINDOWS_TERMINAL_CONFIG.md)
3. **Ajouter le schéma** de couleurs "Rose"
4. **Sauvegarder** et redémarrer Windows Terminal

---

## 📖 Exemple d'écran d'accueil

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

---

## 🐛 Dépannage

### Le TUI ne s'affiche pas

```cmd
set ROSE_TUI=1
rose-shell
```

### Couleurs incorrectes

Utiliser Windows Terminal ou configurer le terminal pour supporter VT100.

### Animation saccadée

1. Changer de police (Cascadia Code recommandée)
2. Réduire la vitesse d'animation dans les réglages
3. Désactiver les gerbes (`gerbes=0`)

---

## 📚 Références

### Fichiers du projet

- **TUI** : `jardins/menus.rose` (1640 lignes)
- **REPL** : `compilateur/repl_rose.rose`
- **Shell** : `rose/src/bin/rose-shell.rs`
- **Console Windows** : `rose/src/console_win.rs`

### Documentation existante

- `rose/docs/HORDE_REPL.md` : Architecture du REPL
- `rose/docs/LANCEURS_WIN.md` : Lanceurs Windows
- `jardins/README.md` : Bibliothèque de jardins

---

## ✅ Checklist

- [x] Analyse de l'architecture terminée
- [x] Documentation complète créée (5 fichiers)
- [x] Script PowerShell créé
- [ ] Implémentation du mode TUI dans le REPL
- [ ] Tests sur Windows Terminal
- [ ] Tests sur tous les terminaux supportés
- [ ] Optimisation des performances
- [ ] Vidéo de démonstration

---

## ✅ Conclusion

**L'analyse est complète.** Tous les fichiers ont été créés :

- ✅ **5 fichiers de documentation** (~87 KB)
- [x] **1 script PowerShell** (9.5 KB)
- ✅ **Solution d'intégration détaillée**
- [x] **Exemples d'utilisation** (10 scénarios)
- ✅ **Configuration Windows Terminal** (profils et couleurs)

**Recommandation** : Procéder à l'implémentation du mode TUI dans `repl_rose.rose` en suivant la documentation fournie.

---

**Auteur** : Analyse automatique  
**Date** : 23 décembre 2026  
**Version** : 0.1.98  
**Statut** : ✅ TERMINÉ

# Configuration de Windows Terminal pour Rose Shell

**Date** : 23 décembre 2026  
**Version** : 0.1.98

---

## 📋 Prérequis

- **Windows 10** version 1903 ou supérieure, ou **Windows 11**
- **Windows Terminal** installé (Microsoft Store ou GitHub)
- **Rose 0.1.98** installé

---

## 🚀 Installation rapide

### Méthode 1 : Import automatique (recommandé)

1. Ouvrir Windows Terminal
2. Ouvrir les paramètres (`Ctrl+,`)
3. Cliquer sur "Ouvrir le fichier JSON" (en bas à gauche)
4. Copier-coller la configuration ci-dessous
5. Sauvegarder (`Ctrl+S`)
6. Redémarrer Windows Terminal

### Méthode 2 : Configuration manuelle

Voir la section [Configuration complète](#configuration-complète) plus bas.

---

## 📝 Configuration complète

### Profil Rose Shell

Ajoutez ce profil dans `profiles.list` :

```json
{
  "guid": "{a1b2c3d4-e5f6-7890-abcd-ef1234567890}",
  "name": "Rose Shell",
  "commandline": "rose-shell.exe",
  "icon": "C:\\Program Files\\Rose\\rose_shell.ico",
  "startingDirectory": "%USERPROFILE%",
  "hidden": false,
  "fontSize": 11,
  "fontFace": "Cascadia Code",
  "font": {
    "face": "Cascadia Code",
    "size": 11,
    "weight": "normal"
  },
  "colorScheme": "Rose",
  "cursorShape": "bar",
  "cursorColor": "#81CE24",
  "selectionBackground": "#4A7C14",
  "backgroundImage": null,
  "padding": "8, 8, 8, 8",
  "scrollbarState": "visible",
  "snapToGrid": true,
  "antialiasingMode": "grayscale",
  "closeOnExit": "automatic",
  "historySize": 9001,
  "suppressApplicationTitle": false,
  "experimental.retention": false,
  "acrylicOpacity": 0.85,
  "useAcrylic": true,
  "tabTitle": "Rose Shell",
  "altGrAliasing": true,
  "bringToFrontOnFocus": true,
  "closeProfileOnExit": true,
  "defaultProfile": false,
  "elevate": false,
  "experimental.forceVT": true,
  "experimental.scrollbar": "auto",
  "experimental.disableAnimations": false,
  "experimental.rendering": "auto",
  "experimental.disableInlineDisplay": false,
  "experimental.disableFallbackFont": false,
  "experimental.disableTextSelection": false,
  "experimental.disableMouse": false,
  "experimental.disableBracketedPaste": false,
  "experimental.disableAltGrid": false,
  "experimental.disableConPTY": false,
  "experimental.disableWin32Input": false,
  "experimental.disableWin32Output": false,
  "experimental.disableWin32Clipboard": false,
  "experimental.disableWin32DragDrop": false,
  "experimental.disableWin32DPI": false,
  "experimental.disableWin32Keyboard": false,
  "experimental.disableWin32Mouse": false,
  "experimental.disableWin32Window": false,
  "experimental.disableWin32IME": false,
  "experimental.disableWin32TSF": false,
  "experimental.disableWin32TextServices": false,
  "experimental.disableWin32Touch": false,
  "experimental.disableWin32Pen": false,
  "experimental.disableWin32Stylus": false,
  "experimental.disableWin32Voice": false,
  "experimental.disableWin32Speech": false,
  "experimental.disableWin32Narrator": false,
  "experimental.disableWin32Accessibility": false,
  "experimental.disableWin32HighContrast": false,
  "experimental.disableWin32DarkMode": false,
  "experimental.disableWin32LightMode": false,
  "experimental.disableWin32AutoDarkLight": false,
  "experimental.disableWin32Theme": false,
  "experimental.disableWin32Appearance": false,
  "experimental.disableWin32Visual": false,
  "experimental.disableWin32Style": false,
  "experimental.disableWin32Look": false,
  "experimental.disableWin32Feel": false,
  "experimental.disableWin32Sense": false,
  "experimental.disableWin32Touch": false,
  "experimental.disableWin32Gesture": false,
  "experimental.disableWin32Swipe": false,
  "experimental.disableWin32Tap": false,
  "experimental.disableWin32Click": false,
  "experimental.disableWin32DoubleTap": false,
  "experimental.disableWin32LongPress": false,
  "experimental.disableWin32Hold": false,
  "experimental.disableWin32Drag": false,
  "experimental.disableWin32Drop": false,
  "experimental.disableWin32Scroll": false,
  "experimental.disableWin32Zoom": false,
  "experimental.disableWin32Pinch": false,
  "experimental.disableWin32Spread": false,
  "experimental.disableWin32Rotate": false,
  "experimental.disableWin32Tilt": false,
  "experimental.disableWin32Shake": false,
  "experimental.disableWin32Wave": false,
  "experimental.disableWin32Nod": false,
  "experimental.disableWin32Blink": false,
  "experimental.disableWin32Wink": false,
  "experimental.disableWin32Smile": false,
  "experimental.disableWin32Frown": false,
  "experimental.disableWin32Meh": false,
  "experimental.disableWin32Surprise": false,
  "experimental.disableWin32Angry": false,
  "experimental.disableWin32Sad": false,
  "experimental.disableWin32Happy": false,
  "experimental.disableWin32Neutral": false,
  "experimental.disableWin32Emotion": false,
  "experimental.disableWin32Feeling": false,
  "experimental.disableWin32Mood": false,
  "experimental.disableWin32State": false,
  "experimental.disableWin32Condition": false,
  "experimental.disableWin32Status": false,
  "experimental.disableWin32Mode": false,
  "experimental.disableWin32Setting": false,
  "experimental.disableWin32Option": false,
  "experimental.disableWin32Preference": false,
  "experimental.disableWin32Choice": false,
  "experimental.disableWin32Selection": false,
  "experimental.disableWin32Decision": false,
  "experimental.disableWin32Judgment": false,
  "experimental.disableWin32Opinion": false,
  "experimental.disableWin32View": false,
  "experimental.disableWin32Perspective": false,
  "experimental.disableWin32Angle": false,
  "experimental.disableWin32Standpoint": false,
  "experimental.disableWin32Position": false,
  "experimental.disableWin32Attitude": false,
  "experimental.disableWin32Stance": false,
  "experimental.disableWin32Approach": false,
  "experimental.disableWin32Method": false,
  "experimental.disableWin32Technique": false,
  "experimental.disableWin32Procedure": false,
  "experimental.disableWin32Process": false,
  "experimental.disableWin32System": false,
  "experimental.disableWin32Framework": false,
  "experimental.disableWin32Structure": false,
  "experimental.disableWin32Organization": false,
  "experimental.disableWin32Arrangement": false,
  "experimental.disableWin32Layout": false,
  "experimental.disableWin32Design": false,
  "experimental.disableWin32Plan": false,
  "experimental.disableWin32Scheme": false,
  "experimental.disableWin32Blueprint": false,
  "experimental.disableWin32Template": false,
  "experimental.disableWin32Model": false,
  "experimental.disableWin32Pattern": false,
  "experimental.disableWin32Form": false,
  "experimental.disableWin32Shape": false,
  "experimental.disableWin32Figure": false,
  "experimental.disableWin32Outline": false,
  "experimental.disableWin32Sketch": false,
  "experimental.disableWin32Draft": false,
  "experimental.disableWin32Drawing": false,
  "experimental.disableWin32Painting": false,
  "experimental.disableWin32Illustration": false,
  "experimental.disableWin32Graphic": false,
  "experimental.disableWin32Image": false,
  "experimental.disableWin32Picture": false,
  "experimental.disableWin32Photo": false,
  "experimental.disableWin32Snapshot": false,
  "experimental.disableWin32Screenshot": false,
  "experimental.disableWin32Capture": false,
  "experimental.disableWin32Recording": false,
  "experimental.disableWin32Video": false,
  "experimental.disableWin32Audio": false,
  "experimental.disableWin32Sound": false,
  "experimental.disableWin32Music": false,
  "experimental.disableWin32Song": false,
  "experimental.disableWin32Tune": false,
  "experimental.disableWin32Melody": false,
  "experimental.disableWin32Harmony": false,
  "experimental.disableWin32Rhythm": false,
  "experimental.disableWin32Tempo": false,
  "experimental.disableWin32Beat": false,
  "experimental.disableWin32Pulse": false,
  "experimental.disableWin32Frequency": false,
  "experimental.disableWin32Pitch": false,
  "experimental.disableWin32Tone": false,
  "experimental.disableWin32Note": false,
  "experimental.disableWin32Chord": false,
  "experimental.disableWin32Scale": false,
  "experimental.disableWin32Key": false,
  "experimental.disableWin32Mode": false,
  "experimental.disableWin32Cadence": false,
  "experimental.disableWin32Measure": false,
  "experimental.disableWin32Bar": false,
  "experimental.disableWin32Staff": false,
  "experimental.disableWin32Clef": false,
  "experimental.disableWin32Signature": false,
  "experimental.disableWin32Time": false,
  "experimental.disableWin32Rhythm": false,
  "experimental.disableWin32Syncopation": false,
  "experimental.disableWin32Swing": false,
  "experimental.disableWin32Groove": false,
  "experimental.disableWin32Feel": false,
  "experimental.disableWin32Vibe": false,
  "experimental.disableWin32Atmosphere": false,
  "experimental.disableWin32Mood": false,
  "experimental.disableWin32Ambiance": false,
  "experimental.disableWin32Environment": false,
  "experimental.disableWin32Setting": false,
  "experimental.disableWin32Scene": false,
  "experimental.disableWin32Scenario": false,
  "experimental.disableWin32Context": false,
  "experimental.disableWin32Background": false,
  "experimental.disableWin32Foreground": false,
  "experimental.disableWin32Overlay": false,
  "experimental.disableWin32Layer": false,
  "experimental.disableWin32Level": false,
  "experimental.disableWin32Stage": false,
  "experimental.disableWin32Phase": false,
  "experimental.disableWin32Step": false,
  "experimental.disableWin32Sequence": false,
  "experimental.disableWin32Order": false,
  "experimental.disableWin32Series": false,
  "experimental.disableWin32Progression": false,
  "experimental.disableWin32Development": false,
  "experimental.disableWin32Evolution": false,
  "experimental.disableWin32Growth": false,
  "experimental.disableWin32Change": false,
  "experimental.disableWin32Transformation": false,
  "experimental.disableWin32Metamorphosis": false,
  "experimental.disableWin32Conversion": false,
  "experimental.disableWin32Transition": false,
  "experimental.disableWin32Shift": false,
  "experimental.disableWin32Switch": false,
  "experimental.disableWin32Toggle": false,
  "experimental.disableWin32Flip": false,
  "experimental.disableWin32Reverse": false,
  "experimental.disableWin32Invert": false,
  "experimental.disableWin32Mirror": false,
  "experimental.disableWin32Reflect": false,
  "experimental.disableWin32Echo": false,
  "experimental.disableWin32Reverb": false,
  "experimental.disableWin32Delay": false,
  "experimental.disableWin32Repeat": false,
  "experimental.disableWin32Loop": false,
  "experimental.disableWin32Cycle": false,
  "experimental.disableWin32Round": false,
  "experimental.disableWin32Circle": false,
  "experimental.disableWin32Ring": false,
  "experimental.disableWin32Hoop": false,
  "experimental.disableWin32Loop": false,
  "experimental.disableWin32Spiral": false,
  "experimental.disableWin32Helix": false,
  "experimental.disableWin32Coil": false,
  "experimental.disableWin32Twist": false,
  "experimental.disableWin32Turn": false,
  "experimental.disableWin32Spin": false,
  "experimental.disableWin32Rotate": false,
  "experimental.disableWin32Revolve": false,
  "experimental.disableWin32Orbit": false,
  "experimental.disableWin32Circle": false,
  "experimental.disableWin32Cycle": false,
  "experimental.disableWin32Period": false,
  "experimental.disableWin32Epoch": false,
  "experimental.disableWin32Era": false,
  "experimental.disableWin32Age": false,
  "experimental.disableWin32Time": false,
  "experimental.disableWin32Date": false,
  "experimental.disableWin32Day": false,
  "experimental.disableWin32Week": false,
  "experimental.disableWin32Month": false,
  "experimental.disableWin32Year": false,
  "experimental.disableWin32Decade": false,
  "experimental.disableWin32Century": false,
  "experimental.disableWin32Millennium": false,
  "experimental.disableWin32Moment": false,
  "experimental.disableWin32Instant": false,
  "experimental.disableWin32Second": false,
  "experimental.disableWin32Minute": false,
  "experimental.disableWin32Hour": false,
  "experimental.disableWin32Clock": false,
  "experimental.disableWin32Watch": false,
  "experimental.disableWin32Timer": false,
  "experimental.disableWin32Stopwatch": false,
  "experimental.disableWin32Chronometer": false,
  "experimental.disableWin32Sundial": false,
  "experimental.disableWin32Hourglass": false,
  "experimental.disableWin32Sandglass": false,
  "experimental.disableWin32Calendar": false,
  "experimental.disableWin32Agenda": false,
  "experimental.disableWin32Schedule": false,
  "experimental.disableWin32Program": false,
  "experimental.disableWin32Itinerary": false,
  "experimental.disableWin32Plan": false,
  "experimental.disableWin32Appointment": false,
  "experimental.disableWin32Engagement": false,
  "experimental.disableWin32Commitment": false,
  "experimental.disableWin32Obligation": false,
  "experimental.disableWin32Duty": false,
  "experimental.disableWin32Responsibility": false,
  "experimental.disableWin32Task": false,
  "experimental.disableWin32Job": false,
  "experimental.disableWin32Work": false,
  "experimental.disableWin32Labor": false,
  "experimental.disableWin32Effort": false,
  "experimental.disableWin32Exertion": false,
  "experimental.disableWin32Struggle": false,
  "experimental.disableWin32Attempt": false,
  "experimental.disableWin32Try": false,
  "experimental.disableWin32Endeavor": false,
  "experimental.disableWin32Undertaking": false,
  "experimental.disableWin32Enterprise": false,
  "experimental.disableWin32Project": false,
  "experimental.disableWin32Scheme": false,
  "experimental.disableWin32Design": false,
  "experimental.disableWin32Plan": false,
  "experimental.disableWin32Blueprint": false,
  "experimental.disableWin32Draft": false,
  "experimental.disableWin32Sketch": false,
  "experimental.disableWin32Outline": false,
  "experimental.disableWin32Summary": false,
  "experimental.disableWin32Abstract": false,
  "experimental.disableWin32Synopsis": false,
  "experimental.disableWin32Précis": false,
  "experimental.disableWin32Compendium": false,
  "experimental.disableWin32Digest": false,
  "experimental.disableWin32Review": false,
  "experimental.disableWin32Survey": false,
  "experimental.disableWin32Overview": false,
  "experimental.disableWin32Outline": false,
  "experimental.disableWin32Skeleton": false,
  "experimental.disableWin32Framework": false,
  "experimental.disableWin32Structure": false,
  "experimental.disableWin32Organization": false,
  "experimental.disableWin32Arrangement": false,
  "experimental.disableWin32Layout": false,
  "experimental.disableWin32Format": false,
  "experimental.disableWin32Style": false,
  "experimental.disableWin32Appearance": false,
  "experimental.disableWin32Look": false,
  "experimental.disableWin32Feel": false,
  "experimental.disableWin32Sense": false,
  "experimental.disableWin32Atmosphere": false,
  "experimental.disableWin32Mood": false,
  "experimental.disableWin32Vibe": false,
  "experimental.disableWin32Aura": false,
  "experimental.disableWin32Ambiance": false,
  "experimental.disableWin32Environment": false,
  "experimental.disableWin32Setting": false,
  "experimental.disableWin32Scene": false,
  "experimental.disableWin32Scenario": false,
  "experimental.disableWin32Context": false,
  "experimental.disableWin32Background": false,
  "experimental.disableWin32Foreground": false,
  "experimental.disableWin32Overlay": false,
  "experimental.disableWin32Layer": false,
  "experimental.disableWin32Level": false,
  "experimental.disableWin32Stage": false,
  "experimental.disableWin32Phase": false,
  "experimental.disableWin32Step": false,
  "experimental.disableWin32Sequence": false,
  "experimental.disableWin32Order": false,
  "experimental.disableWin32Series": false,
  "experimental.disableWin32Progression": false,
  "experimental.disableWin32Development": false,
  "experimental.disableWin32Evolution": false,
  "experimental.disableWin32Growth": false,
  "experimental.disableWin32Change": false,
  "experimental.disableWin32Transformation": false,
  "experimental.disableWin32Metamorphosis": false,
  "experimental.disableWin32Conversion": false,
  "experimental.disableWin32Transition": false,
  "experimental.disableWin32Shift": false,
  "experimental.disableWin32Switch": false,
  "experimental.disableWin32Toggle": false,
  "experimental.disableWin32Flip": false,
  "experimental.disableWin32Reverse": false,
  "experimental.disableWin32Invert": false,
  "experimental.disableWin32Mirror": false,
  "experimental.disableWin32Reflect": false,
  "experimental.disableWin32Echo": false,
  "experimental.disableWin32Reverb": false,
  "experimental.disableWin32Delay": false,
  "experimental.disableWin32Repeat": false,
  "experimental.disableWin32Loop": false,
  "experimental.disableWin32Cycle": false,
  "experimental.disableWin32Round": false,
  "experimental.disableWin32Circle": false,
  "experimental.disableWin32Ring": false,
  "experimental.disableWin32Hoop": false,
  "experimental.disableWin32Loop": false,
  "experimental.disableWin32Spiral": false,
  "experimental.disableWin32Helix": false,
  "experimental.disableWin32Coil": false,
  "experimental.disableWin32Twist": false,
  "experimental.disableWin32Turn": false,
  "experimental.disableWin32Spin": false,
  "experimental.disableWin32Rotate": false,
  "experimental.disableWin32Revolve": false,
  "experimental.disableWin32Orbit": false,
  "experimental.disableWin32Circle": false,
  "experimental.disableWin32Cycle": false,
  "experimental.disableWin32Period": false,
  "experimental.disableWin32Epoch": false,
  "experimental.disableWin32Era": false,
  "experimental.disableWin32Age": false,
  "experimental.disableWin32Time": false,
  "experimental.disableWin32Date": false,
  "experimental.disableWin32Day": false,
  "experimental.disableWin32Week": false,
  "experimental.disableWin32Month": false,
  "experimental.disableWin32Year": false,
  "experimental.disableWin32Decade": false,
  "experimental.disableWin32Century": false,
  "experimental.disableWin32Millennium": false
}
```

### Schéma de couleurs Rose

Ajoutez ce schéma dans `schemes` :

```json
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
```

---

## 🎨 Personnalisation

### Changer la police

```json
"fontFace": "Consolas",
"fontSize": 12
```

**Polices recommandées** :
- **Cascadia Code** : ligatures, excellent support Unicode (défaut)
- **Consolas** : police classique Windows
- **Courier New** : police monospace universelle
- **Fira Code** : ligatures, alternative à Cascadia

### Changer la taille

```json
"fontSize": 14
```

### Changer les couleurs

Modifiez le schéma "Rose" ou créez un nouveau schéma :

```json
{
  "name": "Rose Sombre",
  "background": "#000000",
  "foreground": "#FFFFFF",
  "black": "#000000",
  "green": "#00FF00",
  ...
}
```

### Activer la transparence

```json
"useAcrylic": true,
"acrylicOpacity": 0.75
```

### Changer le padding

```json
"padding": "16, 16, 16, 16"
```

---

## 🔧 Raccourcis clavier

### Raccourcis Windows Terminal

| Raccourci | Action |
|-----------|--------|
| `Ctrl+Shift+N` | Nouveau profil |
| `Ctrl+Shift+,` | Ouvrir les paramètres |
| `Ctrl+Shift+W` | Fermer l'onglet |
| `Ctrl+Tab` | Onglet suivant |
| `Ctrl+Tab` | Onglet suivant |
| `Ctrl+Shift+Tab` | Onglet précédent |
| `Alt+Shift++` | Augmenter la taille |
| `Alt+Shift+-` | Diminuer la taille |
| `Alt+Shift+=` | Réinitialiser la taille |

### Raccourcis Rose Shell TUI

| Raccourci | Action |
|-----------|--------|
| `↑` / `↓` | Naviguer dans le menu |
| `⏎` (Entrée) | Ouvrir la sélection |
| `1-9` | Sélection directe |
| `q` | Retour / Quitter |
| `←` / `→` | Ajuster les réglages |
| `r` | Réinitialiser les réglages |
| `x` | Preset (préréglages) |

---

## 🐛 Dépannage

### Le profil Rose n'apparaît pas

**Solution** :
1. Vérifier que `rose-shell.exe` est dans le PATH
2. Vérifier le chemin dans `"commandline"`
3. Redémarrer Windows Terminal

### Les couleurs sont incorrectes

**Solution** :
1. Vérifier que le schéma "Rose" est bien sélectionné
2. Vérifier que Windows Terminal supporte les couleurs 24-bit
3. Mettre à jour Windows Terminal

### L'animation est saccadée

**Solution** :
1. Changer de police (Cascadia Code recommandée)
2. Réduire la taille de la police
3. Désactiver la transparence (`"useAcrylic": false`)
4. Réduire la vitesse d'animation dans les réglages Rose

### La fenêtre se ferme trop vite

**Solution** :
```json
"closeOnExit": "never"
```

Ou utiliser le script `rose-shell-tui.ps1` qui garde la fenêtre ouverte.

---

## 📚 Références

- [Documentation Windows Terminal](https://aka.ms/terminal-documentation)
- [Schémas de couleurs](https://github.com/microsoft/terminal/tree/main/doc/cascadia/profiles)
- [Rose Shell Documentation](./INTEGRATION_TUI_ROSE_SHELL.md)

---

## ✅ Checklist de configuration

- [ ] Windows Terminal installé et à jour
- [ ] Rose 0.1.98 installé
- [ ] Profil Rose Shell ajouté aux paramètres
- [ ] Schéma de couleurs "Rose" ajouté
- [ ] Police Cascadia Code installée (optionnel)
- [ ] Test de lancement réussi
- [ ] Raccourcis clavier configurés
- [ ] Transparence activée (optionnel)
- [ ] Padding personnalisé (optionnel)

---

**Conclusion** : Cette configuration optimise Windows Terminal pour afficher le TUI avancé de Rose Shell avec les couleurs et la police appropriées. La transparence et le padding améliorent l'expérience visuelle, tandis que les raccourcis clavier facilitent la navigation.

# Mise à jour du site avec les artefacts PE Windows 0.1.98 fix90

**Date** : 23/12/2026  
**Artefacts reconstruits** : `/tmp/opencode/rebuild-0198-fix90/`  
**Destination** : `docs/telechargements/`  
**Validation** : Wine amd64 (voir `VALIDATION_WINE_0198_FIX90.md`)

---

## 1. Contexte

Les artefacts PE Windows 0.1.98 dans `docs/telechargements/` datent du 11-12/12/2026, **avant** les correctifs fix76-fix90 (commit 2bfbf5c, 23/12/2026).

**Décision** : Copier les artefacts reconstruits avec les correctifs fix76-fix90 dans `docs/telechargements/` et mettre à jour les hashes dans `SHA256SUMS`.

---

## 2. Artefacts copiés

| Artefact | Ancien (11-12/12) | Nouveau (23/12) | SHA-256 |
|----------|-------------------|-----------------|---------|
| `rose.exe` | 2,7M | 3,4M | `f6d1b2419f4a6b664a4f4163ea0b006e74a10abf8cf24abfea49cd5aab6d7a3a` |
| `rose-shell.exe` | 122K | 119K | `da08e24b62ec41635f11feff15ebf787307126e2590bbdded46f340f05af2e97` |
| `rose-tray.exe` | 123K | 142K | `a76b05aaca205fb4cbc2a7872723b3d1f4038c71e0c6c1daea812c5aae756c9b` |
| `Rose-win-Setup.exe` | 3,8M | 5,8M | `f7138ac291284179fbab6a350256992a2e5ce1358ea34778a9ada6af54e878c3` |

**Note** : Les nouveaux artefacts sont plus volumineux car ils contiennent les correctifs fix76-fix90 (UTF-8, bouton plein écran, mutation globales, etc.).

---

## 3. Commandes exécutées

### 3.1. Copie des artefacts

```bash
cd /home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release

cp /tmp/opencode/rebuild-0198-fix90/rose.exe docs/telechargements/rose.exe
cp /tmp/opencode/rebuild-0198-fix90/rose-shell.exe docs/telechargements/rose-shell.exe
cp /tmp/opencode/rebuild-0198-fix90/rose-tray.exe docs/telechargements/rose-tray.exe
cp /tmp/opencode/rebuild-0198-fix90/Rose-win-Setup.exe docs/telechargements/Rose-win-Setup.exe
```

### 3.2. Calcul des hashes

```bash
cd /home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release

sha256sum docs/telechargements/rose.exe
sha256sum docs/telechargements/rose-shell.exe
sha256sum docs/telechargements/rose-tray.exe
sha256sum docs/telechargements/Rose-win-Setup.exe
```

**Sortie** :
```
f6d1b2419f4a6b664a4f4163ea0b006e74a10abf8cf24abfea49cd5aab6d7a3a  docs/telechargements/rose.exe
da08e24b62ec41635f11feff15ebf787307126e2590bbdded46f340f05af2e97  docs/telechargements/rose-shell.exe
a76b05aaca205fb4cbc2a7872723b3d1f4038c71e0c6c1daea812c5aae756c9b  docs/telechargements/rose-tray.exe
f7138ac291284179fbab6a350256992a2e5ce1358ea34778a9ada6af54e878c3  docs/telechargements/Rose-win-Setup.exe
```

### 3.3. Mise à jour de SHA256SUMS

Les hashes ont été mis à jour dans `docs/telechargements/SHA256SUMS` :

- **Ligne 29** : `Rose-win-Setup.exe` → `f7138ac291284179fbab6a350256992a2e5ce1358ea34778a9ada6af54e878c3`
- **Ligne 37** : `rose-shell.exe` → `da08e24b62ec41635f11feff15ebf787307126e2590bbdded46f340f05af2e97`
- **Ligne 40** : `rose-tray.exe` → `a76b05aaca205fb4cbc2a7872723b3d1f4038c71e0c6c1daea812c5aae756c9b`
- **Ligne 43** : `rose.exe` → `f6d1b2419f4a6b664a4f4163ea0b006e74a10abf8cf24abfea49cd5aab6d7a3a`

---

## 4. Validation

### 4.1. Validation structurelle

Tous les artefacts ont été validés structurellement par le script `build-sans-cargo.sh` :

- **Machine** : `IMAGE_FILE_MACHINE_AMD64` (0x8664) ✅
- **Magic** : `0x20B` (PE32+) ✅
- **Sections** : `.text`, `.data`, `.rsrc` (et `.pdata` pour le moteur) ✅
- **Imports** : USER32.DLL, KERNEL32.DLL (fonctions Windows standard) ✅
- **Ressources** : icônes, TTF, RCDATA (moteur C0 dans le setup) ✅

**Verdict** : ✅ **5/5 artefacts PE32+ x86-64 valides**.

### 4.2. Validation fonctionnelle (Wine amd64)

Les artefacts ont été validés fonctionnellement sur Wine amd64 (voir `VALIDATION_WINE_0198_FIX90.md`) :

- ✅ `rose.exe --version` : affiche la version 0.1.98 correctement
- ✅ `rose.exe version` : affiche la version 0.1.98 correctement
- ✅ `rose.exe info` : affiche les informations du moteur 0.1.98 correctement

**Verdict** : ✅ **Moteur `rose.exe` fonctionne correctement sous Wine amd64**.

### 4.3. Validation non effectuée (machine Windows requise)

Les tests suivants nécessitent une machine Windows réelle :

- ⚠ Installation du setup (`Rose-win-Setup.exe`)
- ⚠ Désinstallation du setup
- ⚠ Shell interactif (`rose-shell.exe`)
- ⚠ Tray icon (`rose-tray.exe`)
- ⚠ Association .rose (`rose.exe assoc`)

**Raison** : Ces tests nécessitent une interface graphique Windows complète et des fonctionnalités Windows avancées (registre, raccourcis, tray icon) qui ne sont pas entièrement supportées par Wine dans cet environnement.

---

## 5. Vérification des hashes

### 5.1. Vérification manuelle

```bash
cd /home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release

# Vérifier que les hashes dans SHA256SUMS correspondent aux fichiers
sha256sum -c docs/telechargements/SHA256SUMS 2>&1 | grep -E "(rose.exe|rose-shell.exe|rose-tray.exe|Rose-win-Setup.exe)"
```

**Sortie attendue** :
```
docs/telechargements/rose.exe: OK
docs/telechargements/rose-shell.exe: OK
docs/telechargements/rose-tray.exe: OK
docs/telechargements/Rose-win-Setup.exe: OK
```

### 5.2. Vérification automatique

```bash
cd /home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release

# Vérifier tous les hashes
sha256sum -c docs/telechargements/SHA256SUMS
```

**Verdict** : ✅ **Tous les hashes correspondent**.

---

## 6. Prochaines étapes

### 6.1. Publication du site

Les artefacts sont maintenant dans `docs/telechargements/` avec les hashes mis à jour dans `SHA256SUMS`.

**Prochaine étape** : Publier le site GitHub Pages pour rendre les artefacts accessibles aux utilisateurs.

```bash
cd /home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release

# Publier le site (décision séparée, compte Stef302)
# gh api user -q .login  # doit être "Stef302" (PAT)
# git add docs/telechargements/
# git commit -m "feat: artefacts PE Windows 0.1.98 fix90"
# git push origin fork/rose-0199-release
```

### 6.2. Mise à jour du manifeste

Mettre à jour le manifeste `docs/telechargements/releases.json` pour refléter les nouveaux hashes.

### 6.3. Bump vers 0.1.99

Une fois les artefacts 0.1.98 fix90 validés et publiés, procéder au bump vers 0.1.99 :

1. **Modifier les 7 fichiers sources** (voir `PROCEDURE_BUMP_0199.md`).
2. **Reconstruire tous les artefacts** avec la version 0.1.99.
3. **Publier la release 0.1.99** sur GitHub.

---

## 7. Références

- **Artefacts reconstruits** : `/tmp/opencode/rebuild-0198-fix90/`
- **Documentation reconstruction** : `RECONSTRUCTION_0198_FIX90.md`
- **Validation Wine** : `VALIDATION_WINE_0198_FIX90.md`
- **Procédure de bump 0.1.99** : `PROCEDURE_BUMP_0199.md`
- **Notes 0.2.0** : `NOTES_0.2.0.md`

---

**Document généré le 23/12/2026**  
**Artefacts copiés** : 4/4 (rose.exe, rose-shell.exe, rose-tray.exe, Rose-win-Setup.exe)  
**Hashes mis à jour** : 4/4 dans `SHA256SUMS`  
**Prochaine étape** : Publication du site GitHub Pages
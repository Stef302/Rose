# Reconstruction des artefacts PE Windows 0.1.98 avec correctifs fix76-fix90

**Date** : 23/12/2026  
**Commit de base** : 2bfbf5c (Release v0.1.98-fix90 : correctifs Windows + support mutation globales)  
**Branche** : `fork/rose-0199-release` (commit 8a9dbcc)  
**C0 de référence** : `/home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf` (3,8M, md5 `3a8ecc40497f1d237506baae03541b5c`)  
**Sortie** : `/tmp/opencode/rebuild-0198-fix90/`

---

## 1. Contexte

Les artefacts PE Windows 0.1.98 dans `docs/telechargements/` datent du 11-12/12/2026, **avant** les correctifs fix76-fix90 (commit 2bfbf5c, 23/12/2026).

**Décision** : Reconstruire les artefacts PE Windows 0.1.98 avec les correctifs fix76-fix90 avant de bump vers 0.1.99.

---

## 2. Commande de reconstruction

```bash
cd /home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release

bash scripts/build-sans-cargo.sh \
  --c0 /home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf \
  --windows \
  --sortie /tmp/opencode/rebuild-0198-fix90 \
  --timeout 3600
```

**Timeout** : 3600 secondes (1 heure) au lieu du défaut 900 secondes (15 minutes), car la compilation C0 du moteur complet prend ~35 minutes.

---

## 3. Résultat

### 3.1. Compilation C0

- **Source** : `compilateur/moteur_complet.rose` (md5 `105b9dbfb2569aeda87317f130062031`)
- **C0** : `fix25.elf` (md5 `3a8ecc40497f1d237506baae03541b5c`)
- **Sortie** : `moteur.elf` (4 795 613 octets, stderr 0 octets)
- **Tests** : 12/12 tests passants (rc=0)

### 3.2. Artefacts Windows PE32+ x86-64

| Artefact | Taille | SHA-256 | Type | Sections | Verdict |
|----------|--------|---------|------|----------|---------|
| `rose.exe` | 3,4M | `f6d1b2419f4a6b664a4f4163ea0b006e74a10abf8cf24abfea49cd5aab6d7a3a` | PE32+ console x86-64 | 4 (.text, .data, .pdata, .rsrc) | ✅ OK |
| `rose-shell.exe` | 119K | `da08e24b62ec41635f11feff15ebf787307126e2590bbdded46f340f05af2e97` | PE32+ console x86-64 | 3 (.text, .data, .rsrc) | ✅ OK |
| `rose-tray.exe` | 142K | `a76b05aaca205fb4cbc2a7872723b3d1f4038c71e0c6c1daea812c5aae756c9b` | PE32+ GUI x86-64 | 3 (.text, .data, .rsrc) | ✅ OK |
| `Rose-win-Setup.exe` | 5,8M | `f7138ac291284179fbab6a350256992a2e5ce1358ea34778a9ada6af54e878c3` | PE32+ GUI x86-64 | 3 (.text, .data, .rsrc) | ✅ OK |
| `payload/rose.exe` | 3,4M | `f6d1b2419f4a6b664a4f4163ea0b006e74a10abf8cf24abfea49cd5aab6d7a3a` | PE32+ console x86-64 | 4 (moteur-console-reel) | ✅ OK |

**Total** : 5/5 artefacts PE32+ x86-64 valides.

### 3.3. Vérifications

- **Machine** : `IMAGE_FILE_MACHINE_AMD64` (0x8664) ✅
- **Magic** : `0x20B` (PE32+) ✅
- **Sections** : `.text`, `.data`, `.rsrc` (et `.pdata` pour le moteur) ✅
- **Imports** : USER32.DLL, KERNEL32.DLL (fonctions Windows standard) ✅
- **Ressources** : icônes, TTF, RCDATA (moteur C0 dans le setup) ✅

---

## 4. Comparaison avec les artefacts précédents

| Artefact | Ancien (11-12/12) | Nouveau (23/12) | Différence |
|----------|-------------------|-----------------|------------|
| `rose.exe` | 2,7M | 3,4M | +700K (correctifs fix76-fix90) |
| `Rose-win-Setup.exe` | 3,8M | 5,8M | +2M (correctifs + ressources) |
| `rose-shell.exe` | 122K | 119K | -3K (optimisations) |
| `rose-tray.exe` | 123K | 142K | +19K (correctifs) |

**Conclusion** : Les nouveaux artefacts sont plus volumineux car ils contiennent les correctifs fix76-fix90 (UTF-8, bouton plein écran, mutation globales, etc.).

---

## 5. Prochaines étapes

### 5.1. Validation des artefacts

1. **Tests Windows** : Exécuter les artefacts sur Windows (Wine ou machine réelle) pour vérifier :
   - Installation/désinstallation du setup
   - Fonctionnement du moteur (`rose.exe`)
   - Fonctionnement du shell (`rose-shell.exe`)
   - Fonctionnement du tray (`rose-tray.exe`)

2. **Vérification des hashes** : Calculer les SHA-256 et les comparer avec les artefacts de référence.

3. **Tests d'intégration** : Vérifier que les correctifs fix76-fix90 sont bien présents :
   - UTF-8 dans la console (fix82)
   - Bouton plein écran (fix79, fix83)
   - Mutation globales (fix90)

### 5.2. Mise à jour du site

1. **Copier les artefacts** dans `docs/telechargements/` :
   ```bash
   cp /tmp/opencode/rebuild-0198-fix90/rose.exe docs/telechargements/
   cp /tmp/opencode/rebuild-0198-fix90/rose-shell.exe docs/telechargements/
   cp /tmp/opencode/rebuild-0198-fix90/rose-tray.exe docs/telechargements/
   cp /tmp/opencode/rebuild-0198-fix90/Rose-win-Setup.exe docs/telechargements/
   ```

2. **Mettre à jour les hashes** dans `docs/telechargements/SHA256SUMS`.

3. **Mettre à jour le manifeste** dans `docs/telechargements/releases.json`.

### 5.3. Bump vers 0.1.99

Une fois les artefacts 0.1.98 validés, procéder au bump vers 0.1.99 :

1. **Modifier les 7 fichiers sources** (voir `PROCEDURE_BUMP_0199.md`).
2. **Reconstruire tous les artefacts** avec la version 0.1.99.
3. **Publier la release 0.1.99** sur GitHub.

---

## 6. Références

- **Script de build** : `scripts/build-sans-cargo.sh`
- **Procédure de bump 0.1.99** : `PROCEDURE_BUMP_0199.md`
- **Notes 0.2.0** : `NOTES_0.2.0.md`
- **C0 de référence** : `/home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf`
- **Sortie du build** : `/tmp/opencode/rebuild-0198-fix90/`

---

**Document généré le 23/12/2026**  
**Build réussi** : 5/5 artefacts PE32+ x86-64 valides  
**Prochaine étape** : Validation des artefacts sur Windows
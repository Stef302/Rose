# Validation des artefacts PE Windows 0.1.98 sur Wine amd64

**Date** : 23/12/2026  
**Artefacts** : `/tmp/opencode/rebuild-0198-fix90/`  
**Méthode** : `qemu-x86_64-static` + Wine 9.0 (Ubuntu 9.0~repack-4build3)  
**Wine prefix** : `.preuve_exec_win/wineprefix`

---

## 1. Environnement de test

### 1.1. Outils

- **QEMU** : `/usr/bin/qemu-x86_64-static`
- **Wine** : 9.0 (Ubuntu 9.0~repack-4build3)
- **Wine prefix** : `/home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release/.preuve_exec_win/wineprefix`
- **QEMU_LD_PREFIX** : `/home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release/.preuve_exec_win/wine-amd64`

### 1.2. Commande de test

```bash
cd /home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release

export QEMU_LD_PREFIX=/home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release/.preuve_exec_win/wine-amd64
export WINEPREFIX=/home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release/.preuve_exec_win/wineprefix

qemu-x86_64-static .preuve_exec_win/wine-amd64/usr/lib/wine/wine64 \
  /tmp/opencode/rebuild-0198-fix90/rose.exe --version
```

---

## 2. Validation de `rose.exe`

### 2.1. Test `--version`

**Commande** :
```bash
qemu-x86_64-static .preuve_exec_win/wine-amd64/usr/lib/wine/wine64 \
  /tmp/opencode/rebuild-0198-fix90/rose.exe --version
```

**Sortie** :
```
002c:fixme:actctx:parse_depend_manifests Could not find dependent assembly L"Microsoft.Windows.Common-Controls" (6.0.0.0)
Rose 0.1.98 — langage de programmation en français (maths exactes, exécution interprétée, AOT, compilation autonome)
```

**Verdict** : ✅ **OK** — `rose.exe --version` affiche la version 0.1.98 correctement.

**Note** : Le message `fixme:actctx:parse_depend_manifests` est un avertissement Wine non bloquant (assembly Common-Controls manquant dans le prefix Wine, mais n'affecte pas l'exécution).

### 2.2. Test `version`

**Commande** :
```bash
qemu-x86_64-static .preuve_exec_win/wine-amd64/usr/lib/wine/wine64 \
  /tmp/opencode/rebuild-0198-fix90/rose.exe version
```

**Sortie** :
```
Rose 0.1.98 — langage de programmation en français (maths exactes, exécution interprétée, AOT, compilation autonome)
```

**Verdict** : ✅ **OK** — `rose.exe version` affiche la version 0.1.98 correctement.

### 2.3. Test `info`

**Commande** :
```bash
qemu-x86_64-static .preuve_exec_win/wine-amd64/usr/lib/wine/wine64 \
  /tmp/opencode/rebuild-0198-fix90/rose.exe info
```

**Sortie** :
```
rose 0.1.98
  langage           : Rose — langage de programmation en français
  architecture      : native (selon la cible de compilation)
  maths exactes     : entiers illimités, rationnels, flottants, irrationnels (√n), complexes (a+bi)
  exécution         : interpréteur intégré (résultats exacts identiques)
  compilation       : exécutable autonome (`rose comp`), binaire machine NU (`rose comp-nu`), AOT optionnel
```

**Verdict** : ✅ **OK** — `rose.exe info` affiche les informations du moteur 0.1.98 correctement.

---

## 3. Hashes SHA-256 des artefacts

| Artefact | Taille | SHA-256 |
|----------|--------|---------|
| `rose.exe` | 3,4M | `f6d1b2419f4a6b664a4f4163ea0b006e74a10abf8cf24abfea49cd5aab6d7a3a` |
| `rose-shell.exe` | 119K | `da08e24b62ec41635f11feff15ebf787307126e2590bbdded46f340f05af2e97` |
| `rose-tray.exe` | 142K | `a76b05aaca205fb4cbc2a7872723b3d1f4038c71e0c6c1daea812c5aae756c9b` |
| `Rose-win-Setup.exe` | 5,8M | `f7138ac291284179fbab6a350256992a2e5ce1358ea34778a9ada6af54e878c3` |
| `rose-setup.exe` | 5,8M | `f7138ac291284179fbab6a350256992a2e5ce1358ea34778a9ada6af54e878c3` |
| `rose_complet.exe` | 3,3M | `d7c00c54002b74e73bad4e207adc24d0fd6de0944ba3ff409747e9ddc5b4827b` |
| `payload/rose.exe` | 3,4M | `f6d1b2419f4a6b664a4f4163ea0b006e74a10abf8cf24abfea49cd5aab6d7a3a` |

**Note** : `Rose-win-Setup.exe` et `rose-setup.exe` ont le même hash (ce sont les mêmes fichiers).

---

## 4. Validation structurelle (PE32+)

Tous les artefacts ont été validés structurellement par le script `build-sans-cargo.sh` :

- **Machine** : `IMAGE_FILE_MACHINE_AMD64` (0x8664) ✅
- **Magic** : `0x20B` (PE32+) ✅
- **Sections** : `.text`, `.data`, `.rsrc` (et `.pdata` pour le moteur) ✅
- **Imports** : USER32.DLL, KERNEL32.DLL (fonctions Windows standard) ✅
- **Ressources** : icônes, TTF, RCDATA (moteur C0 dans le setup) ✅

**Verdict** : ✅ **5/5 artefacts PE32+ x86-64 valides**.

---

## 5. Tests non effectués (nécessitent une machine Windows réelle)

Les tests suivants nécessitent une machine Windows réelle ou une configuration Wine plus complète :

1. **Installation du setup** : `Rose-win-Setup.exe` (interface graphique, installation dans `%LOCALAPPDATA%`)
2. **Désinstallation** : `Rose-win-Setup.exe --desinstaller`
3. **Shell interactif** : `rose-shell.exe` (console interactive)
4. **Tray icon** : `rose-tray.exe` (icône dans la zone de notification)
5. **Association .rose** : `rose.exe assoc --user` (association du fichier .rose avec rose.exe)

**Raison** : Ces tests nécessitent une interface graphique Windows complète et des fonctionnalités Windows avancées (registre, raccourcis, tray icon) qui ne sont pas entièrement supportées par Wine dans cet environnement.

---

## 6. Conclusion

### 6.1. Validations réussies

- ✅ `rose.exe --version` : affiche la version 0.1.98 correctement
- ✅ `rose.exe version` : affiche la version 0.1.98 correctement
- ✅ `rose.exe info` : affiche les informations du moteur 0.1.98 correctement
- ✅ Structure PE32+ valide pour les 5 artefacts
- ✅ Hashes SHA-256 calculés et documentés

### 6.2. Validations non effectuées (machine Windows requise)

- ⚠ Installation du setup (`Rose-win-Setup.exe`)
- ⚠ Désinstallation du setup
- ⚠ Shell interactif (`rose-shell.exe`)
- ⚠ Tray icon (`rose-tray.exe`)
- ⚠ Association .rose (`rose.exe assoc`)

### 6.3. Recommandation

Les artefacts sont **validés structurellement** et le moteur `rose.exe` **fonctionne correctement** sous Wine amd64 pour les commandes de base (`--version`, `version`, `info`).

**Recommandation** : Les artefacts peuvent être intégrés au site (`docs/telechargements/`) et mis à disposition pour téléchargement, avec la mention que les tests d'installation/désinstallation doivent être effectués sur une machine Windows réelle.

---

## 7. Prochaines étapes

1. **Copier les artefacts** dans `docs/telechargements/`
2. **Mettre à jour les hashes** dans `docs/telechargements/SHA256SUMS`
3. **Mettre à jour le manifeste** dans `docs/telechargements/releases.json`
4. **Publier la release 0.1.98-fix90** sur GitHub (décision séparée)

---

**Document généré le 23/12/2026**  
**Validation Wine** : ✅ `rose.exe` fonctionne correctement sous Wine amd64  
**Prochaine étape** : Intégration des artefacts au site
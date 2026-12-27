# Procédure de bump vers Rose 0.1.99

**Date** : 23/12/2026  
**Branche** : `fork/rose-0199-release` (créée depuis `fork/rose-0198-release` commit 2bfbf5c)  
**Statut** : Préparation — les artefacts ne seront reconstruits qu'après stabilisation

---

## 1. Contexte

La version 0.1.98 est stabilisée avec les correctifs fix76-fix90 (commit 2bfbf5c, 23/12/2026).  
Les artefacts PE Windows dans `docs/telechargements/` datent du 11-12/12/2026, **avant** ces correctifs.

**Décision du 23/12/2026** : Créer directement la branche 0.1.99 et reconstruire tous les artefacts **après stabilisation**.

### Décision : Attendre la stabilisation

**Le bump vers 0.1.99 se fera après la stabilisation, pas maintenant.**

**Raisons** :
1. Les correctifs fix76-fix90 sont déjà dans le commit actuel (2bfbf5c, 23/12/2026)
2. Les artefacts PE 0.1.98 dans `docs/telechargements/` datent du 11-12/12/2026, **avant** ces correctifs
3. Il faut reconstruire tous les artefacts avec les correctifs récents avant de bump vers 0.1.99
4. La branche `fork/rose-0199-release` est créée et la procédure est documentée, mais les 7 fichiers sources ne seront pas modifiés avant la stabilisation

**Critères de stabilisation pour 0.1.99** :
- ✅ Build réussi : moteur ELF/PE compilé par C0 sans erreur
- ✅ Tests passants : corpus 141/141, oracles, point fixe maintenu
- ✅ Artefacts validés : SHA-256 calculés sur les binaires finaux (pas recopiés)
- ✅ Setup fonctionnel : installation/désinstallation testées sur Windows
- ✅ Identité GitHub vérifiée : compte Stef302 (PAT), pas clausake (CLI)

**Prochaines étapes** :
1. **Stabiliser 0.1.98** : reconstruire les artefacts PE avec les correctifs fix76-fix90
2. **Valider les artefacts** : tests, checksums, installation Windows
3. **Bump vers 0.1.99** : modifier les 7 fichiers sources (section 3.1)
4. **Reconstruire tous les artefacts** : ELF, PE, WASM, APK, VSIX, skill
5. **Publier 0.1.99** : release GitHub, site, skill Rose-skill
6. **Commencer 0.2.0** : launcher en Rose (voir `NOTES_0.2.0.md`)

---

## 2. Fichiers sources avec version "0.1.98" en dur

Le script `scripts/release-0199.sh` vérifie la présence de la version "0.1.99" dans **7 fichiers sources** :

| Fichier | Motif attendu | Ligne |
|---------|---------------|-------|
| `rose/Cargo.toml` | `version = "0.1.99"` | 3 |
| `compilateur/moteur_complet.rose` | `Rose 0.1.99` | 15429, 15550, 15551, 15553 |
| `compilateur/emetteur_wasm.rose` | `$version = "0.1.99"` | 871 |
| `vscode-rose/package.json` | `"version": "0.1.99"` | 5 |
| `android/app/src/main/assets/rose/app.js` | `CLI Rose 0.1.99` | 1019 |
| `android/app/src/main/res/values/strings.xml` | `raw.githubusercontent.com/Stef302/Rose/v0.1.99/docs/telechargements/SHA256SUMS` | 48 |
| `android-rose/pont.js` | `raw.githubusercontent.com/Stef302/Rose/v0.1.99/docs/telechargements/SHA256SUMS` | 41 |

**Fichiers supplémentaires** (non vérifiés par le script mais à mettre à jour) :

| Fichier | Contenu actuel | Action |
|---------|----------------|--------|
| `docs/telechargements/VERSION` | `0.1.98` | Remplacer par `0.1.99` |
| `docs/telechargements/releases.json` | Références `0.1.98` | Ajouter entrée `0.1.99` |
| `docs/outils/flasher/js/catalogue.js` | `versionRose: '0.1.98'` | Mettre à jour |

---

## 3. Procédure de bump

### 3.1. Mise à jour des versions sources

```bash
cd /home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release

# 1. rose/Cargo.toml (ligne 3)
sed -i 's/version = "0.1.98"/version = "0.1.99"/' rose/Cargo.toml

# 2. compilateur/moteur_complet.rose (lignes 15429, 15550, 15551, 15553)
sed -i 's/Rose 0.1.98/Rose 0.1.99/g' compilateur/moteur_complet.rose

# 3. compilateur/emetteur_wasm.rose (ligne 871)
sed -i 's/\$version = "0.1.98"/$version = "0.1.99"/' compilateur/emetteur_wasm.rose

# 4. vscode-rose/package.json (ligne 5)
sed -i 's/"version": "0.1.98"/"version": "0.1.99"/' vscode-rose/package.json

# 5. android/app/src/main/assets/rose/app.js (ligne 1019)
sed -i 's/CLI Rose 0.1.98/CLI Rose 0.1.99/' android/app/src/main/assets/rose/app.js

# 6. android/app/src/main/res/values/strings.xml (ligne 48)
sed -i 's|v0.1.98/docs/telechargements/SHA256SUMS|v0.1.99/docs/telechargements/SHA256SUMS|' android/app/src/main/res/values/strings.xml

# 7. android-rose/pont.js (ligne 41)
sed -i 's|v0.1.98/docs/telechargements/SHA256SUMS|v0.1.99/docs/telechargements/SHA256SUMS|' android-rose/pont.js

# 8. docs/telechargements/VERSION
echo "0.1.99" > docs/telechargements/VERSION
```

### 3.2. Vérification de l'alignement

```bash
# Lancer le script de préparation (sans publication)
bash scripts/release-0199.sh --help

# Vérifier manuellement les 7 fichiers
grep -n "0.1.99" rose/Cargo.toml
grep -n "0.1.99" compilateur/moteur_complet.rose | head -5
grep -n "0.1.99" compilateur/emetteur_wasm.rose
grep -n "0.1.99" vscode-rose/package.json
grep -n "0.1.99" android/app/src/main/assets/rose/app.js
grep -n "0.1.99" android/app/src/main/res/values/strings.xml
grep -n "0.1.99" android-rose/pont.js
cat docs/telechargements/VERSION
```

### 3.3. Reconstruction des artefacts

**⚠ NE PAS FAIRE MAINTENANT** — À faire après stabilisation.

Les artefacts à reconstruire :

1. **Moteur ELF aarch64** (Linux) :
   ```bash
   scripts/build-sans-cargo.sh --windows
   ```

2. **Artefacts Windows PE32+** :
   - `rose.exe`
   - `rose-shell.exe`
   - `rose-tray.exe`
   - `Rose-win-Setup.exe`

3. **WASM** :
   ```bash
   # Régénérer depuis compilateur/emetteur_wasm.rose
   ```

4. **APK Android** :
   ```bash
   # Reconstruire avec le nouveau WASM
   ```

5. **VSIX** :
   ```bash
   cd vscode-rose
   vsce package
   ```

6. **Skill Rose** :
   ```bash
   # Archiver .opencode/skills/rose-dev
   ```

### 3.4. Calcul des empreintes

```bash
# Calculer les SHA-256 de tous les artefacts finaux
sha256sum docs/telechargements/rose.exe > /tmp/opencode/expected-0199.sha256
sha256sum docs/telechargements/rose-shell.exe >> /tmp/opencode/expected-0199.sha256
sha256sum docs/telechargements/rose-tray.exe >> /tmp/opencode/expected-0199.sha256
sha256sum docs/telechargements/Rose-win-Setup.exe >> /tmp/opencode/expected-0199.sha256
sha256sum docs/telechargements/rose-wasm.wasm >> /tmp/opencode/expected-0199.sha256
sha256sum docs/telechargements/rose-android-0.1.99.apk >> /tmp/opencode/expected-0199.sha256
sha256sum docs/telechargements/rose-skill.zip >> /tmp/opencode/expected-0199.sha256
sha256sum docs/telechargements/rose-langage-0.1.99.vsix >> /tmp/opencode/expected-0199.sha256
sha256sum docs/telechargements/rose-aarch64-linux >> /tmp/opencode/expected-0199.sha256

# Vérifier le fichier d'attendus
cat /tmp/opencode/expected-0199.sha256
```

### 3.5. Gate de préparation

```bash
# Lancer le gate (écrit la checklist, ne publie rien)
bash scripts/release-0199.sh \
  --expected /tmp/opencode/expected-0199.sha256 \
  --checklist /tmp/opencode/release-0199-checklist.txt

# Code de sortie :
#   0 = prêt pour publication MANUELLE
#   2 = PUBLICATION REFUSÉE (voir la checklist)

cat /tmp/opencode/release-0199-checklist.txt
```

### 3.6. Publication (décision séparée)

**⚠ NE PAS FAIRE AUTOMATIQUEMENT** — Décision prise par une personne autorisée.

```bash
# 1. Vérifier les DEUX identités GitHub
gh api user -q .login                       # doit être "clausake" (CLI local)
curl -sS -H "Authorization: Bearer $(cat ~/.config/opencode/.gh_token)" \
  https://api.github.com/user | python3 -c 'import json,sys; print(json.load(sys.stdin)["login"])'
#                                           # doit être "Stef302" (PAT)

# 2. Créer la release GitHub v0.1.99 avec les assets vérifiés
# (commande fournie uniquement après validation de la checklist)

# 3. Mettre à jour le site (docs/index.html, SHA256SUMS, releases.json)

# 4. Publier le skill Rose (Stef302/Rose-skill)
```

---

## 4. Règles importantes

### 4.1. Identité GitHub

- **Projet** : `Stef302/Rose` (propriétaire)
- **PAT** : `~/.config/opencode/.gh_token` = **Stef302**
- **CLI `gh`** : **clausake** (héberge la machine, PAS propriétaire)
- **Règle** : Aucun dépôt, tag, release ni asset Rose ne doit être créé sous `clausake`

### 4.2. Empreintes

- **Règle d'or** : Une empreinte n'est valable que si elle a été calculée sur l'artefact **final** de la release.
- Ne jamais recopier d'ancien `SHA256SUMS`, du manifeste `releases.json` ou d'une note.
- Le fichier d'attendus est fourni au script avec `--expected` ; le `SHA256SUMS` du site est recoupé et toute divergence bloque.

### 4.3. Artefacts obligatoires

Le script refuse la publication si un de ces assets manque :

- `rose.exe`
- `rose-shell.exe`
- `rose-tray.exe`
- `Rose-win-Setup.exe`
- `rose-wasm.wasm`
- `rose-android-*.apk`
- `rose-skill.zip`
- `rose-langage-0.1.99.vsix`
- `rose-aarch64-linux`

### 4.4. Artefacts optionnels

Avertissement mais non bloquants :

- `Rose-0.1.99-full.nupkg`
- `releases.win.json`
- `releases.json`
- `rose-aot-aarch64-linux`
- `rose-tray-aarch64-linux`
- `rose-wasm-selfhost.wasm`

---

## 5. Notes pour 0.2.0

Le fichier `NOTES_0.2.0.md` mentionne que la version 0.1.99 est une **condition préalable** pour le launcher en Rose (0.2.0).

**Critères de stabilisation 0.1.99** :
- ✅ Build stable (moteur ELF/PE compilé par C0)
- ✅ Tests passants (corpus 141/141, oracles, point fixe)
- ✅ Setup installation/désinstallation fonctionnelles
- ✅ Artefacts reconstruits avec les correctifs fix76-fix90

**Prochaines étapes après 0.1.99** :
1. Stabiliser 0.1.99 (build, tests, setup)
2. Basculer vers 0.1.99 pour la prod
3. Commencer le développement du launcher en Rose pour 0.2.0
4. Tester le launcher en Rose sur Windows
5. Publier 0.2.0 avec le launcher en Rose

---

## 6. Références

- **Script de release** : `scripts/release-0199.sh`
- **Document de release 0.1.98** : `rose/docs/RELEASE_0198.md`
- **État des lieux 0.1.98** : `rose/docs/ETAT_DES_LIEUX_0198.md`
- **Notes 0.2.0** : `NOTES_0.2.0.md`
- **Règle GitHub Stef302** : `~/.config/opencode/regle-rose-stef302.md`

---

**Document généré le 23/12/2026**  
**Branche** : `fork/rose-0199-release`  
**Commit de base** : `2bfbf5c` (Release v0.1.98-fix90)
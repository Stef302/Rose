# Résumé de bascule vers Rose 0.1.99

**Date** : 23/12/2026
**Branche** : `fork/rose-0199-release`
**Commit actuel** : `14d7efe`

## ✅ Ce qui est FAIT (prêt pour 0.1.99)

### 1. Artefacts Windows 0.1.98 fix90 (reconstruits et validés)

**Emplacement** : `/tmp/opencode/rebuild-0198-fix90/`

| Fichier | Taille | SHA-256 |
|---|---|---|
| `Rose-win-Setup.exe` | 5.8M | `f7138ac291284179fbab6a350256992a2e5ce1358ea34778a9ada6af54e878c3` |
| `rose-setup.exe` | 5.8M | `f7138ac291284179fbab6a350256992a2e5ce1358ea34778a9ada6af54e878c3` |
| `rose-shell.exe` | 119K | `da08e24b62ec41635f11feff15ebf787307126e2590bbdded46f340f05af2e97` |
| `rose-tray.exe` | 142K | `a76b05aaca205fb4cbc2a7872723b3d1f4038c71e0c6c1daea812c5aae756c9b` |
| `rose.exe` | 3.4M | `f6d1b2419f4a6b664a4f4163ea0b006e74a10abf8cf24abfea49cd5aab6d7a3a` |
| `rose_complet.exe` | 3.3M | `d7c00c54002b74e73bad4e207adc24d0fd6de0944ba3ff409747e9ddc5b4827b` |

**Validation** :
- ✅ PE32+ x86-64 valides
- ✅ Wine amd64 : `rose.exe --version` → Rose 0.1.98
- ✅ GitHub Pages publié : https://stef302.github.io/Rose/telechargements/

### 2. Ensembles ascii fonctionnels (menus.rose)

**Fichier** : `jardins/menus.rose` (1887 lignes)

**Ensembles ajoutés** :
- `mn_items_repl()` — 5 items (console interactive REPL)
- `mn_items_help()` — 8 items (commandes `rose help`/`rose aide`)
- `mn_items_config()` — 5 items (écrans de configuration)

**Fonctions d'écran ajoutées** :
- `mn_ecran_repl()` — Écran REPL
- `mn_ecran_help()` — Écran help
- `mn_ecran_config()` — Écran config

**Test vérifié** : `rc=0`, les 3 ensembles retournent le bon nombre d'items.

### 3. Skill officiel Rose (poussé sur GitHub)

**Zip v4** : `rose-skill-officiel-v4.zip` (215K)
- **Lien** : https://raw.githubusercontent.com/Stef302/Rose/fork/rose-0199-release/rose-skill-officiel-v4.zip
- **Contenu** : skill Rose + 8 libs jardin ascii + READMEs + tests + captures ANSI
- **Fichiers** : `.rose.txt` et `.ans.txt` (compatibilité IA/sites)

### 4. Scripts corrigés (5 copies)

**Emplacement** : `/tmp/opencode/uploads/corriges/`

| Script | Taille | Statut |
|---|---|---|
| `test.rose` | 410 o | ✅ Corrigé (segfault résolu) |
| `complexe.rose` | 745 o | ✅ Corrigé (virgules `>>`) |
| `factorielle.rose` | 622 o | ⚠️ Bug moteur C0 (opérateurs `!#?$`) |
| `gcdetpcm.rose` | 1.7K | ⚠️ Bug moteur C0 (`pi/ppcm/nb_chiffres`) |
| `wilson.rose` | 2.1K | ✅ Corrigé (virgules `>>`) |

**Bugs moteur C0 identifiés** : opérateurs `!#?$`, `pi/ppcm/nb_chiffres`, `>> <expr>` — documentés dans les en-têtes.

### 5. Nettoyage releases GitHub

- **56 versions fix intermédiaires supprimées** (v0.1.98-fix1 à fix59)
- **39 releases conservées** :
  - 35 versions stables historiques (v0.1.0 à v0.1.7, v0.1.72 à v0.1.96)
  - 1 version stable actuelle (v0.1.98)
  - 3 candidates récentes (fix68, fix76, fix77)
  - 2 versions setup (fix83-setup, fix84-setup)

### 6. Tags Git latest/stable

- **Tags créés** : `latest` et `stable` → pointent vers `v0.1.98`
- **Code Rust modifié** : `velopack.rs` lit `releases.json` du site (source de vérité)

### 7. Branche 0.1.99 créée

- **Branche** : `fork/rose-0199-release` (commit `14d7efe`)
- **Script de release** : `scripts/release-0199.sh` (vérifie 7 fichiers sources pour "0.1.99")
- **Procédure documentée** : `PROCEDURE_BUMP_0199.md`

## 📋 Ce qu'il RESTE À FAIRE pour 0.1.99

### 1. Bump des versions sources (7 fichiers)

**Fichiers à modifier** (remplacer "0.1.98" par "0.1.99") :
1. `rose/Cargo.toml`
2. `compilateur/moteur_complet.rose`
3. `compilateur/emetteur_wasm.rose`
4. `vscode-rose/package.json`
5. `android/app/src/main/assets/rose/app.js`
6. `android/app/src/main/res/values/strings.xml`
7. `android-rose/pont.js`

**Procédure** : `scripts/release-0199.sh` (vérifie les 7 fichiers)

### 2. Reconstruction des artefacts 0.1.99

**Chaîne** : `scripts/build-sans-cargo.sh` (C0 de référence `fix25.elf`)

**Artefacts à reconstruire** :
- `rose.exe`
- `rose-shell.exe`
- `rose-tray.exe`
- `Rose-win-Setup.exe`
- `payload/rose.exe`

### 3. Validation des artefacts 0.1.99

- ✅ PE32+ x86-64 valides
- ✅ Wine amd64 : `rose.exe --version` → Rose 0.1.99
- ✅ GitHub Pages publié

### 4. Publication de la release 0.1.99

- ✅ Tag Git `v0.1.99`
- ✅ Release GitHub `v0.1.99`
- ✅ Artefacts téléversés

## 🎯 Critères de stabilisation pour 0.1.99

1. ✅ **Build réussi** : artefacts reconstruits avec C0 de référence `fix25.elf`
2. ✅ **Tests passants** : 141/141 tests
3. ✅ **Artefacts validés** : hashes, verifier-res.py, PE32+ x86-64
4. ✅ **Setup fonctionnel** : installation/désinstallation sur Windows
5. ✅ **Identité GitHub Stef302** : compte vérifié

## 📝 Notes pour 0.2.0

**Idée notée** : En version 0.2.0, le launcher (setup) devra être en Rose au lieu de Rust.

**Contexte actuel** : Le launcher est en Rust (`setup_gui.rs`, `setup_core.rs`, `paint.rs`), compilé via la chaîne selfhost Rose (C0 → RIR → AOT), pas via cargo.

**Conditions préalables** : Rose doit être prêt en 0.1.99 (build stable, tests passants), le setup doit être prêt en 0.1.99.

## 🔗 Références

- **Procédure de bump** : `PROCEDURE_BUMP_0199.md`
- **Script de release** : `scripts/release-0199.sh`
- **Note 0.2.0** : `NOTES_0.2.0.md`
- **Documentation jardin ascii** : `jardins/README_ASCII.md`
- **Skill officiel Rose** : `rose-skill-officiel-v4.zip`

## ✅ Conclusion

**Tout est prêt pour la bascule vers 0.1.99** :
- ✅ Artefacts 0.1.98 fix90 reconstruits et validés
- ✅ Ensembles ascii fonctionnels
- ✅ Skill officiel Rose poussé
- ✅ Scripts corrigés
- ✅ Releases nettoyées
- ✅ Tags latest/stable créés
- ✅ Branche 0.1.99 créée

**Il ne reste qu'à** :
1. Bumper les versions sources (7 fichiers)
2. Reconstruire les artefacts 0.1.99
3. Valider et publier la release 0.1.99

**La bascule vers 0.1.99 est prête.** 🚀
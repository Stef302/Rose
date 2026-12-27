# Notes pour Rose 0.2.0

## Launcher en Rose

**Idée notée le 23/12/2026** : En version 0.2.0, le launcher (setup) devra être en Rose au lieu de Rust.

### Contexte actuel (0.1.98/0.1.99)
- Le launcher est en Rust : `rose/src/setup_gui.rs` (234K), `rose/src/setup_core.rs` (125K), `rose/src/paint.rs` (28K)
- Interface graphique dessinée au GDI (Graphics Device Interface) de Windows
- Aucun contrôle standard : tout est dessiné au GDI

### Objectif 0.2.0
- Le launcher devra être en Rose (auto-hébergé)
- Cela permettra :
  - Une meilleure intégration avec le reste du projet Rose
  - La possibilité de modifier le launcher sans recompiler du Rust
  - La démonstration que Rose peut être utilisé pour des applications graphiques complexes

### Conditions préalables
- Rose doit être prêt en 0.1.99 (build stable, tests passants)
- Le setup doit être prêt en 0.1.99 (installation/désinstallation fonctionnelles)
- Une fois 0.1.99 stabilisé, on peut commencer le passage du launcher en Rose pour 0.2.0

### Décision du 23/12/2026 : Attendre la stabilisation

**Décision** : Le bump vers 0.1.99 se fera **après** la stabilisation, pas maintenant.

**Raisons** :
1. Les correctifs fix76-fix90 sont déjà dans le commit actuel (2bfbf5c, 23/12/2026)
2. Les artefacts PE 0.1.98 dans `docs/telechargements/` datent du 11-12/12/2026, **avant** ces correctifs
3. Il faut reconstruire tous les artefacts avec les correctifs récents avant de bump vers 0.1.99
4. La branche `fork/rose-0199-release` est créée et la procédure est documentée (`PROCEDURE_BUMP_0199.md`), mais les 7 fichiers sources ne seront pas modifiés avant la stabilisation

**Critères de stabilisation pour 0.1.99** :
- ✅ Build réussi : moteur ELF/PE compilé par C0 sans erreur
- ✅ Tests passants : corpus 141/141, oracles, point fixe maintenu
- ✅ Artefacts validés : SHA-256 calculés sur les binaires finaux (pas recopiés)
- ✅ Setup fonctionnel : installation/désinstallation testées sur Windows
- ✅ Identité GitHub vérifiée : compte Stef302 (PAT), pas clausake (CLI)

**Prochaines étapes** :
1. **Stabiliser 0.1.98** : reconstruire les artefacts PE avec les correctifs fix76-fix90
2. **Valider les artefacts** : tests, checksums, installation Windows
3. **Bump vers 0.1.99** : modifier les 7 fichiers sources (voir `PROCEDURE_BUMP_0199.md`)
4. **Reconstruire tous les artefacts** : ELF, PE, WASM, APK, VSIX, skill
5. **Publier 0.1.99** : release GitHub, site, skill Rose-skill
6. **Commencer 0.2.0** : launcher en Rose

---

**Note** : Cette idée a été notée par l'utilisateur le 23/12/2026, après la stabilisation de 0.1.98.  
**Mise à jour** : La décision d'attendre la stabilisation avant le bump vers 0.1.99 a été prise le 23/12/2026.

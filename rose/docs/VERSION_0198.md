# Version 0.1.98 — constat du 01/12/2026 (worktree fork)

Branche : `fork/rose-0198-release` (worktree isolé, aucun commit/push sur `main` du dépôt principal).

## Ce qui est fait et vérifié

| Domaine | Preuve |
|---|---|
| Bump 0.1.98 sources | `rose/Cargo.toml`, `compilateur/cli_rose.rose`, `compilateur/moteur_complet.rose`, `compilateur/repl_rose.rose`, `compilateur/noyau_wasm.rose`, `docs/telechargements/VERSION`, `docs/index.html`, skill, VS Code `package.json`, Android `strings.xml` / `AndroidManifest.xml` (versionCode 98) |
| Vérif Rose | `ROSE_SANS_JIT=1 rose verif` OK sur `moteur_complet.rose`, `noyau_wasm.rose`, `emetteur_wasm.rose`, `cli_rose.rose`, `repl_rose.rose` (binaire de référence 0.1.93) |
| WASM 0.1.98 | régénéré `docs/telechargements/rose-wasm.wasm` = 8347 o, sha256 `c6a6f9e00036b8ebbbf14d496fbf29619546f217f60fe93ab0dcfcb5046502fe`, copié dans `android/app/src/main/assets/rose/rose.wasm` |
| Android | APK reconstruite (`android/dist/rose-android-0.1.0.apk`, 115767 o, versionName 0.1.98, versionCode 98, WASM embarqué = même sha256). Tests : `android/test-pont.js` 7/7, `android/test-pont-selfhost.js` 7/7, `android-rose/tests/test-pont.js` 16/16, `test-regressions.js` 5/5, `test-nouveautes.js` 50/50 |
| VS Code | `vscode-rose/rose-langage-0.1.98.vsix` empaqueté, copié dans `docs/telechargements/` |
| Skill | `.opencode/skills/rose-dev` 0.1.98 ; poussé sur `Stef302/Rose-skill@5d5fdb0` (PAT Stef302). `docs/telechargements/rose-skill.zip` sha256 `3480d358...`; bouton site pointe vers `telechargements/rose-skill.zip` (cache raw GitHub périmé observé) |
| Site/manifeste | `scripts/sync-site.py --verifier-local` = OK (29 versions, 40 assets, 27 paquets Velopack). `releases.json` 0.1.98 ajouté ; APK copiée en `docs/telechargements/rose-android-0.1.98.apk` |
| Nettoyage | `reference/rust-oracle/` retiré (code mort, références commentées). Entrée fantôme 0.1.95 retirée des manifestes. |
| Formel / réversibilité | `briques/tests_formel.rose` 36/36 (concat briques/maths/formel.rose). `briques/reversible/journal_noimport.rose` : `RÉVERSIBLE modes=1 versions=5 ... rc=0` via `moteur.elf 0.1.97`. Tests réversibles concaténés : `verif` OK, exécution longue/instable sous moteur 0.1.97 (à re-mesurer avec moteur 0.1.98 compilé). |

## En cours (non terminé)

| Chantier | État réel |
|---|---|
| Build C0 `moteur_complet.rose` 0.1.98 | En cours (`/tmp/opencode/C0_h.elf`, pid 3215058, ~17 min CPU au dernier pointage, sortie 0 o). À valider : `--version/version/info` = 0.1.98, tests, installation dans le worktree. |
| RIR self-host `moteur.elf rir moteur_complet.rose` | En cours de reproduction avec moteur 0.1.97 sur la source 0.1.98 (`/tmp/opencode/w98/moteur98_ref.rir`). Constat antérieur : rc=1 après ~28 min. |
| Artefacts PE Windows 0.1.98 | Non reconstruits. Les PE dans `/tmp/opencode/v097` sont 0.1.97 (`dc55f681...`). Rebuild dépend du moteur 0.1.98 et du chemin RIR/PE. |
| Publication GitHub release | Non faite. Dernière release publique = v0.1.96. Règle : compte Stef302, PAT `~/.config/opencode/.gh_token` = Stef302, CLI `gh` = clausake — vérifier avant publication. Ne publier que des artefacts vérifiés. |

## Limites / honnêteté

- Self-host **partiel** : moteur ELF/PE compilé par Rose/C0 sans cargo ; WASM RIR/émission et transpilation Android encore produits via binaire de référence. Bootstrap C0 historique.
- JIT Cranelift absent du moteur composé C0 (interprète RIR). AOT/ORC/link/llvm non couverts par le moteur composé.
- Les mesures de perf native/PE/C0 antérieures au bump sont des **constats datés**, pas des mesures 0.1.98.
- `docs/telechargements/Rose-0.1.95-full.nupkg` absent du disque mais encore référencé historiquement ; `sync-site` le tolère avec avertissement.

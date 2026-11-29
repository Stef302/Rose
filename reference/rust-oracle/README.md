# Rust oracle — RÉFÉRENCE UNIQUEMENT

Ce dossier contient les anciennes sources Rust du moteur Rose et de ses
outils. Elles sont conservées **pour comparaison / inspiration uniquement** :
elles ne sont plus compilées, ne produisent aucun artefact livré, et ne sont
référencées par aucun script de la chaîne de production (C0).

Constat daté du 2026-11-29, worktree `v27ref`, HEAD `b8e57ab`.

- Produit livré (v0.1.96) : `rose.exe`, `payload/rose.exe`,
  `Rose-win-Setup.exe`, `rose-shell.exe`, `rose-tray.exe` = PE32+ produits par
  C0 (`scripts/build-sans-cargo.sh --windows`) ; moteur Linux = ELF produit
  par C0 depuis `compilateur/moteur_complet.rose`.
- Seul le setup Velopack reste buildable côté Rust (`rose/src/lib.rs`,
  `setup_gui.rs`, `setup_core.rs`, `velopack.rs`, …), vérifié par
  `cargo check --release --bin rose-setup`.
- Tableau complet fichier → rôle : `rose/docs/REFERENCE_RUST.md`.
- NE PAS réintroduire ces fichiers dans `rose/src/` ni dans `Cargo.toml` :
  `rose/src/lib.rs` ne déclare plus que les modules du setup, et le `[[bin]]`
  `rose` est commenté dans `rose/Cargo.toml` pour la même raison.

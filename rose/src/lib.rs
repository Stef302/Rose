// Rose — crate Rust RÉSIDUELLE : uniquement la chaîne de SETUP / Velopack.
//
// ⚠ Depuis la release v0.1.96, le moteur Rose (analyse, interpréteur, JIT,
// RIR, AOT, WASM, PE/ELF…) n'est PLUS produit par Rust : il est produit par
// le compilateur auto-hébergé C0 depuis `compilateur/moteur_complet.rose`
// (voir `scripts/build-sans-cargo.sh` et `rose/docs/REFERENCE_RUST.md`).
//
// Les anciennes sources du moteur et des outils sont conservées, SANS être
// compilées, dans `reference/rust-oracle (retiré du dépôt 01/12/2026)/` à la racine du dépôt. Elles servent
// uniquement de référence de comparaison/inspiration (oracle historique).
//
// Ce fichier ne déclare plus QUE les modules dont `cargo check --bin
// rose-setup` a besoin :
//
//   inflate, png, sha256   décompression / image / empreinte (setup + MAJ)
//   paint, assoc_windows   calcul de tracé GDI+ et association .rose
//   console_win            console du setup (`--console`)
//   velopack               manifeste, téléchargement, application des paquets
//   setup_core             logique d'installation partagée
//   demarrage              auto-démarrage discret (utilisé par rose-tray)
//   setup_gui              fenêtre Win32 GDI+ (Windows uniquement)
//
// Licence MIT.

#![allow(unsafe_op_in_unsafe_fn)]

/// DEFLATE / zlib / PNG — partagé par l'installeur et la mise à jour Velopack.
pub mod inflate;

/// Décodeur PNG minimal (RGBA 8 bits) — testable sous toutes les cibles.
pub mod png;

/// Empreinte SHA-256 (autonomie de la crate).
pub mod sha256;

/// Calculs de TRACÉ de l'installeur (découpe de texte, progression, échelle).
/// Module PUR, testable sous Linux : le tracé Win32 de `setup_gui` ne l'est
/// pas, et un plantage y laissait la fenêtre vide (bordures seules).
pub mod paint;

/// Spécificités Windows de la console : icône de la fenêtre, attente avant
/// fermeture quand la console a été ouverte par un double-clic.
pub mod console_win;

/// Association des fichiers `.rose` sur Windows (clic droit / double-clic).
/// Module autonome, testable depuis Linux ; voir docs/ASSOCIATION_WINDOWS.md.
pub mod assoc_windows;

/// Mise à jour Velopack (manifeste, téléchargement, application des paquets).
#[cfg(not(target_arch = "wasm32"))]
pub mod velopack;

/// Installation Rose : cœur partagé (console + interface graphique).
#[cfg(not(target_arch = "wasm32"))]
pub mod setup_core;

/// Auto-démarrage discret via le dossier « Démarrage » (shell:startup).
/// Sans droit admin, sans service, sans tâche planifiée. Voir TRAY3.md.
#[cfg(not(target_arch = "wasm32"))]
pub mod demarrage;

/// Interface graphique Win32 de l'installeur (Windows uniquement).
#[cfg(all(windows, not(target_arch = "wasm32")))]
pub mod setup_gui;

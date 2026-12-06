//! Installeur graphique autonome de Rose (Windows x64, PE32+ GUI).
//!
//! Binaire séparé du moteur : il n'embarque PAS `rose.exe`, il ouvre la
//! fenêtre Win32 de `setup_gui` et laisse `setup_core` faire le travail
//! (copie dans `%LOCALAPPDATA%\Programs\Rose`, PATH utilisateur, association
//! `.rose`, entrée de désinstallation) — aucun droit administrateur.
//!
//! La source du binaire à installer est résolue dans cet ordre :
//!   1. `payload\rose.exe` à côté de l'installeur (dossier de distribution
//!      Velopack) ;
//!   2. `rose.exe` à côté de l'installeur ;
//!   3. l'exécutable courant, quand `Rose-win-Setup.exe` a été renommé en
//!      `rose.exe` (installeur autonome « un seul fichier »).
//!
//! Produit par `installateur/velopack/build.ps1` (Windows) ou
//! `installateur/velopack/build-linux.sh` (Linux, clang + lld-link + SDK
//! xwin) sous le nom `Rose-win-Setup.exe`.
//!
//! Licence MIT.

use std::path::PathBuf;

/// Binaire Rose à installer.
///
/// Ordre :
/// 1. `payload\rose.exe` à côté de l'installeur (distribution Velopack) ;
/// 2. le moteur EMBARQUÉ dans les ressources (`RT_RCDATA 3`), qui fait de
///    `Rose-win-Setup.exe` un fichier unique.
///
/// ⚠⚠ NE JAMAIS retomber sur `current_exe()`. La version précédente le
/// faisait : dans `Rose-win-Setup.exe`, l'installeur se copiait donc
/// lui-même sous `bin\rose.exe`, puis s'inscrivait dans le PATH. Chaque
/// `rose` relançait le setup, qui réinstallait, qui relançait le setup —
/// jusqu'à 60 processus simultanés chez l'utilisateur, obligé de redémarrer
/// son PC. Si rien n'est trouvé, on rend `None` et `installer` refuse
/// proprement avec un message au lieu de boucler.
pub fn source_moteur() -> Option<PathBuf> {
    let dossier = std::env::current_exe().ok()?.parent()?.to_path_buf();
    let candidats = [
        dossier.join("payload").join("rose.exe"),
        dossier.join("rose.exe"),
        dossier.join("payload").join("rose"),
        dossier.join("rose"),
    ];
    if let Some(p) = candidats.into_iter().find(|p| p.is_file()) {
        return Some(p);
    }
    // Moteur embarqué dans les ressources de l'installeur (Windows seul :
    // `setup_gui` n'est compilé que sur cette cible).
    #[cfg(windows)]
    {
        if let Some(p) = rose::setup_gui::moteur_embarque() {
            return Some(p);
        }
    }
    None
}

/// Sous-commandes de gestion des versions téléchargées, accessibles SANS
/// interface graphique (SSH, script, CI). Toutes refusent la version courante
/// et n'ouvrent AUCUN réseau.
///
///     Rose-win-Setup.exe versions                  liste les versions + la courante
///     Rose-win-Setup.exe versions --desinstaller v0.1.91 [--dry-run] [--oui]
///     Rose-win-Setup.exe versions --nettoyer       toutes sauf la courante
///
/// `--dry-run` affiche ce qui serait retiré sans rien toucher. Sans `--oui`,
/// une confirmation interactive est demandée (refus si stdin n'est pas un
/// terminal). Rend le code de sortie du processus.
pub fn cli_versions(args: &[String]) -> i32 {
    use std::io::IsTerminal;

    let dry = args.iter().any(|a| a == "--dry-run");
    let oui = args.iter().any(|a| a == "--oui" || a == "-y");
    let cible = args
        .iter()
        .position(|a| a == "--desinstaller")
        .and_then(|i| args.get(i + 1).cloned());
    let nettoyer = args.iter().any(|a| a == "--nettoyer");

    if cible.is_some() && nettoyer {
        eprintln!("--desinstaller et --nettoyer sont exclusifs.");
        return 2;
    }
    if let Some(pos) = args.iter().position(|a| a == "--desinstaller") {
        if args.get(pos + 1).is_none() {
            eprintln!("--desinstaller exige une version (ex. v0.1.91).");
            return 2;
        }
    }

    let courante = rose::velopack::version_installee();
    let liste = rose::velopack::versions_telechargees();
    if liste.is_empty() {
        println!("Aucune version téléchargée dans {}.",
                 rose::velopack::dossier_racine()
                     .map(|r| r.display().to_string())
                     .unwrap_or_else(|| "(racine indisponible)".to_string()));
        return 0;
    }
    println!("Versions téléchargées :");
    for (v, c) in &liste {
        println!("  app-{v}{}", if *c { "  (courante, protégée)" } else { "" });
    }

    // Ce qui serait retiré : une seule version, ou toutes sauf la courante.
    // La règle (courante protégée, version absente refusée) vient de la
    // fonction PURE `versions_a_retirer`, partagée avec l'UI.
    let cibles = match rose::velopack::versions_a_retirer(&liste, courante.as_deref(), cible.as_deref()) {
        Ok(v) => v,
        Err(e) => {
            eprintln!("Refusé : {e}");
            return 1;
        }
    };
    if !nettoyer && cible.is_none() {
        println!("Aucune action demandée (--desinstaller <version> ou --nettoyer).");
        return 0;
    }

    if cibles.is_empty() {
        println!("Rien à retirer : seule la version courante est présente.");
        return 0;
    }
    println!("À retirer : {}", cibles.join(", "));
    if dry {
        println!("[dry-run] Aucune suppression effectuée.");
        return 0;
    }
    if !oui {
        if !std::io::stdin().is_terminal() {
            eprintln!("Confirmation impossible hors terminal — relancez avec --oui.");
            return 2;
        }
        print!("Confirmer la suppression définitive de {} version(s) ? [o/N] ", cibles.len());
        let _ = std::io::Write::flush(&mut std::io::stdout());
        let mut reponse = String::new();
        if std::io::stdin().read_line(&mut reponse).is_err()
            || !matches!(reponse.trim().to_lowercase().as_str(), "o" | "oui" | "y" | "yes")
        {
            println!("Annulé.");
            return 1;
        }
    }

    let mut echec = false;
    for v in &cibles {
        match rose::velopack::supprimer_version_telechargee(v) {
            Ok(chemin) => println!("Supprimée : {v} ({chemin})"),
            Err(e) => {
                eprintln!("Échec {v} : {e}");
                echec = true;
            }
        }
    }
    if echec { 1 } else { 0 }
}

fn main() {
    let args: Vec<String> = std::env::args().skip(1).collect();
    if args.first().map(String::as_str) == Some("versions") {
        std::process::exit(cli_versions(&args[1..]));
    }
    // Mode console : `Rose-win-Setup.exe --console` rejoue l'installation
    // texte de `rose update` (utile en SSH ou dans un script silencieux).
    if std::env::args().any(|a| a == "--console" || a == "-c") {
        rose::console_win::preparer();
        let prefixe = rose::setup_core::prefixe_defaut();
        let source = source_moteur();
        let journal = rose::setup_core::installer(&prefixe, source.as_deref());
        for ligne in &journal {
            println!("{ligne}");
        }
        let echec = journal.iter().any(|l| l.starts_with("Échec"));
        rose::console_win::attendre_fermeture();
        std::process::exit(if echec { 1 } else { 0 });
    }
    // La fenêtre Win32 n'existe que sous Windows (setup_gui est `#[cfg(windows)]`) :
    // ailleurs le binôme se compile quand même et retombe sur la console.
    #[cfg(windows)]
    rose::setup_gui::lancer();
    #[cfg(not(windows))]
    {
        let prefixe = rose::setup_core::prefixe_defaut();
        let source = source_moteur();
        let journal = rose::setup_core::installer(&prefixe, source.as_deref());
        for ligne in &journal {
            println!("{ligne}");
        }
        std::process::exit(if journal.iter().any(|l| l.starts_with("Échec")) { 1 } else { 0 });
    }
}

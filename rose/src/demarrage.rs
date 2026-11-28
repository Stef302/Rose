//! Auto-démarrage SANS droits administrateur — dossier « Démarrage » de la
//! session utilisateur (`shell:startup`).
//!
//! Le helper `rose-tray.exe` n'est ni un service Windows, ni une tâche
//! planifiée, ni une clé `HKLM`. Dès qu'un mode AUTOMATIQUE est choisi —
//! « À l'ouverture » (`ModeMiseAJour::Auto`, banderole L5) **ou**
//! « Automatique (discret) » (`ModeMiseAJour::Automatique`, timer 6 h) —
//! le setup dépose un tout petit lanceur `.cmd` dans le dossier Démarrage
//! de SON profil :
//!
//! - Windows : `%APPDATA%\Microsoft\Windows\Start Menu\Programs\Startup\rose-tray.cmd`
//! - équivalent : `shell:startup` ( touche Windows + R → `shell:startup` )
//!
//! Ce n'est PAS un raccourci `.lnk` (qui exigerait COM/IShellLinkW, donc
//! cent lignes de FFI non testables ici) : un `.cmd` de quatre lignes suffit,
//! s'écrit avec `std::fs` et se relit pour vérification. Il ne demande aucun
//! privilège : tout est sous le profil de l'utilisateur courant.
//!
//! Le lanceur est **passif** : il teste `if exist` puis `start /B` le helper.
//! Si le binaire a été désinstallé, ou si la config est repassée en
//! `desactive` / `manuel`, le helper se relance mais sort immédiatement
//! (garde-fou `ModeMiseAJour::doit_lancer_helper()` dans `rose-tray.rs`).
//! Une entrée oubliée est donc inoffensive.
//!
//! ⚠ En mode « À l'ouverture », le helper est lancé et enregistré mais reste
//! PASSIF : aucune icône obligatoire, aucun timer 6 h, aucune requête
//! automatique. La vérification au démarrage et la banderole restent au
//! launcher (`doit_verifier_au_demarrage()`). L'icône peut apparaître sans
//! timer ; ce choix est documenté dans `docs/TRAY4.md`.
//!
//! `rose-tray --disable` et le menu « Désactiver le helper » appellent
//! `desactiver()` : le fichier est supprimé et sa disparition est RELUE.
//!
//! Aucune dépendance externe, aucun crate, aucune console au-delà du court
//! instant où Windows exécute le `.cmd` au logon (limite documentée dans
//! `docs/TRAY3.md`).

use std::path::{Path, PathBuf};

/// Nom du lanceur déposé dans le dossier Démarrage.
pub const NOM_LANCEUR: &str = "rose-tray.cmd";

/// Sous-chemin de `%APPDATA%` vers le dossier Démarrage.
///
/// Séparateurs `/` volontaires : `PathBuf::join` les accepte sur Windows
/// comme sur Linux, ce qui rend la composition testable sur cette machine.
pub const SOUS_CHEMIN_STARTUP: &str = "Microsoft/Windows/Start Menu/Programs/Startup";

/// Résultat d'une écriture ou d'une suppression, avec relecture.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct ResultatSession {
    /// Chemin complet du lanceur (None si le dossier Démarrage est introuvable).
    pub chemin: Option<PathBuf>,
    /// Vrai seulement si l'état RELU du fichier correspond à la demande.
    pub reussi: bool,
    /// Lignes destinées à `%TEMP%\rose-tray.log`.
    pub journal: Vec<String>,
}

impl ResultatSession {
    fn nouveau(chemin: Option<PathBuf>) -> Self {
        Self { chemin, reussi: false, journal: Vec::new() }
    }
    fn new(chemin: Option<PathBuf>) -> Self { Self::nouveau(chemin) }
}

/// Dossier Démarrage de l'utilisateur courant.
///
/// Sur Windows : `APPDATA` (répertoire Roaming), avec repli
/// `USERPROFILE\AppData\Roaming`. Le dossier est créé s'il manque : les
/// profils nomades ou verrouillés peuvent ne pas l'avoir encore.
/// Hors Windows : `None` (il n'existe pas de `shell:startup` Linux/macOS).
pub fn dossier_demarrage() -> Option<PathBuf> {
    let dossier = chemin_dossier_startup()?;
    if dossier.is_dir() || std::fs::create_dir_all(&dossier).is_ok() {
        Some(dossier)
    } else {
        None
    }
}

/// Chemin CANDIDAT du dossier Démarrage, SANS rien créer. Utilisé par la
/// désactivation : retirer une entrée ne doit jamais recréer un dossier vide.
fn chemin_dossier_startup() -> Option<PathBuf> {
    #[cfg(windows)]
    {
        let racine = std::env::var_os("APPDATA")
            .map(PathBuf::from)
            .or_else(|| std::env::var_os("USERPROFILE")
                .map(|u| PathBuf::from(u).join("AppData").join("Roaming")))?;
        Some(racine.join(SOUS_CHEMIN_STARTUP))
    }
    #[cfg(not(windows))]
    {
        None
    }
}

/// Chemin complet du lanceur dans le dossier Démarrage courant.
pub fn chemin_lanceur() -> Option<PathBuf> {
    dossier_demarrage().map(|d| d.join(NOM_LANCEUR))
}

/// Contenu EXACT du lanceur. Fonction pure, testable sur Linux.
///
/// ASCII uniquement (pas d'accent) : `cmd.exe` utilise la page de code
/// système, et un commentaire accentué peut être mal décodé sur un profil
/// non francophone. `start "" /B` évite d'ouvrir une SECONDE fenêtre ; le
/// helper lui-même est en sous-système Windows (aucune console).
pub fn contenu_lanceur(exe: &Path) -> String {
    // Un chemin Windows ne peut pas contenir de guillemet double : la mise
    // entre guillemets est donc sûre, y compris avec des espaces.
    let chemin = exe.display().to_string();
    format!(
        "@echo off\r\n\
         rem Rose - verification discrete des mises a jour (session utilisateur)\r\n\
         if exist \"{chemin}\" start \"\" /B \"{chemin}\"\r\n\
         exit /B 0\r\n"
    )
}

/// Écrit (ou réécrit, de façon idempotente) le lanceur dans `dossier`.
/// Le contenu est RELU après écriture : `reussi` ne ment pas.
pub fn activer_dans(dossier: &Path, exe: &Path) -> ResultatSession {
    let chemin = dossier.join(NOM_LANCEUR);
    let mut resultat = ResultatSession::new(Some(chemin.clone()));
    let contenu = contenu_lanceur(exe);
    if std::fs::create_dir_all(dossier).is_err() {
        resultat.journal.push(format!("démarrage : création de {} impossible", dossier.display()));
        return resultat;
    }
    match std::fs::write(&chemin, contenu.as_bytes()) {
        Ok(()) => resultat.journal.push(format!("démarrage : lanceur écrit {}", chemin.display())),
        Err(e) => {
            resultat.journal.push(format!("démarrage : écriture de {} impossible — {e}", chemin.display()));
            return resultat;
        }
    }
    match std::fs::read_to_string(&chemin) {
        Ok(relu) if relu == contenu => {
            resultat.reussi = true;
            resultat.journal.push("démarrage : lanceur RELU conforme (session suivante couverte)".to_string());
        }
        Ok(_) => resultat.journal.push("démarrage : lanceur relu DIFFÉRENT du contenu attendu".to_string()),
        Err(e) => resultat.journal.push(format!("démarrage : relecture impossible — {e}")),
    }
    resultat
}

/// Supprime le lanceur de `dossier`. Une entrée déjà absente est un succès
/// (le mode « désactivée » doit rester idempotent). La disparition est RELUE.
pub fn desactiver_dans(dossier: &Path) -> ResultatSession {
    let chemin = dossier.join(NOM_LANCEUR);
    let mut resultat = ResultatSession::new(Some(chemin.clone()));
    if !chemin.exists() {
        resultat.reussi = true;
        resultat.journal.push(format!("démarrage : aucune entrée à retirer ({})", chemin.display()));
        return resultat;
    }
    match std::fs::remove_file(&chemin) {
        Ok(()) => resultat.journal.push(format!("démarrage : entrée retirée {}", chemin.display())),
        Err(e) => {
            resultat.journal.push(format!("démarrage : suppression de {} impossible — {e}", chemin.display()));
            return resultat;
        }
    }
    if !chemin.exists() {
        resultat.reussi = true;
        resultat.journal.push("démarrage : absence RELUE (plus de relance au prochain logon)".to_string());
    } else {
        resultat.journal.push("démarrage : le fichier existe ENCORE après suppression".to_string());
    }
    resultat
}

/// Active l'auto-démarrage pour le chemin RÉEL du helper.
pub fn activer(exe: &Path) -> ResultatSession {
    match dossier_demarrage() {
        Some(dossier) => activer_dans(&dossier, exe),
        None => {
            let mut r = ResultatSession::new(None);
            r.journal.push("démarrage : dossier shell:startup introuvable (hors Windows ?)".to_string());
            r
        }
    }
}

/// Retire l'auto-démarrage. Appelé par `rose-tray --disable`, par le menu
/// « Désactiver le helper » et quand le setup repasse en « Désactivée ».
pub fn desactiver() -> ResultatSession {
    match chemin_dossier_startup() {
        Some(dossier) => desactiver_dans(&dossier),
        None => {
            let mut r = ResultatSession::new(None);
            r.journal.push("démarrage : dossier shell:startup introuvable (hors Windows ?)".to_string());
            r
        }
    }
}

/* ═══════════════════════════════════════════════════════════════════════
   LANCEMENT IMMÉDIAT — l'entrée `shell:startup` ne suffit PAS
   ═══════════════════════════════════════════════════════════════════════

   Écrire `rose-tray.cmd` ne fait QUE couvrir la session suivante. L'utilisateur
   qui choisit « Automatique (discret) » et termine le setup doit VOIR l'icône
   tout de suite : on spawn donc `rose-tray.exe` ici, en processus détaché,
   SANS attendre, SANS console, SANS service Windows ni tâche planifiée.
   Chaque étape est journalisée dans `%TEMP%\rose-tray.log` (via
   `setup_core::journal_helper`), y compris l'absence du binaire.
   ═══════════════════════════════════════════════════════════════════════ */

/// Résultat d'un lancement immédiat, avec relecture du succès.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct ResultatLancement {
    /// Binaire effectivement lancé (`None` s'il est absent).
    pub chemin: Option<PathBuf>,
    /// Vrai SEULEMENT si `spawn()` a réussi.
    pub lance: bool,
    /// Lignes écrites dans `%TEMP%\rose-tray.log`.
    pub journal: Vec<String>,
}

/// Commande du helper : DETACHED_PROCESS | CREATE_NO_WINDOW sous Windows
/// (aucune fenêtre console, aucun parent), neutre sur les autres systèmes.
pub fn commande_helper(exe: &Path) -> std::process::Command {
    #[allow(unused_mut)]
    let mut commande = std::process::Command::new(exe);
    #[cfg(windows)]
    {
        use std::os::windows::process::CommandExt;
        commande.creation_flags(0x0000_0008 | 0x0800_0000);
    }
    commande
}

/// Lance le helper MAINTENANT (sans `wait`, sans bloquer le setup), et
/// journalise le résultat. Un binaire absent n'est PAS présenté comme lancé.
///
/// Fonction testable sous Linux : `commande_helper` y est un simple
/// `Command::new`, et le journal est partagé avec `rose-tray.rs`.
pub fn lancer_helper_maintenant(exe: &Path) -> ResultatLancement {
    let mut resultat = ResultatLancement {
        chemin: None,
        lance: false,
        journal: Vec::new(),
    };
    if !exe.is_file() {
        resultat.journal.push(format!(
            "helper : binaire {} absent — lancement immédiat impossible", exe.display()
        ));
        for ligne in &resultat.journal {
            crate::setup_core::journal_helper(ligne);
        }
        return resultat;
    }
    resultat.chemin = Some(exe.to_path_buf());
    resultat.journal.push(format!(
        "helper : lancement immédiat DETACHED_PROCESS|CREATE_NO_WINDOW de {}", exe.display()
    ));
    match commande_helper(exe).spawn() {
        Ok(_) => {
            resultat.lance = true;
            resultat.journal.push("helper : spawn OK (processus détaché, sans attente)".to_string());
        }
        Err(e) => {
            resultat.journal.push(format!("helper : spawn ÉCHEC — {e}"));
        }
    }
    for ligne in &resultat.journal {
        crate::setup_core::journal_helper(ligne);
    }
    resultat
}

#[cfg(test)]
mod tests {
    use super::*;

    fn dossier_test(nom: &str) -> PathBuf {
        let nanos = std::time::SystemTime::now()
            .duration_since(std::time::UNIX_EPOCH).map(|d| d.as_nanos()).unwrap_or(0);
        std::env::temp_dir().join(format!("rose-demarrage-{nom}-{}-{}", std::process::id(), nanos))
    }

    #[test]
    fn sous_chemin_startup_est_celui_de_shell_startup() {
        assert_eq!(SOUS_CHEMIN_STARTUP, "Microsoft/Windows/Start Menu/Programs/Startup");
        assert_eq!(NOM_LANCEUR, "rose-tray.cmd");
        // Le chemin complet attendu, tel qu'il est documenté dans TRAY3.md.
        let appdata = PathBuf::from("C:/Users/Toto/AppData/Roaming");
        assert_eq!(appdata.join(SOUS_CHEMIN_STARTUP).join(NOM_LANCEUR),
                   PathBuf::from("C:/Users/Toto/AppData/Roaming/Microsoft/Windows/Start Menu/Programs/Startup/rose-tray.cmd"));
    }

    #[test]
    fn contenu_lanceur_est_un_cmd_ascii_sans_fenetre_supplementaire() {
        let exe = PathBuf::from("C:/Users/Toto/AppData/Local/Programs/Rose/bin/rose-tray.exe");
        let c = contenu_lanceur(&exe);
        assert!(c.starts_with("@echo off\r\n"));
        assert!(c.ends_with("exit /B 0\r\n"));
        assert!(c.contains("if exist"));
        assert!(c.contains("start \"\" /B"));
        assert_eq!(c.matches(&exe.display().to_string()).count(), 2,
                   "le chemin doit servir au test ET au lancement");
        assert!(c.is_ascii(), "un .cmd accentué casse sous une autre page de code");
    }

    #[test]
    fn contenu_lanceur_quote_les_espaces_du_chemin() {
        let exe = PathBuf::from("C:/Program Files/Rose/bin/rose-tray.exe");
        let c = contenu_lanceur(&exe);
        assert!(c.contains("\"C:/Program Files/Rose/bin/rose-tray.exe\""),
                "un chemin avec espace doit être entre guillemets");
    }

    #[test]
    fn activer_puis_desactiver_sont_verifies_par_relecture() {
        let dossier = dossier_test("aller-retour");
        let exe = PathBuf::from("C:/Program Files/Rose/bin/rose-tray.exe");
        let a = activer_dans(&dossier, &exe);
        assert!(a.reussi, "{}", a.journal.join(" | "));
        let chemin = a.chemin.expect("chemin du lanceur");
        assert_eq!(std::fs::read_to_string(&chemin).unwrap(), contenu_lanceur(&exe));
        // Idempotence : relancer l'activation n'empile pas de fichiers.
        assert!(activer_dans(&dossier, &exe).reussi);
        assert_eq!(std::fs::read_dir(&dossier).unwrap().count(), 1);
        let d = desactiver_dans(&dossier);
        assert!(d.reussi, "{}", d.journal.join(" | "));
        assert!(!chemin.exists());
        // Désactiver deux fois reste un succès.
        assert!(desactiver_dans(&dossier).reussi);
        let _ = std::fs::remove_dir_all(&dossier);
    }

    #[test]
    fn desactiver_sans_entree_existante_reussit() {
        let dossier = dossier_test("absent");
        assert!(!dossier.exists());
        let d = desactiver_dans(&dossier);
        assert!(d.reussi);
        assert!(d.journal.iter().any(|l| l.contains("aucune entrée")));
    }

    #[test]
    fn commande_helper_cible_exactement_le_binaire_demande() {
        let exe = PathBuf::from("C:/Program Files/Rose/bin/rose-tray.exe");
        let commande = commande_helper(&exe);
        assert_eq!(commande.get_program(), exe.as_os_str());
        assert_eq!(commande.get_args().count(), 0);
    }

    #[test]
    fn lancer_helper_sans_binaire_ne_ment_pas() {
        let absent = dossier_test("jamais-cree").join("rose-tray.exe");
        let r = lancer_helper_maintenant(&absent);
        assert!(!r.lance);
        assert_eq!(r.chemin, None);
        assert!(r.journal.iter().any(|l| l.contains("absent")));
        assert!(r.journal.iter().any(|l| l.contains("lancement immédiat impossible")));
    }

    #[cfg(unix)]
    #[test]
    fn lancer_helper_ne_bloque_pas_le_setup() {
        use std::os::unix::fs::PermissionsExt;
        let dossier = dossier_test("spawn");
        std::fs::create_dir_all(&dossier).unwrap();
        let exe = dossier.join("rose-tray-factice");
        std::fs::write(&exe, "#!/bin/sh\nsleep 1\n").unwrap();
        std::fs::set_permissions(&exe, std::fs::Permissions::from_mode(0o755)).unwrap();
        let debut = std::time::Instant::now();
        let r = lancer_helper_maintenant(&exe);
        let ecoule = debut.elapsed();
        assert!(r.lance, "{}", r.journal.join(" | "));
        assert_eq!(r.chemin.as_deref(), Some(exe.as_path()));
        assert!(r.journal.iter().any(|l| l.contains("spawn OK")));
        assert!(ecoule < std::time::Duration::from_millis(700),
                "spawn a bloqué le setup pendant {:?}", ecoule);
        // Le fils n'a peut-être pas encore ouvert son script : on lui laisse
        // le temps de le charger avant de nettoyer le dossier temporaire.
        std::thread::sleep(std::time::Duration::from_millis(250));
        let _ = std::fs::remove_dir_all(&dossier);
    }

    #[test]
    fn lancement_immediat_sans_service_ni_tache_planifiee() {
        // Même technique que les tests UI : on lit la source AVANT les tests
        // pour ne pas compter nos propres chaînes littérales.
        let code = include_str!("demarrage.rs").split("#[cfg(test)]").next().unwrap();
        let fonction = &code[code.find("pub fn lancer_helper_maintenant").unwrap()..];
        assert!(fonction.contains("commande_helper(exe).spawn()"),
                "le helper doit être lancé tout de suite, pas seulement au prochain logon");
        assert!(!fonction.contains(".wait()"), "le setup ne doit PAS attendre le helper");
        assert!(!code.contains("schtasks"), "aucune tâche planifiée");
        assert!(!code.contains("sc create"), "aucun service Windows");
        // Le doc du module CITE `HKLM` pour expliquer ce qu'on ne fait PAS :
        // on ne vérifie que le corps de la fonction de lancement.
        assert!(!fonction.contains("HKLM"), "tout est sous le profil utilisateur");
        assert!(code.contains("setup_core::journal_helper"), "résultat journalisé");
    }
}

// ═══════════════════════════════════════════════════════════════════════
// VAGUE 4 — chronométrage du chemin d'amorçage (`ROSE_STARTUP_TRACE`).
// ═══════════════════════════════════════════════════════════════════════
//
// Ce module n'a RIEN à voir avec `shell:startup` ci-dessus : il porte le
// même nom parce qu'il mesure le DÉMARRAGE DU PROCESSUS, pas son
// auto-enregistrement. Il est volontairement sans dépendance (std seul),
// inerte sans la variable d'environnement, et n'écrit jamais sur stdout :
// les oracles du banc et des tests restent bit-identiques.
//
// Il répond à une question que `rose debug-lenteur` ne peut pas trancher :
// combien de temps se passe AVANT le premier `Instant` de `main`, et
// combien dans chaque phase du chemin d'amorçage (console, argv,
// normalisation, préparation de l'exécution). Voir docs/OPT_STARTUP.md.

#[cfg(not(target_arch = "wasm32"))]
pub mod trace {
    use std::time::Instant;

    /// Trace des phases, inactive par défaut.
    ///
    /// Quand `ROSE_STARTUP_TRACE` est posé, chaque `marquer` accumulate le
    /// temps écoulé depuis la marque précédente, et `rapport` (ou le `Drop`)
    /// écrit une ligne `TRACE-STARTUP …` sur STDERR. Aucune écriture sur
    /// stdout, aucun changement de code de sortie.
    pub struct Trace {
        debut: Instant,
        dernier: Instant,
        actif: bool,
        phases: Vec<(&'static str, u128)>,
        publie: bool,
    }

    impl Trace {
        /// Capture l'entrée dans `main`. Un seul `var_os` : le coût est nul
        /// sur le chemin courant (pas de variable → aucun timer supplémentaire).
        pub fn nouveau() -> Self {
            let actif = std::env::var_os("ROSE_STARTUP_TRACE").is_some();
            let maintenant = Instant::now();
            Self { debut: maintenant, dernier: maintenant, actif,
                   phases: Vec::new(), publie: false }
        }

        /// Marque une phase du chemin d'amorçage. Sans effet si la trace
        /// n'est pas demandée.
        pub fn marquer(&mut self, nom: &'static str) {
            if !self.actif { return; }
            let maintenant = Instant::now();
            self.phases.push((nom, maintenant.duration_since(self.dernier).as_nanos()));
            self.dernier = maintenant;
        }

        /// Écrit le rapport, une seule fois, sur stderr.
        pub fn rapport(&mut self) {
            if !self.actif || self.publie { return; }
            self.publie = true;
            eprintln!("TRACE-STARTUP depuis_entree_main={}us",
                      self.debut.elapsed().as_micros());
            for (nom, ns) in &self.phases {
                eprintln!("TRACE-STARTUP {nom}={ns}ns");
            }
        }
    }

    impl Drop for Trace {
        fn drop(&mut self) { self.rapport(); }
    }

    #[cfg(test)]
    mod tests {
        use super::Trace;

        #[test]
        fn trace_inerte_sans_variable() {
            // La variable n'est pas posée par `cargo test` ; aucun rapport,
            // aucune allocation de phases.
            if std::env::var_os("ROSE_STARTUP_TRACE").is_some() { return; }
            let mut t = Trace::nouveau();
            t.marquer("console");
            assert!(t.phases.is_empty());
            t.rapport();
            assert!(!t.publie);
        }
    }
}

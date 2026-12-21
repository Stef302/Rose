//! Spécificités Windows de la console interactive.
//!
//! Ce module règle deux problèmes mesurés par l'utilisateur :
//!
//! 1. **Fenêtre de console sans icône.** Quand on double-clique un fichier
//!    `.rose`, l'Explorateur lance `rose.exe`, ce qui ouvre une fenêtre de
//!    console.
//!
//! 2. **La fenêtre se ferme trop vite.** Un programme Rose affiche son
//!    résultat puis se termine : la console disparaît avant qu'on ait pu le
//!    lire. On détecte que la console a été ouverte POUR NOUS (un seul
//!    processus y est rattaché) et on attend une frappe avant de rendre la
//!    main. Lancé depuis un terminal déjà ouvert, rien ne change.
//!
//! `ROSE_NO_PAUSE=1` désactive l'attente (utile en script).
//!
//! ⚠ **NE JAMAIS utiliser `SendMessageW` sur la fenêtre de console.** Elle
//! appartient à `conhost.exe` : un envoi SYNCHRONE depuis le programme
//! console peut se bloquer (le processus attend conhost, qui attend le
//! verrou de console que nous détenons) — le programme ne rend alors plus la
//! main et l'utilisateur ne voit qu'une fenêtre VIDE, avec les bordures
//! seules (mesuré). On utilise `PostMessageW`, qui ne bloque jamais, et on
//! poste depuis un fil séparé pour que le programme ne dépende même pas du
//! résultat.

/// Vrai quand l'entrée standard est un terminal (un vrai clavier).
#[cfg(windows)]
fn entree_est_un_terminal() -> bool {
    use std::ffi::c_void;
    unsafe extern "system" {
        fn GetStdHandle(n: u32) -> *mut c_void;
        fn GetConsoleMode(h: *mut c_void, m: *mut u32) -> i32;
    }
    const STD_INPUT_HANDLE: u32 = 0xFFFF_FFF6;
    unsafe {
        let h = GetStdHandle(STD_INPUT_HANDLE);
        if h.is_null() || h as isize == -1 { return false; }
        let mut mode = 0u32;
        GetConsoleMode(h, &mut mode) != 0
    }
}

#[cfg(not(windows))]
fn entree_est_un_terminal() -> bool {
    use std::io::IsTerminal;
    std::io::stdin().is_terminal()
}

/// Vrai quand la console a été ouverte pour ce seul programme.
pub fn console_ephemere() -> bool {
    if std::env::var("ROSE_NO_PAUSE").is_ok() || std::env::var("ROSE_SHELL_PERSIST").is_ok() {
        return false;
    }
    #[cfg(windows)]
    {
        use std::ffi::c_void;
        unsafe extern "system" {
            fn GetConsoleProcessList(pids: *mut u32, n: u32) -> u32;
        }
        let mut pids = [0u32; 8];
        // Une console partagée par plusieurs programmes (cmd, PowerShell,
        // Windows Terminal) a plus d'un PID rattaché : dans ce cas, on ne
        // bloque surtout pas.
        unsafe {
            let n = GetConsoleProcessList(pids.as_mut_ptr(), pids.len() as u32);
            n == 1
        }
    }
    #[cfg(not(windows))]
    {
        false
    }
}

/// Attend une frappe avant de rendre la main (fenêtre ouverte par double-clic).
///
/// ⚠⚠⚠ PAS D'ATTENTE QUAND L'ENTRÉE EST REDIRIGÉE (16/11).
/// Mesuré : un programme lancé avec l'entrée en « nul » (`Stdio::null()`,
/// un script, un outil de mesure) restait BLOQUÉ sur « Appuyez sur Entrée »
/// — la lecture rendait EOF et la fenêtre ne se fermait jamais. On ne pose
/// donc la question que si l'entrée est un VRAI clavier (terminal).
pub fn attendre_fermeture() {
    if !console_ephemere() {
        return;
    }
    if !entree_est_un_terminal() {
        return;
    }
    print!("\nAppuyez sur Entrée pour fermer… ");
    use std::io::Write;
    let _ = std::io::stdout().flush();
    let mut ligne = String::new();
    let _ = std::io::stdin().read_line(&mut ligne);
}

/// Prépare la console : titre de la fenêtre, et icône posée en différé.
///
/// ⚠⚠⚠ LE TITRE N'EST POSÉ QUE DANS UNE CONSOLE ÉPHÉMÈRE (16/11).
/// Mesuré chez l'utilisateur : « je vois que ça met à jour dans Windows
/// Terminal l'entête passant de powershell à Rose et sa description quand
/// c'est exécuté ». C'est exactement ce que faisait `SetConsoleTitleW`
/// appelé ici pour TOUS les lancements : dans Windows Terminal, le titre
/// de la fenêtre devient celui de l'onglet, donc lancer un programme Rose
/// depuis un onglet PowerShell renommait l'onglet « Rose 0.1.5 — console
/// interactive ».
///
/// ⚠ La règle : si la console est PARTAGÉE (Windows Terminal, cmd ouvert,
/// PowerShell…), elle a plusieurs processus rattachés — c'est le shell de
/// l'utilisateur, PAS la nôtre : on ne touche NI au titre NI à l'icône.
/// Si la console a été ouverte POUR NOUS (double-clic sur un `.rose`), on
/// la personnalise : elle porte la rose et son titre.
///
/// ⚠ Effet de bord bienvenu : on supprime aussi les deux appels système
/// qui précédaient la première écriture. C'est le suspect n°2 de la
/// « lenteur avant l'affichage » (voir `rose debug-lenteur`).
pub fn preparer() {
    #[cfg(windows)]
    {
        // ⚠ Console PARTAGÉE : on ne renomme rien et on ne pose aucune
        // icône. Le shell de l'utilisateur garde son identité.
        if !console_ephemere() {
            return;
        }
        unsafe extern "system" {
            fn SetConsoleTitleW(titre: *const u16) -> i32;
            fn SetConsoleOutputCP(cp: u32) -> i32;
        }
        unsafe {
            // UTF-8 (code page 65001) pour les accents français.
            SetConsoleOutputCP(65001);
            // Titre de la fenêtre : « Rose 0.1.5 ».
            let titre: Vec<u16> = format!("Rose {} — console interactive", env!("CARGO_PKG_VERSION"))
                .encode_utf16()
                .chain(std::iter::once(0))
                .collect();
            SetConsoleTitleW(titre.as_ptr());
        }
        // L'icône est posée dans un fil à part, et par `PostMessageW` :
        // jamais d'attente, jamais de blocage du programme.
        let _ = std::thread::Builder::new()
            .name("rose-icone".to_string())
            .spawn(poser_icone_console);
    }
}

/// Pose l'icône Rose sur la fenêtre de console, sans jamais bloquer.
#[cfg(windows)]
fn poser_icone_console() {
    use std::ffi::c_void;
    unsafe extern "system" {
        fn GetConsoleWindow() -> isize;
        fn PostMessageW(hwnd: isize, msg: u32, wparam: usize, lparam: isize) -> isize;
        fn GetModuleHandleW(nom: *const u16) -> isize;
        fn GetSystemMetrics(i: i32) -> i32;
        fn LoadImageW(inst: isize, nom: *const u16, type_: u32,
                      cx: i32, cy: i32, drapeaux: u32) -> *mut c_void;
    }
    const WM_SETICON: u32 = 0x0080;
    const ICON_BIG: usize = 1;
    const ICON_SMALL: usize = 0;
    const RT_GROUP_ICON: u32 = 14;
    const LR_DEFAULTSIZE: u32 = 0x0040;
    const LR_SHARED: u32 = 0x8000;
    const SM_CXSMICON: i32 = 49;
    const SM_CYSMICON: i32 = 50;

    unsafe {
        let hfenetre = GetConsoleWindow();
        if hfenetre == 0 {
            return;
        }
        let inst = GetModuleHandleW(std::ptr::null());
        // MAKEINTRESOURCE(1) : l'identifiant 1 comme pointeur.
        let grande = LoadImageW(inst, 1 as *const u16, RT_GROUP_ICON,
                                0, 0, LR_DEFAULTSIZE | LR_SHARED);
        if !grande.is_null() {
            PostMessageW(hfenetre, WM_SETICON, ICON_BIG, grande as isize);
        }
        let petite = LoadImageW(inst, 1 as *const u16, RT_GROUP_ICON,
                                GetSystemMetrics(SM_CXSMICON),
                                GetSystemMetrics(SM_CYSMICON),
                                LR_DEFAULTSIZE | LR_SHARED);
        if !petite.is_null() {
            PostMessageW(hfenetre, WM_SETICON, ICON_SMALL, petite as isize);
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn rose_no_pause_desactive_l_attente() {
        // `ROSE_NO_PAUSE=1` doit rendre la console NON éphémère : c'est le
        // moyen de ne jamais bloquer (scripts, CI).
        unsafe { std::env::set_var("ROSE_NO_PAUSE", "1") };
        let ephemere = console_ephemere();
        unsafe { std::env::remove_var("ROSE_NO_PAUSE") };
        assert!(!ephemere, "ROSE_NO_PAUSE doit désactiver l'attente");
    }
}

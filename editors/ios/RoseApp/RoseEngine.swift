//
//  RoseEngine.swift
//  Rose — moteur d'exécution Rose pour iOS
//
//  Le moteur est le module WebAssembly Rose déjà livré
//  (rose.wasm, l'interpréteur complet Rust + JIT) exécuté dans une
//  WKWebView hors-ligne. La page HTML et la glue JavaScript
//  (rose-wasm.js) sont embarquées dans le bundle : aucune connexion
//  réseau n'est nécessaire.
//
//  Cycle :
//    1. RoseEngine charge la page HTML locale dans une WKWebView.
//    2. La page instancie rose.wasm (via WebAssembly.instantiate sur les
//       octets base64 injectés, pour éviter tout fetch cross-origin).
//    3. execute(source) est appelé depuis Swift, la sortie remonte par
//       un message handler (window.webkit.messageHandlers.rose).
//
//  Si le WASM ne charge pas, l'état passe à `.indisponible` et l'interface
//  affiche un message clair : l'application ne plante jamais.
//

import Combine
import Foundation
import WebKit

/// État du moteur Rose.
enum EtatMoteur: Equatable {
    case chargement
    case pret(version: String)
    case indisponible(message: String)
}

/// Un résultat d'exécution.
struct ResultatRose {
    let sortie: String
    let erreur: Bool
}

/// Pont Swift ⇄ WKWebView vers le moteur Rose WASM.
///
/// `RoseEngine` est un objet observable : l'interface réagit à `etat`.
/// Toutes les méthodes publiques doivent être appelées sur le thread
/// principal (l'UI SwiftUI l'impose de fait).
final class RoseEngine: NSObject, ObservableObject {

    /// État courant du moteur, publié à l'interface.
    @Published private(set) var etat: EtatMoteur = .chargement

    /// Callback invoqué quand une exécution se termine.
    /// (sortie, erreur) — l'interface s'en sert pour remplir la zone de sortie.
    var onResultat: ((ResultatRose) -> Void)?

    private let webView: WKWebView
    private var pret = false
    private var fileAttente: [String] = []

    /// Nom du canal de communication JS → Swift.
    private static let canal = "rose"

    override init() {
        // Configuration : un seul message handler, pas de réseau nécessaire.
        let config = WKWebViewConfiguration()
        let contenu = WKUserContentController()
        config.userContentController = contenu
        config.defaultWebpagePreferences.allowsContentJavaScript = true

        self.webView = WKWebView(frame: .zero, configuration: config)

        super.init()

        contenu.add(self, name: RoseEngine.canal)
        webView.navigationDelegate = self
        webView.isOpaque = false
        webView.backgroundColor = .clear

        chargerPage()
    }

    /// Vue WebView sous-jacente (utile pour l'aperçu ou le débogage).
    var vue: WKWebView { webView }

    // MARK: - Chargement

    /// Charge la page HTML embarquée dans le bundle.
    private func chargerPage() {
        guard let url = Bundle.main.url(forResource: "index", withExtension: "html", subdirectory: "web")
                ?? Bundle.main.url(forResource: "index", withExtension: "html") else {
            etat = .indisponible(message: "La page du moteur (index.html) est absente du bundle.")
            return
        }
        // loadFileURL avec readAccessTo = dossier web : la page peut lire
        // rose-wasm.js et rose.wasm sans réseau (hors-ligne garanti).
        let dossier = url.deletingLastPathComponent()
        webView.loadFileURL(url, allowingReadAccessTo: dossier)
    }

    // MARK: - Exécution

    /// Exécute un programme Rose. Si le moteur n'est pas encore prêt, la
    /// requête est mise en file et lancée dès l'initialisation.
    func execute(_ source: String) {
        guard pret else {
            fileAttente.append(source)
            if case .indisponible = etat {
                onResultat?(ResultatRose(sortie: "Moteur indisponible — impossible d'exécuter.", erreur: true))
            }
            return
        }
        envoyerExecution(source)
    }

    /// Envoie le source au moteur JS.
    private func envoyerExecution(_ source: String) {
        // Sérialisation JSON sûre (échappe guillemets, retours ligne, Unicode).
        guard let donnees = try? JSONSerialization.data(withJSONObject: [source], options: []),
              let json = String(data: donnees, encoding: .utf8) else {
            onResultat?(ResultatRose(sortie: "Erreur interne : encodage du source impossible.", erreur: true))
            return
        }
        // json vaut ["..."] : on retire les crochets pour obtenir une chaîne.
        let litteral = String(json.dropFirst().dropLast())
        let script = "window.roseExecuter(\(litteral));"
        webView.evaluateJavaScript(script) { [weak self] _, erreur in
            if let erreur = erreur {
                self?.onResultat?(ResultatRose(sortie: "Erreur du moteur : \(erreur.localizedDescription)", erreur: true))
            }
        }
    }

    /// Vide la file d'attente une fois le moteur prêt.
    private func viderFileAttente() {
        let attente = fileAttente
        fileAttente.removeAll()
        for source in attente {
            envoyerExecution(source)
        }
    }
}

// MARK: - WKScriptMessageHandler

extension RoseEngine: WKScriptMessageHandler {
    /// Reçoit les messages de la page JS.
    /// Format attendu : dictionnaire { "type": "pret"|"sortie"|"erreur", ... }.
    func userContentController(_ userContentController: WKUserContentController,
                               didReceive message: WKScriptMessage) {
        guard let corps = message.body as? [String: Any],
              let type = corps["type"] as? String else { return }

        switch type {
        case "pret":
            let version = corps["version"] as? String ?? "?"
            pret = true
            etat = .pret(version: version)
            viderFileAttente()

        case "sortie":
            let texte = corps["texte"] as? String ?? ""
            let erreur = corps["erreur"] as? Bool ?? false
            onResultat?(ResultatRose(sortie: texte, erreur: erreur))

        case "indisponible":
            let message = corps["message"] as? String ?? "Le module WASM n'a pas pu être chargé."
            etat = .indisponible(message: message)

        default:
            break
        }
    }
}

// MARK: - WKNavigationDelegate

extension RoseEngine: WKNavigationDelegate {
    /// Échec de chargement de la page : message clair, pas de crash.
    func webView(_ webView: WKWebView, didFailProvisionalNavigation navigation: WKNavigation!,
                 withError error: Error) {
        etat = .indisponible(message: "La page du moteur n'a pas pu être chargée : \(error.localizedDescription)")
    }

    func webView(_ webView: WKWebView, didFail navigation: WKNavigation!, withError error: Error) {
        etat = .indisponible(message: "La page du moteur n'a pas pu être chargée : \(error.localizedDescription)")
    }
}

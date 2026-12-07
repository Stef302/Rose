//
//  ContentView.swift
//  Rose — écran principal de l'application iOS
//
//  Disposition verticale :
//    • en-tête (titre « Rose » + état du moteur)
//    • éditeur de code Rose (monospace, coloration par ligne)
//    • boutons d'exemples pré-chargés
//    • bouton « Exécuter »
//    • zone de sortie (défilante)
//
//  Toute l'interface et les messages sont en français.
//

import SwiftUI
import WebKit

// MARK: - Palette (rouge vif + lime, comme le site et l'app Android)

private enum Palette {
    static let fond      = Color(red: 0.13, green: 0.13, blue: 0.13)   // #212121
    static let panneau   = Color(red: 0.17, green: 0.17, blue: 0.17)
    static let rouge     = Color(red: 1.0,  green: 0.23, blue: 0.23)   // #ff3b3b
    static let lime      = Color(red: 0.75, green: 1.0,  blue: 0.0)    // #bfff00
    static let texte     = Color(red: 0.98, green: 0.98, blue: 0.98)
    static let gris      = Color(red: 0.67, green: 0.67, blue: 0.67)
}

// MARK: - ContentView

/// WKWebView est une UIView : SwiftUI ne la connaît pas directement.
/// Cette enveloppe la rend affichable (taille nulle dans ContentView).
struct MoteurWebView: UIViewRepresentable {
    let webView: WKWebView

    func makeUIView(context: Context) -> WKWebView { webView }
    func updateUIView(_ uiView: WKWebView, context: Context) {}
}

struct ContentView: View {
    @StateObject private var moteur = RoseEngine()

    @State private var code: String = Exemples.premier.code
    @State private var sortie: String = ""
    @State private var sortieErreur: Bool = false
    @State private var enExecution: Bool = false

    var body: some View {
        VStack(spacing: 0) {
            entete
            Divider().background(Palette.gris.opacity(0.3))

            ScrollView {
                VStack(alignment: .leading, spacing: 14) {
                    zoneEditeur
                    rangeeExemples
                    boutonExecuter
                    zoneSortie
                }
                .padding(16)
            }
        }
        .background(Palette.fond.ignoresSafeArea())
        .foregroundColor(Palette.texte)
        .onAppear {
            // Le moteur remplit la zone de sortie à chaque exécution.
            moteur.onResultat = { resultat in
                enExecution = false
                sortieErreur = resultat.erreur
                sortie = resultat.sortie.isEmpty ? "(aucune sortie)" : resultat.sortie
            }
        }
        // La WebView doit vivre dans la hiérarchie pour s'exécuter ;
        // on l'inclut en taille nulle, invisible.
        .background(MoteurWebView(webView: moteur.vue).frame(width: 1, height: 1).opacity(0.0))
    }

    // MARK: - En-tête

    private var entete: some View {
        HStack(alignment: .center, spacing: 12) {
            Text("Rose")
                .font(.system(size: 28, weight: .heavy, design: .rounded))
                .foregroundColor(Palette.rouge)
            Spacer()
            etatBadge
        }
        .padding(.horizontal, 16)
        .padding(.vertical, 12)
        .background(Palette.panneau)
    }

    private var etatBadge: some View {
        let (texte, couleur): (String, Color) = {
            switch moteur.etat {
            case .chargement:
                return ("Moteur : chargement…", Palette.gris)
            case .pret(let version):
                return ("Moteur : \(version)", Palette.lime)
            case .indisponible:
                return ("Moteur indisponible", Palette.rouge)
            }
        }()
        return Text(texte)
            .font(.system(size: 12, weight: .semibold, design: .monospaced))
            .foregroundColor(couleur)
            .lineLimit(1)
    }

    // MARK: - Éditeur

    private var zoneEditeur: some View {
        VStack(alignment: .leading, spacing: 6) {
            Text("Code Rose")
                .font(.system(size: 13, weight: .semibold))
                .foregroundColor(Palette.gris)

            TextEditor(text: $code)
                .font(.system(size: 15, design: .monospaced))
                .foregroundColor(Palette.texte)
                .fondDeScrollMasque()
                .background(Palette.panneau)
                .cornerRadius(8)
                .overlay(
                    RoundedRectangle(cornerRadius: 8)
                        .stroke(Palette.gris.opacity(0.4), lineWidth: 1)
                )
                .frame(minHeight: 180)
                .autocorrectionDisabled(true)
                .textInputAutocapitalization(.never)

            // Coloration simple par ligne : aperçu des mots-clés reconnus.
            apercuColoration
        }
    }

    /// Coloration simple : affiche une légende des couleurs utilisées.
    /// (TextEditor ne permet pas d'attributs par caractère ; on rend donc
    /// une bande de légende qui reflète la classification des lignes.)
    private var apercuColoration: some View {
        let classes = Coloration.classer(lignes: code)
        return ScrollView(.horizontal, showsIndicators: false) {
            HStack(spacing: 4) {
                ForEach(Array(classes.enumerated()), id: \.offset) { paire in
                    Text("\(paire.offset + 1)")
                        .font(.system(size: 11, design: .monospaced))
                        .foregroundColor(paire.element)
                        .padding(.horizontal, 3)
                        .padding(.vertical, 1)
                        .background(Color.white.opacity(0.04))
                        .cornerRadius(3)
                }
            }
        }
    }

    // MARK: - Exemples

    private var rangeeExemples: some View {
        VStack(alignment: .leading, spacing: 6) {
            Text("Exemples")
                .font(.system(size: 13, weight: .semibold))
                .foregroundColor(Palette.gris)
            ScrollView(.horizontal, showsIndicators: false) {
                HStack(spacing: 8) {
                    ForEach(Exemples.tous) { exemple in
                        Button(action: {
                            code = exemple.code
                            sortie = ""
                            sortieErreur = false
                        }) {
                            Text(exemple.titre)
                                .font(.system(size: 12, weight: .semibold, design: .monospaced))
                                .foregroundColor(Palette.lime)
                                .padding(.horizontal, 10)
                                .padding(.vertical, 6)
                                .background(Color.white.opacity(0.06))
                                .overlay(
                                    RoundedRectangle(cornerRadius: 6)
                                        .stroke(Palette.lime.opacity(0.4), lineWidth: 1)
                                )
                                .cornerRadius(6)
                        }
                        .buttonStyle(.plain)
                    }
                }
            }
        }
    }

    // MARK: - Bouton Exécuter

    private var boutonExecuter: some View {
        Button(action: executer) {
            HStack {
                if enExecution {
                    ProgressView()
                        .progressViewStyle(.circular)
                        .tint(.white)
                        .scaleEffect(0.8)
                }
                Text(enExecution ? "Exécution…" : "Exécuter")
                    .font(.system(size: 16, weight: .bold, design: .rounded))
            }
            .frame(maxWidth: .infinity)
            .padding(.vertical, 14)
            .background(Palette.rouge)
            .foregroundColor(.white)
            .cornerRadius(10)
        }
        .buttonStyle(.plain)
        .disabled(enExecution || !estPret)
        .opacity(estPret ? 1.0 : 0.5)
    }

    private var estPret: Bool {
        if case .pret = moteur.etat { return true }
        return false
    }

    private func executer() {
        guard !enExecution else { return }
        guard case .pret = moteur.etat else {
            sortieErreur = true
            sortie = "Le moteur n'est pas encore prêt. Patientez quelques instants."
            return
        }
        enExecution = true
        sortie = ""
        sortieErreur = false
        moteur.execute(code)
    }

    // MARK: - Zone de sortie

    private var zoneSortie: some View {
        VStack(alignment: .leading, spacing: 6) {
            HStack {
                Text("Sortie")
                    .font(.system(size: 13, weight: .semibold))
                    .foregroundColor(Palette.gris)
                Spacer()
                if !sortie.isEmpty {
                    Button(action: { sortie = ""; sortieErreur = false }) {
                        Text("Effacer")
                            .font(.system(size: 12))
                            .foregroundColor(Palette.gris)
                    }
                    .buttonStyle(.plain)
                }
            }

            if case .indisponible(let message) = moteur.etat {
                Text(message)
                    .font(.system(size: 13, design: .monospaced))
                    .foregroundColor(Palette.rouge)
                    .padding(10)
                    .frame(maxWidth: .infinity, alignment: .leading)
                    .background(Palette.panneau)
                    .cornerRadius(8)
            } else {
                ScrollView {
                    Text(sortie.isEmpty ? "La sortie du programme apparaîtra ici." : sortie)
                        .font(.system(size: 14, design: .monospaced))
                        .foregroundColor(sortieErreur ? Palette.rouge : Palette.texte)
                        .frame(maxWidth: .infinity, alignment: .leading)
                        .padding(10)
                }
                .frame(minHeight: 100, maxHeight: 220)
                .background(Palette.panneau)
                .cornerRadius(8)
                .overlay(
                    RoundedRectangle(cornerRadius: 8)
                        .stroke(Palette.gris.opacity(0.4), lineWidth: 1)
                )
            }
        }
    }
}

// MARK: - Exemples pré-chargés

struct Exemple: Identifiable {
    let id = UUID()
    let titre: String
    let code: String
}

enum Exemples {
    static let premier = Exemple(titre: ">> 42", code: ">> 42")

    static let tous: [Exemple] = [
        Exemple(titre: ">> 42", code: ">> 42"),
        Exemple(titre: ">> 1+2", code: ">> 1+2"),
        Exemple(titre: "carre", code: """
        fn carre($n: entier) -> entier { retour $n * $n }
        >> carre(5)
        """),
        Exemple(titre: "liste", code: """
        $l = [1, 2, 3]
        >> longueur($l)
        """),
    ]
}

// MARK: - Coloration simple par ligne

/// Classification légère d'une ligne Rose → couleur (pour la légende).
enum Coloration {
    static func classer(lignes: String) -> [Color] {
        lignes
            .components(separatedBy: "\n")
            .map { ligne in
                let l = ligne.trimmingCharacters(in: .whitespaces)
                if l.isEmpty { return Color.clear }
                if l.hasPrefix("//") || l.hasPrefix("#") {
                    return Color(red: 0.67, green: 0.67, blue: 0.67)  // commentaire : gris
                }
                if l.hasPrefix("fn ") || l.hasPrefix("si ") || l.hasPrefix("tant_que ") || l.hasPrefix("pour ") {
                    return Color(red: 1.0, green: 0.23, blue: 0.23)   // mot-clé : rouge
                }
                if l.hasPrefix(">>") {
                    return Color(red: 0.75, green: 1.0, blue: 0.0)    // demande d'affichage : lime
                }
                return Color(red: 0.85, green: 0.85, blue: 0.85)      // neutre
            }
    }
}

// MARK: - Compatibilité iOS

private extension View {
    /// `.scrollContentBackground(.hidden)` n'existe qu'à partir d'iOS 16 :
    /// on ne l'applique que si disponible pour rester compatible iOS 15.
    @ViewBuilder
    func fondDeScrollMasque() -> some View {
        if #available(iOS 16.0, *) {
            self.scrollContentBackground(.hidden)
        } else {
            self
        }
    }
}

// MARK: - Aperçu

struct ContentView_Previews: PreviewProvider {
    static var previews: some View {
        ContentView()
            .preferredColorScheme(.dark)
    }
}

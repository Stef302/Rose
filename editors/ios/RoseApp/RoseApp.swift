//
//  RoseApp.swift
//  Rose — application iOS du langage Rose
//
//  Point d'entrée SwiftUI. La fenêtre principale héberge ContentView.
//

import SwiftUI

@main
struct RoseApp: App {
    var body: some Scene {
        WindowGroup {
            ContentView()
                .preferredColorScheme(.dark)
        }
    }
}

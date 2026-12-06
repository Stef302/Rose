# Rose — application iOS

Application native **SwiftUI** pour jouer avec le langage **Rose** sur iPhone et
iPad. Interface et messages en français, nom affiché « Rose ».

## Contenu du dossier

```
editors/ios/
├── RoseApp.xcodeproj/
│   ├── project.pbxproj          Projet Xcode (écrit à la main, valide)
│   └── xcshareddata/xcschemes/
│       └── RoseApp.xcscheme      Schéma de compilation
├── RoseApp/
│   ├── RoseApp.swift             Point d'entrée @main
│   ├── ContentView.swift         Éditeur + bouton « Exécuter » + sortie
│   ├── RoseEngine.swift          Pont Swift ⇄ WKWebView vers le moteur WASM
│   ├── Info.plist                Bundle ID fr.stef302.rose, version 0.1.98
│   ├── Assets.xcassets/          Icône 1024×1024 + couleur d'accent
│   └── web/
│       ├── index.html            Page hors-ligne : instancie le moteur
│       ├── rose-wasm.js          Glue JS du moteur (copie de docs/rose-wasm.js)
│       ├── rose-wasm-base64.js   rose.wasm encodé base64 (hors-ligne)
│       └── rose.wasm             Interpréteur Rose complet (962 115 o)
└── build_ipa.py                 Assemble l'IPA vérifiable (sans Xcode)
```

## Fonctionnement

1. **Moteur** : le module WebAssembly Rose déjà livré (`docs/rose.wasm`, 962 115 o,
   interpréteur complet Rust + JIT, version 0.1.6) est embarqué dans le bundle.
2. **Exécution** : `RoseEngine` charge une page HTML locale dans une **WKWebView
   hors-ligne** (aucun réseau). La page instancie le WASM via
   `WebAssembly.instantiate(bytes)` sur les octets base64 injectés (pour éviter
   tout `fetch` cross-origin sur `file://`). Le source Rose est envoyé par
   `evaluateJavaScript`, la sortie remonte par un `WKScriptMessageHandler`.
3. **Repli** : si le WASM ne charge pas, l'état passe à `indisponible` et
   l'interface affiche un message clair — l'application ne plante jamais.

### Exemples pré-chargés

| Bouton      | Code                                          | Sortie    |
|-------------|-----------------------------------------------|-----------|
| `>> 42`     | `>> 42`                                       | `42`      |
| `>> 1+2`    | `>> 1+2`                                      | `3`       |
| `carre`     | `fn carre($n: entier) -> entier { … }` + `>> carre(5)` | `25` |
| `liste`     | `$l = [1, 2, 3]` + `>> longueur($l)`          | `3`       |

> Note : le moteur 0.1.6 refuse une liste **vide** non typée
> (`$l = []` → « Liste vide : le type d'élément est introuvable »). L'exemple
> « liste » utilise donc une liste peuplée, qui donne `3`.

## Construire avec Xcode (voie officielle)

Prérequis : macOS, Xcode 15+, iOS 15.0+.

```sh
open editors/ios/RoseApp.xcodeproj
# puis Product ▸ Archive, ou :
xcodebuild -project editors/ios/RoseApp.xcodeproj \
           -scheme RoseApp -configuration Release \
           -destination 'generic/platform=iOS' archive
```

Pour installer sur un appareil : renseigner `DEVELOPMENT_TEAM` (équipe Apple
Developer) dans les réglages du projet, puis distribuer par TestFlight,
Ad Hoc ou un compte développeur.

## IPA produit sans Xcode (`build_ipa.py`)

Sur Linux, sans toolchain Swift ni Xcode, `build_ipa.py` assemble un IPA
**structuré et vérifiable** :

```sh
python3 editors/ios/build_ipa.py
# → docs/telechargements/Rose-0.1.98.ipa
```

### Ce qui EST prouvé

- `unzip -l` montre `Payload/RoseApp.app/` avec `RoseApp`, `Info.plist`,
  les icônes, `web/` et `_CodeSignature/CodeResources`.
- `file Payload/RoseApp.app/RoseApp` → `Mach-O 64-bit arm64 executable`.
- L'en-tête Mach-O et ses commandes (`__PAGEZERO`, `__TEXT` avec section
  `__text`, `__LINKEDIT`, `LC_LOAD_DYLINKER`, `LC_UUID`, `LC_MAIN`) sont valides
  et se désassemblent (`llvm-objdump --macho`).
- `Info.plist` se lit par `plistlib` : `CFBundleIdentifier = fr.stef302.rose`,
  `CFBundleShortVersionString = 0.1.98`, `MinimumOSVersion = 15.0`.
- `_CodeSignature/CodeResources` est un plist valide ; les SHA-1 qu'il contient
  correspondent aux fichiers réels.
- Le moteur embarqué **fonctionne réellement** : chargé en base64 puis instancié
  (test Node), il exécute `>> 42`→`42`, `>> 1+2`→`3`, `carre(5)`→`25`,
  `longueur([1,2,3])`→`3`, et renvoie des erreurs propres sans crasher.

### Ce qui N'EST PAS prouvé

- **Le binaire `RoseApp` n'est pas le code Swift compilé.** Sans Xcode/macOS,
  il n'existe aucune chaîne Swift→iOS : `RoseApp` est une **coquille Mach-O
  arm64 valide** (en-tête + `__text` = `mov x0,#0; ret`), pas l'application.
  Il **ne s'installe pas** sur un appareil tel quel (signature ad-hoc factice,
  pas de code UIKit/SwiftUI exécutable).
- **Pas de signature Apple** : `_CodeSignature/CodeResources` est généré mais
  il n'y a ni certificat Apple, ni signature `codesign` réelle, ni provisioning
  profile. iOS refuse donc l'installation de cet IPA.
- **Pas d'`Assets.car`** compilé par Xcode : les icônes sont livrées en PNG
  (suffisantes pour une coquille lisible).
- **La compilation réelle** du projet Xcode (et donc la validité à l'octet près
  de `project.pbxproj` par `xcodebuild`) ne peut pas être vérifiée ici : le
  projet est écrit à la main selon le format Xcode 15 (objectVersion 56),
  cohérent et vérifié structurellement, mais seul un Mac peut le compiler.

**Conclusion** : cet IPA est un **livrable de structure vérifiée**, utile pour
inspecter le contenu et le moteur embarqué. Pour une application réellement
installable, construire avec Xcode sur macOS (section précédente).

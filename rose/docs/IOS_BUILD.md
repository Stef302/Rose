# Construire Rose pour iOS sur macOS

Application SwiftUI `editors/ios/RoseApp.xcodeproj` — bundle `fr.stef302.rose`,
version 0.1.98, cible iOS 15.0+, iPhone et iPad.

Ce document décrit exactement ce qui se fait **sur un Mac avec Xcode**. Depuis
Linux, tout ce qui peut être vérifié sans Xcode l'est par
`python3 editors/ios/audit_ios.py` (cohérence du projet, plist, ressources) ;
l'IPA `docs/telechargements/Rose-0.1.98.ipa` n'est qu'un **bundle structurel
non signé** (exécutable placeholder, voir `editors/ios/README.md`) : il n'est
pas installable et aucun outil de sideloading ne peut le rendre utilisable.

## 1. Prérequis

- macOS 13 (Ventura) ou plus récent.
- Xcode 15 ou plus récent (App Store ou developer.apple.com), ouvert au moins
  une fois pour accepter la licence et installer les composants :
  `sudo xcodebuild -license accept`.
- Un Mac avec les SDK iOS : `xcodebuild -showsdks` doit lister `iphoneos` et
  `iphonesimulator`.
- Pour un appareil physique : un identifiant Apple gratuit (7 jours de durée
  de vie, 3 apps) ou une équipe Apple Developer payante (1 an, TestFlight).
- L'outil `plutil` (fourni avec macOS) pour valider les plists.

## 2. Ouvrir le projet

```sh
git clone git@github.com:Stef302/Rose.git
cd Rose
open editors/ios/RoseApp.xcodeproj
```

Vérifications rapides dans le terminal :

```sh
plutil -lint editors/ios/RoseApp/Info.plist
xcodebuild -list -project editors/ios/RoseApp.xcodeproj
python3 editors/ios/audit_ios.py   # si python3 est installé (Xcode l'inclut)
```

`-list` doit afficher le schéma partagé `RoseApp` et la cible `RoseApp`.

## 3. Simulateur (premier build, sans signature)

1. Schéma `RoseApp`, destination « iPhone 15 » (ou un simulateur installé).
2. `Product ▸ Run` (⌘R).

En ligne de commande :

```sh
xcodebuild -project editors/ios/RoseApp.xcodeproj -scheme RoseApp \
  -configuration Debug \
  -destination 'platform=iOS Simulator,name=iPhone 15' build
```

Aucune équipe de signature n'est nécessaire pour le simulateur. Le moteur WASM
s'exécute dans la WKWebView du simulateur comme sur l'appareil.

## 4. Appareil physique : signature

1. Sélectionner la cible `RoseApp` ▸ onglet **Signing & Capabilities**.
2. Cocher **Automatically manage signing**.
3. **Team** : choisir votre équipe (Personal Team avec un Apple ID gratuit).
4. **Bundle Identifier** : garder `fr.stef302.rose` s'il est libre dans votre
   équipe, sinon `fr.votrenom.rose` (il doit être unique).
5. Branché l'iPhone/iPad en USB/Wi-Fi, le sélectionner comme destination.
6. Sur iOS 16+, activer sur l'appareil **Réglages ▸ Confidentialité et
   sécurité ▸ Mode développeur**, redémarrer, puis faire confiance à votre
   certificat dans **Réglages ▸ Général ▸ VPN et gestion de l'appareil**.
7. `Product ▸ Run`.

Le dépôt ne fixe volontairement pas `DEVELOPMENT_TEAM` : Xcode l'ajoute au
`project.pbxproj` quand vous choisissez une équipe. Évitez de committer cette
ligne (elle est propre à votre compte) ; on peut aussi passer l'équipe sur la
ligne de commande.

## 5. Produire un vrai IPA signé

### Via Xcode (recommandé)

1. Destination **Any iOS Device (arm64)** (pas un simulateur).
2. `Product ▸ Archive`.
3. Dans l'Organizer : **Distribute App** ▸
   - **Development** : IPA pour vos appareils enregistrés ;
   - **Ad Hoc** : IPA pour des UDID précis (AltStore/Sideloadly) ;
   - **App Store Connect** : TestFlight / App Store.
4. Exporter : Xcode écrit un `RoseApp.ipa` signé.

### En ligne de commande

```sh
cd editors/ios
mkdir -p build

# 1) Archive (équipe à adapter, ou déjà réglée dans Xcode)
xcodebuild -project RoseApp.xcodeproj -scheme RoseApp \
  -configuration Release \
  -destination 'generic/platform=iOS' \
  -archivePath build/RoseApp.xcarchive \
  archive DEVELOPMENT_TEAM=ABCDE12345 -allowProvisioningUpdates

# 2) Export signé (ExportOptions.plist décrit ci-dessous)
xcodebuild -exportArchive \
  -archivePath build/RoseApp.xcarchive \
  -exportPath build/ipa \
  -exportOptionsPlist ExportOptions.plist \
  -allowProvisioningUpdates
```

`ExportOptions.plist` minimal :

```xml
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>method</key>
    <string>development</string>  <!-- ad-hoc, app-store (app-store-connect sur Xcode 16+) -->
    <key>teamID</key>
    <string>ABCDE12345</string>
    <key>signingStyle</key>
    <string>automatic</string>
    <key>compileBitcode</key>
    <false/>
    <key>stripSwiftSymbols</key>
    <true/>
</dict>
</plist>
```

Vérifier l'IPA produit :

```sh
unzip -l build/ipa/RoseApp.ipa | head
unzip -q build/ipa/RoseApp.ipa -d /tmp/rose-ipa
codesign -dv --verbose=4 /tmp/rose-ipa/Payload/RoseApp.app
plutil -p /tmp/rose-ipa/Payload/RoseApp.app/Info.plist
```

Un IPA signé contient `Payload/RoseApp.app/_CodeSignature/CodeResources` et,
pour Development/Ad Hoc, `embedded.mobileprovision`.

## 6. AltStore / Sideloadly

Ils re-signent une **vraie application compilée** (IPA signé exporté ci-dessus,
ou l'archive décryptée) avec votre certificat. Ils **ne peuvent pas** rendre
utilisable l'IPA `docs/telechargements/Rose-0.1.98.ipa` du dépôt : son
exécutable est un placeholder Mach-O sans code UIKit/SwiftUI (voir
`NOTE.txt` dans le bundle). Re-signer un stub ne crée pas l'application.

## 7. Erreurs courantes

| Message | Cause / solution |
|---|---|
| `Signing for "RoseApp" requires a development team` | Choisir une équipe dans Signing & Capabilities (ou passer `DEVELOPMENT_TEAM=`). |
| `Failed to register bundle identifier` | `fr.stef302.rose` déjà pris : changer `PRODUCT_BUNDLE_IDENTIFIER`. |
| `Untrusted Developer` sur l'appareil | Réglages ▸ Général ▸ VPN et gestion de l'appareil ▸ faire confiance. |
| `Unable to install … , no valid provisioning profile` | Appareil non enregistré dans l'équipe, ou profil expiré (gratuit : 7 jours). |
| `The operation couldn’t be completed. Unable to launch …` | Mode développeur désactivé sur l'appareil (iOS 16+). |
| `No such module 'WebKit'` | Sélectionner un SDK iOS (pas macOS) : destination simulateur ou appareil iOS. |
| La page web du moteur reste vide | Vérifier que `web/` est bien copié comme dossier (référence de dossier) : `unzip -l` d'un build doit montrer `web/index.html`. |

## 8. Ce qui reste à faire sur Mac

- [ ] Ouvrir le projet et laisser Xcode résoudre la signature (équipe).
- [ ] Compiler (⌘B) : l'audit statique Linux a corrigé ce qu'il pouvait
      (`import Combine` manquant, WKWebView non-SwiftUI enveloppée dans
      `UIViewRepresentable`, `.scrollContentBackground` protégé par
      `#available(iOS 16)`), mais seul `swiftc`/Xcode valide le reste.
- [ ] Archiver puis exporter l'IPA signé (section 5).
- [ ] Tester sur un iPhone réel : chargement du WASM, exécution `>> 42`,
      `carre(5)`, `longueur([1,2,3])`.
- [ ] Mettre à jour `docs/telechargements/SHA256SUMS` et `releases.json` si
      l'IPA du dépôt est republié (fait par le processus de release).

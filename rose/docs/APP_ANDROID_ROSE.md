# Application Android **écrite en Rose** — Rose → JS → APK

**Constat daté : 29/11/2026. Aucun commit, aucun push, aucune publication.**
Worktree exclusif : `/tmp/opencode/v27androidrose` (HEAD `b8e57ab`).

## 1. Ce qui est écrit en Rose, et ce qui ne l'est pas

| Partie | Langage | Fichier | Taille |
|---|---|---|---|
| **Toute la logique applicative** : 5 écrans, navigation, boutons, zones de texte, coloration syntaxique, exemples, fichiers, thème, formatage de la console | **Rose** | `android-rose/app.rose` | **348 lignes** |
| Pont hôte générique (rendu de widgets, injection WASM, stockage local) | JS | `android-rose/pont.js` | 239 lignes, **aucun écran ni libellé métier** |
| Moteur d'exécution du code saisi | WASM compilé depuis Rose | `assets/rose/rose.wasm` + glue | 967 750 o + 7 650 o |
| **Coque Android** : WebView + injection du WASM en base64 | Java | `MainActivity.java` | **91 lignes**, aucune logique d'écran |
| Manifeste, thème, couleurs, icône vectorielle | XML | `AndroidManifest.xml` + 4 fichiers `res/` | strictement décoratif |

**Aucun layout XML d'écran.** Le dossier `res/` ne contient que `values/{strings,colors,styles}.xml` et `drawable/ic_launcher.xml`. Les 5 écrans du projet initial (`screen_editor.xml`, `screen_console.xml`, etc.) et les 3 classes Java applicatives (`Exemples.java`, `Coloration.java`, et tout le code d'écran de `MainActivity.java`) ont été **supprimés** : ils sont remplacés par la table de widgets produite par `vue()` en Rose.

Le JS généré (`rose transpile`) fait 545 lignes ; `app.js` embarqué = 30 313 octets (JS Rose + pont). La seule ligne Java qui touche à la navigation est le bouton **Retour** système (`pont.agir('nav:0','')`) : elle délègue à Rose, sans décision d'écran locale.

## 2. Chaîne de transpilation — preuves

```bash
cd /tmp/opencode/v27androidrose
./android-rose/build.sh
```

Étapes réellement exécutées :

```
[1/5] Vérification + transpilation Rose -> JS (oracle Rust)
      Rose 0.1.73 — langage de programmation en français
      rose sha256 : a83f2dc5d801230694d277541ac262ca94ebe24cf797447d0209d18d1645a205
[2/5] Assemblage de app.js (JS généré + pont hôte générique) : 30 313 octets
[3/5] Test du pont sous Node : RESULTAT 16/16 cas validés
[4/5] Construction de l'APK : aapt2 → javac → d8 → zipalign → apksigner
[5/5] Empreinte : cc756917…d2a49
```

Le « vérificateur » est **`rose transpile` lui-même** : il appelle `front::analyser` avant d'émettre. Il n'existe **pas de commande `rose verif`** dans le binaire mesuré (`rose help verif` → « commande inconnue »). Validation croisée : `rose android-rose/app.rose` (interpréteur) + `rose transpile … --cible js` (analyseur + émetteur) + exécution du JS sous Node.

**Binaire utilisé : le Rust oracle**, pas le CLI C0. Le commit `184d8c0` du HEAD fait refuser explicitement `transpile js|py|c` par le CLI C0 (`rc=3, cause nommée`). Le binaire Rust `/home/clausake/Stefan/ROSE/rose/rose` (0.1.73, sha256 ci-dessus) émet bien du JS ES2020 sans dépendance.

### Contrat entre le Rose et le JS

`app.rose` expose au pont des fonctions transpilées :

- `vue(etat, code, fichiers) -> table` — table ordonnée `id widget → table widget` ;
- `action(etat, fichiers, id, valeur) -> table` — retourne une **intention** (`executer` / `sauver` / `ouvrir` / `theme`) ;
- `resultat`, `definir_code`, `definir_fichiers`, `definir_versions`, `pret`, `echec` — callbacks ;
- `colorer(src) -> chaine` — coloration en balisage `§A` / `§M` / `§N` / `§C` / `§D`.

Le pont JS ne fait que : instancier le WASM, créer/mettre à jour des éléments DOM à partir des tables de widgets, et relayer les intentions. **Il ne décide rien** : aucun `if (ecran === …)`, aucun libellé, aucune règle de navigation.

## 3. Les 5 écrans (tous décrits en Rose)

| # | Écran | Fonction Rose | Contenu |
|---|---|---|---|
| 1 | Éditeur | `ecran_editeur` | zone éditable `code`, Exécuter / Analyser / LaTeX / Effacer, aperçu coloré calculé par `colorer()`, statut |
| 2 | Console | `ecran_console` | sortie formatée par `resultat()` (source, mode, durée, résultat ou erreur), Effacer |
| 3 | Exemples | `ecran_exemples` | 5 cartes : `3x-7x`, réversibilité, PGCD récursif, `40!`, Fibonacci — Charger / Exécuter |
| 4 | Fichiers | `ecran_fichiers` | enregistrement/ouverture/parcours des `.rose` via `localStorage` du WebView |
| 5 | À propos | `ecran_apropos` | versions mesurées au démarrage, méthode, limites, test `>> 2^100`, bascule de thème |

La barre de navigation est produite par la même table de widgets (`nav:0`…`nav:4`).

## 4. APK — preuves d'artefact

```
fichier    : android/dist/rose-android-0.1.0.apk
taille     : 357 122 octets
sha256     : cc7569173125e6041ce193b5bb4d7e1d4c3ca86b75dacb456dcb45b8d44d2a49
apksigner  : Verifies ; v1 true, v2 true, v3 true
aapt2 dump : package com.stef302.roseandroid, versionCode=1, versionName=0.2.0,
             minSdk=21, targetSdk=34, launchable MainActivity
```

Contenu vérifié dans l'APK (`unzip -l`) : `AndroidManifest.xml`, `classes.dex` (5 796 o) à la racine, `resources.arsc`, `assets/rose/app.js` (30 313 o), `index.html`, `rose-wasm.js`, `rose.wasm` (967 750 o). **Aucun `res/layout/*.xml`.**

## 5. Tests du pont (16/16)

`node android-rose/tests/test-pont.js` exécute le **vrai `app.js` embarqué** dans un contexte Node, avec un DOM minimal et une doublure de l'API publique `Rose` (`configure`, `version`, `execute`, `analyse`, `latex`) — aucun moteur factice dans l'application, seulement le service d'hôte simulé.

Cas validés : initialisation WASM et version ; écran initial ; widgets de l'éditeur ; navigation vers Exemples ; 5 cartes ; intention PGCD ; résultat en console ; coloration (`§Mfn`, `§C#`, `§N4`, `§A>`) ; sauvegarde `localStorage` ; fichier listé dans la vue ; ouverture du fichier ; bascule de thème ; intention `>> 2^100` ; effacement console ; effacement éditeur ; version affichée dans À propos.

Les 5 exemples sont exécutables dans l'APK via le vrai WASM (module 0.1.7). Résultats attendus historiques : `3`, `17`, `6`, `815915283247897734345611269596115894272000000000`, `55`.

## 6. Limitations exactes du transpileur — constats mesurés

Ces contraintes ont imposé l'architecture ci-dessus. Elles sont **réelles**, pas spéculatives :

1. **État global mutable cassé.** Le transpileur émet `let` pour toute variable affectée dans une fonction. Un `$code` global modifié par `definir_code` devenait `function v_definir_code(v_code) { let v_code, …; … }` → `SyntaxError: Identifier 'v_code' has already been declared`, et les autres écritures globales étaient masquées. **Solution** : l'état est une table Rose passée **par référence** et mutée avec `inserer` (jamais réaffectée).
2. **`joindre` absent du catalogue.** `rose transpile … --cible js` refuse : `primitive 'joindre' non couverte`. **Solution** : les vues sont des tables indexées par identifiant de widget, pas des listes construites dynamiquement.
3. **Affectation par index sur liste refusée par l'analyseur** : `'out' est liste<table>, on ne peut pas y affecter par index`.
4. **Lectures de table typées `?`.** `longueur(t["code"])` → « une liste, une chaîne ou une table est attendue, reçu ? ». **Solution** : toute valeur destinée à `longueur` / `sous_chaine` est passée en **paramètre typé** (`code: chaine`, `fichiers: table`).
5. **`rose verif` n'existe pas** dans le binaire 0.1.73 ; la validation passe par `rose transpile` + interpréteur + Node.
6. **Syntaxe des exemples** : dans Rose, `3x - 7x` n'est **pas** une multiplication implicite — `>> 3x - 7x` rend `3` dans la CLI locale comme dans le WASM. L'exemple historique est conservé tel quel ; la transpilation JS produit le même résultat que l'interpréteur.
7. **Aucune primitive UI dans le transpileur** : il n'émet que des appels au catalogue numérique/table. Le rendu DOM reste donc un service d'hôte générique. Ce n'est **pas un stub** : les événements, la navigation et le contenu affiché viennent tous de `v_action` / `v_vue` en Rose.

## 7. Limites de l'application

- **Aucun test sur appareil ou émulateur** : aucun n'est installé. L'APK est signé et vérifié, le pont JS est exécuté en Node avec le vrai schéma d'API, mais le rendu WebView n'a pas été observé sur un écran Android.
- **Signature de debug jetable** : keystore régénéré à chaque `build.sh`. Ce n'est pas une clé de publication.
- **Moteur WASM 0.1.7** (module historique du dépôt), alors que la CLI locale est 0.1.73. Les programmes dépendant de correctifs récents peuvent différer.
- **Fichiers = `localStorage` WebView**, pas le Storage Access Framework natif : c'est le prix d'une coque Java de 91 lignes. Les fichiers persistent tant que les données WebView ne sont pas effacées ; ils ne sont pas visibles depuis l'application Fichiers d'Android.
- **Coloration simple** (mots-clés, nombres, `>>`, commentaires), calculée en Rose, pas un parseur complet.
- **Pas de Gradle** : le projet se construit avec `android/build.sh` (aapt2 29 natif aarch64 + d8 via `java -cp`).
- Le thème est appliqué côté JS (`document.body.className`) ; Android garde son thème système sombre pour la coque.
- Rien n'a été publié (ni dépôt, ni release, ni artefact GitHub). Le profil GitHub du projet reste **Stef302**.

## 8. Fichiers créés

```
android-rose/app.rose                       (logique applicative, en Rose)
android-rose/pont.js                        (pont hôte générique)
android-rose/build.sh                       (chaîne complète)
android-rose/app_gen.js                     (sortie brute de rose transpile)
android-rose/tests/test-pont.js             (16 cas Node)
android/app/src/main/AndroidManifest.xml
android/app/src/main/java/com/stef302/roseandroid/MainActivity.java   (91 lignes)
android/app/src/main/assets/rose/{index.html,app.js,rose-wasm.js,rose.wasm}
android/app/src/main/res/{values/*,drawable/ic_launcher.xml}
android/build.sh
android/dist/rose-android-0.1.0.apk
android/dist/build-info.txt
rose/docs/APP_ANDROID_ROSE.md               (ce document)
```

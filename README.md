# 🌹 Rose 0.1.98

> Langage de programmation en français, calcul exact et calcul formel multi-variables.

![Rose banner](docs/assets/img/og-rose.png)

![Version](https://img.shields.io/badge/version-0.1.98-E6202A?style=for-the-badge)
![Self-host](https://img.shields.io/badge/self--host-partiel-E6202A?style=for-the-badge)
![Licence](https://img.shields.io/badge/licence-MIT-8CE026?style=for-the-badge)

> **Statut de publication : préparation, pas encore publiée.** La release GitHub
> `v0.1.98` n'existe pas encore. Le build PE Windows est bloqué faute d'un C0
> source→ELF valide ; ne téléchargez pas d'ancien installateur en le prenant
> pour la version 0.1.98.

## Rose, en bref

Rose est un langage de programmation en français avec entiers arbitraires,
ratios exacts, nombres flottants et calcul formel. Les expressions gardent leur
identité symbolique :

```rose
>>~ 3x + 2y - x
# 2x + 2y

>>~ y 3y - 7y
# -4y
```

La réversibilité permet de journaliser des états et de revenir en arrière sur
les opérations prises en charge. Les entrées-sorties non reproductibles sont
refusées explicitement.

## État vérifié de la 0.1.98

- **Linux arm64** : moteur ELF auto-hébergé produit par Rose/C0 ;
  `rose --version`, `rose version` et `rose info` affichent `0.1.98`.
- **Calcul formel** : banc `TOTAL 36/36`.
- **Android** : APK versionName `0.1.98`, versionCode `98` ; cinq bancs
  rejoués, résultats `16/16`, `5/5`, `50/50`, `7/7`, `7/7`.
- **WASM** : 8 347 octets, SHA-256
  `c6a6f9e00036b8ebbbf14d496fbf29619546f217f60fe93ab0dcfcb5046502fe` ;
  partagé entre le site et l'APK. L'émetteur est du code Rose, mais le RIR et
  l'émission livrés ont été pilotés par le binaire de référence.
- **VS Code** : VSIX `rose-langage-0.1.98.vsix` préparé.
- **Skill Rose** : archive 0.1.98 préparée et publiée dans le dépôt skill.
- **Windows x64** : les cinq artefacts 0.1.98 ne sont pas reconstruits.

### Auto-hébergement : partiel

Le moteur Linux arm64 0.1.98 a bien été produit par Rose/C0, sans outil de
compilation externe. Le WASM et la transpilation JavaScript Android utilisent encore le
binaire de référence ; le bootstrap initial a également requis un oracle. Le
C0 source→ELF nécessaire au build Windows n'a pas été retrouvé après le
redémarrage. Le compilateur complet n'est donc pas revendiqué comme entièrement
self-hosté.

## Performances mesurées du moteur auto-hébergé

Mesures 0.1.98 documentées dans [`rose/docs/MESURES_0198.md`](rose/docs/MESURES_0198.md).
Sur des petits fichiers, les médianes de démarrage, exécution, vérification et
émission RIR sont inférieures à 2 ms. Le banc formel 36/36 prend environ 2,6 s.

**Limite importante :** la vérification des gros fichiers est quadratique dans
les mesures effectuées : 50 Ko, 3,17 s ; 100 Ko, 14,27 s ; 200 Ko, 57,15 s ;
400 Ko, 216,13 s. Un fichier de 611 Ko a été tué par SIGTERM après 560 s avec
~4,5 Gio RSS. La cause exacte du signal système n'a pas été établie.
Le moteur C0 interprète la RIR ; il n'émet pas de code machine à l'exécution (pas de compilation à chaud ni d'AOT dans le binaire distribué).

## IA en Rose

Le dépôt contient des expériences de classification, d'alignement, de
prédiction et de génération de caractères. Elles sont des travaux de recherche,
pas un assistant conversationnel prêt à l'emploi. Le transformeur minimal a
échoué à son critère de validation (8/250) ; l'attention testée est plus lente
et moins précise que la baseline dans les mesures documentées.

## Plateformes et téléchargement

Quand la release `v0.1.98` sera créée, télécharger les fichiers depuis ses assets
et vérifier leurs empreintes avec le `SHA256SUMS` du même tag. Le site GitHub
Pages est un miroir et peut être en retard.

Artefacts présents dans la branche de préparation :

| Asset | SHA-256 |
|---|---|
| `rose-aarch64-linux` | `7605c64fa95a412d928e6450abdd07b193b58e2dd1c18352922079af17f3366e` |
| `rose-android-0.1.98.apk` | `53a7a7033435694847fc78c78a1277749a5f6cc65a49106f86069766f3017318` |
| `rose-wasm.wasm` | `c6a6f9e00036b8ebbbf14d496fbf29619546f217f60fe93ab0dcfcb5046502fe` |
| `rose-langage-0.1.98.vsix` | `f713d9789b559cd3aeca2e462b85d279b4c08ee9b08cd1f37713b3d7c3854f4c` |
| `rose-skill.zip` | `3480d3585dfefad5e7a29a4b623113a18b7e47c1f02e00ce0e5dec2bc54a4d5e` |

Ces empreintes sont calculées sur les fichiers du worktree de préparation ;
elles ne constituent pas une preuve de publication. Les PE Windows manquants
bloquent la release.

## Documentation

- [`rose/docs/MESURES_0198.md`](rose/docs/MESURES_0198.md) — mesures réelles et limites.
- [`rose/docs/MANQUES_0198_REPASSE.md`](rose/docs/MANQUES_0198_REPASSE.md) — blocages et preuves.
- [`rose/docs/WINDOWS_0198.md`](rose/docs/WINDOWS_0198.md) — état du build Windows.
- [`rose/docs/RELEASE_0198.md`](rose/docs/RELEASE_0198.md) — note et procédure de release.
- [`rose/docs/WASM_ANDROID_SYNC.md`](rose/docs/WASM_ANDROID_SYNC.md) — mise à jour WASM vérifiée.

Le README détaillé antérieur est conservé dans
[`rose/docs/ARCHIVE_README_PRE_0198.md`](rose/docs/ARCHIVE_README_PRE_0198.md) ;
ses benchmarks et procédures sont historiques et ne décrivent pas la version
0.1.98.
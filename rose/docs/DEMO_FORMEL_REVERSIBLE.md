# Démonstration — calcul formel + réversibilité + screens Android

Constat daté : 29/11/2026. Toutes les commandes ci-dessous ont été exécutées.

## 1. Calcul formel sur le moteur auto-hébergé

Méthode : `final_moteur.elf` (ELF C0, md5 `6a4d28fa…`) exécute la concaténation
`briques/maths/formel.rose + briques/tests_formel.rose` (`importer` n'étant pas
pris en charge par le moteur C0 sur un fichier source).

```
$ cat briques/maths/formel.rose briques/tests_formel.rose > /tmp/formel_tests.rose
$ /tmp/opencode/final_moteur.elf /tmp/formel_tests.rose
OK 1 [-4x]
...
OK 36 [0]
TOTAL 36/36
```

Le cas imposé `3x-7x` donne **`-4x`** (contrôle 1). Autres sorties réelles :
`2x+3x`→`5x`, `x²+2x²`→`3x²`, `x+0`→`x`, `-(-x)`→`x`,
`(x+1)*(x-1)`→`-1 + x²`, `√2*√2`→`2`, `racine(12)`→`2√3`,
`formel_deriver("x^2+2x","x")`→`2 + 2x`,
`formel_integrer("2x","x")`→`x²`, `formel_evaluer("3x-7x", x=5)`→`-20`.

## 2. Réversibilité

```
$ ./rose/target/release/rose briques/tests_reversible.rose
RÉVERSIBLE : 23/23 cas réussis
```

Aller-retour mesuré : md5 initial = restauré = `a6cdfdddeea478e3c1bbcf01fe27e6e0`,
md5 final = `9eb758071ce8cc2e0ddc885fd04fa403`. Sémantique : pile de versions,
chaque instruction a un inverse unique (restaurer la version précédente), refus
explicite `rc=3` pour horloge/réseau/I/O externe.

## 3. Écrans Android (capturés depuis l'APK)

Fichiers : `docs/assets/android-screens/`. Capture via Playwright, viewport
390×844, en injectant le **vrai `rose.wasm`** de l'APK exactement comme le fait
`MainActivity` (base64 par morceaux de 64 Kio puis `pont.roseInitialiser`).

| Fichier | Écran |
|---|---|
| `live-1-editeur.png` | Éditeur + coloration calculée en Rose |
| `live-2-console.png` | Sortie du moteur |
| `live-3-exemples.png` | 5 exemples (calcul formel, réversibilité, PGCD, factorielle, Fibonacci) |
| `live-4-fichiers.png` | Stockage local `.rose` |
| `live-5-apropos.png` | Versions + thème |
| `live-6-execution.png` | Exécution réelle : `x=5`, `>> 3x-7x`→3, `>> x+2`→7, `>> 40!` exact |
| `contact-sheet.png` | Les 6 écrans réunis |

Aucune erreur JavaScript pendant la capture. Le pont JS/WASM est le vrai code
embarqué (`app.js` 30 313 o, `rose.wasm` 967 750 o, md5 `bc1abb95…`).

## Limite affichée dans l'écran À propos

Le WASM embarqué annonce **`Rose 0.1.7 — compilateur Rust + JIT Cranelift`**
et la CLI `0.1.73`. Le moteur courant du dépôt est `0.1.93` et le module Rose
auto-hébergé `rose-wasm-selfhost.wasm` (5 214 o, md5 `d38457ea…`) annonce
0.1.93 mais ne couvre que 3/7 cas canoniques. L'APK reste sur le moteur
fonctionnel (16/16 tests Node) plutôt que sur une version régressive.

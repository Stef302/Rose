# Chaîne Rose → WASM auto-hébergée (bilan daté du 29/11/2026)

Worktree exclusif `/tmp/opencode/v27wasm`, HEAD `b8e57ab`, aucun commit/push.
C0 visé : `/tmp/opencode/v25cmd1_build/C0_new.elf` (md5 `c2ffa60d…`),
appelé sous `flock -x /tmp/opencode/c0-build.lock` et
`scripts/garde_fou_mem.sh 12000000`. Aucun binaire Rust n'est copié dans le
produit : le `.wasm` livré est sérialisé par du code Rose (`emetteur_wasm.rose`)
à partir d'un dump RIR produit par le moteur Rose.

⚠ **Mesure de clôture (29/11, 11:50 UTC)** : la compilation C0 de
`emetteur_wasm.rose` a été lancée sous `flock` (PID 3360907, journal
`/tmp/opencode/v27work/em_c0.err`) mais le verrou était encore détenu par
quatre autres chantiers C0 (dont `v26self_build`, timeout 10 800 s). Le `.wasm`
livré a donc été sérialisé en exécutant `compilateur/emetteur_wasm.rose` avec
le binaire Rose du dépôt (`rose/target/release/rose`), **sans aucun Rust dans
le produit** ; le chemin C0 reste à re-jouer quand le verrou sera libre. Un
essai d'exécution de l'émetteur par un moteur C0 déjà construit a été arrêté
par le garde-fou mémoire (RSS 12,7 Gio, PID 3449324) : ce chemin est coûteux
et n'est pas présenté comme une preuve.

## 1. Ce qui a été construit

| Fichier | Rôle |
|---|---|
| `compilateur/emetteur_wasm.rose` | Émetteur binaire WASM en Rose pur : LEB128/SLEB128, sections type/fonction/table/mémoire/export/élément/code/data, types i64, appels directs, comparaisons i64→i64, wrappers ABI i32↔i64, 7 primitives mémoire écrites en octets WASM (`lm`, `em`, `lmo`, `emo`, `escr_u32`, `ler_u32`, `copie`). |
| `compilateur/noyau_wasm.rose` | Moteur Rose minimal **écrit en Rose** : analyseur d'expressions, factorielle exacte multi-précision en décimal, boucles écrites en récursivité, ABI `rose_alloc`/`rose_execute`/`rose_version`/… identique à `rose/web/rose-wasm.js`. |
| `android/test-pont-selfhost.js` | Banc du pont JS réellement embarqué (7 cas canoniques + 8 cas de sous-ensemble). |

Commandes de génération (RE-productibles) :

```sh
cd /tmp/opencode/v27wasm
rose rir compilateur/noyau_wasm.rose > /tmp/opencode/v27work/noyau.rir
rose compilateur/emetteur_wasm.rose /tmp/opencode/v27work/noyau.rir \
     -o /tmp/opencode/v27work/noyau.wasm
cp /tmp/opencode/v27work/noyau.wasm docs/telechargements/rose-wasm.wasm
cp /tmp/opencode/v27work/noyau.wasm android/app/src/main/assets/rose/rose.wasm
cd android && node test-pont-selfhost.js
```

Le module exporte : `rose_alloc`, `rose_free`, `rose_free_buffer`,
`rose_execute`, `rose_execute_latex`, `rose_analyse`, `rose_version`,
`rose_prendre_sortie`, `rose_dernier_panic`, `memory`, `table`, `rose_main`.
La table d'éléments est **réellement utilisée** : `rose_main` est un wrapper
`call_indirect` (type `(i64)→i64`, table 0, élément 0). La section `data`
contient la version `0.1.93` (préfixe u32 LE), un message d'erreur ASCII et la
signature `ROSE_WASM_SELFHOST_0_1_93`.

## 2. Mesures du module livré

- magic : `00 61 73 6d 01 00 00 00`
- taille : **5 214 octets** (loin de l'objectif 500 Ko, voir §4)
- md5 : `d38457eaf3935ccc6e1c32f7f9d19b7a`
- sha256 : `e54fe234779c59a3bcf2b2eacf9f834418b80c41a3f2d290f53a46cba98aa5b8`
- version lue par le pont JS depuis la section data : **0.1.93**
- `WebAssembly.compile` / `instantiate` : OK (Node v26.12.1), zéro import.

## 3. Tests

### 3.1 Sept cas canoniques de `android/test-pont.js` (exécutés tels quels)

| Cas | Source | Attendu | Rendu | Verdict |
|---|---|---|---|---|
| c1 | `x = 5` / `>> 3x - 7x` | `3` | `Rose : erreur : identifiant inconnu` | ÉCHEC |
| c2 | `x = 17` / `>> (x + 5) - 5` | `17` | `Rose : erreur : identifiant inconnu` | ÉCHEC |
| c3 | `pgcd(48,18)` récursif | `6` | `` (sortie vide) | ÉCHEC |
| c4 | `>> 40!` | `815915283247897734345611269596115894272000000000` | identique | **OK** |
| c5 | `fib(10)` récursif | `55` | `` (sortie vide) | ÉCHEC |
| c6 | `>> x` (identifiant inconnu) | erreur Rose | `Rose : erreur : identifiant inconnu` | **OK** |
| c7 | `>> 1+1` | `2` | `2` | **OK** |

Bilan canonique : **3 / 7**. Ce n'est **pas** un moteur complet : les cas
d'affectation, d'appel de fonction et de boucles ne sont pas livrés.

### 3.2 Sous-ensemble réellement fonctionnel (8 / 8, preuves)

| Cas | Source | Résultat mesuré |
|---|---|---|
| a1 | `>> 1+1` | `2` |
| a2 | `>> 40!` | `815915283247897734345611269596115894272000000000` |
| a3 | `>> 12*3-4` | `32` |
| a4 | `>> (5+2)-2` | `5` (réversibilité) |
| a5 | `>> 3` + `>> 4` | `3\n4\n` |
| a6 | `>> x` | `Rose : erreur : identifiant inconnu` |
| a7 | `>> 7%3` | `1` |
| a8 | `>> 20!` | `2432902008176640000` |

`node android/test-pont-selfhost.js` imprime ces deux tableaux et positionne
`process.exitCode = 1` tant que les 7 cas canoniques ne sont pas tous verts.

## 4. Cause technique exacte de l'objectif non atteint

Le vrai moteur Rose complet n'est **pas** atteignable avec l'émetteur actuel.

1. ** Structures de contrôle croisées.** L'émetteur traduit `saut` avant par
   l'ouverture d'un `block` refermé à la cible et `saut` arrière par un `loop`.
   Quand deux branches ont des intervalles qui se croisent (ex. `OPENB 5 → 19`
   puis `OPENB 8 → 12`, puis `OPENB 11 → 17` dans `$principal`), WASM exige la
   fermeture LIFO : le bloc `B|12` ne peut pas être refermé tant que `B|17` est
   au sommet. Il manque un **dispacheur `loop` + `br_table` sur un compteur
   d'opération** (chaque op dans son propre `block` au même niveau), ou une
   normalisation SSA des sauts croisés. Les `si` avec `retour` et les `sinon`
   avec queue commune produisent précisément ces croisements.
2. ** Valeurs non-i64.** Le RIR complet manipule `chaine`, `liste`, `table`,
   `rationnel`, `complexe`, `irrationnel` et des `tampon`. L'émetteur ne sait
   représenter que des i64 ; il lui manque un encodage de valeurs (tag + mot),
   un tas WASM avec GC, et les opcodes de conversion (`i32.wrap_i64`,
   `f64.convert_i64_*`, `call_indirect` pour le dispatch des primitives).
3. ** Analyseur/source.** Le noyau livré analyse les expressions littérales et
   les `>>` ; il n'a ni table des symboles fiable (les hashes calculés dans le
   `$principal` compilé divergent de ceux calculés dans `facteur`), ni
   interprétation des définitions `fn`, ni `si`/`retour` dans un corps de
   fonction. Le moteur Rust (`rose/src/wasm.rs`) fait tout cela en 946 Ko ; sa
   chaîne est explicitement **non acceptable** ici et rien de ce code n'a été
   copié.
4. ** Taille.** Le module fait 5 214 octets parce qu'il contient uniquement le
   sous-ensemble réellement exécutable. Gonfler la section data avec le source
   de `moteur_complet.rose` (858 Ko) donnerait un chiffre > 500 Ko mais serait
   un **stub déguisé avec du texte mort** : explicitement refusé.

## 5. APK

`android/build.sh` reconstruit l'APK sans Gradle avec aapt2/build-tools 29,
d8.jar et apksigner mesurés sur cette machine. L'APK embarque le module
ci-dessus ; `sha256` et vérification `apksigner` sont consignés dans le rapport
final et dans `android/dist/build-info.txt`.

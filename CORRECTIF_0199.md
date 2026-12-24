# Correctif 0.1.99 — cœur arithmétique, typage et livraison de Thorn

## Objectif
Répondre à l'audit de Rose 0.1.98 (calculs faux sans erreur, échecs silencieux,
typage des paramètres « ? », segfaults du mode défaut) et livrer **Thorn** avec
la 0.1.99 pour prouver mathématiquement un programme avant son exécution.

## 1. Reproductions natives (sans QEMU)
Batterie : `audit_rose_tests.zip` (57 cas × 2 modes = 114 exécutions).

| Moteur | Addition débordante | `somme_boucle` | `fraction_overflow` | Segfaults mode défaut |
|---|---|---|---|---|
| C0 `moteur.elf` 0.1.98 | `-1152921504606846976` (FAUX) | `-805843009213693952` (FAUX) | `-6788704063778859/390625000000000` (FAUX) | 4 |
| Rust 0.1.93 (référence) | `1152921504606846976` (juste) | `1500000000000000000` (juste) | `28737777781/1000000000` (juste) | 0 |

Conclusion : le défaut se situe dans le **backend G5 du moteur C0 auto-hébergé**,
pas dans le moteur Rust historique. La plupart des segfaults signalés sous QEMU
étaient des artefacts d'émulation ; 4 crashes réels restent en mode défaut sur C0.

## 2. Correctifs appliqués

### Backend G5 (`compilateur/emetteur_elf.rose`, `compilateur/rose_natif.rose`)
- `+` : `ADDS` + `b.vs` → promotion en grand entier (descripteur tag 3) puis `bigadd`.
- `-` : `SUBS` + `b.vs` → `bigpromote` des deux opérandes, `bigneg` à droite, `bigadd`.
- `*` : contrôle de plage exact par `SMULH` (|a·b| ≤ 2^60−1) → `bigmul` multi-limbes
  (`g5_emit_bigmul` porté depuis `moteur_complet.rose`).
- `/` et `%` : rejet explicite « Rose : erreur - division par zero » + `exit(1)`
  au lieu du `SDIV` ARM64 qui rend 0 en silence (`5 % 0` → 5).
- Étiquettes fixes `$g5_bigmull = 990021`, `$g5_div0l = 990023`.

### Front-end / typage (`compilateur/moteur_complet.rose`)
- `%`, `longueur()`, conditions `si`/`tant_que`, bornes `pour…de…vers` : un
  opérande de type « ? » (paramètre sans annotation) est désormais résolu à
  l'exécution au lieu d'être refusé statiquement (audit §3).
- Ajout de `addsr`, `subsr`, `smulh` dans la voie AOT-RUN existante déjà exacte.

### Version
- `rose/Cargo.toml`, `compilateur/moteur_complet.rose`,
  `compilateur/emetteur_wasm.rose`, `vscode-rose/package.json` : **0.1.99**.
- `scripts/release-0199.sh` : prerequisites de version + asset obligatoire
  `thorn-preuves-0.1.99.zip`.

## 3. Thorn livré avec 0.1.99
- `thorn/preuve_bench.rose` : certificats BigInt exacts (`cert_entier`) +
  termes de preuve re-soumis au noyau `verifier()`/`convertible()` +
  contrôles négatifs (RESULT falsifié, lemme inconnu → rejet).
- `thorn/tests_preuve_bench.sh` : **preuve avant exécution** puis banc de compétition.
- `thorn/tests_regression.sh` et `.github/workflows/thorn.yml` : la preuve des
  benchmarks entre dans la suite CI de non-régression Thorn.
- `docs/telechargements/thorn-preuves-0.1.99.zip` : bundle livré (36 fichiers).
- `thorn/LIVRABLE_0199.md` : documentation d'utilisation.

## 4. Banc de compétition équitable (`bench/competition/`)
Les anciens tableaux (`bench/complet/out/tableaux.md`) n'étaient **pas
comparables** : les programmes avaient des bornes et des formules différentes
d'un langage à l'autre. Le nouveau banc impose un contrat unique :
même algorithme, mêmes bornes, checksum mod 1000000007, `RESULT` vérifié avant
chaque chronométrage, 3 tirages médians, cœur 15 épinglé, compilation hors chrono.

Résultats complets : `bench/competition/out/tableau.md` et `results.json`.
9 langages sur 10 passent les 8 domaines avec le même RESULT ; Rose 0.1.93
passe 6/8 (`tri` et `stack` butent sur l'absence d'écriture par index et le
type « ? » des valeurs de table). Rose reste **plus lent** que Rust/C/Zig :
l'optimisation de vitesse est un chantier distinct, non résolu par ce correctif.

## 5. État de vérification
À compléter après compilation du C0 corrigé.

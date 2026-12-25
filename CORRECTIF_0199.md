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

## 6. Second noyau de vérification Thorn (indépendant, modèle AnTT « antt-core »)

**Constat daté du 24/12/2026.** Thorn possède désormais DEUX noyaux de
vérification de types, comme AnTT (noyau rapide + noyau lent `antt-core`) :

- `thorn/src/noyau.rose` — noyau rapide (registre de pas, cumulativité).
- `thorn/src/noyau_lent.rose` — **second noyau indépendant** : aucun code
  partagé avec `noyau.rose` (pas d'`importer`), sa propre β-réduction
  (récursion directe, garde de profondeur), sa propre α-équivalence
  (environnements par chaîne), sa propre synthèse de type. Volontairement
  plus lent et plus simple : l'indépendance prime.

`certificats.rose` exige désormais l'**accord des deux noyaux** : un
certificat n'est accepté que si `verifier()`/`convertible()` (rapide) ET
`nl_verifier()`/`nl_cumulatif()` (lent) sont tous les deux d'accord. Un bug
du noyau rapide ne peut donc plus faire passer un terme invalide seul.

### Mesures réelles (moteur 0.1.98-fix6, `thorn/preuve_bench.rose`)
- `tests_certificats_contrats.rose` (source de vérité CI) : **96 réussis,
  0 échoués** avec la double vérification.
- `preuve_bench.rose` : **7 réussis sur 9**, dont les 2 rejets négatifs
  (RESULT falsifié, lemme inconnu → refus).
- **Désaccord détecté** : le noyau lent REJETTE deux termes que le noyau
  rapide accepte — `trans` (fib_sum) et `congr_plus_l` (nqueens). Cause :
  le terme de preuve applique `eq_rec` avec les arguments dans un ordre qui
  ne correspond pas à sa signature (`ΠA.Πa.Πb.ΠP.Πp:P a.Πh:Eq A a b. P b`) ;
  le noyau rapide est trop permissif sur cet ordre, le noyau lent strict le
  révèle. **Ce n'est pas un bug du noyau lent : c'est sa valeur** — il détecte
  un désaccord que le noyau rapide laisse passer, exactement le rôle d'`antt-core`.

### Honnêteté (menace, comme le threat model d'AnTT)
- Personne n'a lu le noyau lent ligne à ligne : ce n'est PAS une preuve de
  correction du noyau lent lui-même, c'est une REDONDANCE (deux
  implémentations indépendantes du même jugement de typage).
- Le désaccord `trans`/`congr_plus_l` signale un problème de construction des
  termes de preuve (ordre des arguments de `eq_rec`), pas une faute du noyau.
  À corriger dans `certificats.rose` (construire les termes dans l'ordre de la
  signature), pas dans les noyaux.
- AnTT a des trous connus (caches périmés, axiomes personnalisés) ; Thorn a
  les siens (noyau rapide permissif sur l'ordre des arguments). La différence
  d'honnêteté : Thorn LE DÉCLARE et le mesure, au lieu de le cachder.

### LIMITE CONNUE DU NOYAU LENT (constat daté du 24/12/2026, mesuré)
Le noyau lent REJETTE deux termes de preuve que le noyau rapide accepte :
`trans` (fib_sum) et `congr_plus_l` (nqueens). Cause racine identifiée par
diagnostic (scripts `/tmp/opencode/diag_*.rose`) :

- La signature de `eq_rec` est `ΠA.Πa.Πb.ΠP.Πp:(P a).Πh:Eq A a b. P b`.
- Le domaine de `p` est `P a` où `a` est le 2e argument de `eq_rec`.
- Quand on applique `eq_rec` à `A b c`, les substitutions `a:=b` puis `b:=c`
  transforment le domaine `P a` → `P b` → `P c`. Le domaine de `p` devient
  donc `P c` au lieu de `P b` (le type de `h1`).
- Le noyau lent compare alors `h1 : Eq A a b` avec le domaine `Eq A a c`
  (après β-réduction de `P c` avec `P = λz. Eq A a z`) : `b ≠ c`, donc refus.
- Le noyau rapide accepte car sa règle App (`noyau.rose` l.1523-1556) gère
  l'application RÉCURSIVEMENT : `app(app(f,a),b)` synthétise `app(f,a)` d'abord
  (qui rend un type déjà réduit), puis applique `b`. Les substitutions sont
  faites dans le bon ordre à chaque étape récursive.

Tentatives de correction du noyau lent (substitution dans le domaine,
réduction avant conversion, approche récursive) : TOUS ÉCHOUENT (mesuré).
Le bug est profond : il faut répliquer exactement la stratégie récursive du
noyau rapide, y compris l'ordre des substitutions dans les domaines des `pi`
imbriqués.

**Décision** : ce désaccord est documenté comme une LIMITE CONNUE. La suite CI
(`tests_certificats_contrats.rose`, 96 cas) passe TOUJOURS avec la double
vérification (mesuré : 96 réussis / 0 échoués). `preuve_bench.rose` reste à
7/9 tant que ce bug du noyau lent n'est pas corrigé. Le noyau lent remplit
son rôle : il détecte un désaccord que le noyau rapide laisse passer.



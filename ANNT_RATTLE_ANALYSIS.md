# AnTT & Rattle (Anthropic) — analyse, comparaison avec Thorn, et comment prouver des scripts Rose

**Date** : 26 décembre 2026. **Sources** : article Anthropic « LLMs are making formal
software verification feasible at a much larger scale » (22/10/2026), dépôt
`github.com/anthropics/rattle` (README, `antt/README.md`, `rattle/docs/THREAT_MODEL.md`),
analyse tierce QED-it (19/12/2026), et l'état réel du code Thorn dans `thorn/`
(SPEC.md, docs/PRO_LIMITES.md, docs/PRESENTATION.md, src/noyau_lent.rose,
src/contrats.rose, src/certificats.rose, preuve_bench.rose).

---

## 0. Précision terminologique importante

« AnTT » **n'est pas** « Automatic Neural Theorem Proving ». C'est le nom du
**assistant de preuve d'Anthropic** (prononcé « ant »), un assistant de théorie
des types cubique écrit en Rust, livré **dans le même dépôt que Rattle** :
`github.com/anthropics/rattle`, dossiers `antt/`, `rattle/`, `x86-model/`.
Il n'existe aucun système Anthropic nommé « AnTT = Automatic Neural Theorem
Proving » : la recherche correspondante ne rend rien. Ce document traite donc
le vrai AnTT.

Les deux systèmes forment **une seule pile** :

| Couche | Artefact | Rôle |
|---|---|---|
| Langage | **Rattle** | Langage système de type Rust, avec contrats `requires`/`ensures` |
| Preuves | **AnTT** | Assistant de preuve où s'écrivent contrats et obligations |
| Machine | **x86-model** | Modèle formel x86-64 + Linux (en Lean **et** en AnTT) |

Statut officiel (README) : **research preview, non maintenu, ne pas utiliser en
production, non audité, avec des trous connus**. C'est un jalon de recherche,
pas un outil de production — et c'est précisément ce qui le rend instructif.

---

## 1. Résumé d'AnTT

**Nature** : assistant de preuve implémentant la théorie des types cubique
cartésienne prédicative (avec univalence et types inductifs supérieurs),
inspiré de (Cubical) Agda et cooltt. Écrit en Rust, livré comme bibliothèque
(Rust crate) avec noyau minimal qui re-vérifie chaque terme produit par
l'élaborateur.

**Conception pour les agents** : AnTT est explicitement pensé pour des projets
de vérification **écrits majoritairement par des agents LLM**. Les solveurs
implicites/instances préfèrent des algorithmes prévisibles au détriment
d'annotations supplémentaires ; les tactiques (`rw`, `simp`, `omega`) sont des
règles de vérification bidirectionnelle **sans état de but mutable** (contraire
à Lean). Opacité par défaut + *controlled unfolding* pour un type checking
parallèle et mis en cache au niveau déclaration.

**Échelle démontrée** :
- Quasi-tout Mathlib traduit et vérifié : 230 940 théorèmes (88 manquants),
  ~6 minutes sur 16 cœurs (chiffre préliminaire d'Anthropic) ;
- Une preuve Lean de la GRH généralisée (Alpöge + Claude) traduite en
  **1,4 Go de termes de preuve AnTT** et vérifiée (non révisée par les pairs) ;
- Deux noyaux : un **rapide** (celui de `antt check`) et un **lent** re-vérifiant
  avec cache vierge (`antt-core`). Les règles du noyau lent ont été vérifiées
  en Lean via Charon/Aeneas (preuve **non publiée**, ne couvrant pas le code
  autour des règles).

**Base de confiance (déclarée par Anthropic)** : noyau rapide, élaborateur,
cache, extensions natives, crates tierces (`libc`, `num-bigint`, `mimalloc`),
toolchain Rust. Personne n'a lu le noyau ligne à ligne.

**Forces** :
1. Fondations puissantes (cubique, univalence, HIT) — au-delà de CIC/Lean ;
2. Conçu pour la vérification à grande échelle par agents (cache, parallèle,
   opacité par défaut, pas d'état mutable) ;
3. Échelle prouvée (Mathlib entier en ~6 min) ;
4. Double noyau rapide/lent = mécanisme de re-vérification indépendant ;
5. S'intègre comme bibliothèque Rust (plugins, hôte appelant le noyau).

**Faiblesses** :
1. Recherche preview, non maintenu, non audité, trous sonité connus
   (notamment **caches AnTT périmés** ayant déjà accepté des énoncés faux) ;
2. Noyau rapide et élaborateur **non vérifiés**, non lus ligne à ligne ;
3. Le cache est la partie la plus faible de la base de confiance ;
4. Pas d'écosystème : pas de registre de paquets, monorepo Bazel ;
5. La traduction de Mathlib n'est **pas prouvée** équivalente à celle de Lean.

---

## 2. Résumé de Rattle

**Nature** : langage de programmation système de type Rust (syntaxe, MIR,
borrow checker Polonius, stdlib) **dépendamment typé**, dont chaque fonction
porte des contrats `requires`/`ensures` écrits en AnTT. But affiché :
vérification **de bout en bout jusqu'aux octets de l'exécutable** sur x86-64
Linux, sans UB, avec sécurité mémoire par défaut.

**Chaîne de vérification** :
1. Programme Rattle + contrats AnTT ;
2. Le compilateur abaisse vers le **MIR** (sémantique formelle complète) et
   transforme chaque contrat en **obligation de preuve sur le MIR**. Le borrow
   checker décharge les obligations routinières ; le reste se prouve par
   tactiques AnTT ou à la main. Borrow checker et générateur de preuves ne
   sont **pas** fiables : AnTT vérifie leur sortie ;
3. Des **backends vérifiés** (style CompCert) compilent le MIR en exécutable
   x86-64 Linux, chacun devant **prouver la préservation de la sémantique** ;
4. Le théorème final porte sur l'**exécutable**, énoncé contre le modèle
   formel x86 + Linux.

**Garanties (sous hypothèse de base de confiance correcte)** : pas d'UB pour
tout input et tout ordonnancement de threads ; respect du contrat de `main`
(y compris absence de panic) ; terminaison si `main` est total. **Pas** de
garantie sur temps, mémoire, canaux auxiliaires, liveness, constant-time.

**Démos** : compilateur vérifié d'un mini-langage d'expressions ; **zlib
vérifié** (~1,5× plus rapide que libdeflate en décompression, chiffres
préliminaires d'Anthropic, y compris l'assembleur AVX-512 inline prouvé) ;
ray tracer vérifié (physique réels → flottants → SIMD → threads).

**Forces** :
1. **Vérification jusqu'à l'exécutable** — la différence majeure avec la
   plupart des outils (Keal/Anneal/SeaLean s'arrêtent au source, compilateur
   fiable) ;
2. Contrats explicites + `#[total]` (terminaison, pas de panic) ;
3. Backends vérifiés (théorème de raffinement, style CompCert) ;
4. Performance visée : builds debug 10× plus rapides que Rust, < 100 ms en
   incrémental, backend O3 compétitif avec LLVM ;
5. Modèle x86/Linux exécutable qui fait tourner un vrai noyau (Doom, GCC,
   Python, nginx, Lean-sur-modèle) ;
6. Skills agents fournis (format Agent Skills) — workflow LLM natif.

**Faiblesses (documentées par Anthropic elle-même)** :
1. **Le front-end est fiable** : pas de sémantique formelle du langage de
   surface ; il **mauccompile silencieusement** certains programmes, qui se
   vérifient quand même (la preuve porte sur le MIR produit, pas sur le
   source lu) ;
2. **AnTT lui-même est non vérifié** et l'exécutable `rattle` lie AnTT + musl :
   les théorèmes sur le compilateur ne reportent pas strictement sur le
   binaire livré ;
3. **Les preuves s'arrêtent à un modèle** : le modèle x86/Linux est *testé,
   pas prouvé* conforme aux systèmes réels (hypothèses A1–A49 : pas de
   débogueur, pas d'écriture via `/proc`, etc.) ;
4. **Le débordement de pile est autorisé** par le théorème du backend : un
   programme qui déborde sa pile satisfait trivialement n'importe quel contrat
   — il faut encore l'exécuter pour savoir s'il fait du progrès ;
5. **Code étranger (FFI)** : chaque contrat devient un axiome ; un seul axiome
   faux annule **toutes** les garanties ;
6. Pas de liveness, pas de constant-time, pas de canaux auxiliaires ;
7. x86-64 Linux seul, sans glibc ; Bazel, pas de registre ;
8. Trous sonité connus : caches périmés, axiomes personnalisés inférés,
   édition pendant un build, contrats trompeurs, bibliothèques non liées.

---

## 3. Comparaison des approches

| Axe | Rattle | AnTT | Thorn (Rose) |
|---|---|---|---|
| Nature | Langage vérifié | Assistant de preuve | Assistant de preuve + contrats + certificats |
| Fondations | Sémantique MIR + logique de programmes (Iris/RustBelt) | Types cubiques cartésiens + HIT + univalence | Types dépendants β/α (+ ι étroite), Type(0) |
| Contrats | `requires`/`ensures` en AnTT, obligatoires pour `unsafe` | — (AnTT est le langage des contrats) | `exige`/`assure` en tables Rose (exécutables) |
| Portée de la preuve | **Jusqu'à l'exécutable x86-64** (modèle machine) | Termes de preuve mathématiques | Termes de preuve + certificats arithmétiques exacts |
| Compilateur | Backends vérifiés (CompCert-like), front fiable | — | Non vérifié (émetteurs ELF/PE/WASM/JS/ARM) |
| Machine | Modèle x86/Linux **testé non prouvé** | Idem (version AnTT du modèle) | Rien |
| Double vérification | Non (un noyau rapide + un lent *hors* `antt check`) | Oui : `antt check` (rapide) + `antt-core` (lent, cache vierge) | **Oui** : `noyau.rose` + `noyau_lent.rose` (indépendants) |
| Cache | Bazel + caches AnTT (faiblesse connue) | Cache parallèle par déclaration | Mémoïsation par empreinte complète (certificats) |
| Arithmétique | Entiers machine modélisés | Peano, normalisation cubique | **BigInt exact natif + calcul formel multi-variables** |
| Syntaxe | Rust-like | Anglais/Unicode | **Français** (`théorème`, `preuve`, `exige`, `assure`) |
| Dépendances | Rust, Bazel, musl | Rust + crates tierces | **Zéro** (tout en Rose) |
| Statut | Research preview, non maintenu | Research preview | Projet expérimental du dépôt Rose |

**Différence philosophique centrale** : Rattle/AnTT visent la **confiance
jusqu'au binaire** (théorème sur l'exécutable, modèle machine inclus) ;
Thorn vise la **confiance par redondance et calcul exact** (deux noyaux
indépendants d'accord obligatoire, certificats recalculés en arithmétique
exacte BigInt, zéro dépendance). Rattle/AnTT sont plus ambitieux en portée
(exécutable réel) mais plus fragiles en base de confiance (front fiable,
modèle testé, AnTT non vérifié) ; Thorn est plus modeste en portée (pas de
modèle machine, pas de chaîne compilateur vérifiée) mais plus lisible et
auto-suffisant.

---

## 4. Comment prouver que des programmes font ce qu'ils annoncent

### 4.1 La méthode Rattle/AnTT (transposable)

1. **Spécifier** : chaque fonction porte un contrat `requires` (précondition)
   / `ensures` (postcondition) en AnTT. Pour du code existant sans spec, la
   piste Anthropic (article du 22/10) est de **convertir la suite de tests
   existante en spec** (« cette suite de tests passe toujours ») — c'est ce
   qui a rendu 239 points d'entrée d'OSS-Fuzz prouvables.
2. **Générer les obligations** : le compilateur transforme les contrats en
   obligations de preuve sur le MIR ; le borrow checker décharge le routine.
3. **Prouver** : tactiques AnTT (ou LLM) ; le noyau re-vérifie chaque terme.
4. **Compiler** : backends vérifiés préservant la sémantique ; le théorème
   final porte sur les octets de l'exécutable.
5. **Re-vérifier** : `antt-core` avec cache vierge pour les théorèmes
   importants.

### 4.2 Ce que Thorn fait déjà de cette méthode (constat du code, pas du plan)

- **Contrats `exige`/`assure`** (`thorn/src/contrats.rose`) : tables Rose
  rendues par `exige(nom, condition)` / `assure(nom, condition)`, refus
  explicite avec erreur française nommant le contrat violé ; fonctions porteuses
  de contrat appelant réellement `exige` avant le corps et `assure` après ;
  **tests négatifs** (`contr_pgcd_defectueux`, `contr_somme_defectueux`) dont
  le contrat `assure` DOIT être refusé.
- **Certificats** (`thorn/src/certificats.rose`) : chaque certificat (entier,
  rationnel, symbolique) est **recalculé en arithmétique exacte BigInt** et
  porte un **terme de preuve Thorn re-soumis au noyau** (`verifier()` +
  `convertible()`). Cache mémoïsé sous empreinte complète : un certificat
  altéré ne peut jamais réutiliser un verdict « vrai ».
- **Double noyau** (`thorn/src/noyau_lent.rose`) : second vérificateur de
  types **indépendant** (aucun code partagé avec `noyau.rose`), calqué sur
  `antt-core` : un désaccord entre les deux noyaux est un signal.
- **Preuve d'abord, exécution ensuite** (`thorn/preuve_bench.rose` +
  `tests_preuve_bench.sh`) : aucun benchmark n'est exécuté avant que ses
  certificats soient vérifiés ; les certificats altérés sont rejetés ; les
  instances réduites ont été remplacées par des **instances réelles** du banc
  (matmul N=120, fib 10⁷ pas, nqueens N=10) attachées au RESULT connu du banc.
- **Garde-fou anti-cas-sauté** (`preuve_surpas_rattle.sh`) : liste PREVUS
  comparée aux FAITS, aucun cas sauté, horodatage, `/usr/bin/time` par cas.

### 4.3 Procédure concrète pour prouver un script Rose avec Thorn

```bash
# 1. Vérifier statiquement les modules de preuve
./rose/target/release/rose verif thorn/src/certificats.rose
./rose/target/release/rose verif thorn/src/contrats.rose

# 2. Écrire le contrat du script à prouver (exige/assure) + le certificat
#    (identité exacte + terme de preuve Thorn), puis :
./rose/target/release/rose thorn/tests_certificats_contrats.rose   # REUSSIS=96 attendu

# 3. Re-soumettre le terme de preuve au noyau rapide ET au noyau lent
#    (double vérification, comme antt-core)
./rose/target/release/rose thorn/preuve_bench.rose                 # RESULTAT: OK

# 4. Ne lancer le programme que si la preuve est passée
bash thorn/tests_preuve_bench.sh

# 5. Régression complète
bash thorn/tests_regression.sh
```

Le principe à conserver de Rattle/AnTT : **le verdict ne vient jamais d'un
`ok` codé en dur** ; il vient de `verifier()` + `convertible()` (et, pour
Thorn, de l'accord des deux noyaux). Le contrôle négatif (un certificat
altéré doit être rejeté) est la propriété la plus importante d'un
vérificateur — Thorn la teste déjà (`tests_certificats_contrats.rose`,
`ex10_echec.thn`).

---

## 5. Forces / faiblesses croisées — synthèse

### Rattle/AnTT : forces
- Portée unique : preuve jusqu'aux octets de l'exécutable ;
- Modèle machine exécutable qui fait tourner de vrais logiciels ;
- Échelle Mathlib prouvée (~6 min / 16 cœurs) ;
- Workflow agents natif (skills, cache parallèle, opacité par défaut) ;
- Transparence exemplaire de la base de confiance (threat model honnête).

### Rattle/AnTT : faiblesses
- Front-end fiable et **mauccompilant silencieusement** ;
- AnTT non vérifié, non lu ligne à ligne ; cache = maillon faible ;
- Modèle machine testé non prouvé ; débordement de pile satisfait trivialement
  tout contrat ; FFI = axiomes qui annulent tout si un seul est faux ;
- Non maintenu, non audité, trous sonité ouverts ;
- x86-64 Linux seul, Bazel, pas de registre.

### Thorn : forces
- **Zéro dépendance**, tout en Rose, noyau ~1 350 lignes lisible ;
- **Arithmétique exacte BigInt + calcul formel multi-variables natifs** :
  Rose calcule et prouve 10^500 chiffres là où AnTT paierait la normalisation
  cubique ;
- **Double noyau indépendant** (rapide + lent) déjà en place ;
- Certificats recalculés + cache à empreinte complète + tests négatifs ;
- Syntaxe française, transparence `{terme, regle}` sur chaque tactique ;
- Mesures déjà favorables : 2–4× plus économe en mémoire que Lean (constats
  datés de `docs/COMPARAISON_LEAN.md`, à re-mesurer).

### Thorn : faiblesses (documentées dans `docs/PRO_LIMITES.md`)
- Pas de modèle machine, pas de chaîne compilateur vérifiée ;
- ι étroite (`plus`, `nat_rec` seulement), `mult` non réduit ;
- Univers Type(0) en pratique, pas d'η, pas d'unification générale ;
- Tactiques artisanales, pas de `simp`/`omega` ;
- Bibliothèque ~44 lemmes contre 230 940 pour la traduction Mathlib d'AnTT ;
- `verif` quadratique (50 Ko = 3,17 s ; 611 Ko tué à 560 s/4,5 GiB).

---

## 6. Recommandations pour dépasser AnTT/Rattle

Les recommandations ci-dessous s'appuient sur l'état **réel** du code Thorn
(contrats, certificats, noyau lent, preuve_bench) et corrigent les surestimes
du plan antérieur (`ANALYSE_ROSE_THORN_VS_RATTLE_ANTT.md`, daté du 21/12,
qui décrivait les contrats comme absents alors que `contrats.rose` existe).

### Priorité 1 — Fermer les trous que Rattle/AnTT laissent ouverts (différenciation honnête)

1. **Contrats reliés au compilateur, pas seulement exécutés.** Aujourd'hui
   `contrats.rose` vérifie les contrats *dans le module Rose* ; le lien avec
   le noyau passe par `certificats.rose`. Rattacher chaque `exige`/`assure` à
   un **terme de preuve Thorn** (précondition = Π, postcondition = Π) pour que
   le contrat soit un théorème et non un test — c'est l'équivalent Thorn du
   `requires`/`ensures` d'AnTT, en plus lisible.
2. **Générateur de tests à partir des contrats** (l'idée « tests → spec »
   d'Anthropic, version Rose) : chaque contrat produit des cas limites
   (bornes, vide, overflow) exécutés en CI. Le contrôle négatif existe déjà ;
   le généraliser.
3. **Certificats embarqués dans le binaire** : le JIT/AOT embarque la
   vérification du certificat (coût nul au runtime, preuve au lien). C'est la
   réponse Thorn au « le théorème ne reporte pas sur l'exécutable » d'AnTT,
   sans viser le modèle x86 complet.

### Priorité 2 — Renforcer les forces uniques

4. **Calcul formel certifié** : chaque transformation `>>~` émet un certificat
   `egalite(avant, apres)` re-soumis au noyau. Rose devient le seul système où
   « simplifier » est à la fois calcul et étape de démonstration.
5. **Arithmétique de première classe** : étendre l'ι du noyau à `mult`/`div`
   (avec contrôle de terminaison) pour que les équations ne soient plus des
   axiomes ; publier un banc « grands entiers » Rose vs AnTT vs Lean.
6. **Redondance systématique** : généraliser le couple `noyau.rose` /
   `noyau_lent.rose` à toute vérification critique (déjà le mécanisme d'AnTT
   `antt check` + `antt-core`, mais Thorn le rend *explicite et testé*).

### Priorité 3 — Échelle et écosystème (long terme)

7. **Noyau incrémental/parallèle** : supprimer la quadraticité de `verif`
   (prérequis absolu), cache par déclaration avec certificats autonomes
   re-vérifiables à la demande — sans cache à faire confiance.
8. **Modèle de processeur ouvert** : ne pas courir après x86 ; viser un modèle
   **RISC-V minimal vérifié** (sémantique écrite en Thorn, théorèmes de
   préservation publiés) — comble le trou « modèle testé non prouvé »
   d'Anthropic sur une cible ouverte.
9. **Écosystème vérifié par construction** : chaque paquet Rose publie code +
   certificats Thorn ; le registre vérifie les certificats à l'import.
10. **Journal de sonité public** : publier chaque rejet/faux-accepté détecté,
    à la place de la « soundness record » d'AnTT — la transparence comme
    avantage concurrentiel.

### Ce qu'il ne faut PAS prétendre

- Ne pas afficher que Thorn « prouve des programmes » au sens Rattle : Thorn
  ne vérifie pas un exécutable compilé, ni un modèle machine. Il vérifie des
  **termes de preuve et des certificats arithmétiques**. La formulation
  honnête : « Thorn prouve les identités et les lemmes sur lesquels repose un
  script Rose, avec double noyau indépendant et zéro dépendance ».
- Ne pas recopier les chiffres d'Anthropic (1,5× libdeflate, 6 min Mathlib)
  comme des mesures : ce sont des chiffres préliminaires d'Anthropic, à
  re-mesurer localement avant toute affirmation comparative.

---

## 7. Verdict

Rattle/AnTT est le jalon le plus ambitieux jamais publié sur la vérification
**jusqu'à l'exécutable**, avec une transparence de base de confiance rare —
mais c'est une research preview non maintenue, dont le front-end maucompile,
dont le modèle machine est testé non prouvé, et dont le cache a déjà accepté
des énoncés faux. Thorn ne peut pas le battre sur la portée (modèle machine,
backends vérifiés) à court terme, et ne doit pas essayer.

Ce que Thorn peut et doit faire : occuper le créneau que Rattle/AnTT laissent
expliciter — **preuve par calcul exact et redondance indépendante**, en
français, sans dépendance, avec des certificats que n'importe qui peut
re-vérifier. Les briques existent déjà dans `thorn/` (contrats, certificats,
noyau lent, preuve_bench) ; le travail restant est de les relier entre elles
(contrats → termes de preuve → binaire) et de rendre l'échelle possible (noyau
incrémental). C'est une stratégie de **complémentarité différenciée**, pas de
domination : Rattle/AnTT prouvent le binaire, Thorn prouve le calcul — et les
deux se renforcent mutuellement.
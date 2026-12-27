# Plan d'action Rose/Thorn — Surpasser Rattle/AnTT sur 10 axes

> **Contexte.** Rattle (Anthropic, research preview, non maintenu) + AnTT (type theory cubique en Rust, ~501 k lignes, deux noyaux dont un prouvé via Aeneas/Lean) forment l'état de l'art du « verified backend » : MIR → x86-64 Linux avec théorème de raffinement (`IsCompiledFrom`), contrats `requires`/`ensures`, et un modèle x86 testé (non prouvé) qui fait tourner Linux 7.0, Doom, GCC, CPython, Lean. Rose 0.1.98 + Thorn possèdent déjà des atouts uniques : arithmétique exacte native, calcul formel multi-variables dans le langage, vérificateur de types dépendants zéro-dépendance écrit en Rose, auto-hébergement partiel (C0 → ELF/PE sans cargo), émetteurs multi-cibles (ELF/PE/WASM/JS/C/C++/ARM Thumb), syntaxe française. Ce plan exploite ces atouts et ferme les écarts concrets.

---

## 1. Arithmétique exacte

**État Rose.** Arithmétique BigInt exacte native (pas de GMP) : `num-bigint` + NTT maison, 1 000 000 ! en ~906 ms ; toutes les opérations entières/rationnelles sont exactes par défaut (`>>~` calcule sur des expressions exactes).

**État Rattle/AnTT.** AnTT manipule des entiers de Peano et des types cubiques ; l'arithmétique machine (i64, flottants) est modélisée mais les calculs sur de très grands entiers ne sont pas le point fort ; Rattle vérifie du code machine, pas de l'arithmétique symbolique.

**Stratégie pour surpasser.** Faire de l'arithmétique exacte une *capacité de preuve de première classe* : chaque résultat arithmétique produit par Rose est accompagné d'un certificat Thorn vérifiable (le calcul exact est la sémantique de référence, le vérificateur en rejoue la validité). Cible : « preuve par calcul » — `calcule 10^500 + 1` rend un terme dont la correction est vérifiée en millisecondes, là où AnTT exigerait des heures de normalisation cubique.

**Défis techniques.** (1) Passer de `verif` quadratique (50 Ko = 3,17 s ; 400 Ko = 216 s ; 611 Ko tué à 560 s/4,5 GiB) à un noyau incrémental ; (2) certificats compacts (les preuves arithmétiques doivent rester < 1 % de la taille du calcul).

**Avantages concurrentiels.** Rose calcule ce qu'AnTT ne peut même pas énoncer efficacement (entiers de 10^500 chiffres) ; la syntaxe française rend les énoncés lisibles par des non-spécialistes.

**Plan concret.**
1. Refactorer le noyau de vérification en vérification par *blocs* avec mémoïsation des sous-termes (cible : 400 Ko < 10 s, 1 Mo < 60 s, profil mémoire plat).
2. Ajouter un mode « certificat » : chaque opérateur arithmétique exporte un preuve-term minimal (identités algébriques, bornes) vérifiable indépendamment.
3. Publier un benchmark comparatif « grands entiers » : Rose vs AnTT vs Lean sur 10^k factorielles/fibonacci, avec temps de vérification du certificat.
4. Intégrer les certificats dans le JIT/AOT : le binaire compilé embarque la vérification du certificat (coût nul au runtime, preuve au lien).

---

## 2. Calcul formel

**État Rose.** Calcul formel multi-variables natif dans le langage : `>>~ 3x + 2y - x` → `2x + 2y`, 36/36 au banc ; dérivation, intégration, simplification sur expressions symboliques.

**État Rattle/AnTT.** AnTT a `simp`/`omega`/`grind` en tactiques-termes et une traduction Mathlib (230 940 théorèmes, 88 manquants) ; le calcul formel *dans le langage exécutable* n'existe pas — c'est du raisonnement sur des termes, pas de l'algère computer-algebra-system.

**Stratégie pour surpasser.** Fusionner calcul formel et preuve : chaque transformation symbolique (`>>~`, factorisation, changement de variable) devient un pas de preuve Thorn auto-vérifié. Rose devient le seul système où « simplifier » est à la fois un calcul *et* une étape de démonstration réutilisable.

**Défis techniques.** (1) Unificateur et règles de réécriture dans Thorn (aujourd'hui : pas d'unification, pas de `simp`, inductifs utilisateurs absents — MATHLIB_ROADMAP M0–M2) ; (2) garantir la correction des transformations (domaines, singularités) sans exploser.

**Avantages concurrentiels.** Le calcul formel est *dans* le langage (pas dans une tactique externe) ; les résultats sont exécutables directement (le même terme calcule et prouve).

**Plan concret.**
1. Implémenter M0–M2 de MATHLIB_ROADMAP : inductifs utilisateurs, unification, hiérarchies/instances, ordres, anneaux, entiers — avec les 165 tests existants comme garde-fou.
2. Ajouter un moteur de réécriture certifié (`simp`-like) dont chaque règle est un lemme Thorn ; les règles non certifiées sont refusées.
3. Connecter `>>~` au vérificateur : chaque simplification émet un certificat `egalite(symbole_avant, symbole_apres)` vérifiable.
4. Banc de comparaison : 50 transformations symboliques types (dérivées, intégrales, sommes télescopiques) chronométrées Rose vs AnTT `simp` vs Lean `ring`/`omega`.

---

## 3. Chaîne de vérification

**État Rose.** Thorn = vérificateur de types dépendants zéro-dépendance écrit en Rose : verdict = `verifier` (synthèse de types) + `convertible` (βι+α) ; axiomes explicites ; test anti-fausse-preuve (`0=1` rejeté) ; régression 17/17 ; gain mémoire 2,25× (registre partagé).

**État Rattle/AnTT.** AnTT a deux noyaux (rapide non prouvé + prouvé via Aeneas/Lean) ; la base de confiance inclut le noyau rapide (jours d'ancienneté), l'élaborateur (410 k lignes) et le cache (partie la plus faible) ; 591 bornes inférieures de « wrong-yes », 8 ouverts.

**Stratégie pour surpasser.** Une chaîne de vérification *monolithique et auto-vérifiable* : le vérificateur Thorn est écrit en Rose, compilé par Rose (C0 → ELF), et sa correction est elle-même prouvée par Thorn (bootstrap vérifié). Objectif : base de confiance = le processeur + le compilateur C0, rien d'autre — contre 4 composants pour AnTT.

**Défis techniques.** (1) Auto-hébergement complet du vérificateur (aujourd'hui partiel : WASM/JS via binaire de référence, C0 hit le garde-fou 12,7 GiB) ; (2) conserver les performances (Thorn 0,08–1,2 s / 22–247 Mo vs Lean 0,32–1,29 s / ~457 Mo — déjà meilleur, à préserver).

**Avantages concurrentiels.** Zéro dépendance = surface d'attaque minimale ; écrit en Rose = auto-hébergement possible ; déjà 2–4× plus rapide en mémoire que Lean.

**Plan concret.**
1. Corriger le pic mémoire du chemin C0 (cible < 4 GiB) pour que le vérificateur soit compilable par lui-même sans binaire de référence.
2. Écrire la preuve de correction du noyau Thorn (βι+α, synthèse) en Thorn lui-même ; publier le terme et son vérification autonome.
3. Ajouter un mode « vérification double » : exécuter le même certificat sous deux implémentations (Thorn-Rose et un port C minimal généré) et exiger l'accord.
4. Journal de sonsité public : chaque rejet/faux-accepté détecté est publié (transparence à la place de la « soundness record » d'AnTT).

---

## 4. Modèle formel de processeur

**État Rose.** Rien : pas de modèle de processeur. Les cibles sont des émetteurs (ELF/PE/WASM/JS/C/C++/ARM Thumb) sans sémantique formelle.

**État Rattle/AnTT.** Modèle x86-64 complet (A1–A49 hypothèses, *testé non prouvé* contre de vrais puces) ; fait tourner Linux 7.0 (52 M pas/9 min), Doom, GCC, Java, nginx, CPython, Lean-sur-modèle (720 M pas/50 min) ; le CLAIM distingue simulation x86-user et puce réelle.

**Stratégie pour surpasser.** Ne pas courir après x86 : viser un **modèle de processeur RISC-V minimal vérifié** (RV32IM ou RV32EC pour microcontrôleurs) dont la sémantique est écrite en Thorn et *prouvée* (pas testée), puis un émetteur Rose → ce modèle. Rose devient le premier langage dont le binaire a une sémantique prouvée de bout en bout sur une cible ouverte.

**Défis techniques.** (1) Écrire la sémantique RV32IM en Thorn (mémoire, instructions, interruptions) — gros mais faisable (~2–3 k lignes de spécification) ; (2) prouver les invariants (pas d'undefined behavior dans le sous-ensemble couvert).

**Avantages concurrentiels.** Cible ouverte et vérifiable (contrairement à x86 fermé) ; ARM Thumb déjà émis par Rose = point d'entrée naturel ; le modèle prouve comble le trou « testé non prouvé » d'Anthropic.

**Plan concret.**
1. Spécifier RV32IM en Thorn : état (registres, mémoire, drapeaux), sémantique pas-à-pas, invariants de non-régression.
2. Prouver les théorèmes de base (preservation, détermination, absence d'UB sur le sous-ensemble) ; publier le modèle + les preuves.
3. Étendre l'émetteur ARM Thumb existant en émetteur RV32IM avec certificat de conformité au modèle (chaque instruction émise = lemme).
4. Portage de démonstration : un noyau « hello + fib » compilé Rose → RV32IM → exécuté sur le modèle, avec preuve que le binaire satisfait le contrat.

---

## 5. Contrats explicites

**État Rose.** Pas de `requires`/`ensures` natifs ; les pré/post-conditions s'écrivent en Thorn (axiomes explicites) mais ne sont pas vérifiées à l'exécution ni reliées au compilateur.

**État Rattle/AnTT.** `requires`/`ensures` dans AnTT, `#[total]`/`never_panics`, fonctions asm vérifiées ; les contrats sont la colonne vertébrale du théorème de raffinement.

**Stratégie pour surpasser.** Contrats *exécutables et vérifiés à la fois* : une annotation Rose (`exige`/`assure`, syntaxe française) est (a) un théorème Thorn prouvé ou à prouver, (b) un test d'exécution généré, (c) une vérification dynamique optionnelle en mode debug. Le contrat survit du source au binaire via le certificat (axe 3).

**Défis techniques.** (1) Inférence de contrats pour le code existant (génération automatique de pré-conditions faibles) ; (2) coût du contrôle dynamique en release (doit être désactivable sans casser la preuve).

**Avantages concurrentiels.** Syntaxe française lisible (`exige n ≥ 0` / `assure résultat ≥ 0`) ; les contrats sont des objets Thorn réutilisables, pas du sucre syntaxique.

**Plan concret.**
1. Définir la syntaxe `exige`/`assure` + vérification statique via Thorn (le corps de fonction doit prouver le contrat).
2. Générateur de tests : chaque contrat produit des cas limites (bornes, vides, overflow) exécutés en CI.
3. Mode `--contrats-dynamiques` : inserts de vérification runtime dans le JIT/AOT, coût mesuré et documenté.
4. Bibliothèque de contrats de base (arithmétique exacte, listes, chaînes) prouvée une fois pour toutes.

---

## 6. Backend vérifié

**État Rose.** Émetteurs ELF/PE/WASM/JS/C/C++/ARM Thumb écrits en Rose ; auto-hébergement partiel (C0 → ELF/PE sans cargo ; WASM/JS encore via binaire de référence ; RIR fast-path rejeté : formats diffèrent de 77 octets, émetteurs en échec).

**État Rattle/AnTT.** Backend vérifié MIR → x86-64 Linux avec théorème `IsCompiledFrom` ; mais frontend source→MIR *non vérifié*, pas de glibc, seul x86-64 Linux, et l'exécutable rattle final (AnTT+musl) est *non vérifié*.

**Stratégie pour surpasser.** Un backend vérifié *multi-cibles* dès le départ : chaque émetteur Rose est accompagné d'un certificat de conformité à la sémantique Rose (via le modèle d'axe 4 pour RV32, via un modèle WASM pour WASM). Rose comble les trois trous d'Anthropic : frontend vérifié, multiple cibles, exécutable final vérifié.

**Défis techniques.** (1) Unifier les émetteurs sous un IR commun certifié (le RIR actuel échoue : formats incompatibles) ; (2) conserver les temps de compilation déjà obtenus (38 min 41 s → 6 min 24 s par shards, ELF en 8,58 s).

**Avantages concurrentiels.** Multi-cibles natifs (ELF/PE/WASM/JS/C/C++/ARM) là où Anthropic n'a qu'une cible ; émetteurs déjà écrits en Rose = auto-hébergement du compilateur lui-même.

**Plan concret.**
1. Refondre l'IR interne en un IR unique *certifié* (sémantique en Thorn), en repartant des émetteurs existants plutôt que du RIR rejeté.
2. Prouver la correction de chaque émetteur par rapport à l'IR (lemmes par instruction, comme le fait Rattle pour MIR).
3. Vérifier l'exécutable final : le binaire produit embarque son propre certificat de conformité (lien vérifiable).
4. CI multi-cibles : chaque commit recompile Rose lui-même en ELF, PE, WASM et RV32IM et vérifie les certificats.

---

## 7. Portabilité

**État Rose.** Déjà portable : Windows (correctifs console en cours, v0.1.98-fix6), Linux, Android (APK), WASM (navigateur), VS Code ; émetteurs C/C++ pour cibles tierces.

**État Rattle/AnTT.** x86-64 Linux uniquement, sans glibc ; Bazel monorepo, pas de registre de paquets ; bootstrap 4–6 h/32 GiB.

**Stratégie pour surpasser.** « Rose partout » : le même code source compile et *se prouve* sur toutes les cibles (ELF/PE/WASM/RV32/Android), avec les certificats vérifiés sur chacune. La portabilité devient un avantage de preuve, pas seulement d'exécution.

**Défis techniques.** (1) Mémoire/exec sur les cibles faibles (Android, WASM 32 bits) — le garde-fou 12,7 GiB du chemin C0 est le symptôme ; (2) uniformiser les tests de preuve entre cibles.

**Avantages concurrentiels.** Distribution Windows par Velopack + APK Android + extension VS Code = canaux déjà en place ; WASM = preuve vérifiable dans le navigateur.

**Plan concret.**
1. Réduire le pic mémoire C0 (< 4 GiB, voir axe 3) pour tenir sur Android/WASM.
2. Matrice de preuve CI : chaque release vérifie les certificats sous Linux, Windows, WASM (navigateur headless), Android (émulé).
3. Paquets : registre de paquets Rose (voir axe 9) avec binaires signés par cible.
4. Document de portabilité : tableau des cibles × états de preuve, tenu à jour automatiquement.

---

## 8. Auto-hébergement

**État Rose.** Partiel : le C0 compilé par Rose produit ELF/PE sans cargo ; mais le moteur C0 expédié est interpréteur seul (pas de JIT/AOT dans le binaire shipé) ; WASM/JS produits via binaire de référence ; crate Rust résiduel (setup/Velopack).

**État Rattle/AnTT.** Bootstrap 4–6 h/32 GiB ; l'exécutable rattle final lie AnTT+musl et n'est *pas* vérifié.

**Stratégie pour surpasser.** Auto-hébergement *vérifié* : Rose compile Rose (C0 → ELF), et le binaire produit est accompagné du certificat prouvant qu'il vérifie les mêmes théorèmes que le binaire de référence. Supprimer le dernier maillon non vérifié (le binaire de référence) — c'est le trou n°1 d'Anthropic.

**Défis techniques.** (1) Faire tourner JIT/AOT dans le moteur C0 auto-hébergé (Cranelift/LLVM ORC sont des dépendances natives) ; (2) boucle de bootstrap reproductible (deux machines, mêmes hashes).

**Avantages concurrentiels.** Chaîne déjà 80 % en place (C0 → ELF/PE prouvé) ; pas de dépendance cargo pour le binaire final.

**Plan concret.**
1. Portage du JIT Cranelift (ou d'un JIT minimal maison) dans le sous-ensemble C0 auto-hébergeable.
2. Bootstrap double : machine A compile Rose, machine B recompile le résultat, comparaison binaire à binaire + certificat.
3. Retirer le binaire de référence du chemin WASM/JS : émetteurs auto-hébergés uniquement.
4. Publier le « bootstrap record » : hashes, temps, certificats — remplaçant le « 4–6 h/32 GiB » d'Anthropic par un enregistrement vérifiable.

---

## 9. Écosystème

**État Rose.** Pas de registre de paquets ; bibliothèque standard en croissance ; extension VS Code + Velopack = distribution existante ; documentation en français (unique).

**État Rattle/AnTT.** Bazel monorepo, pas de registre ; bibliothèque core/std/alloc/heap/arena/bump/os ; traduction Mathlib massive (230 940 théorèmes) mais 88 manquants ; réutilisation = point fort de Lean, pas de Rattle.

**Stratégie pour surpasser.** Un écosystème *vérifié par construction* : chaque paquet Rose publie son code + ses certificats Thorn ; le registre vérifie les certificats à l'import (pas de confiance aveugle). Rose devient le premier écosystème où « installer une lib » inclut sa preuve.

**Défis techniques.** (1) Vérification incrémentale à l'import (ne pas re-vérifier tout l'arbre) ; (2) outillage : résolution de dépendances, versions, conflits de certificats.

**Avantages concurrentiels.** Zéro-dépendance de Thorn = vérification d'import rapide ; syntaxe française = barrière d'entrée faible pour les non-anglophones.

**Plan concret.**
1. Spécifier le format de paquet Rose (code + certificats + hashes) et un registre minimal (dépôt git signé + index).
2. Vérificateur d'import : à l'ajout d'une dépendance, vérification du certificat du paquet seul (mémoïsé par hash).
3. 10 paquets de démonstration prouvés (tri, recherche, structures, crypto-hachage, parsing, HTTP minimal, JSON, CSV, graphe, unités) avec leurs tests Thorn.
4. Intégration VS Code : autocomplétion des paquets + affichage des certificats dans l'extension.

---

## 10. Performance de vérification

**État Rose.** Mesuré 0.1.98 : `verif` quadratique (50 Ko = 3,17 s ; 400 Ko = 216 s ; 611 Ko tué à 560 s/4,5 GiB) ; Thorn 0,08–1,2 s / 22–247 Mo vs Lean 4.36 0,32–1,29 s / ~457 Mo (médianes) — Thorn gagne déjà en mémoire.

**État Rattle/AnTT.** Traduction Mathlib vérifiée en ~6 min sur 16 cœurs (cache parallèle au niveau déclaration) ; GRH en 1,4 Go ; mais cache = partie la plus faible de la base de confiance.

**Stratégie pour surpasser.** Vérification *parallèle et incrémentale* : les déclarations sont vérifiables indépendamment (comme AnTT) mais sans cache non vérifié — chaque résultat est un certificat re-vérifiable à la demande. Cible : Mathlib-scale en < 10 min sur 8 cœurs grand public, avec vérification complète reproductible en < 1 h sur un laptop.

**Défis techniques.** (1) Supprimer la quadraticité de `verif` (axe 1) — prérequis absolu ; (2) parallélisme sans cache de confiance (re-vérification aléatoire d'échantillons).

**Avantages concurrentiels.** Déjà 2–4× plus économe en mémoire que Lean ; zéro-dépendance = pas de cache à faire confiance.

**Plan concret.**
1. Noyau de vérification parallèle par déclaration (fork de processus, certificats autonomes) — réutiliser l'architecture des shards de compilation (6 min 24 s).
2. Vérification probabiliste : re-typer 1 % des déclarations au hasard à chaque build (détection de corruption sans cache).
3. Banc de référence public : 10 000 théorèmes (arithmétique, algèbre, analyse de base) chronométrés Rose vs AnTT vs Lean, avec re-vérification indépendante.
4. Objectif chiffré : 400 Ko de preuves < 10 s, 1 Mo < 60 s, 10 Mo < 20 min sur 8 cœurs — publié et tenu par CI.

---

## Résumé des avantages concurrentiels de Rose

| Atout unique | Face à Rattle/AnTT |
|---|---|
| Arithmétique exacte + calcul formel **dans le langage** | AnTT raisonne sur des termes ; Rose calcule *et* prouve 10^500 chiffres |
| Vérificateur zéro-dépendance **écrit en Rose** | Base de confiance minimale vs 4 composants (noyau rapide, élaborateur 410 k lignes, cache) |
| Auto-hébergement C0 → ELF/PE **déjà partiellement prouvé** | Anthropic : exécutable final non vérifié, bootstrap 4–6 h/32 GiB |
| Émetteurs **multi-cibles** (ELF/PE/WASM/JS/C/C++/ARM Thumb) | Anthropic : x86-64 Linux seul, sans glibc |
| Modèle de processeur **prouvé** (RV32 via Thorn) | Anthropic : modèle x86 testé non prouvé, A1–A49 |
| Syntaxe française + Velopack + APK + VS Code | Adoption et portabilité réelles, pas un monorepo Bazel |
| Déjà 2–4× plus économe en mémoire que Lean (mesuré) | Performance de vérification au-delà de la mémoire |

**Feuille de route suggérée (ordre de dépendance).** Axes 1 → 3 → 10 (noyau rapide et scalable) d'abord ; puis 2 (calcul formel certifié) et 5 (contrats) ; puis 4 → 6 (modèle processeur + backend vérifié multi-cibles) ; puis 7 → 8 → 9 (portabilité, auto-hébergement complet, écosystème). Chaque jalon se termine par une preuve de sortie réelle (commande exécutée, certificat vérifié, benchmark publié), jamais par une intention.

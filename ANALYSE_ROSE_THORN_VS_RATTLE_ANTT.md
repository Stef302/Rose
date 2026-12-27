# Analyse comparative : Rose/Thorn vs Rattle/AnTT
## Plan d'action pour dépasser Rattle/AnTT en tout point

**Date** : 21 décembre 2026  
**Auteur** : Analyse technique approfondie  
**Contexte** : Rose/Thorn est un vérificateur de preuves mathématiques écrit en Rose, avec arithmétique exacte, calcul formel multi-variables, et syntaxe française. Rattle/AnTT est un langage de programmation vérifié pour systèmes critiques (Anthropic), avec chaîne de vérification complète (source → MIR → preuves → x86-64), modèle formel du processeur, et contrats explicites.

---

## 1. Arithmétique exacte

**Rose/Thorn** : Rose possède une arithmétique exacte native avec BigInt sans GMP, ratios exacts réduits automatiquement, et calcul formel multi-variables (`>>~ 3x + 2y - x` → `2x + 2y`). Thorn utilise ces capacités pour vérifier des preuves mathématiques avec une précision infinie.

**Rattle/AnTT** : Rattle/AnTT utilise l'arithmétique standard de Rust (BigInt via stdlib), sans calcul formel intégré ni réduction automatique des ratios.

**Stratégie** : Développer un module d'arithmétique certifiée dans Thorn qui non seulement calcule exactement, mais **vérifie formellement** les propriétés algébriques (associativité, commutativité, distributivité) sur les BigInt. Intégrer un normaliseur de polynômes qui prouve les égalités entre expressions arithmétiques complexes.

**Défis** : Le noyau actuel de Thorn n'a pas d'ι-réduction pour `mult`, donc les équations de multiplication sont des axiomes. Il faut étendre le registre des inductifs pour gérer la multiplication et la division avec vérification de terminaison.

**Avantages concurrentiels** : Arithmétique exacte + vérification formelle = preuves mathématiques plus solides que Rattle/AnTT, qui ne peut que calculer sans certifier les propriétés algébriques.

---

## 2. Calcul formel

**Rose/Thorn** : Rose excelle en calcul formel multi-variables avec simplification automatique (`>>~ y 3y - 7y` → `-4y`). Thorn peut utiliser ces capacités pour vérifier des identité mathématiques complexes.

**Rattle/AnTT** : Pas de calcul formel intégré, seulement de l'arithmétique standard.

**Stratégie** : Créer un module `calcul_formel.rose` dans Thorn qui :
1. Étend le normaliseur de polynômes pour gérer plusieurs variables
2. Ajoute la factorisation et le développement
3. Implémente la dérivation formelle avec vérification
4. Intègre un système de réécriture certifiée (chaque réécriture est vérifiée par le noyau)

**Défis** : Le noyau actuel a une garde de 10 000 pas de réduction ; les expressions complexes peuvent dépasser cette limite. Il faut optimiser la stratégie de réduction et ajouter un cache incrémental.

**Avantages concurrentiels** : Calcul formel certifié = Thorn peut vérifier des identité mathématiques que Rattle/AnTT ne peut même pas exprimer, tout en prouvant leur validité.

---

## 3. Vérification

**Rose/Thorn** : Thorn utilise une chaîne de vérification simple : `verifier(terme, ctx)` + `convertible(type, but)`. Le noyau fait β+α-équivalence avec ι pour 3 inductifs (Nat, Bool, List). Pas de cache incrémental, vérification linéaire.

**Rattle/AnTT** : Chaîne de vérification complète : source → MIR → preuves → x86-64, avec modèle formel du processeur et théorème de raffinement (MIR → x86-64).

**Stratégie** : Développer une chaîne de vérification en plusieurs étapes dans Thorn :
1. **Niveau 1** : Vérification syntaxique (lexeur + parseur)
2. **Niveau 2** : Vérification de type (noyau actuel)
3. **Niveau 3** : Vérification sémantique (propriétés algébriques)
4. **Niveau 4** : Vérification de compilation (RIR → code machine)
5. **Niveau 5** : Vérification d'exécution (interpréteur RIR)

Chaque niveau produit un artefact vérifiable et réutilisable (cache).

**Défis** : Le noyau actuel reconstruit tout à chaque lancement (pas de cache). Il faut sérialiser les termes vérifiés et implémenter un système de cache incrémental.

**Avantages concurrentiels** : Chaîne de vérification multi-niveaux + cache = Thorn peut vérifier des preuves complexes plus rapidement que Rattle/AnTT, avec traçabilité complète.

---

## 4. Modèle formel du processeur

**Rose/Thorn** : Pas de modèle formel du processeur. Le backend universel (`backend_universel.rose`) émet du code machine pour aarch64, x86_64, wasm, mais sans vérification formelle de la correction.

**Rattle/AnTT** : Modèle formel complet du processeur x86-64 et du noyau Linux, avec théorème de raffinement prouvant que le code compilé préserve la sémantique.

**Stratégie** : Développer un modèle formel du processeur dans Thorn :
1. **Spécification formelle** : Écrire en Rose une spécification du jeu d'instructions x86-64 (registre, mémoire, sémantique)
2. **Vérification de l'émetteur** : Prouver que `emetteur_x64.rose` préserve la sémantique (chaque instruction émise est correcte)
3. **Test sur processeur réel** : Comparer les résultats d'exécution sur du matériel réel vs le modèle

**Défis** : Le modèle formel du processeur x86-64 est complexe (des milliers d'instructions). Il faut commencer par un sous-ensemble minimal (arithmétique, sauts, mémoire) puis étendre progressivement.

**Avantages concurrentiels** : Modèle formel + vérification de l'émetteur = Thorn peut certifier que le code généré est correct, pas seulement qu'il a la bonne structure.

---

## 5. Contrats explicites

**Rose/Thorn** : Pas de contrats `requires`/`ensures` explicites. Les préconditions et postconditions sont implicites dans les types.

**Rattle/AnTT** : Contrats explicites `requires`/`ensures` en propositions AnTT, vérifiés formellement.

**Stratégie** : Ajouter un système de contrats dans Thorn :
1. **Syntaxe** : Étendre le lexeur/parseur pour reconnaître `exige` (requires) et `assure` (ensures)
2. **Sémantique** : Traduire les contrats en termes du noyau (preconditions = Π, postconditions = Π)
3. **Vérification** : Le noyau vérifie que les contrats sont satisfaits (preconditions avant appel, postconditions après)
4. **Bibliothèque** : Créer une bibliothèque de contrats courants (non-négatif, borné, monotone)

**Défis** : Le noyau actuel n'a pas de mécanisme pour vérifier les contrats à l'exécution. Il faut étendre le vérificateur pour gérer les preconditions/postconditions.

**Avantages concurrentiels** : Contrats explicites + vérification formelle = Thorn peut certifier que les programmes respectent leurs spécifications, pas seulement que le code est bien typé.

---

## 6. Backend vérifié

**Rose/Thorn** : Le backend universel émet du code machine pour plusieurs architectures, mais sans vérification formelle de la correction. Les émetteurs sont écrits en Rose mais pas vérifiés.

**Rattle/AnTT** : Backend vérifié : chaque étape de compilation préserve la sémantique, avec théorème de raffinement MIR → x86-64.

**Stratégie** : Développer un backend vérifié dans Thorn :
1. **Spécification de l'IR** : Définir formellement la sémantique du RIR (Rose Intermediate Representation)
2. **Vérification des émetteurs** : Prouver que chaque émetteur (`emetteur_elf.rose`, `emetteur_pe_x64.rose`, `emetteur_wasm.rose`) préserve la sémantique
3. **Test sur cibles réelles** : Comparer l'exécution sur différentes architectures (aarch64, x86_64, wasm)
4. **Cache de vérification** : Mémoriser les preuves de correction pour éviter de revérifier à chaque compilation

**Défis** : Les émetteurs actuels sont complexes (des milliers de lignes). Il faut d'abord vérifier les sous-ensembles critiques (arithmétique, sauts, mémoire) puis étendre.

**Avantages concurrentiels** : Backend vérifié + multi-architecture = Thorn peut certifier que le code généré est correct sur toutes les plateformes, pas seulement sur une.

---

## 7. Portabilité

**Rose/Thorn** : Support partiel : Linux arm64 (auto-hébergé), WASM (interprété, ~40× plus lent), Windows (reconstruction bloquée sur RIR complet), Android (APK validé).

**Rattle/AnTT** : Non spécifié pour Windows/WASM, probablement limité à x86-64 Linux.

**Stratégie** : Améliorer la portabilité de Thorn :
1. **Windows** : Débloquer la reconstruction du RIR complet (problème de mémoire identifié dans `WINDOWS_0198.md`)
2. **WASM** : Optimiser l'émetteur WASM pour réduire le facteur 40× (cache, compilation à chaud)
3. **macOS** : Ajouter un émetteur Mach-O
4. **ARM32** : Ajouter un émetteur pour ARM 32 bits (Raspberry Pi, microcontrôleurs)
5. **RISC-V** : Ajouter un émetteur RISC-V (architecture émergente)

**Défis** : Le RIR complet du moteur ne tient pas en mémoire sur Windows (mesuré : 4 essais échoués). Il faut optimiser la sérialisation du RIR ou fragmenter la compilation.

**Avantages concurrentiels** : Portabilité multi-plateforme + vérification = Thorn peut certifier que le code est correct sur toutes les plateformes, pas seulement sur x86-64 Linux.

---

## 8. Auto-hébergement

**Rose/Thorn** : Auto-hébergement partiel : le moteur ELF/PE est produit par Rose/C0, mais le bootstrap initial a nécessité un oracle. Le compilateur complet n'est pas entièrement self-hosté.

**Rattle/AnTT** : Non self-hosté (compilé par Rust).

**Stratégie** : Compléter l'auto-hébergement de Thorn :
1. **Bootstrap autonome** : Éliminer l'oracle en produisant une chaîne C0 → C1 → C2 complète
2. **Vérification du bootstrap** : Prouver que C1 == C2 (point fixe)
3. **Compilation du compilateur** : Utiliser C0 pour compiler le compilateur complet (incluant le vérificateur)
4. **Test de non-régression** : Vérifier que le compilateur auto-hébergé produit le même code que le compilateur de référence

**Défis** : Le blocage actuel est dans `emetteur_elf.rose` : l'accumulateur de liste perd son premier élément après un gros travail (RIR ≥ ~180 Ko). Il faut corriger ce bug dans `rose/src/interp.rs`.

**Avantages concurrentiels** : Auto-hébergement complet = Thorn peut se compiler lui-même, ce qui prouve la complétude du système et facilite la maintenance.

---

## 9. Écosystème

**Rose/Thorn** : Pas d'écosystème : zéro dépendance, mais aussi zéro bibliothèque externe. Seulement 10 lemmes (`bibliotheque.rose`) + 34 lemmes d'algèbre (`algebre.rose`).

**Rattle/AnTT** : Écosystème limité (research preview, non maintenu).

**Stratégie** : Créer un écosystème de bibliothèques pour Thorn :
1. **Bibliothèque standard** : Étendre `bibliotheque.rose` avec 100+ lemmes (arithmétique, algèbre, analyse, topologie)
2. **Gestionnaire de paquets** : Développer un système simple pour importer des bibliothèques (sans dépendances externes)
3. **Documentation** : Créer une documentation exhaustive avec exemples
4. **Communauté** : Ouvrir le projet à la communauté (GitHub, forum, tutoriels)
5. **Bibliothèques tierces** : Encourager la création de bibliothèques communautaires (jeux, graphics, IA)

**Défis** : Rose n'a pas de modules (concaténation de fichiers). Il faut développer un système d'import/export simple ou attendre l'ajout de modules dans Rose.

**Avantages concurrentiels** : Écosystème + zéro dépendance = Thorn peut être utilisé hors ligne, sans gestionnaire de paquets complexe, tout en ayant accès à des bibliothèques vérifiées.

---

## 10. Performance

**Rose/Thorn** : Vérification linéaire (pas de cache incrémental). Mesures : 0,31 s / 22 Mo sur `identite`, 30 s / 5,5 Go sur `tests_algebre` (34 lemmes). Comparaison Lean : 3,53× plus lent sur `associativite`.

**Rattle/AnTT** : Performances non spécifiées, probablement optimisées pour la vérification de systèmes.

**Stratégie** : Optimiser les performances de Thorn :
1. **Cache incrémental** : Mémoriser les termes vérifiés (sérialisation + désérialisation)
2. **Partage de structure** : Réutiliser les sous-termes communs (au lieu de reconstruire)
3. **Compilation à chaud** : Compiler les fonctions critiques en code machine (JIT)
4. **Parallélisation** : Vérifier plusieurs théorèmes en parallèle (20 cœurs disponibles)
5. **Optimisation mémoire** : Réduire l'empreinte mémoire (actuellement 5,5 Go pour 34 lemmes)

**Défis** : Le noyau actuel reconstruit tout à chaque lancement. Il faut implémenter un système de cache et de partage de structure sans casser la vérification.

**Avantages concurrentiels** : Performance optimisée + vérification = Thorn peut vérifier des preuves complexes plus rapidement que Rattle/AnTT, avec une empreinte mémoire réduite.

---

## Plan d'action concret

### Phase 1 : Fondations (3-6 mois)

1. **Arithmétique certifiée** (axe 1)
   - Étendre le registre des inductifs pour `mult` et `div`
   - Développer un normaliseur de polynômes
   - Vérifier les propriétés algébriques sur BigInt

2. **Calcul formel** (axe 2)
   - Créer `calcul_formel.rose` avec factorisation/développement
   - Implémenter la dérivation formelle
   - Ajouter un système de réécriture certifiée

3. **Contrats explicites** (axe 5)
   - Étendre le lexeur/parseur pour `exige`/`assure`
   - Traduire les contrats en termes du noyau
   - Vérifier les preconditions/postconditions

### Phase 2 : Vérification avancée (6-12 mois)

4. **Chaîne de vérification multi-niveaux** (axe 3)
   - Implémenter les 5 niveaux de vérification
   - Développer le cache incrémental
   - Sérialiser les termes vérifiés

5. **Modèle formel du processeur** (axe 4)
   - Spécifier le sous-ensemble minimal x86-64
   - Vérifier `emetteur_x64.rose`
   - Tester sur processeur réel

6. **Backend vérifié** (axe 6)
   - Spécifier la sémantique du RIR
   - Vérifier les émetteurs (ELF, PE, WASM)
   - Cache de vérification

### Phase 3 : Portabilité et écosystème (12-18 mois)

7. **Portabilité** (axe 7)
   - Débloquer Windows (corriger le bug mémoire)
   - Optimiser WASM (compilation à chaud)
   - Ajouter macOS, ARM32, RISC-V

8. **Auto-hébergement** (axe 8)
   - Corriger le bug dans `emetteur_elf.rose`
   - Compléter la chaîne C0 → C1 → C2
   - Vérifier le point fixe

9. **Écosystème** (axe 9)
   - Étendre la bibliothèque standard (100+ lemmes)
   - Développer un gestionnaire de paquets simple
   - Créer une documentation exhaustive
   - Ouvrir le projet à la communauté

### Phase 4 : Performance (18-24 mois)

10. **Optimisation** (axe 10)
    - Cache incrémental
    - Partage de structure
    - Compilation à chaud (JIT)
    - Parallélisation
    - Réduction de l'empreinte mémoire

---

## Résumé des avantages concurrentiels

### Ce que Rose/Thorn a que Rattle/AnTT n'a pas

1. **Arithmétique exacte native** : BigInt sans GMP, ratios exacts, calcul formel multi-variables
2. **Syntaxe française** : `théorème`, `preuve`, `soit`, `montrer` — accessible aux mathématiciens francophones
3. **Zéro dépendance** : Tout tient dans le dépôt, pas de gestionnaire de paquets complexe
4. **Auto-hébergement partiel** : Le moteur est produit par Rose/C0 (preuve de complétude)
5. **Calcul formel certifié** : Simplification automatique + vérification formelle des identité mathématiques
6. **Transparence** : Chaque résultat porte le terme construit et la règle employée

### Ce que Rattle/AnTT a que Rose/Thorn n'a pas (encore)

1. **Chaîne de vérification complète** : source → MIR → preuves → x86-64
2. **Modèle formel du processeur** : x86-64 et Linux
3. **Théorème de raffinement** : MIR → x86-64
4. **Contrats explicites** : `requires`/`ensures` en propositions AnTT
5. **Backend vérifié** : Chaque étape préserve la sémantique
6. **Popularité** : 7 564 étoiles GitHub, soutien d'Anthropic

### Stratégie de domination

**Court terme (6 mois)** : Renforcer les forces uniques de Rose/Thorn (arithmétique exacte, calcul formel, syntaxe française) et combler les lacunes critiques (contrats explicites, chaîne de vérification).

**Moyen terme (12 mois)** : Développer le modèle formel du processeur et le backend vérifié, en s'inspirant de Rattle/AnTT mais en allant plus loin (multi-architecture, vérification formelle complète).

**Long terme (24 mois)** : Compléter l'auto-hébergement, créer un écosystème de bibliothèques, et optimiser les performances pour dépasser Rattle/AnTT sur tous les axes.

**Vision** : Rose/Thorn devient le **standard open-source pour la vérification formelle**, avec une arithmétique exacte incomparable, une syntaxe accessible, et une chaîne de vérification complète qui rivalise avec Rattle/AnTT tout en étant plus portable et plus performant.

---

## Conclusion

Rose/Thorn a les **fondations solides** pour dépasser Rattle/AnTT : arithmétique exacte native, calcul formel multi-variables, syntaxe française, zéro dépendance, et auto-hébergement partiel. Les lacunes sont **combler** : chaîne de vérification complète, modèle formel du processeur, contrats explicites, backend vérifié.

Le plan d'action ci-dessus propose **10 axes d'amélioration** avec des étapes concrètes et réalistes. En suivant cette roadmap, Rose/Thorn peut non seulement rattraper Rattle/AnTT, mais **le dépasser** sur tous les axes grâce à ses forces uniques (arithmétique exacte, calcul formel, transparence) et à sa vision open-source communautaire.

**Prochaine étape** : Prioriser les axes 1 (arithmétique certifiée), 3 (chaîne de vérification), et 5 (contrats explicites) pour les 6 prochains mois, car ce sont les fondations nécessaires aux axes suivants.
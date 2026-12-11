# Feuille de route Rose - état au 11/12/2026

Chiffres mesurés uniquement. Chaque ligne dit ce qui est prouvé et ce qui reste.

## 1. Vitesse de compilation (fait)

- [x] Front-end parallèle par shards (4 morceaux) : build complet **38 min 41 s → 6 min 24 s** (×6)
- [x] Émission ELF/PE : lecture des textes par blocs - **émission du moteur 8,58 s** (était ~90 min)
- [x] Chaîne Windows complète : ~2 h → **~10 min** (30 s quand tout est en cache)
- [x] Tri fusion des fonctions (fini le tri quadratique)
- [x] Cache de build et de RIR (rebuild identique instantané)
- [ ] **Brancher les shards sur l'étape ELF de `build-sans-cargo.sh`** (elle est encore monolithique : c'est pour ça que ce build-ci repasse par ~28 min)
- [ ] K=8 : gain marginal attendu (le coût fixe par shard, ~99 s, domine)

## 2. Mémoire de compilation (fait)

- [x] Émission ELF : 3,19 Go → **1,36 Go** (-57 %)
- [x] Émission PE : 2,73 Go → **1,06 Go**
- [x] Shard : 1,24 Go (mono) → **332 Mo**
- [x] Plus de compilation en un seul processus : front-end puis émission en deux phases (sinon > 12 Go, tué par manque de mémoire)
- [x] `pack_ret` ne recopie plus toute la mémoire à chaque retour

## 3. Mémoire d'exécution (le grand chantier)

- [x] Mesuré : 99 % de la mémoire consommée par un programme vient de l'allocateur qui ne libère jamais
- [x] Prototypes bornés prouvés : cadre d'appel 445 Kio → 0,024 Kio ; calcul des expressions 0,144 → 0,000 Kio/nœud ; arithmétique 10,88 → 0,60 Kio/op
- [x] Modèle chiffré : 512 Kio / 1 Mo de données atteignables avec valeurs immédiates + pile de cadres + canal fixe
- [ ] **Intégrer ces mécanismes dans le moteur** (aucun correctif local ne suffit : le meilleur gagne ~1 %)
- [ ] Gestion automatique de la mémoire (GC) dans le runtime - nécessaire pour les textes
- [ ] Cible calculatrice (220 Kio de tas) : sous le plancher estimé sans cette refonte

## 4. Vitesse d'exécution face à Rust

- [x] Appels de fonction : ×37 → **×6** de ralentissement (cadre détaché, ×32 sur 16 000 appels)
- [x] Accès aux chaînes : **×2,8**
- [x] Écriture dans les tables : **×2,1** isolé, ×1,35 de bout en bout
- [x] Détachement du cadre : mémoire ×20 à ×88 moins sur les appels
- [ ] Récupérer la régression des listes (+24 %) et du calcul exact (+16 %)
- [ ] Lecture des tables (`tab_get`, `tab_has`)
- [ ] Arithmétique des grands nombres
- [ ] Ratios restants : récursion ×10, chaînes ×43, calcul exact ×131, tables = pire domaine
- [ ] Changer la représentation des valeurs (chaînes → entiers immédiats) : le seul levier qui règle à la fois vitesse, mémoire et calculatrice

## 5. Exe Windows / Setup

- [x] Moteur `rose.exe` fonctionne sur Windows réel : `version`/`aide` affichent la bonne version (0.1.98) et sortent en 0 ; un programme s'exécute
- [x] Version du manifeste du Setup : 0.1.5 → **0.1.98**
- [x] URL mortes de l'installateur réparées (rose.exe/rose-tray.exe étaient en 404)
- [x] Arguments de ligne de commande réels (`argument()` ne lisait jamais la ligne de commande)
- [x] Pile 64 Mio (fin du crash immédiat)
- [x] Bibliothèque d'exécution PE : 20 défauts corrigés, chacun prouvé sous wine (affichage, listes, index, tables, booléens, concaténation, sous-chaîne, entier, caractère…)
- [x] Fenêtre du Setup : enregistrement de la classe réparé (alignement des données)
- [ ] **Valider le Setup corrigé** : 4 derniers bugs d'interface corrigés (arguments 64 bits, pointeurs décalés, HWND perdu, fond manquant) - reconstruction en cours, capture du runner à vérifier
- [ ] `rose.exe info` reste muet sous Windows

## 6. Calculatrice NumWorks (.nwa)

- [x] Plateforme vérifiée : ARM Thumb, ~220 Kio utilisables, API EADK
- [x] Mini Rose validé sur la calculatrice (mais écrit en C - rejeté par le demandeur)
- [x] **Backend ARM32/Thumb écrit en Rose** : octets identiques à llvm-mc, code exécuté sous qemu-arm et juste
- [x] **.nwa généré entièrement en Rose**, validé par l'outil officiel NumWorks (« Rose ARM »)
- [ ] Abaissement complet du RIR vers ARM, allocation de registres, runtime
- [ ] Runtime minimal (entiers) : quelques semaines selon l'analyse
- [ ] Rose complet (gros nombres + mémoire automatique + calcul formel) dans 220 Kio : dépend du chantier 3

## Résumé en une phrase

Compilation : réglée (6 min, 1,4 Go). Exécution et mémoire d'exécution : le même chantier de représentation des valeurs est le seul levier, et il débloque aussi la calculatrice.

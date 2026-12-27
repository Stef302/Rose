# TABLEAU COMPARATIF — ROSE/THORN vs RATTLE/AnTT

## 📊 COMPARAISON GÉNÉRALE

| Critère | **Rose/Thorn** | **Rattle/AnTT** |
|---------|----------------|-----------------|
| **Auteur** | Stef302 (communauté) | Anthropic (Sujay Jayakar, Ben Driscoll, Rohan Yadav) |
| **Date de publication** | 2024-2026 (en développement) | 17 décembre 2026 (research preview) |
| **Langage d'implémentation** | Rose (auto-hébergé) | Rust |
| **Licence** | MIT | Apache-2.0 |
| **Statut** | En développement actif | Research preview, non maintenu |
| **GitHub** | `Stef302/Rose` | `anthropics/rattle` |
| **Étoiles GitHub** | (à mesurer) | 7 564 |
| **Forks GitHub** | (à mesurer) | 351 |

## 🎯 OBJECTIF

| Critère | **Rose/Thorn** | **Rattle/AnTT** |
|---------|----------------|-----------------|
| **Objectif principal** | Vérificateur de preuves mathématiques | Vérification de systèmes (x86-64 Linux) |
| **Cible** | Preuves mathématiques, algèbre, arithmétique | Systèmes vérifiés, logiciels critiques |
| **Public** | Communauté Rose, mathématiques | Anthropic, recherche en vérification formelle |
| **Vision** | Langage compilé en français qui se compile lui-même | Vérification formelle pour LLM qui écrivent du code |

## 🔤 LANGAGE

| Critère | **Rose/Thorn** | **Rattle/AnTT** |
|---------|----------------|-----------------|
| **Syntaxe** | Français (`théorème`, `preuve`, `soit`, `montrer`) | Rust-like (anglais) |
| **Typage** | Typé dynamiquement, types dépendants (Π-types) | Typé statiquement, types dépendants |
| **Contrats** | Pas de contrats explicites | Contrats `requires`/`ensures` en propositions AnTT |
| **Arithmétique** | **Exacte** (BigInt natif, sans GMP) | Standard (BigInt via Rust) |
| **Calcul formel** | **Multi-variables** (`>>~ 3x + 2y - x` → `2x + 2y`) | Pas de calcul formel intégré |
| **Rationalité** | Ratios exacts réduits automatiquement | Standard |
| **Nombres complexes** | Supportés | Supportés (via Rust) |
| **Irrationnels** | Supportés (`pi`, `phi`, `e`) | Supportés (via Rust) |

## 🔍 VÉRIFICATION

| Critère | **Rose/Thorn** | **Rattle/AnTT** |
|---------|----------------|-----------------|
| **Approche** | Vérification de preuves par synthèse de type et conversion | Chaîne de vérification complète (source → MIR → preuves → x86) |
| **Assistant de preuve** | Thorn (écrit en Rose) | AnTT (écrit en Rust) |
| **Sémantique formelle** | βι + α-équivalence stricte | Sémantique formelle du MIR en AnTT |
| **Tactiques** | Réflexivité, symétrie, introduction, application, induction | Tactiques AnTT (non spécifiées) |
| **Preuves** | Manuscrites en Rose (`bibliotheque.rose`, `algebre.rose`) | Manuscrites en AnTT (`proofs/`) ou faits `prove!` |
| **Vérification** | Linéaire (pas de cache incrémental) | Linéaire (pas de cache incrémental) |
| **Garde-fou** | 10 000 pas de réduction maximum | Non spécifié |
| **Front end** | Fiable (pas de sémantique définie) | Fiable (pas de sémantique définie) |
| **Backend** | Émetteurs ELF/PE/WASM/JS/C/C++ | Backend vérifié → x86-64 Linux |
| **Théorème de raffinement** | Non | Oui (MIR → x86-64) |

## 🏗️ ARCHITECTURE

| Critère | **Rose/Thorn** | **Rattle/AnTT** |
|---------|----------------|-----------------|
| **Chaîne de compilation** | Tokens → AST → RIR → IR machine → émetteurs | Source → MIR → preuves → x86-64 |
| **Représentation intermédiaire** | RIR (Rose Intermediate Representation) | MIR (Mid-level Intermediate Representation) |
| **Émetteurs** | ELF, PE, WASM, JS, C, C++ | x86-64 Linux (backend vérifié) |
| **Modèle formel du processeur** | Non | Oui (x86-64) |
| **Modèle formel du noyau** | Non | Oui (Linux) |
| **Auto-hébergement** | Partiel (moteur ELF/PE produit par Rose/C0) | Non (compilé par Rust) |

## 🌍 PORTABILITÉ

| Critère | **Rose/Thorn** | **Rattle/AnTT** |
|---------|----------------|-----------------|
| **ARM64** | ✅ Natif (ELF64 aarch64) | ❓ Non spécifié |
| **x86-64** | ✅ Natif (PE32+ x86-64) | ✅ Natif (backend vérifié) |
| **WASM** | ✅ Supporté (interprété, ~40× plus lent) | ❓ Non spécifié |
| **Windows** | ⚠️ Partiellement supporté (reconstruction bloquée sur RIR complet) | ❓ Non spécifié |
| **Linux** | ✅ Supporté | ✅ Supporté (backend vérifié) |
| **macOS** | ❓ Non spécifié | ❓ Non spécifié |
| **Parité WASM/natif** | ✅ Validée (19 programmes testés) | ❓ Non spécifié |

## 📚 BIBLIOTHÈQUES

| Critère | **Rose/Thorn** | **Rattle/AnTT** |
|---------|----------------|-----------------|
| **Bibliothèque de lemmes** | 10 lemmes (`bibliotheque.rose`) + 34 lemmes d'algèbre (`algebre.rose`) | Non spécifié |
| **Tests** | 53 programmes de conformité (`porte_unique.py`) | Non spécifié |
| **Bancs** | `bench/suite/factorielles.rose`, `bench/suite/run_bench_intercale.sh` | Non spécifié |
| **Documentation** | `references/syntaxe.md`, `references/cli.md` | README, guide, FAQ |

## ⚡ PERFORMANCES

| Critère | **Rose/Thorn** | **Rattle/AnTT** |
|---------|----------------|-----------------|
| **Vérification** | 0,31 s / 22 Mo sur `identite` | Non spécifié |
| **Comparaison Lean** | 3,53× plus lent sur `associativite` (cache, bibliothèque) | Non spécifié |
| **Mémoire** | 22 Mo (Thorn) vs 457 Mo (Lean) | Non spécifié |
| **Dépendances** | **Zéro dépendance** | Rust (stdlib) |

## ✅ AVANTAGES

### Rose/Thorn

1. **Arithmétique exacte** : BigInt natif sans GMP, ratios exacts réduits automatiquement
2. **Calcul formel multi-variables** : `>>~ 3x + 2y - x` → `2x + 2y`
3. **Syntaxe française** : `théorème`, `preuve`, `soit`, `montrer`, `par`, `cas`, `fin`
4. **Zéro dépendance** : pas de bibliothèque externe
5. **Transparence** : chaque résultat porte le terme construit et la règle employée
6. **Auto-hébergement partiel** : moteur ELF/PE produit par Rose/C0
7. **Portabilité WASM** : supporté (interprété)
8. **Parité WASM/natif** : validée sur 19 programmes

### Rattle/AnTT

1. **Chaîne de vérification complète** : source → MIR → preuves → x86-64
2. **Modèle formel du processeur** : x86-64
3. **Modèle formel du noyau** : Linux
4. **Théorème de raffinement** : MIR → x86-64
5. **Contrats explicites** : `requires`/`ensures` en propositions AnTT
6. **Backend vérifié** : chaque étape préserve la sémantique
7. **Étoiles GitHub** : 7 564 (popularité)
8. **Soutien d'Anthropic** : recherche en vérification formelle pour LLM

## ❌ LIMITES

### Rose/Thorn

1. **Vérification linéaire** : pas de cache incrémental (contrairement à Lean)
2. **Windows partiellement supporté** : reconstruction bloquée sur RIR complet
3. **WASM interprété** : ~40× plus lent que natif
4. **Pas de modèle formel du processeur** : pas de vérification jusqu'au matériel
5. **Pas de contrats explicites** : pas de `requires`/`ensures`
6. **Auto-hébergement partiel** : bootstrap de C0 a nécessité un oracle
7. **Pas d'écosystème** : zéro dépendance, mais aussi zéro bibliothèque externe

### Rattle/AnTT

1. **Research preview, non maintenu** : pas de soutien à long terme
2. **Front end fiable** : pas de sémantique définie pour le langage de surface
3. **Preuves s'arrêtent au modèle formel** : correspondance avec les puces réelles testée, pas prouvée
4. **Pas d'arithmétique exacte** : BigInt via Rust (standard)
5. **Pas de calcul formel intégré** : pas de `>>~`
6. **Syntaxe anglaise** : pas de syntaxe française
7. **Dépendances** : Rust (stdlib)
8. **Pas de portabilité WASM** : non spécifié

## 🎯 CAS D'USAGE

### Rose/Thorn

1. **Preuves mathématiques** : algèbre, arithmétique, analyse
2. **Éducation** : syntaxe française accessible
3. **Recherche en vérification formelle** : types dépendants, λ-calcul
4. **Langages compilés en français** : projet Rose
5. **Arithmétique exacte** : factorielles, primorielles, multifactorielles

### Rattle/AnTT

1. **Systèmes vérifiés** : logiciels critiques, sécurité
2. **Vérification de compilateurs** : MIR → x86-64
3. **Recherche en vérification formelle** : modèles formels de processeurs et noyaux
4. **LLM qui écrivent du code** : vérification formelle pour code généré par IA
5. **Logiciels critiques** : noyaux, pilotes, bibliothèques de sécurité

## 📈 ÉVOLUTION

### Rose/Thorn

- **En développement actif** : nouvelles fonctionnalités, corrections, tests
- **Auto-hébergement** : objectif de compiler Rose avec Rose
- **Portabilité** : amélioration du support Windows et WASM
- **Bibliothèques** : enrichissement de la bibliothèque de lemmes

### Rattle/AnTT

- **Research preview** : pas de développement actif
- **Non maintenu** : pas de soutien à long terme
- **Recherche** : publication de recherche, pas de produit

## ✅ CONCLUSION

**Rose/Thorn** est un vérificateur de preuves mathématiques écrit en Rose, avec arithmétique exacte, calcul formel multi-variables, et syntaxe française. Il vise la vérification de preuves mathématiques et l'éducation.

**Rattle/AnTT** est un langage de programmation vérifié pour systèmes critiques, avec chaîne de vérification complète (source → MIR → preuves → x86-64), modèle formel du processeur, et contrats explicites. Il vise la vérification de systèmes et la sécurité.

**Différences clés** :
- Rose/Thorn : **arithmétique exacte**, **calcul formel**, **syntaxe française**, **zéro dépendance**
- Rattle/AnTT : **chaîne de vérification complète**, **modèle formel du processeur**, **contrats explicites**, **backend vérifié**

**Rose/Thorn** est mieux adapté aux **preuves mathématiques** et à l'**éducation**.

**Rattle/AnTT** est mieux adapté aux **systèmes vérifiés** et à la **sécurité**.
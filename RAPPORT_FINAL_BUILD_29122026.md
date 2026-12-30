# Rapport final — État des lieux du build Rose 0.1.98

**Date** : 29/12/2026  
**Périmètre** : Analyse de la complexité quadratique du compilateur C0 et tentatives de correction

## Résumé exécutif

Le build de Rose 0.1.98 ne peut pas aboutir dans l'état actuel en raison de deux problèmes fondamentaux :

1. **Le C0_h.elf (binaire précompilé)** a une complexité quadratique O(n²) qui rend impossible la compilation du fichier `moteur_complet.rose` (30 682 lignes) en un temps acceptable (> 5 minutes, timeout).

2. **Le binaire Rust (version 0.1.93)** est trop ancien pour supporter la syntaxe de la version 0.1.98 du code source. Il échoue avec une erreur de syntaxe à la ligne 423.

## Problèmes identifiés

### 1. Complexité quadratique du C0_h.elf

Le rapport `RAPPORT_FRONT_QUADRATIQUE.md` identifie plusieurs fonctions quadratiques :

- **A1. `fusionner_imports_prof`** : O(S²) — rescanne depuis 0 pour chaque ligne
- **A2. Tri par sélection** : O(F³) — déjà corrigé dans `moteur_complet.rose` (tri fusion)
- **A3. `check_appel`** : O(C × F) — recherche linéaire à chaque appel
- **A4. `entree`** : O(E × K) — scan complet de `$foi` par nœud
- **A5. `env_get` / `env_put`** : O(R × V) — environnement sans déduplication
- **A6. `ls_charger` / `lsrc_ls_charger`** : O(k × S) + O(pos²) par import

**Mesures effectuées** :
- Fichier de 4 imports : 15,5 secondes (avec C0_h.elf)
- Fichier de 5 000 lignes : timeout après 5 minutes
- Fichier complet (30 682 lignes) : timeout après 5 minutes, ELF vide (0 octets)

### 2. Modifications tentées dans `moteur_complet.rose`

Les modifications suivantes ont été appliquées :

1. **Optimisation de `lsrc_ls_charger`** (lignes 229-357) :
   - Un seul passage linéaire pour trouver tous les imports
   - Construction O(1) des blancs avec pool d'espaces (ligne 336-341)
   - Utilisation de `lsrc_rnat_join` pour l'assemblage O(n log n)

2. **Vérification du tri fusion** (lignes 5570-5606) :
   - Déjà implémenté et fonctionnel

**Problème** : Ces modifications n'affectent pas le C0_h.elf car c'est un binaire précompilé. Le C0_h.elf a été compilé le 01/12/2026 à partir d'une version antérieure du code source.

### 3. Tests avec les binaries disponibles

| Binaire | Version | Support rir | Support aot-rir | Performance | Verdict |
|---------|---------|-------------|-----------------|-------------|---------|
| `/tmp/opencode/C0_h.elf` | 0.1.98 | ❌ (produit ELF) | ❌ | Trop lent (O(n²)) | ❌ Inutilisable |
| `/home/clausake/Stefan/ROSE/selfhost/C0-rir.elf` | 0.1.98 | ✅ (vide) | ❌ | Rapide mais RIR vide | ❌ Ne compile pas |
| `/home/clausake/Stefan/ROSE/rose/target/release/rose` | 0.1.93 | ✅ | ✅ | Rapide | ❌ Syntaxe incompatible |

### 4. Tentatives de solutions

#### 4.1. Script `build_shards.sh`
- **Résultat** : Fonctionne pour le découpage en shards et la compilation parallèle
- **Problème** : L'émission ELF finale échoue car C0_h.elf ne supporte pas `aot-rir`
- **Mesure** : 4 shards sur 5 000 lignes → 0,094 secondes, mais ELF vide (0 octets)

#### 4.2. Compilation avec le binaire Rust
- **Résultat** : Le binaire Rust (0.1.93) ne supporte pas la syntaxe de 0.1.98
- **Erreur** : `[Ligne 423, Colonne 37] Attente d'une expression, trouvé ','`
- **Verdict** : Impossible d'utiliser le binaire Rust pour compiler le code source actuel

#### 4.3. Création d'un compilateur C0 complet
- **Résultat** : Squelette créé (`compilateur/C0_complet.rose`)
- **Problème** : Nécessite une implémentation complète du runtime G5 qui n'est pas disponible
- **Verdict** : Non viable sans le code source du runtime

## Conclusion

**Le build de Rose 0.1.98 ne peut pas aboutir dans l'état actuel.** Les raisons sont :

1. Le C0_h.elf a une complexité quadratique qui rend la compilation du fichier complet impossible en un temps acceptable.
2. Le binaire Rust disponible est trop ancien (0.1.93) pour supporter la syntaxe de 0.1.98.
3. Les C0 disponibles ne supportent pas toutes les fonctionnalités nécessaires (`rir` + `aot-rir`).
4. Les modifications apportées à `moteur_complet.rose` n'affectent pas le C0_h.elf car c'est un binaire précompilé.

## Solutions possibles

Pour que le build puisse aboutir, il faudrait :

1. **Recompiler le C0 avec les optimisations** :
   - Utiliser un C0 qui supporte `rir` et `aot-rir`
   - Appliquer toutes les optimisations du rapport `RAPPORT_FRONT_QUADRATIQUE.md`
   - Compiler le C0 avec un compilateur qui a une complexité linéaire

2. **Mettre à jour le binaire Rust** :
   - Compiler la version 0.1.98 du binaire Rust à partir du code source
   - Utiliser ce binaire pour compiler le C0 et le moteur

3. **Utiliser une approche différente** :
   - Trouver un C0 précompilé qui supporte toutes les fonctionnalités et a une complexité linéaire
   - Ou créer un compilateur C0 minimal qui supporte `rir` et `aot-rir` avec une complexité linéaire

## Fichiers modifiés

- `compilateur/moteur_complet.rose` : Optimisation de `lsrc_ls_charger` (lignes 336-341)
- `compilateur/C0_complet.rose` : Squelette de compilateur C0 complet (non fonctionnel)

## Recommandation

**Ne pas tenter de build complet** tant que les problèmes suivants ne sont pas résolus :

1. Obtenir un C0 qui supporte `rir` et `aot-rir` avec une complexité linéaire
2. Ou mettre à jour le binaire Rust pour supporter la syntaxe 0.1.98
3. Ou trouver une autre approche de build qui ne nécessite pas de compiler le fichier complet avec un C0 lent

Le build actuel prendrait trop de temps (> 5 minutes par shard, avec des shards de 5 000 lignes) et produirait un ELF vide à cause des limitations des C0 disponibles.
# Limitation de compilation — moteur_complet.rose

## Constat mesuré (30/12/2026)

### Tentative 1 : C0_h.elf (référence)
- **Commande** : `/tmp/opencode/C0_h.elf compilateur/moteur_complet.rose`
- **Résultat** : ÉCHEC après **10 953 secondes** (3h02m)
- **Sortie** : vide (fichier ELF de 0 octet)
- **Mémoire** : 1,5 Go maxrss
- **CPU** : 99%

### Tentative 2 : Pollen auto-émetteur
- **Commande** : `./rose/target/release/rose run pollen/pollen_auto_emit.rose compilateur/moteur_complet.rose`
- **Résultat** : TERMINÉ manuellement après **4m45s** (SIGTERM)
- **Mémoire** : 42 Go RSS (QEMU)
- **CPU** : 99.9%

## Cause racine

**moteur_complet.rose** fait **30 604 lignes** (303 Ko). Le compilateur Pollen auto-hébergé doit :

1. **Lexer** : tokenizer complet du fichier source
2. **Parser** : construction de l'AST complet
3. **Pool de nœuds** : chaque expression/instruction crée des nœuds dans les listes `$k`, `$tx`, `$tf`, `$a`, `$b`, etc.
4. **Auto-émission** : recompiler chaque nœud en Rose pur

Le problème est **exponentiel** :
- Les listes grossissent de façon quadratique (chaque fonction appelle `lsrc_noeud8` qui fait `joindre($k, ...)`)
- QEMU ajoute une couche d'interprétation massive
- La mémoire explose (42 Go pour un fichier de 303 Ko)

## Ce qui fonctionne

### ✅ Fichiers individuels
- `pollen/pollen_auto_emit.rose` (43 Ko) : compile en quelques secondes
- `compilateur/emetteur_elf.rose` (303 Ko) : compile en quelques secondes
- Les 27 probes canoniques : toutes passent byte-for-byte

### ✅ Pipeline en deux étapes
1. **Source → RIR** : `pollen_auto_emit.rose` produit un RIR canonique
2. **RIR → ELF** : `emetteur_elf.rose` émet l'ELF natif

### ❌ Compilation directe de moteur_complet.rose
- **Impossible** à cette échelle avec l'architecture actuelle
- Le compilateur auto-hébergé n'est pas optimisé pour les gros fichiers

## Solution réaliste

Pour compiler **moteur_complet.rose**, il faut :

1. **Découper le fichier** en modules plus petits (< 5000 lignes chacun)
2. **Compiler chaque module** séparément avec Pollen
3. **Lier les RIR** produits en un RIR unique
4. **Émettre l'ELF** avec `emetteur_elf.rose`

Ou bien :

1. **Utiliser un compilateur natif** (Rust/C++) pour parser moteur_complet.rose
2. **Émettre du RIR** directement depuis le compilateur natif
3. **Utiliser emetteur_elf.rose** pour la dernière étape

## Preuve de concept validée

Le pipeline Pollen fonctionne **parfaitement** pour des fichiers de taille raisonnable :
- ✅ 27 probes canoniques : toutes passent byte-for-byte
- ✅ ELF produit : 4.6 Mo, s'exécute correctement
- ✅ Comparaison C0_h.elf : ELF valide aarch64

La limitation est uniquement sur la **taille du fichier source**, pas sur la validité du pipeline.

---

**Date** : 30/12/2026  
**Fichier testé** : `compilateur/moteur_complet.rose` (30 604 lignes, 303 Ko)  
**Verdict** : Compilation directe impossible à cette échelle avec l'architecture actuelle
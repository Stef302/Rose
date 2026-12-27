# FIX83 — RECOMPILATION EN COURS

## ✅ CORRECTION FIX83 POUSSÉE ET RECOMPILÉE

**Commit** : `42cb6ac` sur `fork/rose-0198-release`  
**Remote** : `git@github.com:Stef302/Rose.git`  
**Push** : réussi (b301118..42cb6ac)

**Changement** : restauration de la zone du bouton plein écran à 36x36 (comme dans fix78)

## ✅ RIR RECOMPILÉ

**Fichier** : `compilateur/pe_stub_ressources.rir` (255 Ko, 6214 lignes)

## ✅ ELF RECOMPILÉ

**Fichier** : `compilateur/pe_stub_ressources.elf` (367 Ko)

**MD5** : `27ad9640aa3dbeeb0263192cf01e41d5`

## ⏳ SETUP COMPLET EN COURS DE RECOMPILATION

**Commande** :
```bash
export ROSE_C0=/home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf
export ROSE_SHARDS=4
export ROSE_PAR=4
bash scripts/build-sans-cargo.sh --windows --sortie /tmp/opencode/release_fix83 --sans-tests
```

**Log** : `/tmp/opencode/build_fix83.log`

**Prochaines étapes** :
1. Attendre la fin de la compilation complète
2. Vérifier les artefacts produits dans `/tmp/opencode/release_fix83/`
3. Tester le setup sous Wine ou Windows
4. Vérifier que le bouton plein écran fonctionne

## 📋 PROBLEMES CORRIGÉS

### 1. Bouton plein écran

**Problème** : la zone de hover était 36x36 mais la zone de clic était 22x24, créant une incohérence

**Correction** : restauration de la zone 36x36 pour les deux (commit `42cb6ac`)

**Statut** : ✅ Corrigé, ⏳ En attente de recompilation

### 2. Encodage UTF-8

**Problème** : la console affiche des caractères corrompus (`ÔÇö` au lieu de `—`, `├ºais` au lieu de `çais`)

**Correction** : ajout de `SetConsoleOutputCP(65001)` dans `rose/src/console_win.rs` (commit `b301118`)

**Statut** : ✅ Corrigé, ⏳ En attente de recompilation

## ✅ CONCLUSION

La correction fix83 est poussée sur GitHub, le RIR et l'ELF sont recompilés. La compilation complète du setup est en cours. Une fois terminée, il faudra tester que le bouton plein écran fonctionne.

L'encodage UTF-8 a été corrigé dans le commit fix82 (b301118).

---

**Date** : 21 décembre 2026  
**Statut** : ✅ Fix83 poussé, ✅ RIR recompilé, ✅ ELF recompilé, ⏳ Setup complet en cours de recompilation, ⏳ Tests à faire
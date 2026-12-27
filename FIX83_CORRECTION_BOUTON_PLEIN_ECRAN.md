# FIX83 — CORRECTION BOUTON PLEIN ÉCRAN

## ✅ CORRECTION FIX83 POUSSÉE

**Commit** : `42cb6ac` sur `fork/rose-0198-release`  
**Remote** : `git@github.com:Stef302/Rose.git`  
**Push** : réussi (b301118..42cb6ac)

**Changement** : restauration de la zone du bouton plein écran à 36x36 (comme dans fix78)

**Justification** : la zone de hover était 36x36 (1034,10 -> 1070,46) mais la zone de clic était 22x24 (1040,16 -> 1062,40). Incohérence entre hover et clic. Restauration de la zone 36x36 pour les deux (comme dans fix78).

## ⏳ RECOMPILATION EN COURS

**RIR** : compilation en cours (PID 3694561)

**Prochaines étapes** :
1. Attendre la fin du RIR
2. Recompile l'ELF avec `fix25.elf`
3. Recompile le setup complet avec `build-sans-cargo.sh --windows`
4. Tester que le bouton plein écran fonctionne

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

La correction fix83 est poussée sur GitHub. La recompilation du RIR est en cours. Une fois terminée, il faudra recompiler l'ELF et le setup complet, puis tester que le bouton plein écran fonctionne.

L'encodage UTF-8 a été corrigé dans le commit fix82 (b301118).

---

**Date** : 21 décembre 2026  
**Statut** : ✅ Fix83 poussé, ⏳ RIR en cours de compilation, ⏳ ELF à recompiler, ⏳ Setup à recompiler, ⏳ Tests à faire
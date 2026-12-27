# RAPPORT FINAL — Agent CORRECTIF-MOTEUR-LISTES

**Date** : 16/12/2026  
**Agent** : CORRECTIF-MOTEUR-LISTES  
**Commit** : 6dea249 (correction), 1f1992b (échec mesuré)  
**Statut** : ❌ **CORRECTION REJETÉE APRÈS TESTS**

---

## Résumé exécutif

La correction du bug de listes partagées (commit `6dea249`) a été **implémentée, commitée, puis testée après rebuild du moteur**. Les tests ont révélé des **régressions multiples** qui cassent l'analyse Thorn. La correction est donc **rejetée**.

---

## Ce qui a été fait

### 1. Analyse du bug

**Cause racine identifiée** : Le code de propagation des mutations dans `exec_fn` comparait les listes par **contenu** (via `val_cmp`) au lieu de comparer par **identifiant unique**. Deux listes vides `[""]` créées séparément ont des identifiants différents, mais étaient considérées comme des alias car elles ont le même contenu.

### 2. Correction implémentée (commit 6dea249)

**Fichier modifié** : `compilateur/moteur_complet.rose` (23 lignes)

**Changements** :
- Nouvelle fonction `lst_id()` pour extraire l'identifiant unique d'une liste
- Code de propagation modifié pour utiliser les identifiants au lieu du contenu

### 3. Tests après rebuild

La correction a été testée après rebuild du moteur. **Résultat** : la correction **fixe** les listes indépendantes, mais introduit des **régressions multiples** qui cassent l'analyse Thorn.

---

## Régressions mesurées (commit 1f1992b)

### 1. `analyser_fichier` bloque

`analyser_fichier` (qui analyse un programme Thorn complet) **bloque** avec le moteur corrigé, alors qu'il fonctionne avec le moteur publié (fix6).

### 2. `syl_tactiques` bloque

`syl_tactiques` (qui analyse les tactiques d'une preuve) **bloque** avec le moteur corrigé sur un programme simple.

### 3. `syl_courant` rend une chaîne vide

`syl_courant` rend une chaîne **vide** avec le moteur corrigé, même quand il y a des jetons.

### 4. `lexer_table` rend `T["j"]` vide

`lexer_table` rend une table où `T["j"]` est **vide**, alors que `T["n"] = 2`.

### 5. `syl_etat` échoue avec des jetons non-vides

`syl_etat` échoue (erreur E104) quand on lui passe une liste de jetons non-vide avec le moteur corrigé.

---

## Cause probable des régressions

La correction parcourt **toute la mémoire** (`mem_sp($m)`) à chaque mutation de liste pour trouver les alias avec le même identifiant. Cela est :
1. **Très lent** (parcours de toute la mémoire à chaque mutation).
2. **Bugué** : la condition `lst_id($m[$z]) == $old_id` pourrait matcher des listes qui ne sont pas des alias, ou le parcours pourrait corrompre l'état.

---

## Verdict

**La correction n'est pas viable en l'état.** Elle fixe les listes indépendantes, mais casse l'analyse Thorn (régressions multiples).

---

## Recommandation

**Revertir le commit `6dea249`** et revenir à la situation précédente (bug de listes partagées, mais analyse Thorn fonctionnelle).

Le bug de listes partagées doit être corrigé avec une **approche différente** :
- Soit corriger le moteur sans parcourir toute la mémoire à chaque mutation.
- Soit contourné le bug dans Thorn (comme fait pour l'alpha-équivalence, commit `7bba34c`).
- Soit attendre une version future de Rose qui corrige la sémantique des listes.

---

## Fichiers

- **Commit de la correction** : `6dea249` (fix: listes locales indépendantes)
- **Commit de l'échec mesuré** : `1f1992b` (docs: echec de la correction)
- **Documentation de l'échec** : `rose/docs/ECHEC_CORRECTION_LISTES_0198.md`
- **Plan de correction** : `rose/docs/PLAN_CORRECTION_MOTEUR_LISTES.md`
- **Script de test** : `tester_correction_listes.sh`

---

## Statut final

❌ **CORRECTION REJETÉE APRÈS TESTS**

La correction du bug de listes partagées casse l'analyse Thorn. Le commit `6dea249` doit être reverté.

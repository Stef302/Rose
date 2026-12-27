# FIX79 — ÉTAT FINAL

## ✅ CORRECTIONS APPLIQUÉES

**Fichier modifié** : `compilateur/pe_stub_ressources.rose` (14 insertions, 23 suppressions)

1. **`action_maximiser()` réécrite** (lignes 3147-3182)
   - Suppression de la passe 1 inconditionnelle (SW_RESTORE + MoveWindow)
   - Lecture IsZoomed **d'abord**, puis bascule conditionnelle propre
   - Sauts courts fixes (`cjz32(12)` et `cjmpfwd32(10)`)

2. **Zone de clic alignée** (ligne 3353)
   - `zone(1034, 10, 1070, 46, $p_max)` au lieu de `zone(1040, 16, 1062, 40, $p_max)`

## ⏳ COMPILATION EN COURS

**RIR** : compilation en cours en arrière-plan (PID 2273645)
- Commande : `rose rir pe_stub_ressources.rose > pe_stub_ressources.rir`
- Temps estimé : 5-10 minutes (le compilateur Rose est lent sur les gros fichiers)

**ELF** : compilation à faire après la fin du RIR
- Commande : `C0-rir.elf aot-rir pe_stub_ressources.rir -o pe_stub_ressources.elf`
- C0 disponible : `/home/clausake/Stefan/ROSE/selfhost/C0-rir.elf` (698K, fonctionne correctement)

## 📋 PROCHAINES ÉTAPES

1. **Attendre la fin du RIR** (PID 2273645)
2. **Compiler le RIR en ELF** avec C0-rir.elf
3. **Intégrer dans la chaîne de build** (installateur/velopack/build-linux.sh)
4. **Tester sous Wine** que le bouton plein écran bascule sans crash
5. **Publier fix79** sur GitHub (profil Stef302)

## 📝 DÉPÔT

**Modifications non commitées** :
- `compilateur/pe_stub_ressources.rose` : modifié (corrections fix79)
- `compilateur/pe_stub_ressources.rir` : en cours de génération

**Fichiers de rapport** : créés puis supprimés

## ✅ CONCLUSION

**Les corrections fix79 sont appliquées dans le code.**

La compilation du RIR est en cours en arrière-plan. Une fois terminée, il faudra compiler le RIR en ELF avec C0-rir.elf, puis intégrer dans la chaîne de build et tester sous Wine.

---

**Date** : 21 décembre 2026  
**Statut** : ✅ Corrections appliquées, ⏳ RIR en cours de compilation, ⏳ ELF à compiler, ⏳ Tests à faire, ⏳ Publication à faire
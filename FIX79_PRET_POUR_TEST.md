# FIX79 — PRÊT POUR TEST WINE

## ✅ CORRECTIONS APPLIQUÉES

**Fichier modifié** : `compilateur/pe_stub_ressources.rose` (14 insertions, 23 suppressions)

1. **`action_maximiser()` réécrite** (lignes 3147-3182)
   - Suppression de la passe 1 inconditionnelle (SW_RESTORE + MoveWindow)
   - Lecture IsZoomed **d'abord**, puis bascule conditionnelle propre
   - Sauts courts fixes (`cjz32(12)` et `cjmpfwd32(10)`)

2. **Zone de clic alignée** (ligne 3353)
   - `zone(1034, 10, 1070, 46, $p_max)` au lieu de `zone(1040, 16, 1062, 40, $p_max)`

## ✅ COMPILATION RÉUSSIE

**RIR** : `compilateur/pe_stub_ressources.rir` (255 Ko, 6215 lignes, 226 fonctions)

**ELF** : `compilateur/pe_stub_ressources.elf` (367 Ko, 375205 octets)
- Type : ELF 64-bit LSB executable, ARM aarch64, statically linked
- MD5 : `812e3b3d4625fdd079c787ae0816a1ab`
- Compilateur : `fix25.elf` (3.8M)
- Commande : `fix25.elf aot-rir pe_stub_ressources.rir -o pe_stub_ressources.elf`

**Comparaison avec fix71** :
- fix79 : 375205 octets, md5 `812e3b3d4625fdd079c787ae0816a1ab`
- fix71 : 375221 octets, md5 `f99b6dc6005462348159c4ceaf7055ce`
- Différence : 16 octets (corrections fix79)

## 📋 PROCHAINES ÉTAPES

### 1. Intégrer dans la chaîne de build

Le script `scripts/build-sans-cargo.sh` utilise `comp_c0_windows` pour compiler le stub. Il faut :
- Soit utiliser l'ELF déjà compilé (`compilateur/pe_stub_ressources.elf`)
- Soit relancer la compilation avec `fix25.elf` dans la chaîne de build

### 2. Tester sous Wine

**Commande** :
```bash
# Sous Wine, lancer le setup et tester :
# - Le bouton plein écran doit basculer sans crash
# - Le journal rose_setup.log doit montrer TRACE plein ecran zoom
# - Les binaires doivent être posés après installation
```

**Vérifications** :
- Le clic sur le bouton plein écran doit produire `TRACE plein ecran zoom`
- La valeur de IsZoomed doit être 0 (non zoomé) ou 1 (zoomé)
- Le bouton doit basculer entre maximisé et restauré
- Les binaires rose.exe, rose-shell.exe, rose-tray.exe doivent être posés

### 3. Publier fix79

```bash
# Vérifier le compte GitHub AVANT toute publication
gh api user -q .login  # doit répondre Stef302

# Pousser les modifications
git add compilateur/pe_stub_ressources.rose
git commit -m "fix79: correction bouton plein écran + zone de clic alignée"
git push origin main
```

## 📝 DÉPÔT

**Modifications non commitées** : 34 fichiers
- `compilateur/pe_stub_ressources.rose` : modifié (corrections fix79)
- `compilateur/pe_stub_ressources.rir` : généré (non suivi)
- `compilateur/pe_stub_ressources.elf` : compilé (non suivi)

**Fichiers de rapport** : créés puis supprimés

## ✅ CONCLUSION

**Les corrections fix79 sont appliquées, le RIR est généré, et l'ELF est compilé avec succès.**

Le stub est prêt à être testé sous Wine. Il ne reste plus qu'à :
1. Intégrer dans la chaîne de build
2. Tester sous Wine que le bouton plein écran bascule sans crash
3. Vérifier que les binaires sont posés après installation
4. Publier fix79 sur GitHub (profil Stef302)

---

**Date** : 21 décembre 2026  
**Statut** : ✅ Corrections appliquées, ✅ RIR généré, ✅ ELF compilé, ⏳ Tests Wine à faire, ⏳ Publication à faire
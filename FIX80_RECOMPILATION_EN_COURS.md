# FIX80 — RECOMPILATION EN COURS

## ✅ CORRECTION FIX80 POUSSÉE ET RECOMPILÉE

**Commit** : `9c5e2e7` sur `fork/rose-0198-release`  
**Remote** : `git@github.com:Stef302/Rose.git`  
**Push** : réussi (1254b70..9c5e2e7)

**Changement** : suppression de `trace_val` dans `action_maximiser()` pour éviter le plantage

## ✅ RIR RECOMPILÉ

**Fichier** : `compilateur/pe_stub_ressources.rir` (6214 lignes)

**Commande** :
```bash
cd compilateur && ../rose/target/release/rose rir pe_stub_ressources.rose > pe_stub_ressources.rir
```

## ✅ ELF RECOMPILÉ

**Fichier** : `compilateur/pe_stub_ressources.elf` (367 Ko)

**MD5** : `812e3b3d4625fdd079c787ae0816a1ab`

**Commande** :
```bash
cd compilateur && /home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf aot-rir pe_stub_ressources.rir -o pe_stub_ressources.elf
```

## ⏳ SETUP COMPLET EN COURS DE RECOMPILATION

**Commande** :
```bash
export ROSE_C0=/home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf
export ROSE_SHARDS=4
export ROSE_PAR=4
bash scripts/build-sans-cargo.sh --windows --sortie /tmp/opencode/release_fix80 --sans-tests
```

**Log** : `/tmp/opencode/build_fix80.log`

**Prochaines étapes** :
1. Attendre la fin de la compilation complète
2. Vérifier les artefacts produits dans `/tmp/opencode/release_fix80/`
3. Tester le setup sous Wine ou Windows

## 📋 VÉRIFICATIONS À FAIRE

### 1. Bouton plein écran

- [ ] Le clic sur le bouton plein écran ne doit plus planter
- [ ] Le bouton doit basculer entre maximisé et restauré

### 2. Bouton INSTALLER

- [ ] Le clic sur le bouton INSTALLER doit se déclencher
- [ ] L'installation doit démarrer (vue 3)

### 3. Extraction des fichiers

- [ ] Les binaires rose.exe, rose-shell.exe, rose-tray.exe doivent être posés
- [ ] Le journal doit montrer `TRACE fichier N` pour chaque binaire
- [ ] Les jardins et icônes doivent être extraits

## ✅ CONCLUSION

La correction fix80 est poussée sur GitHub, le RIR et l'ELF sont recompilés. La compilation complète du setup est en cours. Une fois terminée, il faudra tester que le bouton plein écran ne plante plus et que le bouton INSTALLER se déclenche.

---

**Date** : 21 décembre 2026  
**Statut** : ✅ Correction fix80 poussée, ✅ RIR recompilé, ✅ ELF recompilé, ⏳ Setup complet en cours de recompilation, ⏳ Tests à faire
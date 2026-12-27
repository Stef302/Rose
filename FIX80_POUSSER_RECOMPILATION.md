# FIX80 — CORRECTION POUSSÉE, RECOMPILATION EN COURS

## ✅ CORRECTION FIX80 POUSSÉE

**Commit** : `9c5e2e7` sur `fork/rose-0198-release`  
**Remote** : `git@github.com:Stef302/Rose.git`  
**Push** : réussi (1254b70..9c5e2e7)

**Changement** : suppression de `trace_val` dans `action_maximiser()` pour éviter le plantage

**Justification** : `pos_trace[1]` est encore la sentinelle 0 quand `action_maximiser` est appelé, ce qui fait planter le setup au clic sur le bouton plein écran. Le diagnostic n'est pas critique.

## ⏳ RECOMPILATION EN COURS

**RIR** : compilation en cours (PID 2828111, 2 minutes écoulées)

**Commande** :
```bash
cd compilateur && ../rose/target/release/rose rir pe_stub_ressources.rose > pe_stub_ressources.rir
```

**Prochaine étape** : une fois le RIR terminé, recompiler l'ELF et le setup complet

## 📋 PROCHAINES ÉTAPES

### 1. Attendre la fin du RIR

**Vérification** :
```bash
ps -p 2828111 -o pid,etime --no-headers
ls -lh compilateur/pe_stub_ressources.rir
wc -l compilateur/pe_stub_ressources.rir
```

### 2. Recompile l'ELF

```bash
cd compilateur
/home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf aot-rir pe_stub_ressources.rir -o pe_stub_ressources.elf
```

### 3. Recompile le setup complet

```bash
export ROSE_C0=/home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf
export ROSE_SHARDS=4
export ROSE_PAR=4
bash scripts/build-sans-cargo.sh --windows --sortie /tmp/opencode/release_fix80 --sans-tests
```

### 4. Tester le setup

```bash
# Sous Wine :
wine /tmp/opencode/release_fix80/Rose-win-Setup.exe
```

**Vérifications** :
- Le bouton plein écran ne doit plus planter
- Le bouton INSTALLER doit se déclencher
- Les fichiers doivent être extraits

## ✅ CONCLUSION

La correction fix80 est poussée sur GitHub. La recompilation du RIR est en cours. Une fois terminée, il faudra recompiler l'ELF et le setup complet, puis tester que le bouton plein écran ne plante plus et que le bouton INSTALLER se déclenche.

---

**Date** : 21 décembre 2026  
**Statut** : ✅ Correction fix80 poussée, ⏳ RIR en cours de compilation, ⏳ ELF à recompiler, ⏳ Setup à recompiler, ⏳ Tests à faire
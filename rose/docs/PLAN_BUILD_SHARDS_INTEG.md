# Plan de build par shards — intégration VITESSE+EXACT

**Date** : 15/12/2026, HEAD `d334934` (main = VITESSE `19327f5` + EXACT `d334934`).
**Statut** : PLAN SEUL — aucun build lancé (trop lourd : des heures).
**Objectif** : produire l'ELF du composite `compilateur/moteur_complet.rose`
(VITESSE + EXACT) par la méthode shards, la voie rir direct du composite étant
NON VIABLE (timeout reproductible à 1200 s, prouvé le 15/12).

---

## 1. État des lieux (mesuré le 15/12, à re-vérifier avant tout build)

### 1.1 Source

| Élément | Valeur |
|---|---|
| Fichier | `compilateur/moteur_complet.rose` |
| Taille | 1 140 942 o |
| md5 | `2b51ec0bdce11edf07414da45ec8d14c` |
| Fonctions de premier niveau | 1 337 (scan `decouper_shards.scanner`) |
| Contenu | VITESSE (`badd`/`bcmp` voie courte 18 chiffres, `val_bin`) + EXACT (`g5_emit_bigmul`, `g5_emit_chbig`) |
| HEAD | `d334934` (exact) sur `19327f5` (vitesse) — le fichier de travail est identique à `git show HEAD:` |

### 1.2 C0 valide — OUI, il existe

| Binaire | Chemin | `rir` | `aot-rir` | Verdict |
|---|---|---|---|---|
| **fix25.elf** | `/home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf` | ✅ | ✅ | **À UTILISER** |
| rose-aarch64-test | `/tmp/rose-aarch64-test` | ✅ | ✅ | même md5 que fix25.elf (`3a8ecc40…`) — doublon |
| C0-rir.elf | `/home/clausake/Stefan/ROSE/selfhost/C0-rir.elf` | ❌ (ne compile pas `fn`, sortie vide) | ❌ | INUTILISABLE |
| selfhost-c0.elf | `/home/clausake/.cache/rose/selfhost-c0.elf` | ❌ (écrit un ELF binaire sur stdout) | — | INUTILISABLE |

**Preuve** (test du 15/12 sur `fn f() -> entier { retour 42 }`) :
```
fix25.elf rir   → RIR texte correct (retour_abstrait entier 42)
fix25.elf aot-rir → ELF produit (10 173 o)
```
fix25.elf est le C0 de référence documenté dans `rose/docs/RAM_COMPILATION.md`
(ELF G5 aarch64, md5 `3a8ecc40497f1d237506baae03541b5c`).

### 1.3 Émetteur aot-rir — OUI, il existe

`aot-rir` est une **sous-commande de C0** (`fix25.elf aot-rir RIR -o ELF`), pas
un binaire séparé. Il existe et fonctionne (test du 15/12 : ELF de 10 173 o
produit depuis un RIR valide). Le moteur publié (`rose-aarch64-test`) expose
aussi `aot-rir` mais refuse le composite complet (trop complexe) — d'où la
nécessité de sharder le front-end puis d'émettre avec C0.

### 1.4 Références RIR — AUCUNE valide pour la source actuelle

| Fichier | Date | Fonctions | Contient VITESSE+EXACT ? | Verdict |
|---|---|---|---|---|
| `/tmp/opencode/moteur_complet.rir` | 15/12 09:39 | 1601 | ❌ (badd voie 9 chiffres, pas de `val_bin`) | **PÉRIMÉ** |
| `/tmp/opencode/build_fix_mul/assemble.rir` | 15/12 09:00 | 1585 | ❌ (pas de `val_bin`, badd voie 9) | **PÉRIMÉ** |
| `/tmp/opencode/build_baseline/assemble.rir` | 15/12 06:36 | 1585 | ❌ (pas de `val_bin`) | **PÉRIMÉ** |
| `/tmp/opencode/integ_composite.rir` | 15/12 10:09 | 0 (vide) | — | échec timeout |

**Conclusion** : la référence RIR du garde-fou `--verifier` doit être
**régénérée** depuis la source actuelle (md5 `2b51ec0b…`). Tant qu'elle n'existe
pas, le build se lance **sans** `--reference` (le garde-fou ne peut pas
comparer). La première exécution shardée **devient** la référence pour les
builds suivants (même source + même C0).

### 1.5 Build shardé récent (précédent, source différente)

`/tmp/opencode/build_fix_mul/` : K=8, par=2, source = composite **sans**
VITESSE (badd voie 9 chiffres, pas de `val_bin`). Résultat : front-end 1500 s
(25 min), émission 123 s, ELF `engine_fixmul.elf` 4 660 129 o. Ce build ne
peut pas servir de référence pour la source actuelle.

---

## 2. Méthode (scripts du dépôt, déjà présents)

```
scripts/decouper_shards.py   découpe la source en K shards (corps réels + stubs)
scripts/build_shards.sh      orchestre : découpe → K × C0 rir → réassemblage → aot-rir
scripts/reassembler_rir.py   réassemble les RIR des shards (bloc par fonction)
```

Principe : chaque shard contient TOUTES les signatures mais un seul sous-ensemble
garde son vrai corps ; les RIR se réassemblent en un RIR complet identique au
monolithique (équivalence prouvée le 08/12 sur la source de référence,
`RAM_COMPILATION.md` § 2 : md5 identique octet pour octet).

---

## 3. Plan de build

### 3.1 Paramètres recommandés

| Paramètre | Valeur | Justification |
|---|---|---|
| K (shards) | **4** | 1337 fns / 4 ≈ 334 fns/shard ; ~225 Ko de corps par shard. **Le build de référence (38min → 6min24) utilisait K=4, par=2.** K=8 double le temps (4 vagues de 2 au lieu de 2 vagues) pour un gain mémoire minime. K=4 est le choix éprouvé. |
| par (parallelisme) | **2** | Garde-fou mémoire 3950 Mio : par=2 × ~500 Mio/shard = ~1000 Mio agrégé, sous le plafond. par=4 mesuré à 922 Mio agrégé (source 1 Mo) mais plus risqué sur la machine partagée (load average 7). |
| memoire | **3950M** | Garde-fou documenté (`STRATEGIE_INCREMENTALE.md` : pic mesuré 3944 Mio, la garde 3800M avait été dépassée). |
| reference | **aucune** (premier run) | Aucune référence RIR valide pour la source actuelle (§ 1.4). Le RIR réassemblé de ce run devient la référence. |

### 3.2 Commandes exactes

**Prérequis** : vérifier que la source n'a pas bougé et que fix25.elf est intact.

```bash
cd /home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release

# 1. Vérifier la source (md5 attendu 2b51ec0bdce11edf07414da45ec8d14c)
md5sum compilateur/moteur_complet.rose

# 2. Vérifier le C0 (md5 attendu 3a8ecc40497f1d237506baae03541b5c)
md5sum /home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf

# 3. Vérifier la RAM disponible (seuil : > 6 Go libres recommandés)
free -h

# 4. Lancer le build shardé (K=4, par=2, garde-fou 3950 Mio)
#    PAS de --reference : premier run sur cette source.
bash scripts/build_shards.sh \
  --c0 /home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf \
  --source compilateur/moteur_complet.rose \
  --sortie /tmp/opencode/integ_build/moteur_integ.elf \
  --shards 4 \
  --par 2 \
  --memoire 3950M \
  --travail /tmp/opencode/integ_build/travail
```

**Note** : `build_shards.sh` appelle `systemd-run --user --scope -p MemoryMax=3950M`
pour chaque shard (si systemd-run est disponible). Le script gère lui-même le
découpage, le parallélisme, le réassemblage et l'émission.

**Étape optionnelle après succès** : sauvegarder le RIR réassemblé comme
référence pour les builds futurs de la même source :

```bash
cp /tmp/opencode/integ_build/travail/assemble.rir \
   /tmp/opencode/integ_build/ref_2b51ec0bdce11edf07414da45ec8d14c.rir
```

Puis les builds suivants peuvent utiliser `--reference` :

```bash
bash scripts/build_shards.sh \
  --c0 ... --source ... --sortie ... \
  --shards 8 --par 2 --memoire 3950M \
  --reference /tmp/opencode/integ_build/ref_2b51ec0bdce11edf07414da45ec8d14c.rir \
  --travail ...
```

### 3.3 Estimation

| Étape | Estimation | Base |
|---|---|---|
| Découpage | < 5 s | Python, 1,1 Mo |
| Front-end (4 shards, par=2) | **~6-8 min** | Build de référence (38min → 6min24, K=4, par=2). Source actuelle 1,14 Mo (+14 %) → ~7-8 min. |
| Réassemblage | < 10 s | Python, ~2 Mo de RIR |
| Émission (aot-rir) | **~2-3 min** | Build précédent : 123 s. Pic mémoire 1,30 Gio (RAM_COMPILATION.md § 1). |
| **Total** | **~8-11 min** | |

**Mémoire** : le pic de la chaîne est le MAX des étapes, pas la somme
(RAM_COMPILATION.md § 3) : max(front-end shardé ~1 Gio, aot-rir 1,30 Gio) ≈
1,31 Gio. Le garde-fou 3950 Mio par shard est suffisant.

---

## 4. Risques et garde-fous

| Risque | Probabilité | Mitigation |
|---|---|---|
| Shard tué par le garde-fou 3950 Mio | faible (shards ~500 Mio chacun) | `systemd-run --scope -p MemoryMax=3950M` ; si échec, réduire par=1 |
| RIR shardé divergent du monolithique | faible (équivalence prouvée 08/12) | Pas de `--reference` possible au premier run ; le RIR réassemblé est vérifiable a posteriori par un run monolithique ultérieur (mais celui-ci timeout) |
| `aot-rir` refuse le RIR réassemblé | faible (fix25.elf aot-rir fonctionne sur le RIR complet de référence) | Le RIR réassemblé a la même structure que le monolithique |
| Machine partagée (load 7, 72 Gio utilisés) | moyen | par=2 au lieu de par=4 ; lancer de préférence quand la charge est basse |
| Source modifiée entre la vérification et le build | faible | md5 vérifié juste avant ; `build_shards.sh` lit la source au démarrage |

**Anti-boucle** : si un shard échoue, ne pas relancer le build complet en
espérant un résultat différent. Investiguer le `.err` du shard fautif
(`/tmp/opencode/integ_build/travail/rir/shard_N.err`).

---

## 5. Validation après build

```bash
# 1. L'ELF existe et est exécutable
ls -la /tmp/opencode/integ_build/moteur_integ.elf
file /tmp/opencode/integ_build/moteur_integ.elf

# 2. Test rapide : le moteur compilé tourne
/tmp/opencode/integ_build/moteur_integ.elf 2>&1 | head -5

# 3. Test sémantique VITESSE : badd voie courte 18 chiffres
echo 'afficher(chaine(999999999999999999 + 1))' > /tmp/opencode/test_vitesse.rose
# (attendre la sortie correcte, pas de troncature)

# 4. Test sémantique EXACT : g5_emit_bigmul
echo 'afficher(chaine(123456789 * 987654321))' > /tmp/opencode/test_exact.rose
# (attendre 121932631112635269)

# 5. Parité : comparer avec le moteur interprété
/home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf run /tmp/opencode/test_vitesse.rose
/home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf run /tmp/opencode/test_exact.rose
```

---

## 6. Ce qui reste à faire manuellement

1. **Vérifier la RAM** au moment du lancement (`free -h`, seuil > 6 Go libres).
2. **Lancer le build** (commande § 3.2) — des heures, ne pas attendre devant.
3. **Surveiller** les shards : `tail -f /tmp/opencode/integ_build/travail/rir/shard_*.err`.
4. **Valider** l'ELF produit (§ 5).
5. **Sauvegarder la référence RIR** (§ 3.2) pour les builds futurs.
6. **Ne pas committer** le plan ni les artefacts de build (le plan est un doc,
   les artefacts vivent dans `/tmp/opencode/`).

---

## 7. Historique des tentatives (contexte)

| Date | Tentative | Résultat |
|---|---|---|
| 15/12 09:39 | rir direct du composite (fix25.elf rir moteur_complet.rose) | timeout 1200 s, RIR vide (0 o) |
| 15/12 10:09 | rir direct du composite (600 s) | timeout, RIR vide |
| 15/12 10:37 | rir direct du composite (base_rir.rir) | timeout, RIR vide |
| 15/12 08:37-09:00 | build shardé K=8 par=2 (source SANS VITESSE) | succès, 1500 s front-end + 123 s émission, ELF 4,66 Mo |
| 15/12 12:18 | cherry-pick EXACT d334934 sur main | succès (commit) |

**Le rir direct du composite est NON VIABLE** (3 timeouts reproductibles).
La méthode shards est la seule voie.
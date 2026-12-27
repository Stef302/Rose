# Rapport de session — 27 décembre 2026

## Contexte
Travail dans le dossier Stefan (`/home/clausake/Stefan/ROSE`, remote `Stef302/Rose`).
Un agent a nettoyé `/tmp/opencode` sans concertation (perte de fichiers de travail,
tous régénérables ou survivant ailleurs).

## Pertes du nettoyage `/tmp/opencode` (12:32)

| Fichier | Impact | Récupération |
|---|---|---|
| `release_fix86/moteur.elf` (C0 0.1.98) | Moyen | `fix10b/opt.elf` existe + `installateur/velopack/stage/moteur.elf` |
| `build_ins/` (shards RIR 1-7) | Faible | Régénérable via `scripts/build_shards.sh` |
| `moteur_0199_fix2.elf` (moteur 0.1.99 de l'agent Thorn) | **Élevé** | Régénéré (build en cours, PID 1930714) |
| `PREUVE_RECIPROKE.md` | Faible | Preuve documentée dans le code (g5_reciproke) |
| `thorn_vs_lean/` (benchmarks Lean/AnTT) | Faible | Régénérable |
| Rapports agents (Pollen, Thorn, front) | **Nul** | Survivent dans le worktree + rapatriés dans Stefan |

**Pas de perte critique** : binaire 0.1.99 final, C0 (fix10b), rapports, et tout le
source sont intacts.

## Découvertes majeures

### 1. Bug interpréteur du binaire 0.1.99 final
**Symptôme** : 3 variables + `%` + 10^6 itérations → la sortie (`>>` ou
`ecrire_bytes`) n'est pas rendue (rc=0, sortie vide).

**Mesure** :
- `%` seul 10^6 (1 variable `$s`) : OK (fin=170183)
- 3 variables avec `%` 10^6 : **VIDE** (rc=0)
- fibonacci 2 variables 800k : OK ; 900k : **VIDE**
- Le même bug est présent dans le C0 fix10b (0.1.98) ET le binaire 0.1.99 final.

**Conséquence** : le banc Thorn de l'agent (fib 10^6 pas avec `%`) passait 49/49
avec `moteur_0199_fix2.elf` (perdu), mais le binaire `moteur_0199_final.elf`
(qui survit) ne rend pas la sortie du banc.

**Action** : rebuild 0.1.99 en cours (PID 1930714) pour vérifier si le nouveau
binaire gère fib 10^6 + `%`.

### 2. Bug AOT du binaire 0.1.99 final
**Symptôme** : l'émetteur AOT (`aot` et `aot-rir`) segfaulte sur TOUT, même
`>> "bonjour AOT"` (RIR de 103 octets).

**Cause** : probablement `ea_rir_vers_elf` mal compilé par le build shardé
(documenté dans le commit d4f571f9 du worktree : « désactiver l'AOT auto —
ea_rir_vers_elf mal compilé par l'aot-rir de fix10b (ELF natif segfaulte) »).

**Comparaison** : le C0 fix10b (0.1.98) fait de l'AOT correctement
(`t_aot_c0.elf produit`).

**Conséquence** : le binaire 0.1.99 final ne peut pas produire d'exécutables
natifs. L'interpréteur fonctionne (sauf le bug #1).

### 3. Bug Thorn corrigé (noy_alpha branche ind)
**Symptôme** : `thorn/preuve_bench.rose` échouait « Argument de noy_copie_ch:
chaine reçu, liste<chaine> attendu ».

**Cause racine** : dans `thorn/src/noyau.rose`, la branche `ind` de `noy_alpha`
fait `noy_copie_ch(ea)` + `joindre($nx_nea, ...)`, mais `ea`/`eb` sont des
`chaine` (environnement encodé avec `;`), pas des `liste<chaine>`.

**Correctif** : remplacer `noy_copie_ch(ea)` + `joindre` par `noy_push_env(ea,
...)` (qui manipule des `chaine`), cohérent avec le type `ea: chaine`.

**Validation** : `noyau.rose` seul compile (« n1 ok »), les 4 imports du banc
compilent (« combo ok »).

### 4. Rapatriement dans Stefan
Tout le travail 0.1.99 a été rapatrié du worktree vers Stefan :
- `compilateur/moteur_complet.rose` (30495 lignes, tous correctifs : g5_reciproke,
  g5_lsrk, lsrc_fnmap, SECTION_OWN, MEMOISE)
- `thorn/` : preuve_bench.rose + 3 modules (contrats_noyau, certificats_embarques,
  generateur_tests) + certificats.rose, contrats.rose, noyau_lent.rose
- `pollen/` : parse.rose (6/6 banc identique), lex.rose, moteur_pollen.rose
- `jardins/symboles.rose`, `jardins/etapes.rose`
- `bench/competition/` (8 programmes .rose + .rs + .py)
- Rapports : RAPPORT_PERF_POLLEN.md, RAPPORT_PERF_THORN_LEAN_ANTT.md,
  RAPPORT_FRONT_QUADRATIQUE.md, ANNT_RATTLE_ANALYSIS.md

**Note** : les 4 fichiers thorn/src/ où Stefan avait des modifs plus récentes
(analyse, noyau, principal, tactiques — 21/12) ont été PRÉSERVÉS (pas écrasés
par le worktree 1-15/12). Seul le bug noy_alpha a été corrigé.

## Build 0.1.99 en cours
- PID 1930714, `scripts/build_shards.sh` (8 shards, C0 fix10b, ~50 min)
- Sortie : `/tmp/opencode/build_stefan/moteur_0199_stefan.elf`
- Objectif : vérifier si le nouveau binaire gère fib 10^6 + `%` (bug #1)

## Prochaines étapes
1. Attendre le build 0.1.99 (PID 1930714).
2. Tester le nouveau binaire sur fib 10^6 + `%` (bug #1).
3. Si le bug persiste : corriger l'interpréteur (gestion 3 variables + `%`).
4. Rejouer le banc Thorn 49/49 avec le nouveau binaire.
5. Rejouer le banc de competition (Rose doit gagner honnêtement).
6. Tester la réciproque Granlund-Montgomery (AOT bloqué par bug #2).

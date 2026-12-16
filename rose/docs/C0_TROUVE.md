# C0 trouvé — fix25.elf + front-end shardé : chaîne complète validée

**Constat daté : 16/12/2026.** Toutes les mesures ci-dessous ont été ré-exécutées
le 16/12 sur cette machine ; ce document est un constat, pas une consigne.

## 1. Verdict

**Un C0 valide existe et la chaîne complète est validée de bout en bout :**

| Élément | Valeur mesurée |
|---|---|
| C0 | `/home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf` |
| md5 C0 | `3a8ecc40497f1d237506baae03541b5c` (3 944 589 o, ELF aarch64) |
| Sous-commandes | `rir` ✅ et `aot-rir` ✅ (les deux, testées le 15/12 sur `fn f() -> entier { retour 42 }`) |
| Source | `compilateur/moteur_complet.rose`, md5 `2b51ec0bdce11edf07414da45ec8d14c` (1 140 942 o, 1 337 fonctions de premier niveau) |
| Méthode | front-end **shardé** (`scripts/build_shards.sh`, K=4, par=2, garde-fou 3950 Mio) + `aot-rir` |
| ELF produit | 4 748 565 o, ELF 64-bit ARM aarch64, statiquement lié |
| Validation | batterie `tests_selfhost/` **144/144** : 143 rc=0 + 1 XFAIL attendu (t82), **0 divergence d'octets** vs fix25.elf interprété |

**La voie monolithique `fix25.elf rir compilateur/moteur_complet.rose` reste
NON VIABLE** (timeouts reproductibles à 600 s et 1200 s, prouvés le 15/12,
documentés dans `PLAN_BUILD_SHARDS_INTEG.md` § 7). La méthode shards est la
seule voie — et elle est maintenant prouvée fonctionnelle de bout en bout.

## 2. Ce qui a été fait le 16/12 (preuves)

### 2.1 Ré-émission indépendante depuis le RIR réassemblé

Le RIR réassemblé du build du 16/12 (`/tmp/opencode/release_win/travail/assemble.rir`,
1 974 264 o, 1 604 fonctions) a été re-émis **à froid** avec fix25.elf :

```
$ time /home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf \
    aot-rir /tmp/opencode/release_win/travail/assemble.rir \
    -o /tmp/opencode/c0_valid/moteur_valid.elf
real 2m6.344s   (rc=0)
```

| Contrôle | Résultat |
|---|---|
| `file` | ELF 64-bit LSB executable, ARM aarch64, statically linked |
| Taille | 4 748 565 o (> 1 Mo, attendu ~4,7 Mo) |
| md5 | `f01766e20051a4c7fb7d9f389c18062b` — **identique** à `moteur_win.elf` du build du 16/12 |
| `version` | `Rose 0.1.98 — langage de programmation en français…`, rc=0 |
| fib(20) récursif | `6765`, rc=0 |
| fib(25)/fib(30) | `75025` / `832040`, rc=0 (parité Python) |
| Arithmétique 18 chiffres (voie VITESSE) | `123456789012345678 + 876543210987654321 == 999999999999999999` ✅, `999999999999999999 + 1 == 1000000000000000000` ✅ |
| Bigmul (voie EXACT) | `123456789012345678 * 876543210987654321 == 108215210259106841348574911222374638` ✅ (parité Python), `123456789 * 987654321 == 121932631112635269` ✅ |
| Rationnels / puissances | `1/3 + 1/6 == 1/2` ✅, `2^100 == 1267650600228229401496703205376` ✅ |
| Ticker (jardins/menus, import réel) | `longueur(mn_ticker(0, 10, "abc")) == 217` ✅ (marges 3+3, code couleur), rc=0 |

**Le bug d'émission shardée du 15/12 (`BUG_EMISSION_SHARDEE_0198.md`, core dump
sur l'addition 18 chiffres) NE SE REPRODUIT PAS** sur l'ELF du 16/12 : la voie
courte 18 chiffres fonctionne (les deux tests ci-dessus). Le build du 16/12
(`moteur_win.elf`) est donc le bon produit, et l'émission re-émise à froid est
**octet-identique** (md5 `f01766e2…`) : la chaîne est déterministe.

### 2.2 Batterie tests_selfhost sur l'ELF validé (144/144)

```
$ for prog in tests_selfhost/*.rose; do
    timeout 25 /tmp/opencode/c0_valid/moteur_valid.elf "$prog" … ; done
rc0 = 143 / 144   (t82_argument_hors : rc=1 = XFAIL documenté, erreur voulue)
```

Comparaison octet pour octet avec fix25.elf **interprété** sur les 144 mêmes
programmes : **0 divergence** (les 6 premières divergences mesurées étaient un
artefact de mon harnais — fichiers `.out` périmés d'une passe précédente ;
après ré-exécution propre : 0/144).

### 2.3 Chaîne Windows déjà produite (rappel, 16/12)

`/tmp/opencode/release_win/` contient le build complet du 16/12 depuis la même
source (md5 `2b51ec0b…`) avec le même C0 (fix25.elf) :

- `moteur_win.elf` 4 748 565 o, md5 `f01766e20051a4c7fb7d9f389c18062b` ;
- `pe_out/rose_complet.exe` 3 353 088 o, PE32+ x86-64 (md5 `5f0dd36e…`) ;
- `emetteur_pe_x64.elf`, `pe_stub_ressources.elf`, `rose_shell_win.elf`,
  `rose_tray_win.elf` — tous émis par fix25.elf.

**Aucun build Windows complet n'a été relancé le 16/12** (consigne : valider
seulement le C0). La validation ci-dessus suffit à débloquer
`scripts/build-sans-cargo.sh --windows` : il suffit de passer
`--c0 /home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf`
(ou `ROSE_C0=…`), car l'auto-sélection du script ne trouve aucun des candidats
par défaut (`/tmp/opencode/v25cmd1_build/C0_new.elf`, `C0_f.elf`, `C0_b.elf`,
`C0_h.elf`, `$ROOT/../C0.elf` — aucun n'existe).

## 3. Historique des C0 (pourquoi fix25.elf est LE C0)

| Binaire | Chemin | md5 | `rir` | `aot-rir` | Verdict |
|---|---|---|---|---|---|
| **fix25.elf** | `~/.local/share/opencode/rose-release-0198-build/fix25.elf` | `3a8ecc40…` | ✅ | ✅ | **LE C0 à utiliser** |
| rose-aarch64-test | `/tmp/rose-aarch64-test` | `3a8ecc40…` | ✅ | ✅ | doublon de fix25.elf |
| C0_new.elf | perdu (`/tmp/opencode/v25cmd1_build/`) | `c2ffa60d…` | — | — | **PERDU** ; seul son jumeau md5 survit : `/home/clausake/.cache/rose/selfhost-c0.elf` (2 186 884 o, `c2ffa60d…`), mais **INUTILISABLE comme C0** (écrit un ELF binaire sur stdout, pas de sous-commande `rir`) |
| C0-0198-rir-to-elf.elf | `~/.local/share/opencode/rose-release-0198-build/` | `7a371fa3…` | ❌ | ❌ | INUTILISABLE (voie rir→elf distincte, `REBUILD_C0_CORRIGE_0198.md`) |
| C0-rir.elf | `/home/clausake/Stefan/ROSE/selfhost/` | — | ❌ | ❌ | INUTILISABLE (ne compile pas `fn`, sortie vide) |

C0_new.elf avait été reconstruit le 29/11 par la voie oracle Rust
(`rose rir compilateur/rose_natif.rose > rnat2.rir` puis
`rose compilateur/emetteur_elf.rose rnat2.rir > C0_new.elf`, ~70 min —
`CMD_VM_CONSOLE_C0.md` § 5-6). Il n'est plus nécessaire : fix25.elf + shards
produit le même résultat de bout en bout, en ~20 min.

## 4. Procédure de build recommandée (K=4, par=2)

```bash
cd /home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release
md5sum compilateur/moteur_complet.rose   # attendu 2b51ec0bdce11edf07414da45ec8d14c
md5sum /home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf  # attendu 3a8ecc40…
free -h                                   # > 6 Go libres recommandés

bash scripts/build_shards.sh \
  --c0 /home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf \
  --source compilateur/moteur_complet.rose \
  --sortie /tmp/opencode/<sortie>/moteur.elf \
  --shards 4 --par 2 --memoire 3950M \
  --travail /tmp/opencode/<sortie>/travail
```

Coûts mesurés (16/12, même source) : front-end ~18 min (1 076–1 081 s),
réassemblage < 10 s, `aot-rir` ~2 min (126 s mesuré à froid), ELF 4,7 Mo.
Pic mémoire : max des étapes ≈ 1,3 Gio (RAM_COMPILATION.md § 3).

**Référence RIR** : le RIR réassemblé du 16/12
(`/tmp/opencode/release_win/travail/assemble.rir`, md5
`3697355d5cef4948962af2036a6694b1`) peut servir de `--reference` pour les
builds futurs de la même source. Attention : il intègre `jardins/menus.rose`
telle qu'au commit `7466441` (marges du ticker) — si `jardins/menus.rose`
change, le RIR change et la référence doit être régénérée.

## 5. Ce qui reste vrai (rappel des blockers connus)

- La voie monolithique `rir` du composite : NON VIABLE (timeouts 600/1200 s).
- `build-sans-cargo.sh --windows` : débloqué **à condition** de passer `--c0`
  explicitement (auto-sélection cassée, cf. § 2.3).
- Le build Windows complet n'a PAS été relancé le 16/12 (consigne) ; les
  artefacts de `/tmp/opencode/release_win/` (16/12) restent valides pour la
  source actuelle.
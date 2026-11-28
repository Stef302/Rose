# JIT — parité booléenne et divergences résiduelles (28/11/2026)

Worktree isolé `/tmp/opencode/v23jit`, HEAD `cfd986d`. Aucun commit, aucun push.
Binaire : `rose/target/release/rose` (build C0 unique,
`bash scripts/garde_fou_mem.sh 12000000 cargo build --release --bin rose --manifest-path rose/Cargo.toml`).

## 1. Constat initial — le préambule de la mission ne correspond pas à HEAD

La mission annonçait « 8 programmes sur 141 divergent uniquement parce que le
JIT affiche `1`/`0` au lieu de `vrai`/`faux` ; zéro écart arithmétique ».

**Mesure re-productible sur HEAD `cfd986d`** (avant toute modification) :

```
$ bash briques/tests_jit_parite.sh ./rose/target/release/rose
JIT vs INTERPRETE: ok=131 diverg=10 ignore=0
```

Les 10 divergences réelles étaient :

| Programme | Symptôme JIT | Cause |
|---|---|---|
| `g5b522_puissance_encoding` | `1`, `-1`, `faux` au lieu de `73786976294838206465`, `73786976294838206463`, `vrai` | `2^66` (exposant > 64) passait la porte `+`/`-` |
| `g5b601_cmp_big_litteraux` | comparaisons fausses sur grands littéraux | comparaison `icmp` sur i64 tronqués |
| `t200_cmp_big_litteraux` | idem | idem |
| `t224_promotion_execution` | **aucune sortie** (boucle infinie) | garde « boucle nue » échouant en boucle |
| `t225_accumulation_boucle` | `$s == 30000000000000000000` → `faux` | grand littéral tronqué dans la comparaison |
| `t64_table_dans_fonction` | `faux` au lieu de `vrai` | délégué : paramètre chaîne converti en entier |
| `t100_arg31`, `t101_arg36`, `t72_si_imbrique`, `t999_critique_g5` | **aucune sortie** (panique) | `DuplicateDefinition("f")` : `compiler_tout` appelé deux fois |

**Important : le helper `rose_affiche_bool` (`jit.rs`, anciennement ~9770-9781)
était déjà atteint et correct sur HEAD.** `rose/src/run.rs` (l'ancienne ligne
1616) rend déjà `Valeur::Booleen(b) → "vrai"/"faux"`. Les programmes qui
divergeaient affichaient déjà `vrai`/`faux` — mais avec la mauvaise **valeur**
(comparaison sur i64 tronqué/boxé). Le correctif « helper bool » proposé par le
préambule n'était donc ni nécessaire ni suffisant. La cible `141/0` a été atteinte
en corrigeant les quatre causes mesurées ci-dessous.

## 2. Causes exactes et correctifs

### 2.1 Double `define_function` → panique (4 programmes)

`compiler_principal` appelle `compiler_tout()` pour définir les fonctions avant
`$principal` ; `executer_source_analyse` appelle ensuite `compiler_tout()` une
**seconde fois**. L'ancienne garde

```rust
if self.foncs.contains_key(nom) && self.delegues.contains_key(nom) { continue; }
```

ne protégeait que l'intersection `foncs ∩ delegues`. Une fonction éligible mais
**non déléguée** (> 4 paramètres, ou paramètre `chaine` hors ABI) était donc
définie deux fois → `DuplicateDefinition` (`jit.rs:4082`).

**Correctif** : garde sur `self.foncs.contains_key(nom)` seule. La table
`Compile::Natif` est peuplée par la boucle POSTÉRIEURE à
`finalize_definitions`, qui parcourt tous les `eligibles` : aucune perte de
trampoline ni de performance.

### 2.2 Comparaisons sur valeurs boxées / grands littéraux (5 programmes)

Dans `bloc_compilable` → `sur_i64`, les opérateurs de comparaison renvoyaient
`true` **sans examiner leurs opérandes**. L'émetteur AST (`binaire`) compare
ensuite deux i64 bruts avec `icmp`, en ignorant le tag de boxage ; les grands
littéraux y sont parsés avec `unwrap_or(0)`. Le court-circuit `+`/`-` laissait
aussi passer `2^66 + 1` (exposant hors limite).

**Correctif** : propager la garde sur les opérandes des comparaisons et de
`+`/`-`. Tout littéral hors i64 ou exposant non borné force maintenant le repli
interpréteur (porte déjà en place, mais contournée). Aucun helper arithmétique
nouveau, aucune modification de l'émetteur.

### 2.3 Boucle nue à garde always-false → boucle infinie (`t224`)

`rir::boucle_nu` acceptait une boucle dont un slot gardé était initialisé par un
littéral hors de `±BOUCLE_NU_VALEUR_MAX` (2^40) — ici `$a = 2^59 - 3`. Le garde
de `emettre_boucle_nu` échouait donc toujours ; son repli `generic` sautait sur
le **corps** de la boucle, puis le saut arrière ramenait au test, où le même
garde échouait à nouveau : aucun octet produit, timeout.

**Correctif** : dans `rir::boucle_nu`, refuser la voie « boucle nue » dès qu'une
valeur initiale connue dépasse la borne prouvée par le garde.

### 2.4 Délégué : handles non restaurés (`t64`, `t72`)

`appeler_delegue` (interp.rs) convertissait TOUS les arguments i64 avec
`Valeur::z(b)`. Un paramètre `chaine`/`liste`/`table`/`rationnel` est un **handle**
(index dans `JIT_HANDLES`) : `cle_presente("x")` cherchait donc l'entier 0 dans
la table et rendait `faux`. Réciproquement, un délégué rendant une chaîne
(`klasse`) était ramené au bits 0, que l'appelant compilé lisait comme le handle 0
→ crash.

**Correctif** : rendre `jit_lire_handle` / `jit_allouer_handle` publics et
restaurer les valeurs handle à l'entrée et à la sortie de `appeler_delegue`,
sous `#[cfg(feature = "jit")]` (les shims WASM/autonome restent inchangés).

## 3. Preuve — parité JIT ↔ interpréteur : 141/141

```
$ bash briques/tests_jit_parite.sh ./rose/target/release/rose
JIT vs INTERPRETE: ok=141 diverg=0 ignore=0
```

Avant : `ok=131 diverg=10 ignore=0`. Après : `ok=141 diverg=0 ignore=0`.
Aucun écart arithmétique résiduel, aucun booléen affiché en `1`/`0`.

Non-régression complémentaire :

```
$ cargo test --release --manifest-path rose/Cargo.toml --bin rose
test result: ok. 330 passed; 0 failed; 4 ignored
```

Smoke CLI : `run`, `jit`, `interprete`, `latex --apercu` rendent la même sortie
sur `tests_selfhost/t200_cmp_big_litteraux.rose`. `ROSE_SANS_JIT=1` reste
fonctionnel (utilisé comme voie de comparaison par la sonde).

## 4. Harnais self-hosté avec oracle JIT (tâche 4)

Le harnais `scripts/verifier_parite_selfhost.sh` pose `ROSE_SANS_JIT=1` sur
l'oracle en dur. Un shim (`/tmp/opencode/rose_jit_oracle.sh`, hors dépôt) a
neutralisé cette variable pour mesurer l'oracle JIT. Résultat avec le moteur
self-hosté disponible (`/tmp/opencode/parite_build_h/moteur_complet.elf`) :

```
tests=141  CONFORMES=135  DIVERGENTS=3  BLOQUES=3
```

**Le résultat est STRICTEMENT IDENTIQUE avec l'oracle interprété** (`135/3/3`) :
passer l'oracle au JIT ne casse donc aucune parité. Les 3 DIVERGENTS
(`t104`, `t105` : surcharges refusées par Rust ; `t999` : `2/1` au lieu de `2`
dans le moteur self-hosté) et les 3 BLOQUES (`t55`, `t106`, `t107`) sont
**préexistants et propres au moteur self-hosté**, documentés dans l'en-tête du
harnais. Une tentative `--forcer-build` d'un moteur neuf a dépassé le délai
`timeout 900` du script (C0 `C0_141.elf` + composite `moteur_complet.rose`) ;
aucun second build C0 n'a été lancé (constraint « un seul build C0 à la fois »).

**Conclusion sur la tâche 4** : le « 141/141 » demandé n'est pas mesurable avec
le harnais self-hosté tel qu'il existe (son verdict inclut déjà 6 cas
historiques hors JIT) ; la preuve JIT demandée est la sonde dédiée
`briques/tests_jit_parite.sh`, qui rend bien `141/141` (`ok=141 diverg=0`).

## 5. Fichiers modifiés

- `rose/src/jit.rs` — garde anti-redéfinition, propagation `sur_i64`, handles publics.
- `rose/src/interp.rs` — restauration des handles dans `appeler_delegue`.
- `rose/src/rir.rs` — refus de `boucle_nu` hors borne initiale.

Aucune modification sous `compilateur/*.rose`. Aucun commit, aucun push.

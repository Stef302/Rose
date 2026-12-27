# Reprise du chantier « battre Rust » — 14/12/2026 (salve d'état des lieux)

Constat daté du 14/12/2026, worktree `fork-rose-0198-release`, branche
`fork/rose-0198-release`. Chaque chiffre ci-dessous est une MESURE rejouée sur
cette machine (banc `subq_perf`, oracle Rust 0.1.93 figé), pas une recopie.
Protocole : `taskset` cœur 15, échantillons entrelacés, médianes, sources salées
(nonce), caches RIR chauffés puis replis de résultat effacés, charge notée.

Ce document répond à trois questions : (1) où en était le travail repris,
(2) quel est l'état MESURÉ actuel par domaine, (3) ce qui plafonne réellement,
avec preuve — y compris une correction d'un constat périmé.

---

## 0. État trouvé à la reprise (travail partiel d'un agent mort)

L'agent précédent est mort (limite d'usage) en laissant un travail **non
commité et CASSÉ** dans `compilateur/moteur_complet.rose` :

1. **Renommages incomplets** : les *définitions* de 11 fonctions liste/table
   (`lst_empty`, `lst_len`, `lst_append`, `lst_get`, `tab_empty`, `tab_len`,
   `tab_get`, `tab_has`, `tab_cle_at`, `tab_set`, `tab_del`) avaient été
   renommées en `*_leg_*` (scaffolding pour un « registre d'objets natifs »,
   levier 2), mais **48 sites d'appel** utilisaient encore les anciens noms,
   devenus undefined. La source ne compilait pas.
2. **Retrait accidentel de code committed** : les branches AOT-RUN exactes de
   `+` et `-` (commit `a7b1bf7`, « + et - exacts en AOT ») avaient été supprimées
   (17 occurrences de `lbigA/lfinA/lbigS/lfinS` → 0). Régression mesurée.

**Action** : `git checkout HEAD -- compilateur/moteur_complet.rose`. Le diff
perdu est conservé hors dépôt (`/tmp/opencode/agent_mort_moteur.diff`,
`…moteur_complet.rose.broken`). Aucune autre fichier du moteur n'était cassé ;
les autres fichiers modifiés du worktree (`calculatrice/*`, `jardins/menus.rose`,
`compilateur/cli_rose.rose`, `repl_rose.rose`, `pe_stub_ressources.rose`, icônes,
`scripts/icone_pe.py`) appartiennent à d'autres chantiers (Mini Rose / menus
animés / PE Windows) et n'ont PAS été touchés.

**Levier 2 déjà fusionné ailleurs** : le gabarit « boucle canonique native +
cadre par fonction » que l'agent tentait via `moteur_complet.rose.rej` est
déjà dans HEAD — commit `fd6cab4` (« boucle canonique native +9,5 %, cadre par
fonction 9 232 → 1 616 o », `g5_essai_boucle`/`g5_layout`/`g5_lay_v`). Le `.rej`
est un artefact périmé d'un `patch` résolu le 12/12, pas un travail en attente.

---

## 1. Mesure fraîche du banc (avant/après = même moteur : le revert restaure HEAD)

Moteur de référence : `moteur_c2.elf` (build 14/12 08:36, source = HEAD moins le
primitives `tas_allouer` du commit `49d2ef2`, **non utilisée par aucun domaine du
banc**). Oracle : `rose/target/release/rose` 0.1.93. Salve du 14/12 ~22:11,
load1 ≈ 5 (machine plus calme que la salve du matin, load ≈ 9).

| domaine | N | Rust (s) | Rose c2 (s) | ratio | RSS Rose | verdict |
|---|---:|---:|---:|---:|---:|---|
| appel | 4000 | 0,0066 | 0,0063 | **0,95** | 11 Mio | bat Rust |
| liste | 500 | 0,0061 | 0,0061 | **0,99** | 11 Mio | parité/bat |
| recursif | 100 | 0,0040 | 0,0042 | 1,05 | 11 Mio | ~parité |
| boucle | 20000 | 0,0032 | 0,0037 | 1,13 | 11 Mio | proche |
| table | 300 | 0,0070 | 0,0085 | 1,21 | 11 Mio | proche |
| fibiter | 50000 | 0,0028 | 0,0040 | 1,40 | 11 Mio | derrière |
| chaine | 10000 | 0,0047 | 0,0253 | **5,44** | 48 Mio | loin (O(n²)) |
| exact | 1500 | 0,0220 | 0,1664 | **7,55** | 219 Mio | loin (repli) |

Lecture honnête : les ratios du journal du matin (`boucle 1,09`, `fibiter 1,51`,
`exact 41,4`) étaient gonflés par la charge (load ≈ 9). Sur machine calme,
`appel` et `liste` sont déjà **≤ 1**, `recursif`/`boucle`/`table` sont à la
parité dans le bruit. Les vrais écarts structurels sont `fibiter`, `chaine`,
`exact` et Levenshtein (§ 3).

Surcharge fixe mesurée séparément (programme minimal `>> "x"`, 7 tirages) :
Rose c2 **0,90 ms** contre Rust **1,07 ms** — le démarrage du moteur auto-hébergé
est déjà plus rapide que celui de l'oracle. Pour `boucle` (1,8 ms au total),
~0,9 ms est cette surcharge fixe et ~0,9 ms le calcul ; le calcul natif pur
(ELF direct) est 3 à 7× plus rapide que Rust (constat `AOT_RUN.md` § 4).

---

## 2. Correction d'un constat périmé : les listes imbriquées EXISTENT

`LEVIERS_BLOQUES.md` § 1 (commit `76aee4f`, 14/12 08:42) conclut que le levier 2
est « impossible sous cette contrainte » car « `liste<liste<T>>` n'existe pas ».
**Ce constat est périmé** : le commit `75caa43` (13/12, « listes imbriquées,
identité de liste ») — ancêtre de HEAD — a ajouté les listes imbriquées.
Vérifié au moteur `moteur_c2.elf` (sorties réelles) :

| forme testée | résultat mesuré |
|---|---|
| `$x = [[1,2],[3]]` puis `chaine($x[0])` | `[1, 2]`, rc=0 — **marche** |
| `inserer($t,"a",[1,2,3])` puis `chaine($t["a"])` | `[1, 2, 3]`, rc=0 — **marche** |
| `joindre($t["a"], 2)` (liste sortie d'une table) | `erreur — joindre: une liste est attendue, reçu ?` — **bloqué** |

Donc : ranger et relire des listes imbriquées fonctionne ; la seule limite
restante est qu'une valeur **sortie d'une table** est typée `?` et les opérations
de liste la rejettent. Le levier 2 n'est donc plus « bloqué par le langage » de
manière générale — il reste bloqué **dans sa forme « registre via table »**.

---

## 3. Ce qui plafonne réellement, avec preuve

### 3.1 Levenshtein et `exact` : le verrou est le REPLI, pas les listes

Constat clé qui recadre la mission : pour Levenshtein, le **chemin natif est déjà
0,24× Rust** (`LEVIERS_BLOQUES.md` § 3 : ELF natif direct 0,0977 s contre
0,4195 s Rust). Les ×1022 mesurés viennent de ce que `run` **se replie sur
l'interpréteur** dès que le produit de l'LCG dépasse 2^60
(`$x = ($x * 1103515245 + 12345) % 2147483648`, produit jusqu'à ~2,37·10^18 >
2^60 ≈ 1,15·10^18 ; la garde AOT de `*` rejette au-delà de ±(2^60−1) car un
entier natif est tagué `n<<3`). Une fois replié, TOUT le programme tourne en
interprété, où `lst_append` recopie la liste et `lst_get` balaye (O(n²)/O(n³)).

Preuve fraîche (sonde 60 caractères, `moteur_c2.elf`) : même un petit
Levenshtein consomme **178 Mio de RSS** et déclenche le repli (scripts
`aotbail_v1_*` présents) — la mémoire des listes-chaînes retenues par l'arène
sans libération.

**Conclusion honnête** : « valeurs de liste mutables » (levier 2) NE ferait PAS
battre Rust sur Levenshtein, car le problème n'est pas la représentation des
listes mais le repli. Il faudrait soit (a) une **multiplication multi-limbes
native** pour que Levenshtein/`exact` restent natifs (alors 0,24×), soit
(b) accélérer les listes de l'*interpréteur* (levier 2), ce qui resterait
interprété donc plus lent que le natif. (a) est la voie qui bat Rust ; c'est un
chantier de représentation/émetteur, pas un correctif local.

### 3.2 `chaine` : concaténation O(n²) du runtime natif

`$s = $s + "x"` recopie la chaîne entière à chaque `+` (déjà optimisé octet →
8 octets par `g5_emit_cat`, `AOT_RUN.md` § 3). RSS 48 Mio pour 10 000
concaténations (arène sans récupération). Le verrou est la représentation
« chaîne = texte sérialisé immutable » ; le corriger exige une rope ou un
tampon croissant (levier 4), chantier de représentation.

### 3.3 `fibiter`, `boucle`, `table` : surcharge fixe + micro-coût

Ces domaines sont à la parité ou peu derrière. `fibiter` (1,40) paie le modulo
gardé (`%` AOT : test d'étiquette, division par zéro, ajustement plancher) sur
50 000 tours ; la boucle canonique rapide (`fd6cab4`) est déjà active. Gains
attendus : marginaux, sans changer de classe.

---

## 4. Dette d'auto-hébergement (chaîne encore en Rust) — notée, non migrée

Le moteur d'exécution est auto-hébergé : `compilateur/moteur_complet.rose` est
la source AUTORITATIVE, compilée par le compilateur natif C0
(`C0-0198-rir-to-elf.elf`, RIR → ELF aarch64) en `moteur.elf`. Le produit livré
est produit par Rose/C0, pas par Rust (`REFERENCE_RUST.md`).

Parties de la chaîne **encore en Rust** (dette, à migrer plus tard) :

1. **Setup Velopack** : `rose/src/lib.rs`, `setup_gui.rs`, `setup_core.rs`,
   `velopack.rs`, `assets_installeur.rs`, `assoc_windows.rs`, `console_win.rs`,
   `paint.rs`, `png.rs`, `inflate.rs`, `demarrage.rs` — crate Rust résiduelle,
   buildable (`cargo check --release --bin rose-setup`), utilisée par la chaîne
   d'installation/mise à jour Windows.
2. **Bootstrap C0** : C0 est un artefact pré-construit ; ce qui le construit à
   son tour (amorçage initial) relève encore d'outils Rust/historiques.
3. **Oracle de parité** : le binaire Rust `rose/target/release/rose` sert
   d'oracle dans les bancs (référence de parité), pas comme produit livré.

Aucune migration n'est faite ici (hors périmètre de cette salve d'état des
lieux) ; c'est explicitement signalé comme dette.

---

## 5. Ce qui reste pour « battre Rust en tout point » (roadmap honnête)

Par ordre d'impact mesuré, tous sont des chantiers de représentation/émetteur :

1. **Multiplication multi-limbes native G5** (débloque `exact` 7,55→~1 et
   Levenshtein 1022→0,24 en évitant le repli). C'est LE levier qui ferait passer
   Levenshtein et `exact` sous 1,0. Coût : émetteur + représentation bigint
   native (l'interpréteur a déjà `bigint_rose.rose`, Karatsuba).
2. **Rope / tampon croissant pour les chaînes** (débloque `chaine` 5,44→~1).
   Levier 4 ; bute sur la même limite « valeur sortie de table typée `?` » pour
   le registre de morceaux, mais une arène plate + longueur mémorisée est
   implémentable (`LEVIERS_BLOQUES.md` § 2).
3. **Réduction de la surcharge fixe** (~0,9 ms) : beneficeie à tous les domaines
   « proches » (boucle/table/fibiter), mais le démarrage auto-hébergé est déjà
   plus rapide que Rust ; gains de classe faible.

Les domaines `appel` (0,95) et `liste` (0,99) sont déjà à ou sous la parité.

---

## 6. Reproduction

```sh
# banc (oracle Rust + moteur c2), domaines rapides :
cd /tmp/opencode/subq_perf
ENGINES=rust,c2 ENG_c2=/tmp/opencode/subq_build1/moteur_c2.elf REPS=6 PIN=15 \
  python3 harness.py boucle appel liste chaine table recursif fibiter exact

# sonde listes imbriquées (moteur c2) :
echo '$x = [[1,2],[3]]
>> chaine($x[0])' > /tmp/t1.rose
/tmp/opencode/subq_build1/moteur_c2.elf run /tmp/t1.rose t1   # -> [1, 2]
```

Aucun commit de performance dans cette salve : le revert restaure HEAD (déjà
commité), et aucun gain mesuré n'a été produit — les verrous (`exact`,
Levenshtein, `chaine`) sont des chantiers de représentation au-delà d'une session.
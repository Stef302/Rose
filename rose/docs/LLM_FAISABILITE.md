# Faisabilité d'un vrai LLM en Rose pur — exploration bornée

**⚠️ CECI EST UNE EXPLORATION, PAS UN LLM FONCTIONNEL.**

Le prototype `briques/ia/llm_mini.rose` démontre que le **mécanisme**
d'attention (plongements de tokens, Q/K/V, produit scalaire mis à l'échelle,
softmax stable, masque causal, agrégation, tête de sortie, descente sur la tête)
**tourne en Rose pur**, en virgule fixe entière exacte. Il ne produit **aucun
texte utile** : son vocabulaire a 4 tokens, son corpus 16 tokens, sa dimension
est 8, une seule tête, une seule couche. La « génération » est une distribution
sur 4 tokens pour un motif répété `0 1 2 3 0 1 2 3 …`.

Aucun poids n'a été téléchargé ni lu. Aucun modèle HuggingFace n'a été touché.
Aucun `.rs` n'a été modifié. Aucun build C0, aucun PE, aucune ressource lourde
n'a été prise (les autres agents ont la priorité sur le verrou C0).

## 1. Fichiers livrés

| Fichier | Rôle |
|---|---|
| `briques/ia/llm_mini.rose` | prototype : arithmétique fixe, exp/softmax, modèle, attention causale 1 tête, tête de sortie, entraînement de la tête, persistance |
| `briques/tests_llm_mini.rose` | **44 cas**, tous verts (attention, softmax, propagation, déterminisme, causalité, entraînement, persistance) |
| `briques/ia/demo_llm_mini.rose` | mesures réelles sur l'oracle, comparaison avec le MLP de `reseau.rose` |
| `scripts/verifier_llm_mini.sh` | protocole reproductible (oracle, 44 tests, démo, point fixe, absence de `.rs`/poids) |
| ce document | verdict et cause technique exacte |

## 2. Oracle et précautions de mesure

Oracle = `docs/telechargements/rose-aarch64-linux`, **Rose 0.1.73**
(`version` renvoie `Rose 0.1.73 — langage de programmation en français…`).
C'est le moteur Rust de référence ; « temps sur l'oracle » = temps mesuré avec
`millisecondes()` dans ce binaire, pas une spéculation.

**Piège JIT mesuré dans cette version.** Le JIT écrit les arguments *calculés*
d'un appel de fonction imbriquée dans les variables de l'appelant. Reproductible
minimalement (sans `importer`) :

```rose
fn interieur(a: entier, b: entier) -> entier {
  $x = a ; $y = b ; retour $x * $y
}
fn exterieur(a: entier, b: entier) -> entier { retour interieur(a * b, 100000) }
$alpha = [0]
$beta  = [0]
$gamma = [0]
$z = exterieur(99610, 99610)
```

| Mode | `$alpha` | `$beta` | `$gamma` |
|---|---|---|---|
| JIT (défaut) | `9922152100` (= `a*b`) | `100000` | `9922152100` |
| `ROSE_SANS_JIT=1` | `[0]` | `[0]` | `[0]` |

Conséquence : avec le JIT, `lm_softmax` lisait une case sentinelle comme donnée
et renvoyait `[0, …]` ; les tests et la démo tournent donc **en interprète
pur** (`ROSE_SANS_JIT=1`), comme le protocole déjà en place
`briques/ia/valider.sh`. Ce n'est pas un bug du prototype : c'est une propriété
mesurée de l'oracle 0.1.73 qui doit être connue avant toute mesure Rose.

## 3. Ce qui fonctionne (preuves de sortie)

Sortie réelle de `ROSE_SANS_JIT=1 <oracle> briques/tests_llm_mini.rose` :

```
OK 24 scores longueur
OK 25 scores masques
OK 26 poids masques nuls
OK 27 poids somme ~ E
OK 32 causal: futur ignore
OK 33 causal: present pris
OK 36 distribution somme ~ E
OK 39 apprentissage progresse
OK 41 apprentissage deterministe
OK 43 chargement exact
TESTS LLM MINI VERTS : 44/44 cas
```

Sortie réelle de `ROSE_SANS_JIT=1 <oracle> briques/ia/demo_llm_mini.rose` :

```
=== llm_mini : faits mesurés ===
modele entiers=258 octets_i64=2064
vocab=4 dim=8 tetes=1 corpus=16 tokens
inf_1pos_ms=18 dist=[25441, 27128, 24355, 23075]
inf_corpus_ms=142 correct=2/15
train_100pas_ms=15103
correct_avant=2 correct_apres=8
exp_0=100000 exp_-1=36738
softmax_shift_invariant=vrai
sauvegarde=vrai chemin=/tmp/opencode/llm_mini_modele.txt
mlp_entiers=112 octets_i64=896
mlp_15passes_ms=8 sortie=[56455, 28189, 51837, 24739]
=== fin mesures ===
```

### Résumé des mesures

| Mesure | Valeur mesurée |
|---|---|
| Taille du modèle | **258 entiers** = 2 064 octets en i64 ; 1 634 octets sérialisés en texte |
| Inférence, 1 position | **18 ms** |
| Inférence, 15 prédictions | **142 ms** (≈ 9,5 ms/position) |
| Entraînement tête, 100 pas | **15 103 ms** |
| Précision du corpus avant/après | **2/15 → 8/15** (la tête apprend, Q/K/V restent gelés) |
| MLP équivalent (`reseau_creer([8,8,4])`) | 112 entiers = 896 octets ; 15 passes en **8 ms** |
| Rapport de coût attention / MLP | **≈ 17,8× plus lent** sur 15 passes |

Le MLP est plus petit et ~18× plus rapide : l'attention a un coût
quadratique en longueur de contexte (`T²`) que le MLP n'a pas.
Ces temps sont des mesures uniques sur l'oracle (deux passages ont donné
17/18 ms pour 1 position, 141/142 ms pour 15, 15 103/15 374 ms pour
l'entraînement) : les ratios, pas les millisecondes, sont significatifs.

La sortie des 44 tests est **octet-pour-octet identique entre deux
exécutions** : 45 lignes, md5 `e33bec5703844bf96a82a128ba7f27a7` des deux
côtés (`cmp` = 0).

## 4. Virgule fixe : précision mesurée

Représentation : `X = x * E`, `E = 100000`. `lm_mul(a,b) = a*b ÷ E`
(troncature vers zéro, signe normalisé). `lm_exp(x)` pour `x ≤ 0` est
`(1 + x/256)^256` par 8 carrés entiers — aucune primitive `exp`, aucun
flottant natif.

| `x` | fixe `lm_exp(x·E)` | `exp(x)·E` exact | erreur absolue | erreur relative |
|---|---:|---:|---:|---:|
| 0 | 100000 | 100000,00 | 0,00 | 0 |
| −0,5 | 60612 | 60653,07 | −41,07 | 4,1·10⁻⁴ |
| −1 | 36738 | 36787,94 | −49,94 | 5,0·10⁻⁴ |
| −2 | 13427 | 13533,53 | −106,53 | 1,1·10⁻³ |
| −4 | 1774 | 1831,56 | −57,56 | 5,8·10⁻⁴ |
| −8 | 29 | 33,55 | −4,55 | 4,5·10⁻⁵ |
| −16 | 0 | 0,01 | −0,01 | ~0 |

Erreur maximale mesurée **< 0,11 %** sur `[−16, 0]`. En dessous de −16,
l'exponentielle sous-écoule sous `1/E` et devient 0 — ce qui est sans
conséquence pour un softmax (ces poids devaient être négligeables).

Stabilité du softmax : avec des scores `[0, 50000, −30000, 10000]`, ajouter
`60000` à **tous** les scores donne exactement la même distribution
(écart maximal **0** unité sur deux séries de tests). La soustraction du max
garantit l'invariance par translation, donc pas de débordement.

Limite de précision : la somme des poids normalisés vaut `E − δ` avec
`0 ≤ δ ≤ nombre_de_classes` (une troncature par classe) : 99 997 observés
sur 4 classes, 99 998 sur 16. C'est déterministe et reproductible, mais
ça interdit d'enchaîner des couches sans renormaliser.

## 5. Ce qui manque pour un LLM complet

### 5.1 Mémoire (ordre de grandeur, pas une mesure)

| Poste | Estimation |
|---|---|
| GPT-2 small, 117 M paramètres × 8 octets | **936 Mo** de poids |
| Cache KV, 12 couches × 2048 tokens × 768 × 2 × 8 octets | **302 Mo** par séquence |
| Prototype ici | 2 064 octets |

La mémoire de cette machine n'est pas le blocage physique premier : ce qui
manque, ce sont les **poids entraînés** (interdits de téléchargement ici) et
le **temps de calcul**.

### 5.2 Données et tokenisation

- Le corpus intégré fait **16 tokens** d'un motif périodique. Un LLM exige
  des milliards de tokens, un tokenizer (BPE/WordPiece), un vocabulaire de
  32 000 à 100 000 entrées et un jeu d'entraînement. Rien de tout cela
  n'existe dans le dépôt, et l'ajout de poids externes est explicitement
  interdit dans ce chantier.
- Le prototype n'a **aucune idée du langage** : les tokens sont des entiers,
  les plongements sont générés par LCG, pas appris.

### 5.3 Temps — la cause technique exacte

Le prototype fait ≈ **3 400 multiplications fixes par position** (mesuré :
9,5 ms/position, soit ≈ **2,8 µs par multiplication** en interprète Rose).
Rose n'a pas de tenseur, pas de noyau matriciel vectorisé, pas de
FMA, pas de parallélisme de données ; chaque `lm_mul` est un appel de
fonction avec division entière.

Projection pour GPT-2 small (12 têtes, `d_modèle=768`, `d_tête=64`,
contexte 2 048) : environ **2,4·10⁹ multiplications par token**
(projections Q/K/V + scores + agrégation). Au rythme mesuré de 2,8 µs :

> **≈ 6 750 s, soit ≈ 1,9 heure par token généré.**

⚠ Cette projection est un **constat daté du 29/11/2026**, calculé sans cache
KV et avant les accélérations des §9–§11. Ce n'est **pas une mesure courante**
et elle ne doit pas être recitée comme telle : voir le §11.4.

Même en supposant un JIT 10× plus rapide (et en ignorant son bug d'arguments
imbriqués ci-dessus), on resterait à ~11 minutes par token. Ce n'est pas un
problème d'optimisation marginale : c'est l'**absence de primitive de calcul
tensoriel** dans le langage. Un LLM « utile » ici demanderait d'abord
d'ajouter au moteur un type tenseur et des noyaux vectorisés — ce qui sort
du périmètre (aucun `.rs` modifié).

### 5.4 Entraînement incomplet

Seule la **tête de sortie** (`Wout`, 32 poids) est entraînée. `Wq`, `Wk`,
`Wv` et les plongements restent fixes. La rétropropagation à travers
le softmax et l'attention (gradient de `q·k/√d` et de la normalisation)
n'est pas implémentée : c'est le véritable obstacle algorithmique pour
passer de la démonstration mécanique à un modèle appris.

### 5.5 Autres manquants

- Multi-têtes (une seule tête ici, `d = 8`) ;
- couches empilées, résidus, LayerNorm, dropout ;
- tokenisation et détection de fin de séquence ;
- échantillonnage (température, top-k) — seul `argmax` est implémenté ;
- précision supérieure à 1/100 000 sans grossir les entiers ;
- lots (batch) et parallélisme.

## 6. Ce que cette exploration PROUVE et ce qu'elle NE PROUVE PAS

**Prouve :** Rose sait exprimer, de façon déterministe et sans flottant,
tout le chemin d'un transformeur minimal : embedding → QKV → score mis à
l'échelle → softmax stable → masque causal → contexte → logits →
distribution → descente de gradient sur une tête. 44 tests verts sur
l'oracle, sorties octet-pour-octet reproductibles.

**Ne prouve pas :** qu'un LLM utile peut tourner dans ce dépôt. Le passage
du prototype au modèle réel bute sur trois murs mesurés ou quantifiés :
(absence de noyaux tensoriels → projection datée du 29/11, non mesurée, voir
§11), (absence de corpus
et de poids entraînés, téléchargement interdit), (rétropropagation
incomplète à travers l'attention).

## 7. Reproduction

```bash
cd /tmp/opencode/v35llm
R=./docs/telechargements/rose-aarch64-linux
$R version
$R verif briques/ia/llm_mini.rose
$R verif briques/tests_llm_mini.rose
ROSE_SANS_JIT=1 $R briques/tests_llm_mini.rose | tail -1
ROSE_SANS_JIT=1 $R briques/ia/demo_llm_mini.rose
bash scripts/verifier_llm_mini.sh
```

Point fixe de l'émetteur, exigé inchangé (deux voies consécutives) :

```bash
$R rir compilateur/emetteur.rose | md5sum
$R rir compilateur/emetteur.rose | md5sum
```

Attendu deux fois : `b3ed9262dd54776a6dbd07bc12368d0e` (263 520 octets).
Ce chantier ne touche ni à `compilateur/emetteur.rose`, ni au moteur Rust.

## 8. Verdict

**Faisabilité du mécanisme : démontrée.** **Faisabilité d'un LLM fonctionnel
ici : non, dans l'état actuel du langage et sous les contraintes du chantier.**
La cause technique exacte n'est pas la virgule fixe (erreur < 0,11 %, softmax
stable) mais l'**absence d'opérations tensorielles vectorisées** : ~2,8 µs
par multiplication entière en interprète → ~1,9 h/token projeté pour un
GPT-2 small, avant même de parler des poids et du corpus absents.

## 9. Addendum du 30/11/2026 — cache Q/K/V mesuré, JIT re-vérifié

Toutes les valeurs ci-dessous sont des **mesures du 30/11/2026** rejouées sur
`./rose/target/release/rose` (binaire présent, étiquette 0.1.93), en
`ROSE_SANS_JIT=1` sauf indication. Elles remplacent les constats datés du
29/11 pour ce qui concerne la vitesse du prototype.

### 9.1 Bug JIT des appels imbriqués : corrigé, mais un autre subsiste

La reproduction minimale du §2 (`exterieur(a*b, 100000)`) donne maintenant
`[0] [0] [0]` **avec et sans JIT** : l'écrasure des variables appelantes est
corrigée dans le binaire présent. En revanche le banc LLM complet échoue
encore sous JIT (`index sur une valeur qui n'est pas une liste`) alors qu'il
passe **44/44** en interprète. Le protocole `ROSE_SANS_JIT=1` reste donc
obligatoire pour ce chantier — mais pour une raison différente de celle
documentée le 29/11.

### 9.2 Ce qui a été intégré

`briques/ia/llm_mini.rose` expose désormais un cache Q/K/V exact :

- `lm_cache_creer(m, toks, n)` — calcule les 3 projections de chaque token
  **une seule fois** (vecteur plat `[sentinel, Q, K, V]`, 384 entiers pour
  vocab=4, dim=8, n=16) ;
- `lm_attn_cache(m, n, t, c)` / `lm_dist_cache(...)` — attention et
  distribution à partir du cache, avec le même ordre d'opérations entières ;
- `lm_correct_cache(...)` / `lm_entrainer_cache(...)` — inférence et
  entraînement de la tête sans recalcul des projections.

Les fonctions historiques restent intactes : aucun appel existant n'est cassé,
et le banc 44/44 est toujours vert.

### 9.3 Preuve d'égalité et gains (mesurés)

`briques/ia/demo_llm_cache.rose` vérifie l'égalité **exacte** sur des listes
d'entiers : distributions sur les 15 positions, nombre de prédictions justes,
et modèle complet après 10 **et** 100 pas d'entraînement. Tout est `1` / `vrai`.

| Mesure | Avant | Avec cache | Gain |
|---|---:|---:|---:|
| 15 prédictions | 135 ms | **24 ms** | ×5,6 |
| 100 pas d'entraînement | 15 076 ms | **2 627 ms** | ×5,7 |
| 1 position (constat 29/11) | 17 ms | — | — |

### 9.4 Ce qui reste vraiment manquant

Le gain vient d'une **réutilisation des calculs**, pas d'un noyau tensoriel :
chaque multiplication reste un appel Rose avec division entière. La
projection « ~1,9 h/token » du §5.3 était un ordre de grandeur **sans cache
KV**, calculé à partir de 2,8 µs/multiplication ; elle n'est pas une mesure
d'un LLM et ne doit pas être recitée comme un fait courant. La limite
structurelle identifiée reste l'absence de type tenseur et de noyaux
vectorisés/FMA dans le moteur. Prochaine étape mesurable : un opérateur de
produit scalaire sur vecteurs i64 avec accumulation i128 exposé comme
primitive Rose, puis re-mesure du prototype — **avant** toute discussion de
poids externes, qui restent interdits dans ce chantier.

## 10. Addendum du 30/11/2026 — entraînement sans copie de modèle (×6,9 mesuré)

### 10.1 Baseline reproductible (AVANT modification)

`briques/ia/demo_llm_cache.rose`, `ROSE_SANS_JIT=1`, 7 exécutions complètes,
médianes (min–max) relevées dans `/tmp/opencode/llm_bench_ab.txt` :

| Mesure | Médiane | Min | Max |
|---|---:|---:|---:|
| 15 prédictions, sans cache | 136 ms | 135 | 137 |
| 15 prédictions, cache Q/K/V | 23 ms | 23 | 24 |
| 100 pas, sans cache | 15 069 ms | 15 058 | 15 133 |
| 100 pas, cache Q/K/V | 2 624 ms | 2 622 | 2 635 |

Golden capturé avant modification : 15 distributions complètes, modèle après
10 pas, modèle après 100 pas (fichier `/tmp/opencode/llm_golden_avant.txt`,
3 866 octets). Empreintes entières `Σ (k+1)·modèle[k]` : **−42 410 236**
après 10 pas, **−37 248 336** après 100 pas ; empreinte des 15 distributions :
**3 673 766**.

### 10.2 Changement structurant (une seule optimisation)

Le coût dominant de `lm_entrainer_cache` n'était pas le produit scalaire mais
les **copies de listes** : 32 appels à `lm_set` sur le modèle entier (258
entiers) à chaque pas, soit 8 256 copies, plus 480 copies de 32 entiers pour
le gradient. Nouvelles fonctions, ajoutées **sans toucher aux anciennes** :

- `lm_set_bloc(lst, off, vals)` — remplace un bloc en reconstruisant la liste
  **une seule fois** (258 copies au lieu de 8 256 par pas) ;
- `lm_ctx_cache(...)` — calcule les 15 contextes attentionnels **une fois**.
  Ils ne dépendent que de Q/K/V (figés) et du corpus, jamais de la tête
  `Wout` entraînée ;
- `lm_logits_plate(...)` — logits lus directement dans le contexte plat ;
- `lm_entrainer_opt(...)` — gradient construit une seule fois (un terme par
  `(t,v,j)`, sommé dans l'ordre `t` croissant comme dans la référence), puis
  mise à jour de la tête en un seul passage.

L'arithmétique est **la même** : mêmes `lm_mul(err, ctx)`, mêmes termes, même
ordre des sommes sur `t`. Aucun poids, aucune primitive Rust, aucune
approximation. Aucune sémantique modifiée.

### 10.3 Preuve d'égalité et gains (mesurés)

`briques/ia/demo_llm_opt.rose` vérifie à chaque exécution :

- `set_bloc_correct=vrai` ;
- `dist_fp=3673766` = empreinte golden d'avant optimisation ;
- `modele10_opt_egal_cache=vrai` **et** empreinte −42 410 236 ;
- `modele100_opt_egal_cache=vrai` **et** empreinte −37 248 336 ;
- `egalite_totale=1` (sortie `quitter(9)` sinon).

Le golden complet rejoué après modification est **octet pour octet identique**
à celui d'avant (`diff -u` sur 3 866 octets). Le banc conservé : **44/44**.

Mesures entrelacées A/B, 7 séries, médianes :

| Mesure | Médiane | Min | Max |
|---|---:|---:|---:|
| 15 prédictions, cache (contrôle) | 23 ms | 23 | 24 |
| 15 prédictions, démo opt | 23 ms | 23 | 24 |
| 100 pas, cache (contrôle, n=14) | 2 649,5 ms | 2 631 | 2 680 |
| **100 pas, optimisé** | **384 ms** | 380 | 386 |

Gain médian : **×6,9** sur l'entraînement par rapport au cache Q/K/V, et
**×39,4** par rapport à la version sans cache. L'inférence est **inchangée**
(23 ms) : cette optimisation cible l'entraînement, pas la propagation.

### 10.4 Ce qui reste bloqué — état honnête

- Ce prototype **n'est toujours pas un LLM fonctionnel** : vocab 4, dim 8,
  une tête, 16 tokens, entraînement de la tête seulement (Q/K/V restent
  figés). Aucun texte utile n'est produit.
- Le JIT reste inutilisable sur ce banc (échec « index sur une valeur qui
  n'est pas une liste ») : toutes les mesures ci-dessus sont faites avec
  `ROSE_SANS_JIT=1`.
- Le gain vient d'une **réorganisation des calculs dans le langage**, pas
  d'un noyau tensoriel. Chaque multiplication reste un appel Rose avec
  division entière. Le moteur n'a toujours ni type tenseur, ni noyau
  vectorisé/FMA, ni accumulation i128 exposée à Rose.
- La projection « ~1,9 h/token » du §5.3 (et rappelée au §8) était un ordre
  de grandeur **daté, sans cache KV**, déduit de 2,8 µs/multiplication.
  **Ce n'est pas une mesure courante et ne doit pas être recité comme un
  fait.** Les seuls faits mesurés aujourd'hui sont les tableaux ci-dessus.
- Poids/modèles externes, Rust dans le moteur et publication git restent
  hors périmètre.

### 10.5 Reproduction

```bash
cd /home/clausake/Stefan/ROSE
./rose/target/release/rose verif briques/ia/llm_mini.rose
./rose/target/release/rose verif briques/ia/demo_llm_opt.rose
ROSE_SANS_JIT=1 ./rose/target/release/rose briques/tests_llm_mini.rose | tail -1   # 44/44
ROSE_SANS_JIT=1 ./rose/target/release/rose briques/ia/demo_llm_cache.rose        # contrôle
ROSE_SANS_JIT=1 ./rose/target/release/rose briques/ia/demo_llm_opt.rose          # preuve + gain
```

## 11. Addendum du 30/11/2026 (fin de journée) — voie rapide exacte

### 11.1 Protocole de mesure

Binaire `./rose/target/release/rose` (Rose 0.1.93), `ROSE_SANS_JIT=1` dans
**un seul processus** : `AVANT` est la copie gelée du commit `7020d49`
(`briques/ia/llm_mini_avant.rose`, fonctions préfixées `lb_`, aucune
modification d'arithmétique), `APRÈS` est la voie rapide du §11 de
`briques/ia/llm_mini.rose`. Neuf séries A/B **entrelacées**, médianes et
min–max calculées dans la démo elle-même. Sortie complète conservée dans
`/tmp/opencode/llm_demo_rapide.txt`. Le JIT reste inutilisable sur ce banc.

### 11.2 Ce qui a changé — aucune valeur modifiée

Quatre économies, toutes vérifiées entier pour entier :

1. `lm_div` / `lm_mul` utilisent la division entière `÷` avec normalisation
   de signe au lieu de `partie_entiere(a / b)` sur un rationnel exact.
   Équivalence vérifiée sur **1 002 001 paires** dans
   `/tmp/opencode/llm_probe.rose`, puis re-vérifiée dans la démo et le banc.
2. `lm_cache_vite` calcule `x(token) = emb + pos` **une fois par token**
   (au lieu de 3 × 8 fois) et indexe les matrices directement, sans appels
   `lm_w` / `lm_emb` dans la boucle interne. Le format du cache reste
   `[sentinel, Q(0..n-1), K(0..n-1), V(0..n-1)]`, 384 entiers.
3. `lm_attn_vite` ne calcule **aucun score masqué** (ceux-ci valaient
   `-100000000` de toute façon) et n'accumule aucun produit de poids nul.
   L'ordre des sommes sur `s <= t` est inchangé.
4. `lm_softmax_vite` fusionne exponentielle et normalisation, court-circuite
   les exponentielles saturées à 0 (écart au max `<= -1600000`) et sort dès
   qu'un carré devient nul. Chaque `lm_mul` et chaque troncature restent
   identiques à ceux de `lm_softmax`.

Les fonctions historiques des §0–§10 restent présentes et servent de
référence. Aucun poids, aucun `.rs`, aucun résultat simulé.

### 11.3 Preuve d'égalité (sortie réelle de la démo)

```
div_ancienne_egalite=vrai divergences=0
cache_egal=vrai cache_entiers=384
dist_egale_15positions=1 dist_fp=3673766 dist_fp_attendu=3673766
correct_ref=2 correct_vite=2
modele10_ref_egal_vite=vrai modele10_opt_egal_vite=vrai fp10=-42410236
modele100_opt_egal_vite=vrai fp100=-37248336
egalite_avant_apres_cache_dist_modeles=1
egalite_totale=1
```

`egalite_avant_apres_cache_dist_modeles=1` compare la voie rapide à la copie
gelée du commit `7020d49` : cache, 15 distributions et modèles après 10 et
100 pas sont identiques entier pour entier aux valeurs d'**avant toute
optimisation**. Le banc est passé de **44/44 à 57/57** : 13 cas ciblés
(`briques/tests_llm_mini.rose` 45–57) couvrent l'équivalence de `lm_div`,
le cache vite, la softmax vite et son masque saturé, les 15 distributions,
les logits, la causalité, les modèles 10/100 pas et leurs empreintes.

### 11.4 Gains mesurés (9 séries entrelacées, médianes et min–max)

| Mesure | AVANT (commit 7020d49) | APRÈS (voie rapide) | Gain médian |
|---|---:|---:|---:|
| 15 prédictions | 23 ms (23–24) | **5 ms** (4–5) | **×4,6** |
| 100 pas d'entraînement | 383 ms (381–386) | **188 ms** (188–189) | **×2,0** |

Décomposition constatée le même jour : la seule correction de `lm_div`
amenait déjà les anciennes fonctions à 13 ms / 208 ms ; la voie rapide
ajoutait ensuite ×2,6 sur l'inférence et ×1,11 sur l'entraînement par
rapport à cet état intermédiaire. Ces deux niveaux sont des **constats
datés** sur ce prototype, pas des propriétés du langage.

### 11.5 Ce qui reste bloqué — état honnête

- Le prototype **n'est toujours pas un LLM fonctionnel** : vocabulaire 4,
  dimension 8, une tête, 16 tokens, entraînement de la tête seulement.
- Le gain vient d'une **réorganisation des calculs dans le langage**, pas
  d'un noyau tensoriel : le moteur n'a toujours ni type tenseur, ni noyau
  vectorisé/FMA, ni accumulation i128 exposée à Rose. Chaque produit reste
  une multiplication entière Rose avec division tronquante.
- La projection « ~1,9 h/token » du §5.3 est un ordre de grandeur **daté**
  (29/11, sans cache KV), pas une mesure courante ; elle n'est pas recitée
  ici comme un fait. Les seuls faits mesurés sont les tableaux ci-dessus.
- Poids/modèles externes, Rust dans le moteur et publication git restent
  hors périmètre.

### 11.6 Reproduction

```bash
cd /home/clausake/Stefan/ROSE
B=./rose/target/release/rose
$B verif briques/ia/llm_mini.rose
$B verif briques/ia/llm_mini_avant.rose
$B verif briques/ia/demo_llm_rapide.rose
$B verif briques/tests_llm_mini.rose
ROSE_SANS_JIT=1 $B briques/tests_llm_mini.rose | tail -1          # 57/57
ROSE_SANS_JIT=1 $B briques/ia/demo_llm_cache.rose                 # contrôle
ROSE_SANS_JIT=1 $B briques/ia/demo_llm_opt.rose                   # contrôle
ROSE_SANS_JIT=1 $B briques/ia/demo_llm_rapide.rose                # preuve + A/B
```

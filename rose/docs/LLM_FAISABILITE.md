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
(absence de noyaux tensoriels → ~1,9 h/token projeté), (absence de corpus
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

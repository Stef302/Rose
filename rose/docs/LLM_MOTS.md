# LLM_MOTS — petit modèle de langage génératif en Rose pur

**État : livré et vérifié le 30/11/2026.** Ce document décrit ce qui tourne
réellement dans `briques/ia/llm_mots.rose`, pas un projet annoncé.

⚠ **L'addendum du 30/11/2026 en fin de document remplace les mesures
ci-dessous** : celles qui suivent datent de la version sans séparation
train/validation. La version livrée entraîne sur 167 mots et tient 41 mots
à l'écart ; lire l'addendum pour les chiffres courants.

## Ce que c'est

Un modèle de langage **caractère par caractère** qui apprend ses propres
plongements et **forme lui-même des mots** par décodage autorégressif. Tout
est calculé en Rose, en virgule fixe exacte, avec le binaire
`./rose/target/release/rose` lancé avec `ROSE_SANS_JIT=1`.

Aucun poids externe, aucun téléchargement, aucun fichier de modèle préentrant,
aucune primitive Rust, aucun flottant natif, aucun GPU, aucun FMA. Le corpus
est une liste de mots français courants **écrite dans le source** (208 mots),
pas un assistant à base de réponses.

## Architecture exacte

- Vocabulaire `V = 28` jetons : `a..z` → 0..25, espace → 26, fin de séquence → 27.
- Dimension des plongements `d = 8`.
- Fenêtre causale de **2 caractères** : pour prédire `c_t`, on lit `c_{t-1}`
  et `c_{t-2}` (à `t = 1`, `c_{-1} = fin`).
- Paramètres (liste plate de `2 + 2·V·d + V = 478` entiers) :
  `E[V][d]` plongements, `W[V][d]` tête de sortie, `Bo[V]` biais de sortie.

```
x[k] = E[c_{t-1},k] + E[c_{t-2},k]
z[v] = Bo[v] + Σ_k W[v,k]·x[k]
p    = softmax(z)                 (max soustrait, exp=(1+x/256)^256)
```

C'est un **modèle log-bilinéaire à fenêtre 2** (factorisation de bas rang
d'une table de bigrammes/trigrammes). Ce n'est **pas** un transformeur :
pas d'attention, pas de Q/K/V, pas de masque multi-têtes, pas de couches
empilées.

### Rétropropagation (écrite en Rose)

Avec `err[v] = p[v] - 1{v = cible}` (entropie croisée, virgule fixe `E=100000`) :

```
dBo[v]      += err[v]
dW[v,k]     += err[v]·x[k]
dx[k]       =  Σ_v err[v]·W[v,k]
dE[c_{t-1},k] += dx[k]       dE[c_{t-2},k] += dx[k]
```

Un pas = **moyenne des gradients sur tout le corpus** (batch de 1319
positions), puis une seule mise à jour simultanée de `E`, `W`, `Bo`.
Les plongements sont donc réellement appris (vérifié : `E[0]` passe de
`-19500` à `-17700` en 10 pas avec un autre réglage, et le banc teste
`E != E_initial`). Le générateur LCG ne sert qu'à l'initialisation
déterministe.

### Variante abandonnée (mesurée, pas spéculative)

Une version avec couche cachée sigmoïde (`u = Bh + A·x`, `h = sig(u)`,
`z = Bo + W·h`) a été écrite puis mesurée : le double produit en virgule fixe
(`err·W` puis `du·A` avec `sig'(u) ≈ 0,35`) tombait sous la précision
`1/100000`. Mesure relevée dans le code d'instrumentation : `dus0 = -1`,
`dxs0 = 0`, `gE0 = 0`, et `E` avant = `E` après = `-19500`. Le gradient
d'embedding était donc **exactement nul**. Cette variante a été retirée ;
celle qui est livrée a une perte qui descend et des plongements qui bougent.

## Fichiers livrés

| Fichier | Rôle |
|---|---|
| `briques/ia/llm_mots.rose` | modèle, corpus local, entraînement, génération, persistance |
| `briques/ia/demo_llm_mots.rose` | preuves mesurées + mode « parler » |
| `briques/tests_llm_mots.rose` | 60 cas de test |
| `scripts/parler-llm.sh` | lanceur avec préfixe en argument |
| `rose/docs/LLM_MOTS.md` | ce document |

## Commandes

```bash
cd /home/clausake/Stefan/ROSE
ROSE_SANS_JIT=1 ./rose/target/release/rose verif briques/ia/llm_mots.rose
ROSE_SANS_JIT=1 ./rose/target/release/rose verif briques/ia/demo_llm_mots.rose
ROSE_SANS_JIT=1 ./rose/target/release/rose verif briques/tests_llm_mots.rose

ROSE_SANS_JIT=1 ./rose/target/release/rose briques/tests_llm_mini.rose   # 57/57 (non modifié)
ROSE_SANS_JIT=1 ./rose/target/release/rose briques/tests_llm_mots.rose   # 60/60

ROSE_SANS_JIT=1 ./rose/target/release/rose briques/ia/demo_llm_mots.rose          # sortie déterministe
ROSE_SANS_JIT=1 ./rose/target/release/rose briques/ia/demo_llm_mots.rose --temps  # + millisecondes
scripts/parler-llm.sh ro                                                          # continuation
```

## Mesures du 30/11/2026 (réelles, binaire `rose/target/release/rose`)

Réglage de la démo : graine `424242`, pas `200000` (= 2,0 en virgule fixe),
20 itérations sur le batch complet, `MAX=14`, plancher `MIN=6`.

| Mesure | Valeur |
|---|---|
| Paramètres | 476 entiers (478 avec l'en-tête) |
| Corpus local | 208 mots / 1320 jetons / 1319 positions d'apprentissage |
| Perte avant | `96324` (ms mesuré : 452) |
| Perte après | `87584` |
| Précision avant / après | `57/1319` → `336/1319` |
| Temps d'entraînement (20 pas) | `31854 ms` (`millisecondes()`) |
| Mots générés | 12 |
| Mots hors corpus | `12 / 12` |
| Nouveaux mots produits | `roeree, fleree, maeree, cheree, lumere, verter, jouree, kareer, zyaree, boneer, areere, solere` |
| Banc nouveau | `60/60` |
| Banc existant `tests_llm_mini` | `57/57` |

La perte affichée est `moyenne(100000 - p(cible))` en virgule fixe : un
nombre réel, calculé sur le corpus, qui décroît pendant l'entraînement. Ce
n'est pas une cross-entropie en bits (il n'y a pas de `ln` natif ici), et
elle est documentée comme telle.

### Reproductibilité

Trois exécutions de la démo sans argument ont rendu **le même md5** :

```
3bb89d3ef363275e9baae90e763d7bf6  demo_llm_run1.txt
3bb89d3ef363275e9baae90e763d7bf6  demo_llm_run2.txt
3bb89d3ef363275e9baae90e763d7bf6  demo_llm_run3.txt
```

Les lignes de temps ne sont affichées qu'avec `--temps` : sans cela, la
sortie est octet pour octet identique. La démo vérifie aussi en interne
`reproductible=vrai` (même mot regénéré) et `recharge_identique=vrai`
(sauvegarde puis rechargement du modèle entraîné).

## Génération

À partir du préfixe, on tokenise caractère par caractère, on demande
`argmax(p)` au modèle, on ajoute le caractère, on recommence jusqu'au jeton
de fin ou à `MAX=14`. `lm2_generer` s'arrête au jeton de fin ;
`lm2_generer_mot` (utilisé par la démo et le lanceur) **masque le jeton de fin
avant `MIN=6` caractères** pour éviter un mot vide. C'est une contrainte de
décodage, pas une phrase mémorisée : à chaque étape le caractère vient de la
distribution apprise sur les deux caractères précédents.

`scripts/parler-llm.sh ro` ré-entraîne le modèle à chaque appel (aucun poids
sauvegardé réutilisé) puis affiche `continuation=roeree`.

## Limites honnêtes

- Petit vocabulaire de 28 caractères : **pas de BPE**, pas de sous-mots.
- Fenêtre de 2 caractères : pas de mémoire long terme, pas d'attention.
- **Pas de Q/K/V, pas de transformeur**, pas de couches empilées.
- Virgule fixe `1/100000` : certaines probabilités s'additionnent à `99988`
  au lieu de `100000` (erreur de troncature par jeton, tolérée dans les tests).
- Corpus local de 208 mots : les mots générés sont des suites de caractères
  plausibles, **pas du français correct**. `roeree` est un mot nouveau, pas
  une phrase mémorisée — et ce n'est pas une traduction ni une réponse utile.
- **Pas de GPU, pas de FMA**, pas de parallélisme : l'entraînement prend
  ~32 s pour 20 pas sur cette machine (mesuré le 30/11/2026).
- **Pas comparable à GPT-2** (ni à aucun LLM de production) : la taille, le
  corpus, l'architecture et la précision sont sans commune mesure.
- Aucune affirmation de performance n'est recopiée d'une spécification ou
  d'un README : tous les chiffres ci-dessus ont été mesurés avec le binaire
  indiqué et `millisecondes()`.

---

# Addendum du 30/11/2026 — validation tenue à l'écart et tentative d'amélioration

Toutes les valeurs de cet addendum ont été **mesurées** avec
`ROSE_SANS_JIT=1 ./rose/target/release/rose` sur cette machine. Aucune n'est
reprise d'une spec, d'un README ou d'une session précédente. Aucun poids ni
corpus externe, aucun Rust ajouté au moteur, aucun `git commit`/`push`.

## Architecture exacte de la version livrée

Inchangée par rapport au corps de ce document : modèle **log-bilinéaire à
fenêtre 2 caractères**, `V = 28`, `d = 8`, `2 + 2·V·d + V = 478` entiers
(476 paramètres), `x[k] = E[c_{t-1},k] + E[c_{t-2},k]`,
`z[v] = Bo[v] + Σ_k W[v,k]·x[k]`, `p = softmax(z)`, virgule fixe `1/100000`.
Les trois blocs `E`, `W`, `Bo` sont appris par rétropropagation sur le batch
complet. Aucune couche cachée, aucune attention, aucun Q/K/V.

**Séparation déterministe (nouvelle)** : on parcourt `lm2_mots()` dans son
ordre intégré ; `indice % 5 == 4` → validation, sinon entraînement.
Aucun tirage au sort, aucun recouvrement possible.

| Ensemble | Mots | Jetons | Positions d'apprentissage |
|---|---:|---:|---:|
| Entraînement | 167 | 1069 | 1068 |
| Validation (tenue à l'écart) | 41 | 251 | 250 |
| Total | 208 | 1320 | 1319 |

L'entraînement utilise **uniquement** les 1069 jetons d'entraînement. Les
jetons de validation servent seulement à la mesure : ils ne contribuent à
aucun gradient. La précision est le nombre de caractères suivants correctement
prédits par `argmax`, divisé par le nombre de positions (250 en validation).

## Métrique principale : précision sur la validation

Réglage de la démo : graine `424242`, pas `200000` (= 2,0 en virgule fixe),
20 itérations, `MIN=6`, `MAX=14`.

| Mesure | Avant entraînement | Après entraînement |
|---|---:|---:|
| Validation (`--temps`, 20 itérations) | `10/250` = 4,0 % | `65/250` = 26,0 % |
| Entraînement (20 itérations) | `47/1068` | `281/1068` |
| Perte sur entraînement | `96357` | `87521` |
| Validation (banc, 8 itérations) | `10/250` | `48/250` |

Temps mesurés par `millisecondes()` : perte avant `368 ms`, entraînement
`26367 ms` (20 pas), total mur `28026 ms`. Le banc à 8 pas prend `22550 ms`.

## Génération et nouveauté — résultat NÉGATIF assumé

Boucle autorégressive inchangée ; le jeton FIN est masqué avant 6 caractères
(`lm2_generer_mot`). Les 12 mots générés à partir des préfixes
`ro fl ma ch lum vert jour ka zy bon ar sole` sont :

`roeree, fleree, maeree, cheree, lumere, verter, jouree, kareer, zyaree, boneer, areere, solere`

- Hors du corpus complet des 208 mots : **12/12**.
- Hors du corpus d'entraînement **et présents dans le corpus de validation**
  (`lm2_nouveau_val`) : **0/12**.

**Objectif > 0 non atteint.** Les 12 mots sont bien formés par le modèle,
mais aucun n'égale un mot réel laissé en validation. Ce chiffre est mesuré,
pas fabriqué : le banc vérifie que la métrique est cohérente
(`lm2_nouveau_val(mot)` équivalent à `¬train ∧ val`) et que `rivage` (mot de
validation) est bien classé vrai, `rose` (mot d'entraînement) et `roeree`
(invention) faux. Aucun échantillonnage aléatoire ni élargissement du nombre
de préfixes n'a été employé pour gonfler ce compteur.

## Tentatives d'amélioration — toutes mesurées, toutes rejetées

Un seul changement à la fois, avec la même graine, le même split et la même
mesure de validation. La référence à battre est `65/250` (20 pas, pas `200000`).

**Option (b) — entraîner plus longtemps / pas adapté** (modèle à fenêtre 2) :

| Pas | Itérations | Validation | Entraînement | Temps |
|---:|---:|---:|---:|---:|
| 200000 | 20 (référence) | 65/250 | 281/1068 | 26387 ms |
| 100000 | 40 | 65/250 | 281/1068 | 53015 ms |
| 200000 | 40 | 65/250 | 302/1068 | 52464 ms |
| 100000 | 60 | 64/250 | 298/1068 | 79884 ms |
| 50000 | 100 | 64/250 | 285/1068 | 130440 ms |
| 100000 | 80 | 66/250 | 299/1068 | 103762 ms |

Le meilleur écart est `+1 mot` pour `4×` le temps : bruit de quantification,
pas un gain. La précision d'entraînement monte, la validation plafonne.

**Option (a1) — fenêtre 3, plongements positionnels additifs, tête `W`
partagée** (502 entiers). `x = E[c-1]+E[c-2]+E[c-3]+P[0]+P[1]+P[2]`.
Avec une tête partagée, `dP[pos]` est identique pour les 3 positions : les
plongements positionnels ne peuvent pas se spécialiser.

| Pas | Itérations | Validation | Temps |
|---:|---:|---:|---:|
| 200000 | 20 | 52/250 | 28583 ms |
| 100000 | 40 | 40/250 | 56493 ms |
| 200000 | 40 | 65/250 | 55859 ms |
| 100000 | 60 | 52/250 | 84921 ms |

**Option (a2) — fenêtre 3 avec têtes `W_pos` par position** (950 entiers),
`x_pos = E[c_pos]+P[pos]`, `z = Bo + Σ_pos W_pos·x_pos`, gradients réellement
distincts par position : `54/250` à 20 pas (`95460 ms`), `61/250` à 40 pas
(`186455 ms`). Toujours under la référence `65/250`, et 3,6× plus lent.

**Conclusion (à cette date) : gain nul ou négatif.** Les trois variantes ont
été **revertées** ; le fichier livré était le modèle à fenêtre 2. L'option (c)
(attention) a depuis été tentée et **rejetée elle aussi** : voir l'addendum
final du 30/11/2026 en fin de document pour les chiffres.

## Bancs et reproductibilité de la version livrée

```
ROSE_SANS_JIT=1 ./rose/target/release/rose briques/tests_llm_mots.rose   # 76/76
ROSE_SANS_JIT=1 ./rose/target/release/rose briques/tests_llm_mini.rose   # 57/57 (non modifié)
scripts/parler-llm.sh ro                                                  # continuation=roeree
```

Les 60 cas d'origine sont conservés et numérotés 1..60 ; 16 cas nouveaux
(61..76) couvrent la séparation, l'absence de recouvrement, les jetons de
validation, la précision validation et la cohérence de la métrique de
nouveauté. La démo sans argument a été rejouée 3 fois : **le même md5**
`5b97d5484307977908b86f79c00e99dd` pour les trois sorties (les temps ne
sont affichés qu'avec `--temps`). La démo vérifie aussi en interne
`reproductible=vrai` et `recharge_identique=vrai`.

## Limites honnêtes (addendum)

- Pas de BPE, pas de sous-mots, vocabulaire 28 caractères.
- Pas de GPU, pas de FMA, pas de parallélisme, pas de Rust dans le moteur.
- `ROSE_SANS_JIT=1` obligatoire : le JIT casse les boucles imbriquées du prototype.
- Virgule fixe `1/100000` : troncature de softmax tolérée dans les tests.
- Corpus local de 208 mots : suites de caractères plausibles, **pas du français
  garanti**. `novelty_val = 0/12` est un échec mesuré, pas un succès déguisé.
- Aucune affirmation de performance n'est recopiée d'une spécification ou d'un
  README : tous les chiffres ci-dessus ont été mesurés avec le binaire indiqué.

---

# Addendum du 30/11/2026 (fin de journée) — essai d'attention causale, REJETÉ

Toutes les valeurs ci-dessous ont été **mesurées le 30/11/2026** avec
`ROSE_SANS_JIT=1 ./rose/target/release/rose`, binaire inchangé. Aucune n'est
reprise d'une spec, d'un README ou d'une session précédente. Aucun poids ni
corpus externe, aucun Rust ajouté au moteur, aucun `git commit`/`push`.

## Architecture réellement retenue

**La baseline reste inchangée** : modèle log-bilinéaire à fenêtre 2 (`E`, `W`,
`Bo`, 476 paramètres), entraînement par batch complet, graine `424242`, pas
`200000`, 20 itérations dans la démo. Les 76 cas d'origine et les 16 cas de
séparation sont conservés.

La variante expérimentale est dans `briques/ia/llm_mots_attn.rose` (nouveau
fichier autorisé) : **une tête d'attention causale**, `L = 4`, `d = 8`, avec
`E[V][d]`, `P[L][d]`, `Q[d][d]`, `K[d][d]`, `Vm[d][d]`, `W[V][d]`, `Bo[V]`
(700 paramètres, 703 entiers avec l'en-tête `[V,L,d]`). Pour chaque position
`i` : `q_i=Q·x_i`, `k_i=K·x_i`, `v_i=Vm·x_i`, `s_ij=(q_i·k_j)/E` pour
`j ≤ i` (masque causal), `a_ij=softmax_j(s_ij)`, `x=Σ_i Σ_{j≤i} a_ij·v_j`,
puis la même tête linéaire `z[v]=Bo[v]+Σ_k W[v,k]·x[k]` et softmax. La
rétropropagation modifie **tous** les blocs (`dQ`, `dK`, `dVm`, `dE`, `dP`,
`dW`, `dBo`) ; le banc vérifie 86–88 que `Q`, `K`, `Vm`, `W`, `Bo` et `E`
bougent réellement.

Optimiseur de la variante : **mini-batch SGD de 16 positions**, pas `500`
(= 0,005 en virgule fixe), 67 mises à jour par époque. Ce n'est pas le batch
complet de la baseline : différence assumée et documentée. Le mini-batch est
aussi imposé par une limite du moteur livré, **mesurée** : au-delà d'environ
100 000 cases, `joindre` + `longueur`/copie de listes perd des éléments
(reproduit : une liste de 136 705 cases puis 8 545 puis 29 905 rendait 29 903
après copie). Aucun contournement dans le moteur (hors périmètre autorisé).

## Mesure baseline reproductible (20 époques, 3 exécutions)

| Exécution | Validation | Entraînement (ms) | novelty_val |
|---:|---:|---:|---:|
| 1 | 65/250 | 25 516 | 0/12 |
| 2 | 65/250 | 26 182 | 0/12 |
| 3 | 65/250 | 25 641 | 0/12 |
| **Médiane** | **65/250** | **25 641** | **0/12** |

## Variante attention — mesure à 20 époques (graine et split identiques)

| Modèle | Validation avant | Validation après | Entraînement (ms) | novelty_val |
|---|---:|---:|---:|---:|
| Baseline (médiane 3 ex.) | 10/250 | **65/250** | 25 641 | 0/12 |
| Attention (1 ex., pas 500) | 7/250 | **32/250** | 168 494 | 0/12 |

Perte sur entraînement (variante) : `96 531 → 92 094`. Les 12 mots générés
par la variante sont `roeeee, fleeee, maeeee, cheeee, lumeee, vertee,
jouree, kaeeee, zyeeee, boneee, areeee, soleee` : 12/12 hors du corpus,
**0/12 dans la validation**. Same verdict que la baseline pour `novelty_val`.

## A/B entrelacé — 7 séries à 8 époques (`--iter8`)

Ordre réel : baseline, attention, baseline, attention, … (7 paires). Même
graine, même split, mêmes 12 préfixes. Réglage attention : pas `500`.

| Série | Baseline val | Attention val |
|---:|---:|---:|
| 1 à 7 | 48/250 (7 fois) | 4/250 (7 fois) |

| Métrique (médiane des 7) | Baseline | Attention |
|---|---:|---:|
| Précision validation /250 | **48** | **4** |
| Temps d'entraînement (ms) | **10 776** | **67 231** |
| novelty_val /12 | 0 | 0 |

Un réglage plus agressif (pas `2000`, 8 époques, même mini-batch) a aussi été
mesuré : `29/250`, temps médian `67 456 ms` sur 7 séries entrelacées — toujours
très sous la baseline. À 20 époques ce réglage faisait exploser les poids
(nombres de milliers de chiffres, temps non borné) : rejeté aussi pour raison
de stabilité.

**Verdict : la variante est REJETÉE.** Elle perd 21 positions de précision à
20 époques, 44 à 8 époques, coûte 6,2× le temps et n'améliore pas
`novelty_val`. `llm_mots.rose` reste le modèle livré ; le fichier
`llm_mots_attn.rose` est conservé comme preuve de l'essai, pas comme modèle
recommandé. Aucun chiffre n'a été arrondi en faveur de la variante.

## Bancs et lanceur après cet essai

```
ROSE_SANS_JIT=1 ./rose/target/release/rose briques/tests_llm_mots.rose   # 91/91
ROSE_SANS_JIT=1 ./rose/target/release/rose briques/tests_llm_mini.rose   # 57/57 (non modifié)
scripts/parler-llm.sh ro                                                 # continuation=roeree
ROSE_SANS_JIT=1 ./rose/target/release/rose briques/ia/demo_llm_mots.rose --attn --temps
```

Les 76 cas existants sont intacts ; 15 cas nouveaux (77–91) couvrent la
structure de la variante, le masque causal, la distribution, l'apprentissage
réel de chaque bloc et la génération déterministe. La démo sans option rend
toujours le même md5 sur 3 exécutions :
`5b97d5484307977908b86f79c00e99dd` (les temps ne sont affichés qu'avec
`--temps`). Les options `--attn` et `--iter8` sont nouvelles et ne changent
pas le mode par défaut ni `scripts/parler-llm.sh`.

## Limites honnêtes (addendum)

- Pas de BPE, pas de sous-mots : vocabulaire 28 caractères.
- Pas de GPU, pas de FMA, pas de parallélisme, pas de Rust ajouté au moteur.
- `ROSE_SANS_JIT=1` obligatoire : le JIT casse les boucles imbriquées du prototype.
- Virgule fixe `1/100000` : troncature de softmax tolérée dans les tests.
- Corpus local de 208 mots : suites de caractères plausibles, **pas du français
  garanti**. `novelty_val = 0/12` reste un échec mesuré, aussi bien pour la
  baseline que pour l'attention.
- Aucune affirmation de performance n'est recopiée d'une spécification ou d'un
  README : tous les chiffres ci-dessus ont été mesurés avec le binaire indiqué.

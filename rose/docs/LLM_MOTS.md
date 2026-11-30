# LLM_MOTS — petit modèle de langage génératif en Rose pur

**État : livré et vérifié le 30/11/2026.** Ce document décrit ce qui tourne
réellement dans `briques/ia/llm_mots.rose`, pas un projet annoncé.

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

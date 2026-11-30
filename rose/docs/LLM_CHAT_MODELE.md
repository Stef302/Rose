# LLM_CHAT_MODELE — cœur conversationnel en Rose pur : livré, mesuré, REJETÉ

**Date du constat : 30/11/2026. Binaire : `./rose/target/release/rose` → `Rose 0.1.93`.
Toutes les commandes sont lancées avec `ROSE_SANS_JIT=1`.**

---

## 0. Verdict en une phrase

Le cœur du décodeur est **écrit, vérifié (70/70 tests verts) et réellement
entraîné** : les rétropropagations sont non nulles dans **tous** les blocs, la
perte baisse sur un mini-échantillon, mais **la précision de validation
n'atteint pas le seuil d'acceptation** : **8/250 contre 65/250 attendus**
(≈ 132 s d'entraînement). **Ce modèle n'est PAS revendiqué comme un assistant
conversationnel** ; il est livré comme démonstration technique d'un
transformeur minimal en Rose pur, avec son échec documenté — conformément au
critère d'abandon de `LLM_CHAT_ARCHI.md` §5 phase 3.

---

## 1. Périmètre respecté

| Contrainte | État |
|---|---|
| 100 % Rose, aucun poids externe, aucun téléchargement | **Respecté** |
| Aucune modification de compilateur, `rose/src/`, `android/` | **Respecté** (`git status` : seuls les 4 fichiers du chantier sont nouveaux) |
| Aucun commit, aucun push | **Respecté** |
| Fichiers créés | `briques/ia/llm_chat/modele.rose`, `briques/ia/llm_chat/entrainer.rose`, `briques/tests_llm_chat_modele.rose`, ce document |
| Fichiers lus et non modifiés | `corpus.rose`, `tokeniseur.rose`, `tenseur.rose`, `eval.rose`, `llm_mots.rose`, `llm_mots_attn.rose`, `reseau.rose`, `LLM_CHAT_ARCHI.md` |

⚠ Le dépôt étant partagé avec d'autres agents, `git status` affiche de
nombreux fichiers **étrangers à ce chantier** (déjà modifiés ou non suivis) :
ils n'ont ni été lus dans ce but, ni touchés ici.

---

## 2. Interface publique (contrat)

```rose
md_creer(vocab: entier, d: entier, tetes: entier, graine: entier) -> liste<entier>
md_sortie(modele: liste<entier>, tokens: liste<entier>, n: entier) -> liste<entier>
md_apprendre(modele: liste<entier>, tokens: liste<entier>, n: entier,
             cible: entier, pas: entier) -> liste<entier>
md_taille() -> entier
md_est_valide(modele: liste<entier>) -> booleen
```

Fonctions supplémentaires exposées aux tests et à l'entraîneur (le contrat ci-dessus
reste inchangé) : `md_gradients`, `md_prediction`, `md_perte`,
`md_taille_config`, `md_nb_poids`, `md_nb_poids_config`, `md_isqrt`,
`md_echelle_scores`, `md_sig`, `md_sig_der`, `md_softmax_grad`,
`md_centrer_grad`, `md_ajouter_bloc`, `md_maj_bloc`, tous les `md_o_*`.

### Sémantique exacte

- `md_sortie(m, tokens, n)` : distribution sur `V = m[0]`, **entiers à l'échelle
  `E = 100000`** (même convention que `ts_softmax`), pour le jeton qui suit les
  `n` premiers jetons de `tokens`. Contexte = `tokens[max(0,n-16) .. n-1]`.
- `md_apprendre` : **un seul pas SGD** pour la cible `tokens[n]`... plus
  précisément la cible explicite passée en argument ; la prédiction porte sur
  la position `n`. Renvoie un **nouveau** modèle (aucune mutation).
- `md_taille()` : **5588**, la longueur de la liste plate du modèle canonique
  `V=64, d=16, H=2, T=16`, soit **5584 poids + 4 entiers d'en-tête**
  (`md_nb_poids() = 5584`). Pour une autre configuration, utiliser
  `md_taille_config(V,d,H)`. Avec `V=256, d=16, H=2` (configuration d'architecture),
  la liste fait **11924** cases / **11920** poids ; avec `V=256, d=8, H=2`
  (configuration réellement entraînée), **5324** cases / **5320** poids.

### Normalisations d'entrée (documentées, pas des replis silencieux)

`n < 0 → 0` ; `n > longueur(tokens) → longueur(tokens)` ; contexte vide → un
seul jeton `UNK(0)` ; jeton ou cible hors `[0,V)` → `UNK(0)` ; configuration
invalide (`d % H != 0`) → message d'erreur + `quitter(90)`.

---

## 3. Architecture exacte

Décodeur à **une couche**, `H` têtes d'attention causale, fenêtre `T = 16`,
virgule fixe `E = 100000` (`mul(a,b) = ts_div(a*b,E)`, troncature vers zéro).

```
[ V, d, H, T,
  E[V][d], P[T][d],
  Wq[d][d], Wk[d][d], Wv[d][d], Wo[d][d],
  gLN1[d], bLN1[d], gLN2[d], bLN2[d],
  W1[4d][d], bf1[4d], W2[d][4d], bf2[d],
  Wout[V][d], Bout[V] ]
```

`dh = d ÷ H` (exigé exact) ; `1/√dh` est calculé par
`md_isqrt(E² ÷ dh)` → **35355 pour dh=8**, valeur de référence du document
d'architecture.

**Notation FFN** : le document d'architecture écrivait `W1[d][4d]`, transpose
de la convention row-major employée ici ; les deux ont `8d²` entiers et la
même sémantique `d → 4d → d`. C'est explicité dans le code.

Passe avant (position `L-1`, dernière du contexte) :

```
x_i   = E[tok_i] + P[i]                      (positions APPRISES)
q/k/v = Wq/Wk/Wv · x_i                       (par tête)
s_ij  = mul(q_i^h · k_j^h, 1/√dh),  j ≤ i
a_ij  = ts_softmax_j(s_ij)
c^h   = Σ_{j≤i} mul(a_ij, v_j^h) ; ch = concat_h(c^h)
c     = Wo · ch
y     = LN1(x_{L-1} + c)
f     = W2 · sig(W1·y + bf1) + bf2
o     = LN2(y + f)
z[v]  = Bout[v] + mul(Wout[v], o) ; p = ts_softmax(z,V,E)
```

**LayerNorm simplifiée** : `LN(u) = mul(u − moyenne(u), gain) + biais`, sans
division par la variance ni racine. Ce n'est **pas** la LayerNorm canonique ;
sa dérivée inclut le terme de moyenne `δ_kj − 1/d`.

**Optimisation de décodage (pas une approximation)** : une prédiction n'utilise
que la sortie de la dernière position ; les positions antérieures n'agissent
que par leurs clés/valeurs. LN1/FFN/LN2/tête ne sont donc calculés que sur la
dernière position.

**Sigmoïde rationnelle et dérivée exacte**, copiées de `reseau.rose` (non modifié) :
`sig(z) = E(E+|z|+z) / (2(E+|z|))`, `sig'(z) = E³ / (2(E+|z|)²)`.

### Rétropropagation

`err[v] = p[v] − 1{v=cible}`. Chaîne complète : `Wout/Bout → LN2 → W2/bf2 →
sig → W1/bf1 → LN1 → Wo → attention (a, s, q, k, v) → Wq/Wk/Wv → E/P`.
Les formules exactes sont dans l'en-tête de `modele.rose` et dans
`LLM_CHAT_ARCHI.md` §1.5 ; la différence est que la mesure de la correction
softmax est `Σ_k a_k·da_k / E` (pas `/n`) — voir §6.

**Optimiseur** : SGD à gradient **normalisé par bloc** (max-norm `G0 = 1000`),
`w ← w − ts_div(pas·g·G0/max|g|, E)`. Raison mesurée : la tête reçoit un
gradient ~10⁵ fois plus grand que les plongements ; sans normalisation, elle
explose avant que `E` ne bouge. Ce choix est documenté, pas un réglage caché.

**Loss scaling attention ×256** : sans ce facteur, après correction de
l'initialisation, les gradients `Wq/Wk` ne valaient que **14 et 3** unités
(troncature sévère) ; avec ×256 ils montent à **3549 et 1276**. La
normalisation par bloc annule l'échelle avant la mise à jour.

---

## 4. Commandes de rejeu (toutes rejouées le 30/11/2026)

```bash
cd /home/clausake/Stefan/ROSE
B=./rose/target/release/rose
$B version
ROSE_SANS_JIT=1 $B verif briques/ia/llm_chat/modele.rose
ROSE_SANS_JIT=1 $B verif briques/ia/llm_chat/entrainer.rose
ROSE_SANS_JIT=1 $B verif briques/tests_llm_chat_modele.rose
ROSE_SANS_JIT=1 $B briques/tests_llm_chat_modele.rose | tail -3
ROSE_SANS_JIT=1 $B briques/ia/llm_chat/entrainer.rose --demo
```

Les trois `verif` rendent « vérifié ». Le banc rend
`TOUS LES CAS SONT VERTS : 70` et sort 0. La démo sort 0 et écrit
`/tmp/opencode/modele_chat.txt`.

---

## 5. Résultats mesurés

Légende : **[MESURE]** = valeur relevée dans une commande rejouée ;
**[CALCUL]** = déduction arithmétique ; **[CONSTAT]** = fait de code.

### 5.1 Tests

| Mesure | Valeur |
|---|---|
| Cas verts | **70/70** **[MESURE]** |
| Couverture | déterminisme, forme, causalité, 9 groupes de blocs de gradient non nuls, pas nul/zéro, descente, différences finies, persistance canonique et réduite, mini-batch, métriques `eval.rose` **[CONSTAT]** |

### 5.2 Temps — banc entrelacé, 6 séries, `V=256, d=8, H=2`

Protocole : dans chaque série on mesure 5 `md_sortie` puis 5 `md_apprendre`,
sur le même modèle mis à jour ; `millisecondes()` **[MESURE]**.

| Série | 5 sorties (ms) | 5 pas (ms) |
|---:|---:|---:|
| 0 (froide) | 293 | 1036 |
| 1 | 157 | 603 |
| 2 | 156 | 606 |
| 3 | 157 | 604 |
| 4 | 157 | 614 |
| 5 | 156 | 606 |
| **Médiane des 5 séries chaudes** | **157** | **606** |

Soit **[CALCUL]** **31,4 ms par inférence** et **121 ms par pas SGD** à cette
configuration. Dispersion des séries chaudes : 156–157 ms (0,6 %) pour la
sortie, 603–614 ms (1,8 %) pour le pas — sous le seuil de 5 % demandé.
À `V=256, d=16, H=2`, une mesure non entrelacée (5 séries) donnait
**79 ms/sortie et 304 ms/pas** avant optimisation **[MESURE]** : configuration
canonique donc **trop lente pour le budget mur**, d'où le choix de `d=8` pour
l'entraînement réel.

### 5.3 Rétropropagation — diagnostic `V=16, d=4, H=2`, graine 7

`md_gradients` sur 8 jetons, cible 5. Maximum absolu et nombre de cases non
nulles par bloc **[MESURE]** :

| Bloc | max \|g\| | cases non nulles |
|---|---:|---:|
| `E` | 19707 | 32/32 |
| `P` | 19707 | 32/32 |
| `Wq` | 3549 | 16/16 |
| `Wk` | 1276 | 16/16 |
| `Wv` | 568 | 16/16 |
| `Wo` | 2302 | 16/16 |
| LN1+LN2 | 17710 | 12/8 |
| FFN (`W1`,`bf1`,`W2`,`bf2`) | 17844 | 152/88 |
| Tête (`Wout`,`Bout`) | 93514 | 80/80 |

Aucun bloc n'a de gradient nul. **[MESURE]** sur un mini-échantillon :
`perte 93514 → 92642` après 5 pas (pas 50000), modèle toujours valide,
347 poids modifiés.

### 5.4 Différences finies — ce qui est résolvable et ce qui ne l'est pas

- Identité exacte vérifiée : `dBout[cible] = p[cible] − E` → **−93514 =
  6486 − 100000** **[MESURE]**.
- Descente directionnelle sur ce biais : `L(w+3000)=93698`,
  `L(w−3000)=93340`, `L(w)=93514` **[MESURE]** — le signe analytique est le
  bon (la descente est `−sign(g)`).
- Différences finies **à l'échelle E** sur ce biais : dérivée mesurée
  **−5966**, théorique **−6064**, écart **98** (≈ 1,6 %) **[MESURE]**. C'est le
  seul bloc où le signal dépasse le quantum avec `h = 3000`.
- Sur un poids de `Wout` (g = −242) et sur `E` (g = 5), `h = 2000` et `4000`
  donnent une variation de perte de **0 ou 1 unité** : la dérivée entière
  vaut **0** après division. **[MESURE]** — **ce n'est pas un gradient nul**,
  c'est une limite de résolution : `∂Lfix/∂w ∝ p·g/E²` est plus petit que
  `1/E`. Le gradient de ces blocs est validé par la descente directionnelle et
  par la décroissance de perte, **pas** par des différences finies à `E=10⁵`.
  Ce point est assumé, non masqué.

### 5.5 Entraînement complet sur le corpus local

Commande : `ROSE_SANS_JIT=1 $B briques/ia/llm_chat/entrainer.rose --demo`.
Sortie réelle **[MESURE]** :

```
BPE : vocab=256 base=113
Corpus : train=7096 jetons, val=1716 jetons, tokenisation=899ms
Sous-ensemble d'entraînement : 1199 positions (budget mur)
Modele : taille=5324 valide=vrai
AVANT  exactitude=1/250 perte=99683 proxy=99611
batch=20 positions=160 perte=99580 ... total=15690
batch=40 positions=320 perte=99589 ... total=36025
batch=60 positions=480 perte=99596 ... total=52740
batch=80 positions=640 perte=99529 ... total=70185
batch=100 positions=800 perte=99648 ... total=92092
batch=120 positions=960 perte=99501 ... total=108875
batch=140 positions=1120 perte=99830 ... total=124908
ENTRAINEMENT : 149 mini-batchs, 1192 positions, 132146ms
APRES  exactitude=8/250 perte=99741 proxy=99505
       somme_ecarts=24876287 repetition=25000/100000
PERSISTANCE : sauvegarde=vrai recharge_identique=vrai taille_chargee=5324
GENERE : irrationnelles ?/e/?), au
NOUVEAUTE : 0/1000 (1 sequence)
REPETITION n=3 sur genere : 58/1000
VERDICT : ECHEC du critere d'abandon — exactitude <= 65/250. Modele NON revendique.
```

Budget mur **132 146 ms < 180 000 ms** **[MESURE]**. Le proxy moyen baisse
légèrement (99611 → 99505), l'exactitude passe de 1 à 8/250, mais reste
**très loin de 65/250**. La mesure de perte ponctuelle imprimée aux itérations
porte sur une seule position et n'est **pas** une courbe de perte moyenne ;
elle ne doit pas être présentée comme telle.

### 5.6 Comparaison à la référence

`llm_mots.rose` : **65/250** avec `V=28` caractères, Fenêtre 2, 20 époques,
25,6 s **[MESURE du document LLM_MOTS.md]**. Ici `V=256` jetons BPE sur un
corpus de textes techniques, avec **1192 positions seulement** et 132 s.
Les deux chiffres ne sont **pas** directement comparables comme métriques
(vocabulaire et jeu de données différents) ; le seuil 65/250 est un **critère
d'acceptation du chantier**, pas une mesure de référence identique. Il n'est
pas atteint.

---

## 6. Deux bugs réels trouvés et corrigés au cours du chantier

1. **Initialisation 100× trop faible** : `md_tire` oubliait le facteur `E`,
   donc tous les poids étaient de l'ordre de quelques centaines au lieu de
   ±0,5·E. Conséquence **[MESURE]** : `dWq = dWk = dWv = 0` exactement, `dch=0`
   alors que `dWo ≠ 0` — exactement le piège décrit dans `LLM_CHAT_ARCHI.md`
   §1.5. Après correction, les gradients des trois matrices sont non nuls
   (3549 / 1276 / 568).
2. **Correction softmax divisée par `n`** : `md_softmax_grad` soustrayait
   `Σ a·da / (E·n)` au lieu de `Σ a·da / E`. Le test 51 (`Σ ds ≈ 0`) l'a
   détectée ; corrigée, la somme des gradients softmax est nulle à la
   troncature près.

Aucun de ces deux points n'est dissimulé : ils sont dans le code et dans le
banc de tests.

---

## 7. Limites

- **Pas de conversation cohérente** : `novelty_val = 0/1000`, génération
  courte et non grammaticale (`irrationnelles ?/e/?), au`). Aucun rôle UT/AT,
  aucun ring buffer multi-tours : le périmètre livré est un **générateur
  auto-régressif mono-tour avec distribution sur 256 jetons**, pas un assistant.
- **Aucun cache Q/K/V** : `md_sortie` recalcule tout le contexte à chaque
  appel (l'API pure du contrat l'impose).
- **Pas de variance dans la LayerNorm**, pas de softmax résiduel
  renormalisé, pas de dropout, pas d'Adam, pas de warmup, pas de
  décroissance du pas.
- **Virgule fixe `E=10⁵`** : les gradients profonds sont sous le quantum ;
  voir §5.4.
- **Coût** : ~121 ms/pas à `d=8`, ~304 ms/pas à `d=16` ; 7096 jetons
  d'entraînement exigeraient ~[CALCUL] **14 min** pour une seule époque à
  `d=8` (7096 × 121 ms = 859 s), hors budget. D'où le sous-ensemble de 1199
  positions, lui-même documenté.
- **Aucune mesure sur GPU** : aucun noyau GPU exposé par Rose, aucun poids
  déplacé.
- **Comparaison 65/250 non atteinte** : le modèle ne doit pas être présenté
  comme fonctionnel.

---

## 8. État des lieux factuel (fin de chantier)

- **Fait** : 3 fichiers Rose + 1 document créés, aucun autre fichier du
  périmètre modifié, aucun commit/push.
- **Fait** : 70/70 tests verts, 3 `verif` OK, démo rejouée (sortie 0).
- **Fait** : rétroprop réelle, non nulle dans 11 blocs, validée par descente
  directionnelle et différences finies là où le quantum le permet.
- **Fait** : entraînement de 132 146 ms, précision validation **8/250**.
- **Décision** : **critère d'abandon déclenché**. Le cœur est livré comme
  preuve technique ; le modèle entraîné n'est **pas survendu** et ne doit pas
  être utilisé comme assistant. Le meilleur modèle génératif réellement
  validé du dépôt reste `llm_mots.rose` (65/250).

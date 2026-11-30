# LLM_CHAT_ARCHI — conception d'un décodeur conversationnel minimal en Rose pur

**Date du constat : 30/11/2026. Statut : CONCEPTION UNIQUEMENT — aucun code écrit, aucun autre fichier modifié, aucun commit, aucune publication.**

Ce document décrit comment construire un décodeur transformeur **réel mais minuscule** en Rose, en s'appuyant uniquement sur des briques déjà présentes dans le dépôt et sur des **mesures déjà rejouées**. Il ne promet aucun résultat : chaque seuil annoncé est un **critère de test**, pas une valeur attendue.

Convention de marquage utilisée partout :

| Marqueur | Sens |
|---|---|
| **[MESURE]** | Valeur relevée et rejouée, avec la source et les conditions. |
| **[CALCUL]** | Déduction arithmétique d'une formule ou d'un budget, à partir de paramètres déclarés. Pas une mesure. |
| **[PROJECTION]** | Extrapolation d'une mesure vers une autre échelle. **Jamais une mesure.** |
| **[HYPOTHÈSE]** | Choix de conception à valider par un test. |

---

## 0. Périmètre, sources et état réel de la machine

### 0.1 Fichiers lus (lecture seule)

| Fichier | Apport |
|---|---|
| `briques/ia/llm_mini.rose` (892 lignes) | Attention causale 1 tête, cache Q/K/V exact, voie rapide `lm_*_vite`, entraînement **de la tête seulement**, 57 cas verts. |
| `briques/ia/llm_mots.rose` (650 lignes) | Modèle log-bilinéaire à fenêtre 2, plongements **appris**, rétroprop complète sur `E/W/Bo`, batch complet, génération autorégressive, split train/val, 91 cas verts. |
| `briques/ia/llm_mots_attn.rose` (645 lignes) | Attention causale avec **rétropropagation complète déjà écrite** (`dQ`, `dK`, `dVm`, `dE`, `dP`, `dW`, `dBo`), mini-batch 16 — **mesurée puis rejetée**. |
| `briques/ia/reseau.rose` (490 lignes) | MLP à rétroprop, sigmoïde rationnelle `sig(z)=(1+z/(1+\|z\|))/2` et sa **dérivée exacte** `1/(2(1+\|z\|)²)`, virgule fixe `E=100000`. |
| `briques/ia/alignement.rose` (lignes 56–106) | Tokenizer déterministe existant (`al_id_mot`, codage base 1 000 000 des points de code) et vocabulaire par ordre de première apparition — réutilisable, mais **ce n'est pas un BPE**. |
| `rose/docs/LLM_FAISABILITE.md` (512 lignes, §0–§11) | Mesures d'inférence, d'entraînement, de précision virgule fixe, et le détail des optimisations successives. |
| `rose/docs/LLM_MOTS.md` (413 lignes, 3 addenda) | Split 167/41 mots, précision validation, `novelty_val`, tentatives rejetées, verdict attention. |
| `rose/docs/COMPILATION_GOULOTS.md` (71 lignes) | Matériel, et rappel que la chaîne Rose est lente et dominée par la concaténation de chaînes. |

### 0.2 Matériel — re-mesuré le 30/11/2026

- `nproc` → **20** cœurs. `free -h` → **121 Gi** au total, **109 Gi** disponibles **[MESURE]**.
- `nvidia-smi -L` → **GPU NVIDIA GB10 présent** (`GPU-e4f00667…`), `/dev/nvidia0` et modules `nvidia*` chargés **[MESURE]**.
  ⚠ Correction au présupposé « pas de GPU » : le GPU est **physiquement là**, mais **aucun noyau CUDA/GPU n'est exposé par Rose** et aucun poids n'est placé dessus. Toutes les projections ci-dessous supposent **20 cœurs CPU et zéro accélération GPU**. C'est une hypothèse de calcul, pas une absence matérielle.
- Binaire de mesure : `./rose/target/release/rose` → `Rose 0.1.93` **[MESURE]**. Le protocole impose `ROSE_SANS_JIT=1` : sous JIT, le banc échoue par « index sur une valeur qui n'est pas une liste » alors qu'il passe en interprète pur **[MESURE, §9.1 de LLM_FAISABILITE.md]**. **Re-mesurer avec le binaire courant avant toute décision** : toute valeur ci-dessous est un constat daté du 30/11, pas une propriété du langage.

### 0.3 Ce qui existe déjà, en une phrase chacun

- `llm_mini.rose` : le mécanisme de l'attention causale tourne, mais vocab 4 / dim 8 / 16 tokens et **Q/K/V gelés**.
- `llm_mots.rose` : le meilleur modèle génératif réel du dépôt (plongements appris), mais **fenêtre 2, pas d'attention**.
- `llm_mots_attn.rose` : la rétroprop à travers l'attention **est déjà implémentée** et vérifiée (les blocs bougent), mais elle est **plus mauvaise et 6,2× plus lente** que la baseline.
- `reseau.rose` : la dérivée de sigmoïde exacte existe ; l'échec d'une couche cachée dans `llm_mots.rose` venait d'une dérivée **approchée à 0,35**, pas de la brique elle-même.

---

## 1. Architecture proposée : décodeur minimal mais complet

### 1.1 Forme générale

Un **décodeur autorégressif à une couche**, deux têtes d'attention causale, résidus, LayerNorm simplifiée, FFN, tête de sortie, entraîné par rétropropagation sur le corpus local, avec un **ring buffer de contexte multi-tours** et un cache Q/K/V réutilisé d'un tour à l'autre.

Ce n'est pas une innovation théorique : c'est l'assemblage de pièces **déjà exécutées** dans les fichiers ci-dessus. La nouveauté est l'assemblage, le tokenizer sous-mots et le protocole multi-tours.

### 1.2 Vocabulaire sous-mots (sans BPE 32k)

Inventaire fixe de **V = 64** jetons **[CALCUL]** :

- 26 lettres `a..z` + 1 espace = 27 (hérité de `llm_mots.rose`) ;
- 25 bigrammes les plus fréquents du corpus local ;
- 6 mots entiers les plus fréquents ;
- 6 jetons spéciaux : `PAD`, `FIN`, `BOS`, `UT` (début de tour utilisateur), `AT` (début de tour assistant), `UNK`.

Règle de construction **déterministe** : comptage sur les 208 mots intégrés, ordre de première apparition en cas d'égalité, aucun tirage au sort. Tokenisation par **plus longue correspondance** (3 caractères puis 2 puis 1), sinon `UNK`. Le tokenizer déterministe `al_id_mot` de `alignement.rose` peut servir à identifier les mots entiers ; il ne fournit **pas** de fusion sous-mots apprise.

⚠ Ce n'est **pas un BPE** : pas de fusion itérative apprise, pas de 32 000 entrées. C'est un inventaire sous-mots local, auditable et reproductible.

### 1.3 Paramètres et layout (liste plate d'entiers, convention sentinelle)

Dimensions **[HYPOTHÈSE à valider]** : `d = 16`, `H = 2` têtes, `d_tête = 8` (identique à la dimension éprouvée de `llm_mini.rose`), `T = 16` jetons de contexte, `L = 1` couche, FFN de largeur `4d = 64`.

Layout, en reprenant la convention `[en-tête, blocs plats]` de `llm_mini.rose` et `llm_mots_attn.rose` :

```
[ V, d, H, T, E[V][d], P[T][d],
  Wq[d][d], Wk[d][d], Wv[d][d], Wo[d][d],
  gLN1[d], bLN1[d], gLN2[d], bLN2[d],
  W1[d][4d], b1[4d], W2[4d][d], b2[d],
  Wout[V][d], Bout[V] ]
```

### 1.4 Passe avant (une position `t`, contexte `0..t`)

Formules, avec virgule fixe `E = 100000`, `mul(a,b) = a*b ÷ E` tronquant, `exp(x≤0) = (1 + x/256)^256` par 8 carrés **[HYPOTHÈSE de réemploi : repris de `llm_mini.rose`, précision mesurée < 0,11 % sur `[-16,0]`]** :

```
x_i     = E[tok_i] + P[i]                      (positions APPRISES, table P)
q_i^h   = Wq^h · x_i ; k_i^h = Wk^h · x_i ; v_i^h = Wv^h · x_i
s_ij^h  = mul(q_i^h · k_j^h, 35355)            (1/√8, comme dans llm_mini.rose), j ≤ i
a_ij^h  = softmax_j(s_ij^h)                     (max soustrait, masque causal)
c_i^h   = Σ_{j≤i} mul(a_ij^h, v_j^h)
c_i     = Wo · concat(c_i^0, c_i^1)
y_i     = LN1(x_i + c_i)                        (résidu)
f_i     = W2 · sig(W1 · y_i + b1) + b2          (sigmoïde rationnelle de reseau.rose)
o_i     = LN2(y_i + f_i)                        (résidu)
z[v]    = Bout[v] + Σ_k mul(Wout[v,k], o_i[k]) ; p = softmax(z)
```

**LayerNorm simplifiée** — choix explicite : `LN(u) = mul(u − moyenne(u), gain) + biais`, **sans division par la variance ni racine carrée**. C'est une variante de LayerNorm, pas la LayerNorm canonique ; elle est retenue parce qu'elle n'introduit ni `sqrt` ni division variable en virgule fixe. À valider par le test de gradient de la phase 2. **[HYPOTHÈSE]**

### 1.5 Rétropropagation

Les équations de l'attention sont **déjà écrites et testées** dans `llm_mots_attn.rose` (lignes 21–24 et §2) ; on les réutilise telles quelles en ajoutant les deux résidus, les deux LN et le FFN :

```
err[v]        = p[v] − 1{v = cible}
dWout[v,k]   += err[v]·o[k] ;             dBout[v] += err[v]
do[k]         = Σ_v err[v]·Wout[v,k]
dLN2, dW2, db2, dW1, db1 : via la dérivée EXACTE sig'(u) = E³/(2(E+|U|)²)  (reseau.rose, ia_sig_der)
dy[k]        += do[k] + dFFN[k]
dWo          += dc ⊗ x ;  dx_attn = Woᵀ·dc
da           = dx_attn·v ;  ds = a·(da − Σ a·da)      (softmax + masque)
dq = ds·k ;  dk = ds·q ;  dv = a·dx_attn
dQ += dq⊗x ; dK += dk⊗x ; dV += dv⊗x
dE[tok_i] += Qᵀdq + Kᵀdk + Vᵀdv ;   dP[i] += idem
dLN1, puis y_i += x_i + c_i  (résidu)
```

⚠ Piège documenté : dans `llm_mots.rose`, une couche cachée avec dérivée **approchée** `sig'≈0,35` a produit `dus0=-1`, `dxs0=0`, `gE0=0` et `E` inchangé avant/après — **gradient d'embedding exactement nul** [MESURE, LLM_MOTS.md §« Variante abandonnée »]. La brique `ia_sig_der` de `reseau.rose` donne une dérivée non nulle, mais **cela ne garantit pas** que la pile profonde gardera un gradient exploitable à `E=1/100000` : c'est précisément le test de la phase 2.

### 1.6 Entraînement et génération multi-tours

- **Entraînement** : batch complet sur les jetons d'entraînement (1069 jetons / 1068 positions **[MESURE]**), une mise à jour simultanée de tous les blocs, comme dans `llm_mots.rose`. Mini-batch de 16 si une limite de taille de liste se manifeste (voir §3.2).
- **Contexte multi-tours** : ring buffer de `T = 16` jetons ; séparateurs `UT`/`AT` ; le cache `Q/K/V` est calculé **une fois par jeton** (`lm_cache_vite` de `llm_mini.rose`) et conserve les jetons des tours précédents. À chaque nouveau jeton, on ne recalcule que sa propre ligne Q/K/V et on éjecte le plus ancien.
- **Décodage** : `argmax` d'abord (seul échantillonneur éprouvé dans les deux prototypes). Température/top-k sont **à ajouter et à mesurer**, pas supposés disponibles. Arrêt sur `FIN` ; garde-fou « ne pas émettre `FIN` avant 6 jetons » repris de `lm2_generer_mot`.
- **Persistance** : `lm2_sauvegarder` / `lm2_charger` (texte d'entiers), déjà vérifiés (`recharge_identique=vrai`).

---

## 2. Budget paramètres — **[CALCUL]**, pas une mesure

| Bloc | Formule | Entiers |
|---|---|---:|
| Plongements `E[V][d]` | 64 × 16 | 1 024 |
| Positions `P[T][d]` | 16 × 16 | 256 |
| `Wq, Wk, Wv, Wo` | 4 × (16 × 16) | 1 024 |
| 2 LayerNorm (gain + biais) | 2 × (16 + 16) | 64 |
| FFN `W1,b1,W2,b2` | 16×64 + 64 + 64×16 + 16 | 2 128 |
| Tête `Wout, Bout` | 64 × 16 + 64 | 1 088 |
| **Total (L=1)** | | **5 584** |
| **Total (L=2, même couche répétée)** | + 3 216 | **8 800** |

Mémoire **[CALCUL]** : 5 584 × 8 octets = **44 672 octets** (~43,6 KiB) en `i64`, avant en-tête et sérialisation texte. Avec `L=2` : ~69 KiB. À comparer aux ordres de grandeur **déjà étiquetés estimations** dans `LLM_FAISABILITE.md §5.1` : GPT-2 small = 936 Mo de poids, cache KV = 302 Mo — **pas des mesures**, et sans commune mesure avec ce prototype.

Comparaison aux prototypes mesurés **[MESURE]** : `llm_mini` = 258 entiers, `llm_mots` = 476 (478 avec en-tête), `llm_mots_attn` = 700 (703 avec en-tête). La proposition est donc **~11,7× `llm_mots`** et **~8,0× la variante attention** **[CALCUL]**. La RAM (121 Gi) n'est pas le blocage ; le calcul et la qualité le sont.

---

## 3. Coût par token — mesures d'abord, projections ensuite

### 3.1 Tableau des mesures existantes (conditions incluses)

Toutes avec `ROSE_SANS_JIT=1 ./rose/target/release/rose` (Rose 0.1.93). Sources : `LLM_FAISABILITE.md` §3, §9.3, §10.3, §11.4 ; `LLM_MOTS.md` addenda.

| # | Mesure | Valeur rejouée | Conditions |
|---:|---|---:|---|
| M1 | Inférence 1 position, prototype initial | 17–18 ms | V=4, d=8, n=16 |
| M2 | 15 prédictions, prototype initial | 141–142 ms (~**9,5 ms/position**) | idem ; 2 passages |
| M3 | 100 pas d'entraînement (tête seule), initial | 15 103 / 15 374 ms | idem |
| M4 | 15 prédictions avec cache Q/K/V | 23–24 ms | §9.3 / §10.3, 7 séries A/B |
| M5 | 100 pas avec cache Q/K/V | 2 622–2 680 ms | 7–14 séries, médiane ~2 649,5 ms |
| M6 | 100 pas sans copie de modèle (`lm_entrainer_opt`) | **384 ms** (380–386) | A/B entrelacé, 7 séries |
| M7 | 15 prédictions, **voie rapide** `lm_*_vite` | **5 ms** (4–5), ×4,6 | 9 séries A/B entrelacées |
| M8 | 100 pas, **voie rapide** | **188 ms** (188–189), ×2,0 | 9 séries A/B entrelacées |
| M9 | 20 époques, `llm_mots` (476 param., 1068 positions) | **25 641 ms** médiane (25 516–26 182), 3 ex. | validation 65/250 |
| M10 | 8 époques, baseline / variante attention | 10 776 ms / 67 231 ms (×6,2) | 7 paires entrelacées, val 48 / 4 sur 250 |
| M11 | 20 époques, variante attention | 168 494 ms, val 32/250 | pas 500, mini-batch 16 |
| M12 | Précision exp fixe | erreur < 0,11 % sur `[-16,0]` | table §4 |
| M13 | Somme softmax | `E − δ`, δ ≤ nb_classes ; 99 997 sur 4 classes | invariance par translation exacte (écart 0) |

**[CALCUL, dérivé de M2]** « ≈ 2,8 µs par multiplication » vient de `~3 400 mul/position` et `9,5 ms/position` dans le §5.3. **Ce n'est pas une mesure directe d'une multiplication**, et c'est un chiffre de la version *avant* optimisation. Le §5.3 lui-même le qualifie de constat daté du 29/11. Ne pas le présenter comme le coût courant.

### 3.2 Projections — explicitement pas des mesures

Modèle de la §1 : ~5 280 multiplications par jeton généré avec cache **[CALCUL]** :

```
3·d² (Q,K,V du nouveau jeton) = 768
T·d scores + T·d pondération valeurs = 256 + 256
Wo = d² = 256 ; LN ≈ 32 ; FFN = 2·d·4d = 2048 ; tête = V·d = 1024
exp : (T + V)·8 carrés = 640
```

| Projection | Formule | Résultat | Statut |
|---|---|---:|---|
| P1 | 5 280 mul × 2,8 µs **[dérivé de M2, obsolète]** | ~14,8 ms/token | **[PROJECTION]** borne pessimiste datée |
| P2 | (5 ms / 15 positions **[M7]**) × (5 280 / 3 400) | ~0,52 ms/token | **[PROJECTION]** borne optimiste |
| P3 | Réponse de 100 jetons | ~50 ms … 1,5 s | **[PROJECTION]** |
| P4 | 20 époques sur 1 068 positions avec 5 584 param. | 25,6 s **[M9]** × (5 584/476) ≈ **~5 min**, hors surcoût attention T² | **[PROJECTION]** — à mesurer, pas un fait |
| P5 | GPT-2 small, 2,4·10⁹ mul/token → ~1,9 h/token | §5.3 du 29/11, **sans cache KV** | **[PROJECTION]** historique, **ne pas reciter comme fait courant** |

Fourchette honnête : **0,5 à 15 ms/token projetés**, soit un facteur ~30 d'incertitude. Elle ne sera réduite qu'en mesurant le modèle réel. Le seul chiffre réellement mesuré sur un décodeur de cette famille reste **M7 : 5 ms pour 15 positions sur un V=4/d=8/n=16** — pas sur le modèle de la §1.

Limite transverse mesurée : au-delà d'environ **100 000 cases**, `joindre` + copie de liste perd des éléments (une liste de 136 705 puis 8 545 puis 29 905 est devenue 29 903 après copie) **[MESURE, LLM_MOTS.md]**. Tout buffer du modèle proposé doit rester sous quelques milliers de cases ; c'est pour cela que la variante attention utilisait un mini-batch de 16 et des listes < 5 000 cases.

---

## 4. Les trois blocages les plus durs, et un contournement testable chacun

Matériel disponible pour les tests : 20 cœurs, 121 Gi, GPU physique mais **inutilisable depuis Rose** (aucun noyau CUDA exposé), aucun poids externe autorisé.

### Blocage 1 — Coût de calcul : pas de noyau tensoriel dans Rose

**Preuve** : M1–M8 ; M7 reste 5 ms pour 15 positions sur un vocabulaire de 4. Le moteur n'a ni type tenseur, ni noyau vectorisé/FMA, ni accumulation `i128` exposée à Rose **[MESURE/constat §11.5]**. Les gains obtenus (×4,6 inférence, ×39,4 entraînement) viennent d'une **réorganisation des calculs dans le langage**, pas d'un noyau nouveau.

**Étape de contournement testable** : écrire **un seul** micro-banc Rose (aucune modification du moteur) qui compare, sur des vecteurs `i64` plats de dimensions 8, 16, 64, 128, (a) un `lm_dot` idiomatique avec appels de fonction et (b) une boucle directe indexée dans une liste plate avec accumulation locale, le tout en `ROSE_SANS_JIT=1`, **A/A/A entrelacé, ≥6 échantillons, médianes**. Mesurer le nombre réel de `mul` par jeton du modèle de la §1 et le comparer à P1/P2. Critère : le banc donne une borne supérieure **< 20 ms/token** et un écart A/A < 5 %. Si le banc ne passe pas, ne pas attribuer le gain à un « noyau », seulement à une réorganisation.

### Blocage 2 — Précision et stabilité du gradient en virgule fixe à travers la pile

**Preuve** : couche cachée à dérivée approchée → gradient d'embedding **exactement nul** [MESURE] ; softmax somme à `E−δ` donc « ça interdit d'enchaîner des couches sans renormaliser » [MESURE, §4] ; réglage agressif (pas 2000) de la variante attention → poids de milliers de chiffres, temps non borné, rejeté [MESURE]. Bonus : `E³ = 10^15 ≪ 2^63` est une contrainte d'overflow **[CALCUL]** — passer à `E = 10^6` donnerait `E³ = 10^18`, encore sous `9,22·10^18`, mais `E = 10^7` dépasserait.

**Étape de contournement testable** : un **test de gradient par différences finies** en Rose sur un mini-échantillon (2 positions, V=64, d=16), en comparant `dWout`, `dE`, `dQ` analytiques à `(perte(w+h) − perte(w−h))/(2h)` avec `h = 1000` (soit 0,01 en virgule fixe, largement au-dessus du quantum 1/100000). Refaire à `E = 10^5` puis `E = 10^6` **[CALCUL : encore dans i64]**. Critère : écart relatif < 1 % sur au moins 3 blocs sur 4 et aucun débordement sur 1 000 mises à jour. Si le test échoue aux deux échelles, **la pile profonde en virgule fixe est abandonnée** — pas « réparée par des réglages ».

### Blocage 3 — Données, tokenisation et évaluation : le signal est trop faible

**Preuve** : corpus local de 208 mots / 1 320 jetons **[MESURE]** ; validation plafonne à **65/250** et ne bouge plus quand on multiplie les pas par 5 (65, 65, 65, 64, 64, 66 sur les six réglages balayés) **[MESURE]** ; `novelty_val = 0/12` **aussi bien pour la baseline que pour l'attention** **[MESURE]** ; fenêtre 3 et têtes par position ont toutes deux échoué (52/250, 54/250) **[MESURE]** ; l'attention perd 21 positions à 20 époques et 44 à 8 époques **[MESURE]**. Il n'existe **aucun corpus de dialogue** dans le périmètre — seulement des listes de mots.

**Étape de contournement testable** : construire le vocabulaire sous-mots de la §1.2, **sans BPE appris**, et rejouer exactement le même split déterministe (`indice % 5 == 4`), les mêmes 12 préfixes et la même métrique `novelty_val`. Ajouter un **protocole de cohérence multi-tours fermé** : insérer un jeton-clé au tour 1, puis demander au tour 3 un `argmax` parmi 4 candidats ; mesurer le nombre de tours où le bon candidat est rendu. Critère : `novelty_val > 0/12` **et** précision validation strictement > 65/250 à **budget mur égal** (30 s), **et** rappel ≥ 2 tours sur 3. Aucun de ces seuils n'est une prédiction : ce sont des conditions d'acceptation.

---

## 5. Feuille de route — 4 phases, critères mesurables et abandon explicite

Chaque phase est **entrelacée A/B/A avec ≥6 échantillons et médianes** ; les temps sont relevés par `millisecondes()` dans un seul processus, sous `ROSE_SANS_JIT=1`. Aucune phase ne commence avant que la précédente ait publié sa preuve de sortie (fichier de log lu, pas intention).

### Phase 1 — Socle sous-mots et inférence causale (Q/K/V encore figés)

Livrable : tokenizer déterministe V=64, modèle à 2 têtes, résidus, LN simplifiée, FFN, tête de sortie, cache multi-tours ; **aucun entraînement des poids d'attention**.

- **Réussite** : sortie octet-pour-octet identique entre deux exécutions ; 15 prédictions ≤ 100 ms **[seuil de test, à comparer à M7 = 5 ms]** ; tests de causalité (le futur ne change pas la distribution) verts ; queue du cache égale à la voie non-cache entier pour entier.
- **Abandon** : si l'inférence dépasse 100 ms sur 15 positions, ou si l'égalité cache/non-cache échoue d'un seul entier → ne pas empiler ; rester sur `llm_mini.rose` + `lm_*_vite`.

### Phase 2 — Rétropropagation complète et test de gradient

Livrable : gradients de tous les blocs (`E`, `P`, `Q/K/V/Wo`, LN, FFN, tête), test de différences finies.

- **Réussite** : gradient check < 1 % sur ≥3 blocs/4 aux deux échelles `E=10^5` et `E=10^6` ; perte d'entraînement décroissante sur 20 époques ; au moins 4 blocs dont la valeur change réellement.
- **Abandon** : gradient nul ou écart > 1 % aux deux échelles ; débordement `i64` ; instabilité avant 100 mises à jour → **abandon de la pile profonde en virgule fixe**, retour au modèle log-bilinéaire de `llm_mots.rose`.

### Phase 3 — Entraînement sur corpus local et pilotage

Livrable : batch complet (ou mini-batch 16 si nécessaire), split 167/41 inchangé, mesure validation et temps/token.

- **Réussite** : précision validation **> 65/250** à budget mur égal (30 s) **[référence M9 = 65/250]** ; temps/token médian ≤ 20 ms avec cache **[seuil de test ; P1/P2 donnent 0,5–15 ms]** ; perte en baisse ; dispersion A/A < 5 %.
- **Abandon** : validation ≤ 65/250 **et** `novelty_val = 0/12` après deux budgets murs différents → le transformeur n'apporte rien de mesurable ici ; clore la voie et documenter l'échec, comme pour `llm_mots_attn.rose`.

### Phase 4 — Conversation multi-tours et verdict

Livrable : ring buffer `T=16`, séparateurs `UT/AT`, génération autorégressive sur 3 tours, `novelty_val`, bilan daté.

- **Réussite** : 3 tours consécutifs sans réinitialisation du contexte ; token-clé rappelé au tour 3 dans ≥2 cas sur 3 ; `novelty_val > 0/12` **[référence mesurée : 0/12]** ; séparation train/validation vérifiée (aucun mot de validation n'a contribué à un gradient) ; rapport daté avec commandes de rejeu.
- **Abandon** : contexte perdu au tour 2, ou temps/token > 50 ms, ou génération répétitive (même jeton > 50 % des positions) → **ne pas revendiquer « conversation cohérente »** ; livrer uniquement un générateur mono-tour et le documenter comme tel.

---

## 6. Ce qui n'est PAS faisable ici (pour éviter toute surrenchérissement)

| Non-faisable | Raison sourcée |
|---|---|
| **Poids GPT / modèles HuggingFace / poids externes** | Interdits par le chantier ; aucun poids téléchargé ni lu dans les explorations précédentes [MESURE]. Le modèle doit être entraîné ici, depuis le corpus intégré. |
| **BPE 32 000 / 100 000 jetons** | Aucun tokenizer sous-mots appris dans le dépôt ; `alignement.rose` fait du word-level par base 1 000 000, `llm_mots.rose` du character-level V=28. Le vocabulaire proposé est **64 jetons fixes**, pas un BPE. |
| **GPU / CUDA / FMA / tenseurs** | Le GPU GB10 est physique et pilote chargé [MESURE], **mais Rose n'expose aucun noyau GPU** et le moteur n'a ni type tenseur ni FMA [MESURE]. Aucune accélération GPU ne peut être supposée dans le budget. |
| **Français fluide garanti** | 208 mots, `novelty_val = 0/12`, validation 65/250 [MESURE]. Les mots générés (`roeree`, `fleree`, …) sont des suites plausibles, **pas du français correct**. Aucune phrase mémorisée, aucune traduction, aucune réponse utile démontrée. |
| **JIT comme accélérateur** | Le banc échoue sous JIT (`index sur une valeur qui n'est pas une liste`) ; `ROSE_SANS_JIT=1` reste obligatoire [MESURE]. |
| **GPT-2 small en temps raisonnable** | Projection datée du 29/11, sans cache : ~1,9 h/token **[PROJECTION]**. Même re-mesurée, elle resterait hors périmètre matériel et hors périmètre « aucun poids externe ». |
| **Instruction suivie / assistant utile** | Aucun corpus de dialogue, aucun alignement, aucun test de préférence dans le périmètre. Le chantier livre au mieux un **générateur++ avec mémoire de contexte**, pas un assistant. |

---

## 7. Protocole de re-mesure (à exécuter par le chantier suivant, pas ici)

```bash
cd /home/clausake/Stefan/ROSE
B=./rose/target/release/rose                       # re-lire `version` avant de croire les chiffres
$B version
$B verif briques/ia/llm_mini.rose                  # 57/57 attendu (constat 30/11)
$B verif briques/ia/llm_mots.rose                  # 91/91 attendu (constat 30/11)
ROSE_SANS_JIT=1 $B briques/tests_llm_mini.rose | tail -1
ROSE_SANS_JIT=1 $B briques/tests_llm_mots.rose | tail -1
ROSE_SANS_JIT=1 $B briques/ia/demo_llm_cache.rose  # contrôle 23–24 ms / 15 prédictions
ROSE_SANS_JIT=1 $B briques/ia/demo_llm_opt.rose    # contrôle 384 ms / 100 pas
ROSE_SANS_JIT=1 $B briques/ia/demo_llm_rapide.rose # voie rapide 5 ms / 188 ms
```

Toute valeur relue doit être datée à nouveau. Un changement de binaire, de quantification interne ou de topologie rend les tableaux §3 caducs.

---

## 8. État des lieux factuel (fin de ce chantier)

- **Fait** : un seul fichier a été créé, `rose/docs/LLM_CHAT_ARCHI.md` (ce document). Aucun code Rose, aucun `.rs`, aucun autre doc, aucune publication git.
- **Fait** : 8 fichiers sources/docs ont été lus intégralement ou dans les passages cités ; les chiffres M1–M13 proviennent des deux docs de mesures et des en-têtes de code, pas d'une spéculation.
- **Fait** : matériel re-mesuré le 30/11 : 20 cœurs, 121 Gi, GPU NVIDIA GB10 présent mais non exploité par Rose, binaire Rose 0.1.93.
- **Fait** : l'architecture complète (sous-mots, plongements, positions, 2 têtes, résidus, LN, FFN, tête, backprop, multi-tours) est **décrite et chiffrée** ; sa faisabilité computationnelle reste **à mesurer**.
- **Non fait** : aucun modèle de la §1 n'a été écrit, entraîné ou généré. Les seuils des phases 1–4 sont des critères d'acceptation, **pas des résultats obtenus**.
- **Décision conservée** : le meilleur modèle réellement livré à ce jour reste `llm_mots.rose` (91/91 tests, 65/250 en validation, `novelty_val=0/12`) ; la variante attention reste rejetée (6,2× plus lente et moins précise). Rien dans ce document ne les modifie.

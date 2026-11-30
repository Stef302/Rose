# LLM_CHAT_EVAL — protocole d'évaluation du futur modèle conversationnel Rose

## Statut — à lire avant toute interprétation

Ce document définit **un protocole de mesure**, il ne rapporte **aucune mesure de
qualité d'un modèle**. Aucun modèle conversationnel n'a été entraîné, chargé ou
évalué dans ce chantier. Les seuls chiffres qui suivent sont :

1. des **définitions arithmétiques** (échelle en virgule fixe, bornes des
   métriques) ;
2. des **valeurs calculées à la main** sur des entrées intégrées, utilisées
   comme attentes de tests ;
3. des **seuils proposés** pour la phase suivante, explicitement marqués comme
   propositions de protocole, jamais comme des performances observées.

Les seuils devront être révisés après une première campagne de mesure réelle.

Fichiers du chantier (les seuls modifiés) :

- `briques/ia/llm_chat/eval.rose` — module de métriques et fixture intégrée ;
- `briques/tests_llm_chat_eval.rose` — 101 cas de test ;
- `rose/docs/LLM_CHAT_EVAL.md` — ce document.

Vérification exécutée (résultat réel, pas une intention) :

```bash
cd /home/clausake/Stefan/ROSE
ROSE_SANS_JIT=1 ./rose/target/release/rose verif briques/ia/llm_chat/eval.rose
# → vérifié
ROSE_SANS_JIT=1 ./rose/target/release/rose verif briques/tests_llm_chat_eval.rose
# → vérifié
ROSE_SANS_JIT=1 ./rose/target/release/rose briques/tests_llm_chat_eval.rose
# → 101 lignes « OK n … », puis « TOUS LES CAS SONT VERTS : 101 »
```

`ROSE_SANS_JIT=1` est obligatoire : le JIT du binaire présent casse les
boucles imbriquées des prototypes LLM (même contrainte que
`briques/tests_llm_mots.rose`).

## Représentation des valeurs

- Échelle `E = ev_E() = 100000`. Une valeur `x` représente `x / E`.
  Toutes les métriques rendent un entier dans `[0, E]`.
- Entrée invalide (longueurs incompatibles, token hors vocabulaire, probabilité
  hors `[0, E]`, dialogue mal formé, échelle ≤ 0) : `ev_ERR() = -1`.
  Aucun fallback silencieux, aucune valeur par défaut, aucune exception masquée.
- Rose ne permet pas de littéral de liste vide vérifiable ici
  (`[]` → « Liste vide : le type d'élément est introuvable »). Les listes de
  travail commencent donc par une **sentinelle non comptée** : `-1` pour les
  entiers (tokens et codes de n-grammes sont ≥ 0), `""` pour les chaînes.
  `ev_nb_i` / `ev_nb_s` retranchent cette sentinelle.
- Le pont vers le modèle génératif existant se fait par
  `importer "briques/ia/llm_mots.rose"`. Le jeu de tokens tenus à l'écart est
  `lm2_corpus_val()`, obtenu par la règle déterministe « indice du mot ≡ 4 mod 5
  dans `lm2_mots()` » (aucun mot n'appartient aux deux ensembles).

## Métrique A — précision du token suivant sur validation tenue à l'écart

**Définition.** Sur `N` positions alignées, avec `pred_t` le token prédit et
`cible_t` le token attendu :

```
precision = E * card({ t : pred_t = cible_t }) / N      (arrondi par troncature)
```

**Calcul en Rose.** `ev_precision(preds, cibles, echelle)` compare deux listes
d'entiers déjà alignées ; c'est la forme testable sur une liste fournie.
`ev_precision_modele(m, toks, n, echelle)` appelle `lm2_correct(m, toks, n)` et
applique le même ratio. L'appelant passe le corpus de validation
(`lm2_corpus_val()`), jamais le corpus d'entraînement : la séparation est une
responsabilité de l'appelant, pas une propriété magique de la métrique.

**Prouve.** La capacité du modèle à choisir le bon token suivant sur des
séquences jamais vues à l'entraînement. Sensible à la tokenisation.

**Ne prouve pas.** Ni la qualité d'une réponse complète, ni la cohérence
dialogue, ni la généralisation hors du vocabulaire (les tokens inconnus sont
rejetés par la fonction `*_modele`), ni l'absence de fuite si l'appelant passe
mal ses listes. Une précision élevée peut coexister avec un modèle qui
génère des séquences triviales.

**Domaine / erreurs.** `[0, E]` ; `-1` si une liste est vide, si les longueurs
diffèrent, si un token est hors `[0, V)` ou si `n < 2`.

## Métrique B — proxy de perplexité en virgule fixe

**Définition.** Pour chaque position, soit `p_t ∈ [0, E]` la probabilité que le
modèle attribue au token cible. On calcule l'écart `d_t = E - p_t` (0 si la
cible est certaine, E si elle est impossible), puis :

```
somme_ecarts = Σ_t d_t                      ∈ [0, N*E]
proxy_moyen  = floor(somme_ecarts / N)      ∈ [0, E]
produit      = P initialisé à E, puis P ← floor(P * p_t / E) pour chaque t
```

Le produit est une probabilité jointe en virgule fixe : il vaut `E` pour une
suite de cibles certaines et `0` dès qu'une cible a probabilité nulle.

**Calcul en Rose.** `ev_somme_ecarts(ps, echelle)`, `ev_proxy_moyen(ps, echelle)`
et `ev_produit_cibles(ps, echelle)` travaillent sur une liste de probabilités
cibles fournie. `ev_probas_cibles_modele(m, toks, n, echelle)` extrait ces
probabilités de `lm2_proba` (softmax en virgule fixe déjà présent dans
`llm_mots.rose`), et `ev_proxy_modele` compose les deux. **Aucun `exp`, aucun
`log` coûteux n'est appelé** : ce n'est pas une perplexité au sens
`exp(-1/N Σ log p_t)`, mais un proxy de surprise moyen. La contrainte
`echelle == ev_E()` est explicite : un modèle dont la softmax utiliserait une
autre échelle est refusé, pas converti silencieusement.

**Prouve.** Une tendance : plus le proxy moyen est bas, plus la masse de
probabilité placée sur les cibles de validation est forte. Le produit donne une
vue multiplicative, plus sensible aux échecs isolés.

**Ne prouve pas.** Une perplexité comparable à celle d'un autre modèle utilisant
une vraie fonction `log` ou une autre échelle. Le proxy ne respecte pas
l'additivité des log-probabilités, écrase les petites probabilités (toutes à
`p = 0` donnent le même écart maximal `E`) et n'est donc pas adapté au classement
fin de modèles très faibles. Il doit être utilisé comme contrôle de non-régression
relatif, jamais comme une valeur absolue interprétable.

**Domaine / erreurs.** Somme `[0, N*E]`, moyenne et produit `[0, E]` ; `-1` si
la liste est vide, si une probabilité est hors `[0, E]`, si l'échelle est
incompatible avec celle du modèle.

## Métrique C — taux de nouveauté

**Définition.** Sur `G` séquences générées, avec `T` l'ensemble d'entraînement
et `V` l'ensemble de validation :

```
nouveauté = E * card({ g ∈ G : g ∈ V et g ∉ T }) / |G|
```

Une chaîne vide n'est pas comptée comme nouvelle (règle explicite). La
comparaison est **exacte, sensible à la casse** : `Rose` et `rose` sont deux
séquences distinctes. La fixture est entièrement en minuscules.

**Calcul en Rose.** `ev_nouveaute(seqs, train, val, echelle)`. Le pont depuis
des tokens est `ev_tokens_en_chaine(toks, V)`, qui s'arrête au jeton `FIN` ;
`ev_tokens_valides(toks, V)` doit être appelé avant (une liste invalide rend
`""`, règle testée explicitement).

**Prouve.** Que le modèle produit au moins parfois des séquences qui existent
dans le texte tenu à l'écart sans avoir été vues à l'entraînement — forme faible
de généralisation lexicale.

**Ne prouve pas.** Que ces séquences sont pertinentes, grammaticales ou
sémantiquement correctes. Le taux peut être gonflé en émettant des mots rares
de validation hors contexte. Il mesure une couverture, pas une qualité. Une
séquence présente à la fois dans `T` et dans `V` est comptée comme **non neuve**
(par précaution contre les fuites).

**Domaine / erreurs.** `[0, E]` ; `-1` si aucune séquence ou si échelle ≤ 0.

## Métrique D — taux de répétition de n-grammes

**Définition.** Pour un ordre `n ≥ 1` et un vocabulaire de taille `V`, chaque
n-gramme est codé en base `V` : `code = ((t_1*V + t_2)*V + ... )`. Soit `D` le
nombre de codes DISTINCTS et `R` le nombre de codes distincts apparaissant au
moins deux fois dans la séquence :

```
repetition = E * R / D
```

Séquence plus courte que `n` : aucun n-gramme, taux défini à `0` (convention
explicite, testée). Token hors `[0, V)` : erreur.

**Calcul en Rose.** `ev_repetition(toks, n, v, echelle)` calcule les codes à la
volée avec `ev_code_position`, déduplique via `ev_dedup_i`, puis recompare chaque
code distinct à toutes les positions.

**Prouve.** Une tendance à la boucle / au collage de motifs, typique d'un
modèle autoregressif trop déterministe. Un taux élevé sur les bigrammes est un
signal de dégradation.

**Ne prouve pas.** Une mauvaise qualité intrinsèque : certaines langues ou
certains registres répètent légitimement des motifs. Le taux dépend fortement
de `n` et de la tokenisation ; il doit toujours être rapporté avec sa taille de
n-gramme. Il ne détecte pas les répétitions de sens avec des mots différents.

**Domaine / erreurs.** `[0, E]` (ou `0` si la séquence est trop courte) ; `-1`
si `n < 1`, `V < 1`, échelle ≤ 0 ou token invalide.

## Métrique E — score de cohérence de dialogue

**Définition.** Le dialogue est une liste alternant question (indice pair) et
réponse (indice impair). Pour chaque échange `(q, a)` :

```
mots(q)      = mots distincts de q après normalisation ASCII minuscule
reuse        = E * card(mots(q) ∩ mots(a)) / card(mots(q))
contradiction= vrai si les DEUX membres d'une paire antonyme sont dans a
               et ne sont pas déjà tous les deux dans q
score_echange= 0 si contradiction, sinon reuse
coherence    = moyenne des score_echange sur tous les échanges
```

Paires antonymes intégrées (8) : oui/non, grand/petit, jour/nuit, chaud/froid,
vrai/faux, matin/soir, haut/bas, ici/loin. Normalisation : majuscules ASCII →
minuscules, tout caractère non alphanumérique ASCII devient séparateur.

**Calcul en Rose.** `ev_normaliser`, `ev_mots`, `ev_uniques`, `ev_compte_mot`,
`ev_reuse`, `ev_ant_a`/`ev_ant_b`, `ev_paire_dans`, `ev_contradit`,
`ev_coherence_pair`, `ev_coherence`. Une variante purement sur jetons,
`ev_reuse_tokens`, permet de tester la réutilisation sans passer par des
chaînes.

**Prouve.** Une forme très faible de « rester dans le sujet » : la réponse
réutilise le vocabulaire de la question et n'introduit pas de paire antonyme
évidente. Utile comme garde-fou de dégradation, pas comme évaluation de
l'intention.

**Ne prouve pas.** La cohérence sémantique, la vérité des affirmations, le
raisonnement, le ton ou le respect d'un rôle. Une réponse peut réutiliser tous
les mots de la question et rester absurde. Les accents sont traités comme des
séparateurs, pas normalisés (`é` ≠ `e`) : limitation connue et assumée. La liste
d'antonymes est fermée et ne couvre pas la langue.

**Domaine / erreurs.** `[0, E]` ; `-1` si le dialogue est vide, de longueur
impaire (question sans réponse), ou si l'échelle est ≤ 0. Question sans mot :
`reuse = 0` (convention explicite).

## Jeu de référence intégré

Toutes les entrées sont écrites dans `eval.rose`, sans fichier ni réseau :

| Fonction | Contenu |
|---|---|
| `ev_fixture_preds()` / `ev_fixture_cibles()` | `[0,1,2,0,5]` / `[0,1,3,4,5]` |
| `ev_fixture_probas()` | `[100000,50000,25000,0]` |
| `ev_fixture_tokens()` | `[0,1,2,0,1,2,0]` |
| `ev_fixture_seq_tokens()` | `[17,14,18,4,27]` = « rose » + `FIN` |
| `ev_fixture_train()` / `ev_fixture_val()` | mots vus / mots tenus à l'écart |
| `ev_fixture_genere()` | `jardin, rose, inconnu, lumiere, chat` |
| `ev_fixture_dialogue()` | 3 échanges dont un avec contradiction |

Attentes calculées à la main et vérifiées par les tests (arithmétique sur les
entrées ci-dessus, **pas** des mesures de modèle) :

| Cas | Valeur attendue |
|---|---|
| précision (3 corrects / 5) | 60000 |
| somme des écarts (0+50000+75000+100000) | 225000 |
| proxy moyen (225000 / 4) | 56250 |
| produit (présence d'un `p = 0`) | 0 |
| nouveauté (2 neuves / 5) | 40000 |
| répétition bigrammes (3 distincts, tous répétés) | 100000 |
| répétition trigrammes (2 répétés / 3 distincts) | 66666 |
| cohérence (100000 + 0 + 0) / 3 | 33333 |

## Seuils d'acceptation proposés pour la phase suivante

⚠️ **Toutes les valeurs de ce tableau sont des PROPOSITIONS DE PROTOCOLE.
Elles n'ont jamais été mesurées sur un modèle Rose.** Elles servent de point de
départ à la campagne suivante et doivent être remplacées par des seuils issus
de mesures re-mesurées, pas recopiées d'ici.

| Métrique | Proposition | Justification (design, pas mesure) |
|---|---|---|
| A. Précision validation | ≥ précision du modèle non entraîné mesurée dans la MÊME campagne, et > 50000 (hasard sur `V = 28` ≈ 3571, seuil volontairement bien au-dessus) | Une comparaison A/A entraîné/non entraîné prouve un effet de l'apprentissage ; la valeur absolue plancher n'est qu'une garde-fou |
| B. Proxy de perplexité | ≤ proxy du modèle non entraîné mesuré dans la MÊME campagne ; toute régression > 5 % relative rejette la version | Le proxy n'a pas d'échelle interprétable : seul le comparatif est sûr |
| C. Nouveauté | > 0 et < E ; variation entre deux exécutions = 0 (déterminisme exact) | 0 = aucun mot de validation produit ; E = tous les mots produits sont de la validation (suspicion de fuite ou de décodage forcé) |
| D. Répétition bigrammes | ≤ 2 × la valeur mesurée sur le corpus de référence, avec `n` et `V` rapportés | Empirique à calibrer ; le facteur 2 est une tolérance de design, pas un résultat |
| E. Cohérence | ≥ 50000 sur un jeu de dialogues de référence à écrire dans la phase suivante | Exige au moins la moitié du vocabulaire de la question réutilisé en moyenne ; à confirmer sur des dialogues réels |
| Déterminisme (toutes métriques) | écart exact = 0 entre deux exécutions avec la même graine | Condition nécessaire avant toute comparaison A/B |

Règles de campagne à respecter quand ces seuils seront réellement mesurés :

1. mesurer avant d'affirmer, jamais citer une spécification ou un README ;
2. comparer dans la même salve, avec les mêmes graine, corpus, tokenisation et
   échelle `E` ;
3. journaliser les échecs et les valeurs brutes, pas seulement les médianes ;
4. ne retenir un changement que s'il bat les deux contrôles voisins ;
5. re-mesurer après tout changement de modèle, de quantification ou de
   tokenisation : un seuil est un constat daté, pas une consigne permanente.

## État restant à faire (phase suivante, hors de ce chantier)

- Écrire le jeu de dialogues de référence servant au seuil E et le figer.
- Mesurer réellement les cinq métriques sur le modèle conversationnel, avec
  entraînement et validation tenus à l'écart, puis remplacer le tableau de
  seuils ci-dessus par des valeurs datées et justifiées.
- Étendre l'antonyme « ici/loin » et la normalisation des accents si la mesure
  montre que ces limitations dominent.
- Ne pas publier ni committer ces fichiers sans accord explicite.

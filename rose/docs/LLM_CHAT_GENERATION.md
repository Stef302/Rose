# LLM_CHAT_GENERATION — couche génération/conversation en Rose pur

**Date du constat : 30/11/2026. Statut : IMPLÉMENTÉ ET VÉRIFIÉ. Aucun commit, aucune publication, aucun `.rs` modifié, aucun poids téléchargé.**

Ce document décrit ce qui **tourne réellement** dans les fichiers livrés par ce chantier. Les valeurs marquées **[MESURÉ]** ont été obtenues par les commandes de rejeu ci-dessous, avec le binaire indiqué ; toute autre valeur est une **[DÉFINITION]** de l'algorithme, pas une mesure de qualité.

---

## 1. Périmètre

| Fichier | Rôle |
|---|---|
| `briques/ia/llm_chat/generer.rose` | Noyau de décodage : LCG, température entière, choix, arrêt EOS/longueur, décodage via `tokeniseur.rose`, garde-fou modèle absent, parser de modèle sauvegardé. |
| `briques/ia/llm_chat/conversation.rose` | Ring buffer `T=16`, formatage UT/AT, conservation du contexte sur 3 tours et plus, intégration des métriques `ev_reuse` / `ev_coherence` de `eval.rose`. |
| `briques/tests_llm_chat_generation.rose` | 86 cas, **faux modèle `md_*` défini dans le fichier de test**, aucune dépendance au vrai `modele.rose`. |
| `scripts/parler-llm-chat.sh` | Lanceur CLI : force `ROSE_SANS_JIT=1`, charge un modèle sauvegardé, **refuse explicitement** sinon. |
| `rose/docs/LLM_CHAT_GENERATION.md` | Ce document. |

Fondations lues, **non modifiées** : `rose/docs/LLM_CHAT_ARCHI.md`, `briques/ia/llm_chat/{corpus,tokeniseur,tenseur,eval}.rose`, `briques/ia/llm_mots.rose`, `scripts/parler-llm.sh`. Le fichier `modele.rose` (contrat `md_*`) est écrit par un autre agent : **ni implémenté, ni modifié ici**.

---

## 2. Décision d'architecture : pourquoi la distribution est une donnée

Le vérificateur d'import du binaire 0.1.93 exige qu'un fichier importé ne puisse appeler qu'une fonction définie dans **son propre chaînon d'import** ; une fonction définie par l'importateur reste « inconnue », et un fichier importé deux fois provoque « définie deux fois » ou des symboles écrasés. **[MESURÉ]** le 30/11/2026 sur des fichiers scratch (`Fonction 'md_double' inconnue`, `Fonction 'md_double' définie deux fois`).

Une bibliothèque ne peut donc pas « recevoir » une implémentation `md_sortie` de son appelant. En conséquence :

- `generer.rose` et `conversation.rose` **n'appellent aucun `md_*`** et n'importent pas `modele.rose` ;
- le cœur de boucle consomme une **liste plate de distributions** : `nb_pas * vocab` cases, la distribution du pas `k` occupant `dists[k*vocab .. (k+1)*vocab-1]` ;
- le **pilote** (lanceur CLI) appelle `md_sortie` du contrat et fournit les distributions, ou utilise `gen_pas` pour un pas à la fois ;
- le test fournit ses propres distributions via son faux `md_sortie`, ce qui teste 100 % de la boucle sans le vrai modèle.

C'est un choix de testabilité et de découplage, **pas** une approximation du modèle.

---

## 3. API exacte

### 3.1 `generer.rose`

Constantes : `gen_E() = 100000`, `gen_TEMPS_AVIDE() = 0`, `gen_TEMPS_NEUTRE() = 1`, `gen_ARRET_MAX() = 0`, `gen_ARRET_EOS() = 1`, `gen_ARRET_DIST_MANQUANTE() = 2`, `gen_MAX_DEF() = 16`.

| Signature | Effet |
|---|---|
| `gen_graine(graine: entier) -> entier` | Graine normalisée (<= 0 → 1). |
| `gen_lcg(etat: entier) -> entier` | LCG `a=1103515245`, `c=12345`, `m=2^31`, arithmétique exacte. |
| `gen_tirage(etat: entier, e: entier) -> entier` | `gen_lcg(etat) % e` ; 0 si `e <= 0`. |
| `gen_argmax(dist: liste<entier>) -> entier` | Index du maximum, le plus petit en cas d'égalité. |
| `gen_puissance_fixe(p, t, e) -> entier` | `p^t` en virgule fixe, une troncature arrondie par étape. |
| `gen_temperature(dist, t, e) -> liste<entier>` | `t=0` glouton (toute la masse sur l'argmax, somme `e`), `t=1` identité (somme = somme de `dist`), `t>=2` `p^t` renormalisé (somme exacte `e`, résidu dans la dernière case). |
| `gen_choix(dist, r) -> entier` | Sélection par distribution cumulée ; `r < 0` force l'argmax ; dist nulle → argmax. |
| `gen_pas(dist, t, graine, e) -> liste<entier>` | `[token_choisi, nouvel_etat_lcg]`. |
| `gen_detail(prefixe, dists, vocab, eos, max, t, graine, e) -> liste<entier>` | `[tokens..., arret]`. Le token EOS qui arrête n'est pas inclus. |
| `gen_tokens(...)` | `gen_detail` sans la dernière case ; liste vide = `[-1]`. |
| `gen_arret(...)` | Dernière case de `gen_detail`. |
| `gen_texte(tokens, tok) -> chaine` | `dc_decoder(tok, tokens)` ; `""` si séquence vide. |
| `gen_chaine_tokens(tokens) -> chaine` | Tokens séparés par des virgules. |
| `gen_resultat(prefixe, dists, vocab, eos, max, t, graine, e, tok) -> liste<chaine>` | `[texte_decode, tokens_en_chaine]` (Rose n'a pas de tuple). |
| `gen_modele_absent(modele) -> booleen` | Garde-fou structurel : longueur < 2, `modele[0] < 2` ou `modele[1] < 1`. |
| `gen_parser_entiers(texte) -> liste<entier>` | Parse décimal signé ; retour `[-1, valeurs...]` (sentinelle en tête). |
| `gen_modele_depuis_texte(texte) -> liste<entier>` | Parser sans sentinelle ; liste vide = `[-1]`. |

`gen_prefixe_nettoyer(prefixe, eos)` retire les EOS de fin ; séquence vide → `[-1]`.

### 3.2 `conversation.rose`

| Signature | Effet |
|---|---|
| `cv_T() = 16`, `cv_SEP() = dc_eos()`, `cv_UT() = "UT"`, `cv_AT() = "AT"`, `cv_ECHELLE() = 100000` | Constantes. |
| `cv_ring_creer() -> liste<entier>` | `[-1]`, sentinelle en tête. |
| `cv_ring_longueur`, `cv_ring_est_valide`, `cv_ring_est_plein` | Contrôles du ring. |
| `cv_ring_ajouter(ring, token)`, `cv_ring_ajouter_tokens(ring, tokens)`, `cv_ring_separateur(ring)` | Ajout avec éjection du plus ancien au-delà de 16. |
| `cv_ring_tokens(ring) -> liste<entier>` | Jetons utiles ; vide = `[-1]`. |
| `cv_format_invite(q)`, `cv_format_reponse(r)` | `"UT q"`, `"AT r"`. |
| `cv_tokeniser(tok, message)` | `dc_encoder` (BPE appris sur le corpus local). |
| `cv_preparer_tour(tok, ring, message)` | Séparateur + jetons du message, sans toucher au modèle. |
| `cv_tour(ring, question, reponse)` | Séparateur + question + séparateur + réponse, dans le ring. |
| `cv_historique_creer()`, `cv_historique_ajouter(h, q, r)`, `cv_historique_nb_tours(h)`, `cv_historique_dialogue(h)` | Historique `["", q1, r1, ...]`. |
| `cv_reuse(q, r)`, `cv_coherence(q, r)` | `ev_reuse` / `ev_coherence_pair` à `E=100000`. |
| `cv_metriques_tour(q, r, echelle) -> liste<entier>` | `[reuse, coherence]`. |
| `cv_coherence_dialogue(h)`, `cv_reutilise_contexte(q, r)`, `cv_reuse_tokens(q, a)` | Variantes. |
| `cv_modele_absent(m)`, `cv_refus_modele()` | Refus explicite, sans repli. |

### 3.3 Contrat `md_*` (référence, autre agent)

`md_creer(vocab, d, tetes, graine) -> liste<entier>`, `md_sortie(modele, tokens, n) -> liste<entier>`, `md_apprendre(modele, tokens, n, cible, pas) -> liste<entier>`, `md_taille() -> entier`, `md_est_valide(modele) -> booleen`. Ces fonctions ne sont **ni définies ni modifiées** dans les fichiers de ce chantier, sauf dans le fichier de test où un faux modèle conforme est écrit pour la vérification.

---

## 4. Protocole de génération

1. **Préfixe** : `cv_preparer_tour` tokenise le message avec le BPE local (`dc_apprendre(160)` dans le lanceur) et ajoute un séparateur EOS au ring.
2. **Distribution** : le pilote appelle `md_sortie(modele, contexte, pas)` ; la distribution est une liste de `vocab` entiers.
3. **Température** : `gen_temperature(dist, t, E)` avec `t=0` glouton, `t=1` neutre, `t>=2` plus net. Le lanceur utilise `t=1` **[DÉFINITION]**, pas un réglage mesuré.
4. **Tirage** : LCG déterministe, `r = gen_lcg(etat) % E`, puis `gen_choix`. Le LCG est une **source d'aléa pour l'échantillonnage uniquement**, jamais un modèle.
5. **Arrêt** :token EOS → `gen_ARRET_EOS()` ; `max` pas atteints → `gen_ARRET_MAX()` ; distribution absente → `gen_ARRET_DIST_MANQUANTE()`. Le EOS d'arrêt n'est pas rendu.
6. **Renvoi** : `gen_resultat` rend `[texte, tokens]` ; `gen_tokens` rend les tokens seuls ; `gen_arret` rend la cause d'arrêt.
7. **Métriques** : `cv_reuse` mesure la réutilisation des mots de la question dans la réponse ; `cv_coherence` met à 0 un échange contenant une paire antonyme absente de la question. Ce sont des **définitions de eval.rose**, pas des mesures de qualité du modèle.

Convention de liste : `-1` en tête = sentinelle ; `[-1]` = séquence de tokens vide (Rose refuse la liste vide).

---

## 5. Lanceur CLI

```
scripts/parler-llm-chat.sh "bonjour"
LLM_CHAT_MODELE=/chemin/modele.txt scripts/parler-llm-chat.sh "bonjour"
```

- `ROSE_SANS_JIT=1` est forcé par `env`.
- Binaire : `ROSE_BIN` ou `rose/target/release/rose`.
- Modèle : `LLM_CHAT_MODELE` ou `briques/ia/llm_chat/modele.txt`. Format = **liste plate d'entiers en texte**, un entier par séparateur quelconque (format produit par `md_creer`/`md_apprendre`).
- Sans `modele.rose` **ou** sans fichier de modèle : message explicite « Aucun modèle entraîné n'est disponible », code `3`. **Aucun fallback, aucune réponse codée en dur.**
- Le pilote Rose est généré dans `/tmp/opencode` puis supprimé ; tout le calcul est en Rose.

---

## 6. Limites (à ne pas franchir dans un rapport)

- **Pas de français garanti** : le corpus intégré et le vocabulaire BPE ne produisent pas des phrases correctes ; un modèle non entraîné rend des suites de caractères plausibles (constat ci-dessous). Aucune phrase mémorisée, aucune traduction, aucun assistant utile démontré.
- **Pas de sampling GPU** : le GPU GB10 est physique mais Rose n'expose aucun noyau CUDA ; tout est entier exact sur CPU.
- **Pas de poids externes** : aucun téléchargement, aucun HuggingFace, aucun `.rs` modifié.
- **Pas de JIT** : `ROSE_SANS_JIT=1` obligatoire (le JIT du binaire 0.1.93 casse les boucles imbriquées des prototypes LLM, voir `LLM_CHAT_ARCHI.md` §0.2).
- **Température entière** : `t` est un exposant de netteté (`0/1/>=2`), **pas** une température softmax flottante.
- **Distribution précalculée** : le cœur de boucle ne rappelle pas le modèle à chaque pas ; c'est le pilote qui fournit les distributions. Un modèle dont la distribution dépend fortement du contexte doit être piloté pas à pas avec `gen_pas`.
- **Aucune mesure de qualité** (`novelty_val`, précision validation, temps/token) n'a été faite ici : ces seuils appartiennent aux phases 3–4 de `LLM_CHAT_ARCHI.md` et restent à mesurer.

---

## 7. Commandes de rejeu et résultats **[MESURÉ]**

Binaire : `./rose/target/release/rose` → `Rose 0.1.93` **[MESURÉ]**.

```bash
cd /home/clausake/Stefan/ROSE
B=./rose/target/release/rose
$B version
ROSE_SANS_JIT=1 $B verif briques/ia/llm_chat/generer.rose
ROSE_SANS_JIT=1 $B verif briques/ia/llm_chat/conversation.rose
ROSE_SANS_JIT=1 $B verif briques/tests_llm_chat_generation.rose
ROSE_SANS_JIT=1 $B briques/tests_llm_chat_generation.rose | tail -1
ROSE_SANS_JIT=1 $B briques/tests_llm_chat_generation.rose | grep -c '^OK'
./scripts/parler-llm-chat.sh "bonjour"          # sans modèle : refus, rc=3
./scripts/parler-llm-chat.sh                    # sans message : rc=1
```

Résultats relevés le 30/11/2026 :

- `verif` des trois fichiers Rose : **vérifié** (rc 0).
- Banc : **86 cas verts**, `TOTAL 86 CAS VERTS`, `grep -c '^OK'` = **86**, rc 0.
- Lanceur sans modèle : message « Aucun modèle entraîné n'est disponible », **rc 3**.
- Lanceur sans argument : usage, **rc 1**.
- Lanceur avec un modèle **fraîchement initialisé** (`md_creer(64,16,2,7)`, 5 588 entiers, `md_est_valide = vrai`, généré dans `/tmp/opencode/rosechat/modele_test.txt`) : sortie `AT JJ` / `reuse=0 coherence=0`, **rc 0**, identique sur 3 exécutions consécutives **[MESURÉ]**. Ce n'est **pas** une réponse utile : c'est la preuve que le pilote tourne sans fallback.
- Aucune mesure de temps, de précision ou de cohérence de modèle n'a été effectuée.

---

## 8. État des lieux factuel (fin de chantier)

- **Fait** : 5 fichiers créés/modifiés, tous dans le périmètre autorisé ; aucun commit, aucun push, aucun `.rs`, aucun `rose/src/`, aucun `android/`, aucun compilateur touché.
- **Fait** : `generer.rose`, `conversation.rose` et le banc passent `verif` ; le banc rend 86/86.
- **Fait** : le lanceur refuse proprement sans modèle (rc 3) et génère réellement avec un modèle sauvegardé (rc 0), sans réponse codée.
- **Non fait** : entraînement, mesure de qualité, réglage de température, intégration de `novelty_val`, amélioration du français. Le modèle reste celui de l'autre agent, non modifié ici.
- **Blocage rencontré et contourné** : l'isolation d'import du binaire 0.1.93 interdit à une bibliothèque d'appeler `md_*` fourni par son importateur ; contourné en déplaçant l'appel `md_sortie` dans le pilote CLI et en passant les distributions comme données. Aucun autre blocage.

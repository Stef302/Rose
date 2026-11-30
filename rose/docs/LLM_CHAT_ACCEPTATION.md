# LLM_CHAT_ACCEPTATION — banc d'acceptation du LLM conversationnel Rose pur

**Date du constat : 30/11/2026. Statut : BANC D'ORCHESTRATION LIVRÉ, MODÈLE RÉEL ABSENT. Aucun commit, aucune publication, aucun poids externe.**

Ce document accompagne `briques/ia/llm_chat/banc.rose` et
`briques/tests_llm_chat_banc.rose`. Il définit **comment** le futur modèle sera
accepté ; il **ne rapporte aucune mesure de qualité d'un modèle conversationnel**.
Le seul exécuté ici est un **modèle factice** défini dans le fichier de test,
dont le rapport dit explicitement « MODÈLE FACTICE ». Ses valeurs (précision,
proxy, nouveauté, répétition, cohérence, rappel) décrivent l'orchestration,
**pas la qualité d'un LLM**.

## 1. Ce qui a réellement été exécuté (preuve de sortie)

Binaire re-mesuré : `ROSE_SANS_JIT=1 ./rose/target/release/rose` répond
`Rose 0.1.93 — langage de programmation en français (maths exactes, JIT, AOT, compilation autonome)`.

```bash
cd /home/clausake/Stefan/ROSE
B=./rose/target/release/rose

ROSE_SANS_JIT=1 $B verif briques/ia/llm_chat/banc.rose
# → vérifié
ROSE_SANS_JIT=1 $B verif briques/tests_llm_chat_banc.rose
# → vérifié
ROSE_SANS_JIT=1 $B briques/tests_llm_chat_banc.rose | tail -1
# → TOUS LES CAS SONT VERTS : 95
#    (le rapport du modèle factice est imprimé juste avant cette ligne)
ROSE_SANS_JIT=1 $B briques/tests_llm_chat_eval.rose | tail -1
# → TOUS LES CAS SONT VERTS : 101
ROSE_SANS_JIT=1 $B briques/tests_llm_tokeniseur.rose | tail -1
# → TOUS LES CAS SONT VERTS (52/52)
ROSE_SANS_JIT=1 $B briques/tests_llm_tenseur.rose | tail -1
# → TESTS TENSEUR VERTS : 84/84 cas
```

La démonstration d'orchestration est rejouable avec le modèle factice intégré
au fichier de test (le banc imprime son rapport dans le banc de tests). Le
rapport indique « ORCHESTRATION SEULE — aucune mesure de qualité d'un vrai
modèle ». Les chiffres qu'il affiche ne doivent **jamais** être recopiés comme
résultats d'un LLM : ils dépendent de la configuration factice, de la graine,
du nombre de pas et des plafonds de mesure.

Le banc vérifie notamment : exactitude de l'agrégation des cinq métriques sur
des entrées calculées à la main, rejet des modèles mal formés par
`md_est_valide` et rejet par `ba_executer` (descripteur invalide, vocabulaire
incompatible avec le tokeniseur, paramètres hors bornes), reproductibilité
deux exécutions identiques, et séparation train/validation (aucun morceau
commun, nombre de jetons conforme aux statistiques figées, évaluation sur le
split de validation seul).

Le « modèle factice » du banc est une **configuration** définie dans le fichier
de test : `md_creer(256, 16, 2, 424242)`, poids initiaux déterministes, un seul
pas d'apprentissage borné, 32 positions de validation et 2 générations. Le
banc n'affirme pas que ce modèle conversationne ;
il prouve que l'orchestration tourne. Les positions évaluées et les générations
sont plafonnées par les paramètres de `ba_executer` et affichées dans le rapport.

## 2. Contrat du modèle attendu par le banc

Le contrat est celui de `briques/ia/llm_chat/modele.rose` (lu, non modifié) :

| Opération | Contrat |
|---|---|
| `md_creer(vocab, d, tetes, graine)` | descripteur plat `[V, d, H, T, poids…]` ; configuration invalide = refus explicite. |
| `md_sortie(modele, tokens, n)` | distribution de longueur `V`, valeurs dans `[0, E]`, calculée sur `tokens[0..n-1]` avec une fenêtre causale `T`. |
| `md_apprendre(modele, tokens, n, cible, pas)` | un pas de rétropropagation ; retourne un nouveau descripteur. |
| `md_taille()` | taille nominale de la configuration (en-tête inclus). |
| `md_est_valide(modele)` | `vrai` seulement si en-tête, fenêtre `T`, longueur et bornes sont cohérents. |

Aucun de ces noms n'est redéfini dans le banc : il importe le contrat réel et
ne crée aucun conflit d'import. Aucun appel Rust, aucun poids externe, aucune
primitive GPU (Rose n'en expose aucune ici).

Le banc n'invente pas de valeurs : il enchaîne `md_apprendre` sur les tokens du
split train, puis les cinq métriques de `eval.rose` sur le split validation,
et produit `ba_rapport`. Le vocabulaire du modèle doit être **égal** à celui du
tokeniseur (`dc_vocab`) : sinon `ba_executer` refuse explicitement, sans
conversion silencieuse. Chaque morceau de validation est encodé séparément ;
une position n'est évaluée que si un token la précède dans le même morceau.

Les paramètres de `ba_executer(modele, tok, nb_pos, nb_gen, long_gen, nb_pas,
pas)` sont explicites et apparaissent dans le rapport : nombre de positions de
validation, nombre de générations, longueur de génération, nombre de pas
d'apprentissage et taille du pas. Aucun token de validation n'entre dans
`md_apprendre`. Pour une campagne d'acceptation réelle, ces plafonds doivent
être retirés ou fixés au budget mur choisi, et la procédure §4 s'applique.

## 3. Seuils de la phase suivante — **PROPOSITIONS, NON MESURÉES ICI**

⚠️ **Toutes les valeurs du tableau ci-dessous sont des seuils proposés pour la
phase suivante. Elles n'ont jamais été mesurées sur un modèle Rose réel et ne
sont pas des résultats du banc factice.** Elles doivent être révisées après la
première campagne de mesure réelle et datées à ce moment-là.

| Critère | Seuil proposé | Origine du chiffre (contexte, pas une mesure nouvelle) |
|---|---|---|
| Précision validation | **> 65/250** | Référence historique `llm_mots.rose` (65/250, `LLM_CHAT_ARCHI.md` §4 blocage 3, M9). À re-mesurer dans la même campagne. |
| `novelty_val` | **> 0** | Référence historique `novelty_val = 0/12` pour la baseline et la variante attention (`LLM_MOTS.md`, `LLM_CHAT_ARCHI.md` §4). |
| Coût par token | **≤ 20 ms/token** | Seuil de test de la phase 3 de `LLM_CHAT_ARCHI.md`. Les projections P1/P2 (0,5–15 ms) sont des **[PROJECTIONS]**, pas des mesures ; M7 (5 ms / 15 positions) porte sur un V=4/d=8/n=16, pas sur ce modèle. |
| Rappel conversationnel | **≥ 2 tours sur 3** avec le token-clé rappelé au tour 3 | Critère de la phase 4 de `LLM_CHAT_ARCHI.md` ; protocole fermé `ba_dialogue_3` (3 essais de 3 tours, contexte non réinitialisé). |
| Déterminisme | écart exact = 0 entre deux exécutions | Condition nécessaire avant toute comparaison (`LLM_CHAT_EVAL.md`, règle de campagne 1). |
| Séparation train/val | 0 morceau commun ; aucune valeur de validation dans l'apprentissage | Règle déterministe `index % 5 == 4` (`LLM_CHAT_DONNEES.md`) ; vérifiée par les cas 81–95 du banc. |

Ces propositions ne sont **pas** des garanties : un échec sur l'un d'elles
déclenche l'abandon documenté de la voie, comme pour `llm_mots_attn.rose`
(6,2× plus lent et moins précis), et non un réglage opportuniste.

## 4. Procédure de mesure quand le vrai modèle existera

À appliquer **telle quelle**, sans recopier les valeurs de ce document :

1. **Re-mesurer le binaire** : `ROSE_SANS_JIT=1 $B version` ; toute valeur
   antérieure devient un constat daté, pas une consigne.
2. **Plafond d'abord** : fixer le budget mur (ex. 30 s), la graine, `E`, le
   vocabulaire et la tokenisation avant la première mesure ; `CONTEXT` serait
   un plafond, pas une réservation (aucun contexte externe ici).
3. **A/A/A entrelacé, ≥ 6 échantillons par variante**, dans la même salve : par
   exemple `A1, B1, A2, B2, A3, B3, …` avec A = contrôle (modèle non entraîné
   ou baseline `llm_mots.rose`) et B = candidat. Ne jamais lancer 6 A puis 6 B.
4. **Médianes et valeurs brutes** : journaliser les deux, plus les échecs et
   les temps `millisecondes()` relevés dans un seul processus. La dispersion
   A/A doit rester < 5 % ; sinon la salve est invalide et on la rejoue.
5. **Règle d'acceptation** : ne retenir un changement que s'il bat **les deux**
   contrôles voisins, sur les cinq métriques et le coût par token, à budget mur
   égal. Un seul critère manquant = non acceptation.
6. **Durée par token** : mesurer `millisecondes()` autour d'une génération
   complète, diviser par le nombre de jetons réellement émis, et rapporter la
   médiane avec la dispersion. Ne pas présenter P1/P2 ni M7 comme cette mesure.
7. **Re-mesurer après tout changement** de modèle, de quantification interne,
   de tokenisation ou de topologie ; un seuil est un constat daté.
8. **Rapport daté** : `ba_rapport` plus les commandes de rejeu, le nom du
   modèle, sa graine, la taille du descripteur et les valeurs brutes. Si le
   rapport indique « MODÈLE FACTICE », il n'est **pas** une acceptation.

## 5. Limites connues du banc actuel

- Le backend livré est une table de Markov déterministe : il prouve
  l'orchestration, **pas** la conversation, ni la qualité linguistique.
- `ba_dialogue_3` mesure une réutilisation lexicale et un rappel fermé sur 4
  candidats : c'est un garde-fou de dégradation, pas une évaluation de
  l'intention (voir les limites de la métrique E dans `LLM_CHAT_EVAL.md`).
- Le proxy de perplexité n'utilise ni `exp` ni `log` : il n'est comparable
  qu'entre variantes de la même campagne, jamais en valeur absolue.
- Aucune mesure de temps/token n'est faite ici : le banc d'acceptation
  n'appelle pas `millisecondes()`. Le seuil 20 ms/token du tableau §3 reste une
  proposition à mesurer avec la procédure §4.

## 6. État des lieux factuel (fin de ce chantier)

- **Fait** : trois fichiers créés uniquement — `briques/ia/llm_chat/banc.rose`,
  `briques/tests_llm_chat_banc.rose`, `rose/docs/LLM_CHAT_ACCEPTATION.md`.
- **Fait** : `verif` vert sur les cinq modules llm_chat et les quatre bancs
  listés au §1 ; 95 cas verts sur le nouveau banc ; 101 / 52 / 84 cas verts
  sur les bancs préexistants.
- **Fait** : le rapport du modèle factice a été réellement imprimé ; il annonce
  « MODÈLE FACTICE » et « aucune mesure de qualité d'un vrai modèle ».
- **Non fait** : aucun modèle réel conforme (`genre = 1`), aucune mesure de
  qualité, aucune mesure de temps/token, aucun test A/A/A. Les seuils du §3
  sont des propositions.
- **Non fait** : aucun commit, aucun push, aucune modification de
  `compilateur/`, `rose/src/`, `android/`, ni des fondations énumérées.

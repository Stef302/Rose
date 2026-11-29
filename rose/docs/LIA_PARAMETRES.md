# LIA PARAMÈTRES — chatbot Rose pur, 13 paramètres à effet mesurable

**Date : 29/11/2026.** Worktree `v32lia`, HEAD de départ `67c13fb`.
Fichiers : `briques/ia/chatbot.rose` (existants, inchangés), `briques/ia/chatbot_pro.rose`
(nouveau, importe `chatbot.rose`), `briques/ia/demo_chat_pro.rose`,
`briques/tests_chatbot_pro.rose`. Aucun `.rs` modifié, aucun poids téléchargé.

## Honnêteté

LIA PRO **ne génère aucune phrase**. Elle rend uniquement l'une des **60 réponses
intégrées** ou un **refus explicite**. Les 13 paramètres modifient le score, le
classement, la mémoire, la troncature ou l'apprentissage — jamais l'invention
d'une réponse hors corpus.

## Avant / après (mesuré)

| Grandeur | Avant (`chatbot.rose`, HEAD `67c13fb`) | Après (`chatbot_pro.rose`) |
|---|---|---|
| Paires question→réponse | 30 | **60** (Rose, maths formelles, réversibilité, IA, aide) |
| Paramètres | 5 | **13**, tous bornés, tous utilisés |
| Paires mot-ancre d'apprentissage | 116 | **117** (liste plate de 234 chaînes) |
| Vocabulaire appris `V` | non mesuré ici | **103** |
| Contexte | 3 tours fixes | **0…8** (paramètre réel) |
| Cas de tests | 50/50 verts | **82/82 verts** |
| Démonstration | 10 échanges, 1 config | **12 échanges, 3 configs**, scores affichés |
| Refus hors corpus | explicite | explicite (seuil **et** redondance) |
| Durée du banc (interpréteur, `ROSE_SANS_JIT=1`) | non mesurée ici | **1 min 59 s** |
| Durée d'un entraînement (1 itération, 60 paires) | non mesurée ici | **26 s** (mesuré) |

## Les 13 paramètres

`E = 100000` (virgule fixe exacte). Les scores cités sont ceux de l'intention 0
pour la question « bonjour rose », avec le modèle par défaut (1 itération,
pas 3000) et le contexte initial, sauf indication contraire.
Configuration par défaut : `[8, 5, 70000, 0, 75000, 25000, 0, 3, 64, 1000, 3000, 1, 1]`.

| # | Paramètre | Borne | Défaut | Effet réel (mesuré, avant → après) |
|---|---|---|---|---|
| 0 | `dim` | 4–32 | 8 | Dimension du plongement. `dim=4 → 32` : score **1.00000 → 0.89788**. |
| 1 | `voisins` | 1–16 | 5 | Nombre de voisins renvoyés par `lxp_top_scores` : **1 → 16** entrées. |
| 2 | `seuil` | 0–E | 70000 | Confiance minimale. `seuil=E` : intention **0 → −1** (refus) sur « bonjour ». |
| 3 | `temperature` | 0–E/2 | 0 | Bruit déterministe reproductible. `0 → 50000` : score **0.95239 → 0.69779**. |
| 4 | `poids_lexical` | 0–E | 75000 | Part du recouvrement de mots. `75000 → 0` (avec `psem=100000`) : **0.95239 → 0.65956**. |
| 5 | `poids_semantique` | 0–E | 25000 | Part de la similarité de plongements. `25000 → 0` (avec `plex=0`) : **0.95239 → 0.05000**. |
| 6 | `desactivation` | 0–E | 0 | Masquage déterministe de dimensions. `0 → 50000` : score **0.95239 → 1.00000**. |
| 7 | `taille_contexte` | 0–8 | 3 | Mémoire et relances. Après une réponse 14, « encore » donne **« Suite : Rose est un langage… »** à 3, et **« Je ne sais pas… »** à 0. |
| 8 | `longueur_max` | 1–64 | 64 | Troncature de la chaîne rendue. `64 → 10` : longueur de la réponse **60 → 10** caractères. |
| 9 | `seuil_redondance` | 0–E | 1000 | Refus si écart 1er/2e score trop faible. `1000 → 100000` : intention **0 → −1**. |
| 10 | `pas_apprentissage` | 1–E/10 | 3000 | Pas du MLP, lu dans `lxp_modele_creer`. `3000 → 10000` : score **0.95239 → 0.95109**. |
| 11 | `iterations` | 1–100 | 1 | Itérations du MLP. `1 → 3` : score **0.95239 → 0.95094**. |
| 12 | `mode` | 0–2 | 1 (equilibre) | Réécrit d'autres paramètres : `strict` = `[8,5,90000,0,75000,25000,0,3,40,20000,3000,1,0]` ; `creatif` = `[8,5,40000,8333,75000,60000,0,3,64,0,3000,1,2]`. Score **0.95239 → 0.91831** de strict à creatif. |

Le paramètre `mode` est fourni sous forme de chaîne par
`lxp_mode_configurer("strict" | "equilibre" | "creatif", …)` et stocké en entier
0 / 1 / 2 dans la configuration. `lxp_mode_nom(m)` rend le nom.

## Validation réellement exécutée

```
rose verif briques/ia/chatbot_pro.rose            → vérifié
rose verif briques/ia/demo_chat_pro.rose          → vérifié
rose verif briques/tests_chatbot_pro.rose         → vérifié
ROSE_SANS_JIT=1 rose briques/tests_chatbot_pro.rose
    → TESTS CHATBOT PRO VERTS : 82/82 cas      (rc=0, 1 min 59 s)
ROSE_SANS_JIT=1 rose briques/ia/demo_chat_pro.rose
    → 12 échanges, 3 configurations, 3 refus explicites, aucune phrase inventée
point fixe (emetteur) :
    rose rir compilateur/emetteur.rose                 → b3ed9262dd54776a6dbd07bc12368d0e
    rose compilateur/emetteur.rose compilateur/emetteur.rose
                                                       → b3ed9262dd54776a6dbd07bc12368d0e
```

Les 82 cas couvrent : corpus (10), valeurs par défaut des 13 paramètres (14),
bornage des 13 paramètres (13), tokenisation/contexte (10), 10 questions
canoniques réparties sur tout le corpus, paraphrase/refus/honnêteté (7), et **18 cas d'effet** (`voisins` 2, `taille_contexte` 2, `mode` 3).

## Ce qui n'a PAS été mesuré

- **Parité JIT ↔ interpréteur : non mesurée.** Le verrou
  `/tmp/opencode/c0-build.lock` était occupé par un autre agent (build C0
  `v33temps`) au moment de la mesure ; l'attente a été interrompue pour ne pas
  monopoliser le verrou. Seul le banc interpréteur (`ROSE_SANS_JIT=1`) est prouvé.
- **C0 / PE : non mesurés.** Aucun ELF self-hosté, aucun PE Rose pur n'a été
  construit ni exécuté dans ce worktree (verrou occupé, priorité faible).
- Les performances citées sont des constats datés sur cette machine
  (interpréteur Rose, ARM64, binaire `rose/rose` du 21/11/2026), pas des specs.

## Limites structurelles

16 concepts seulement (2^4 = largeur du plongement appris par `alignement.rose`) :
plusieurs intentions partagent un concept, le recouvrement lexical les départage.
La redondance et le seuil peuvent donc refuser des questions proches — c'est un
refus explicite, jamais une invention. Le modèle reste déterministe et sans
aucun fichier extérieur : `lxp_corpus_alignement()` est construit depuis les
60 paires intégrées, puis appris par `reseau.rose` en virgule fixe exacte.

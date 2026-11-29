# LIA — chatbot réel en Rose pur

**Statut : démonstration, pas production.** LIA n'est **pas** un grand modèle,
pas même un petit modèle génératif. Elle ne produit **aucune phrase inventée** :
sa réponse est toujours l'une des **30 réponses du corpus intégré**, ou un refus
explicite « je ne sais pas ». Aucun poids n'est téléchargé, aucun fichier
extérieur n'est lu, aucun `.rs` n'est modifié, aucun modèle HuggingFace n'est
touché.

Fichiers :

- `briques/ia/chatbot.rose` — brique (corpus, paramètres, pipeline, réponse) ;
- `briques/ia/demo_chat.rose` — conversation scriptée, 10 échanges ;
- `briques/tests_chatbot.rose` — **50 cas**, tous verts ;
- `rose/docs/LIA_CHATBOT.md` — ce document.

## 1. Ce que fait LIA

```
question (français)
  → normalisation ASCII minuscule + tokenisation ......... alignement.rose
  → vocabulaire et intentions appris depuis le corpus ... reseau.rose
  → plongement de dimension d (virgule fixe E = 100000)
  → score = 0,70 * recouvrement lexical + 0,30 * similarité L1
  → bruit déterministe de température + bonus contexte
  → intention la plus proche, si confiance >= seuil
  → réponse EXACTE du corpus, sinon refus explicite
```

Le vocabulaire est construit à l'exécution : pour chaque question canonique,
les mots de contenu et l'ancre de son concept (`c0`…`c15`) forment une paire.
`al_modele_creer` (dans `alignement.rose`) entraîne un MLP via
`reseau_apprendre` (dans `reseau.rose`) sur ces paires. Les plongements sont
donc appris sur le corpus intégré, en arithmétique entière exacte.

## 2. Pipeline exact

1. **Normalisation** (`lia_normaliser`) : `A-Z → a-z`, accents et ponctuation →
   blanc. `BONJOUR` et `bonjour` donnent le même jeton.
2. **Tokenisation** : `al_mots` de `alignement.rose` (codage base 1 000 000 des
   points de code). Les mots-outils (`qu, est, ce, que, tu, …`) sont retirés
   pour le calcul : `qu est ce que rose` ne garde que `rose`.
3. **Apprentissage** : 58 paires mot-ancre, concept ∈ [0,15], 3 itérations,
   pas `3 * E`. Sur l'oracle Rust, la construction + l'entraînement prennent
   **~15 s** en interprète pur (`ROSE_SANS_JIT=1`) ; 30 itérations dépassent
   120 s (pourquoi le banc utilise 3).
4. **Plongement**, dimension `d` :
   - les **4 premières composantes** sont le plongement appris par
     `alignement.rose` (`al_plongement`, MLP 4D) ;
   - les **`d-4` suivantes** sont déterministes : `hash(concept, j)` ramené dans
     `[-1, 1]` en virgule fixe. Elles ne sont **pas** apprises : c'est une
     extension documentée, pas un mystère. `d = 4` donne un plongement
     purement appris.
   - La question est la **moyenne** des plongements de ses mots utiles.
5. **Score** (entier, virgule fixe) :

   ```
   lex    = E * (mots canoniques présents dans la question) / taille canonique  (plafonné à E)
   emb    = al_similarite(vecteur_question, vecteur_ancre_du_concept)
   score  = (poids*lex + (E-poids)*emb) / E
          + E/20 * nombre_de_mots_canoniques_présents
          + bruit(température, tour, intention)
          + E/10 si cette intention était la dernière ET un mot est partagé
   ```

   `al_similarite` = `1 - distance L1 moyenne`, définie dans
   `alignement.rose`. Le bonus de spécificité départage `rose verif` (2 mots)
   de `rose` (1 mot). Le bruit est un LCG entier, reproductible.
6. **Réponse** : la chaîne `lia_reponse(intention)` du corpus. Sous le seuil,
   refus avec affichage des deux nombres (`confiance < seuil`).

## 3. Paramètres (tous bornés, tous documentés)

`lia_configurer(d, k, seuil, temp, poids) -> liste<entier>` renvoie
`[d, k, seuil, temp, poids]`. Valeurs par défaut :
`lia_configurer(8, 3, 75000, 0, 70000)`.

| Paramètre | Bornes | Défaut | Rôle |
|---|---|---|---|
| `d` — dimension | `[4, 16]` | `8` | 4 composantes apprises + `d-4` composantes déterministes. Hors bornes : écrêtage. |
| `k` — voisins | `[1, 8]` | `3` | Nombre de meilleures intentions affichées par `lia_top_scores`. |
| `seuil` — confiance | `[0, E]` (`E=100000`) | `75000` (0,75) | Confiance minimale. En dessous : **refus explicite**, jamais de réponse approximative. |
| `temp` — température | `[0, E/5 = 20000]` | `0` | Amplitude du bruit déterministe sur le score. `0` = pur. `20000` = ±0,20. Le bruit ne peut **jamais** créer une réponse hors corpus. |
| `poids` — poids lexical | `[0, E]` | `70000` (0,70) | Part du recouvrement lexical ; `E-poids` est la part des plongements. |

La température est **déterministe** : `chat_bruit(c, tour, temp)` dépend de
l'intention et du numéro de tour, jamais de `hasard`/`graine` ni de l'heure.
Mesuré : `score("bonjour rose", intention 0)` = `0.97470` à `temp=0`,
`0.98956` à `temp=20000`, et identique à deux appels successifs.

## 4. Contexte sur 2-3 tours

`lia_contexte_creer() -> [tour, derniere_intention, dernier_score]` ;
`lia_avancer(ctx, intention, cfg)` fait avancer `tour modulo 3` et mémorise
l'intention.

- si la dernière intention reparaît parmi les candidats avec un mot partagé,
  elle reçoit `+E/10` ;
- une **relance** (`et`, `alors`, `encore`, `continue`, `precise`, `detail`,
  `suivant`) sans autre mot utile rejoue la réponse précédente, préfixée de
  `Suite : ` — toujours la chaîne du corpus ;
- sans mémoire (`intention = -1`) ou sous le seuil, la relance ne s'applique
  pas et le refus reste explicite.

## 5. Corpus intégré (30 paires question → réponse)

Questions canoniques, dans l'ordre des intentions `0..29` :
`bonjour`, `au revoir`, `qui es tu`, `quel est ton nom`, `que sais tu faire`,
`quel est ton but`, `comment fonctionnes tu`, `utilises tu un grand modele`,
`parles tu francais`, `parles tu anglais`, `connais tu la date`,
`connais tu l heure`, `combien font deux plus deux`,
`combien font trois fois trois`, `qu est ce que rose`, `qu est ce que lia`,
`qu est ce qu un reseau`, `qu est ce qu un plongement`, `comment apprends tu`,
`peux tu mentir`, `connais tu la meteo`, `qu est ce que la virgule fixe`,
`que fait rose verif`, `comment ecrire une fonction`, `combien de tests as tu`,
`es tu conscient`, `peux tu traduire`, `que fait alignement`,
`que fait le calcul formel`, `aide moi`.

Les réponses sont dans `lia_reponses()` (`briques/ia/chatbot.rose`). Elles
sont volontairement courtes, honnêtes et souvent des refus (« je n'ai pas
d'horloge », « je ne peux pas inventer », « non : je n'ai pas de corpus de
traduction »). Aucune réponse ne prétend donner une information absente du
corpus.

## 6. Limites exactes — ce que LIA ne sait PAS faire

- **Pas de génération** : sortie = corpus ou refus. Aucun texte composé, hors
  le préfixe fixe `Suite : ` et le message de refus.
- **Pas de poids externes** : tout est créé au lancement depuis le corpus.
- **16 concepts seulement** : `alignement.rose` code ses cibles sur 4 bits
  (`2^4 = 16`). 30 intentions partagent donc 16 ancres ; le recouvrement
  lexical et les dimensions déterministes les départagent. C'est une limite
  structurelle de la brique réutilisée, pas un réglage.
- **Pas de compréhension sémantique** : « parles tu allemand » est refusé
  (0,62452 < 0,75000) alors que « parles tu francais » est accepté. Une
  reformulation avec d'autres mots tombe sous le seuil : c'est voulu et
  documenté.
- **Vocabulaire ASCII minuscule** : les accents sont séparateurs ; les noms
  propres accentués ne sont pas reconnus.
- **Pas d'horloge, pas de météo, pas de traduction, pas de date** : refus
  explicite.
- **Oracle uniquement pour les tests** : les globaux d'un fichier `importer`
  ne sont pas visibles depuis le programme appelant (mesuré :
  `Variable 'CHAT_QUESTIONS' utilisée sans valeur`) ; le corpus est donc
  renvoyé par des fonctions. Le self-host C0 n'a **pas** été mesuré ici (voir
  §8).

## 7. Validation réelle (29/11/2026)

Commandes :

```bash
cd /tmp/opencode/v31chat
ROSE=/home/clausake/Stefan/ROSE/rose/rose
$ROSE verif briques/ia/chatbot.rose
$ROSE verif briques/ia/demo_chat.rose
$ROSE verif briques/tests_chatbot.rose
ROSE_SANS_JIT=1 $ROSE briques/tests_chatbot.rose
ROSE_SANS_JIT=1 $ROSE briques/ia/demo_chat.rose
```

Résultats mesurés :

- `rose verif` : **3 × `vérifié`** (rc 0) ;
- banc : **`TESTS CHATBOT VERTS : 50/50 cas`**, rc `0`, 50 lignes `OK`, aucune
  ligne `ECHEC` ;
- démo : **10 échanges**, 1 refus explicite, 0 phrase inventée ;
  confiances mesurées : `bonjour` 1,00000 · `qui es tu` 1,00000 ·
  `bonjour rose` 0,97470 · `et alors` (relance) 0,14965 ·
  `connais tu la meteo` 1,00000 · `combien font trois fois trois` 1,00000 ·
  `parles tu allemand` 0,62452 (refus) · `qu est ce que rose` 0,92875 ·
  `encore` (relance) 0,19069 · `au revoir` 1,00000 ;
- toutes les 30 questions canoniques sont classées sur la bonne intention
  (**30/30**) ;
- point fixe de l'émetteur : `rose rir compilateur/emetteur.rose` ×2 →
  **`b3ed9262dd54776a6dbd07bc12368d0e` ×2**, 263 520 octets, `cmp = 0`,
  stderr vide (rc 0) ;
- aucun `.rs`, aucun poids, aucun modèle modifié (commit local uniquement).

## 8. Ce qui n'a PAS été mesuré

- **C0 / PE : non mesuré.** Le verrou `/tmp/opencode/c0-build.lock` était
  `LOCK_OCCUPE` au moment de la mesure (build `v29revops` en cours), et un
  autre agent (`v30cvto`) utilisait la machine. Aucune tentative de build C0
  ni de PE n'a été faite : ne pas en déduire que le programme fonctionne sous
  C0. Le point fixe `b3ed9262` a néanmoins été re-mesuré sur l'oracle Rust.
- **JIT** : banc exécuté avec `ROSE_SANS_JIT=1` (interprète pur), comme les
  briques `reseau`/`alignement` environnantes. La parité JIT n'a pas fait
  l'objet d'une mesure séparée ici.
- Le passage de 30 à 3 itérations a été choisi pour le temps d'exécution
  (15 s contre >120 s) ; la qualité d'intention a été re-vérifiée à 30/30
  après ce choix.

# Alignement de mots en Rose pur

Statut : **implémenté et mesuré** (29/11/2026, worktree `v30align`).

## 1. But et périmètre

Étendre l'IA légère déjà livrée (`briques/ia/reseau.rose`, MLP exact en
Rose pur, XOR 1,212050 → 0,023810, 41 tests) à l'**alignement de mots** :
deux phrases alignées mot à mot produisent des plongements proches, et une
expression symbolique peut être alignée sur sa forme simplifiée par le
calcul formel Rose (`briques/maths/formel.rose`).

Aucun poids externe, aucun téléchargement, aucun `.rs`, aucun flottant natif,
aucune primitive Rust. Le seul fichier écrit est un scratch LOCAL généré par
l'entraînement lui-même (`/tmp/opencode/alignement_modele.txt`) pour l'API
publique à deux arguments.

## 2. Architecture

```
chaîne → tokenizer déterministe → identifiants entiers (base 1 000 000)
       → vocabulaire ordonné (corpus) → concepts (paires)
       → vecteurs-cibles binaires 4 bits
       → MLP existant [V, 6, 4] (reseau_creer / reseau_apprendre)
       → plongements en virgule fixe E = 100 000
       → similarité = 1 − distance L1 moyenne → alignement / plus proche voisin
```

Le **modèle** est une liste plate autonome :
`[V, d, nb_concepts, id_1..id_V, concept_1..concept_V, réseau...]`, où le bloc
`réseau...` est exactement celui de `reseau.rose`. Les fonctions `al_*_modele`
sont pures (aucun état global, aucun fichier) : c'est cette variante qui est
utilisée par le self-host. Les fonctions publiques `aligner(phrase1, phrase2)`
et `mot_proche(mot, vocabulaire)` chargent le modèle sauvegardé.

### Pourquoi des cibles binaires

Une cible « graduelle » (numéro de concept réparti sur 4 dimensions) a été
essayée puis **rejetée** : avec 13 concepts, après 160 itérations à pas 1, les
sorties du MLP restaient toutes presque identiques (`sim(chat,cat)=0,97979`,
`sim(chat,dog)=0,98467` : mauvais alignement). Le code binaire à 4 bits
(0,1 / 0,9) donne un écart mesurable entre concepts et converge en 60
itérations : `sim(chat,cat)=0,99269` contre `sim(chat,dog)=0,73027`.

### API

| Fonction | Rôle |
|---|---|
| `al_modele_creer(corpus, iterations, pas)` | entraîne et rend le modèle (pur) |
| `alignement_entrainer(corpus, iterations, pas)` | entraîne + sauvegarde le scratch |
| `aligner(p1, p2)` | `liste<chaine>` de `"mot1\|mot2\|score"` |
| `mot_proche(mot, vocabulaire)` | voisin le plus similaire |
| `al_aligner_modele(m, p1, p2)`, `al_mot_proche_modele(m, mot, v)` | variantes pures |
| `al_similarite(a, b)`, `al_sim_mots(m1, m2)` | similarité exacte en virgule fixe |
| `al_id_mot`, `al_mot_id`, `al_mots`, `al_plongement` | tokenizer / plongements |

Le corpus est une **liste plate de chaînes alternant les deux membres de
chaque paire** : `["chat", "cat", "chien", "dog", ...]`.

## 3. Corpus de la démonstration

Neuf concepts, tous définis **dans** `briques/ia/demo_align.rose` :

| Source | Cible | Origine de la vérité-terrain |
|---|---|---|
| chat | cat | corpus bilingue fourni |
| chien | dog | corpus bilingue fourni |
| rouge | red | corpus bilingue fourni |
| bleu | blue | corpus bilingue fourni |
| maison | house | corpus bilingue fourni |
| arbre | tree | corpus bilingue fourni |
| `3x-7x` | `-4x` | `simplifier("3x-7x")` |
| `2x+3x` | `5x` | `simplifier("2x+3x")` |
| `x+x+x` | `3x` | `simplifier("x+x+x")` |

Entraînement réel : `V = 18`, `d = 4`, couche cachée 6, **60 itérations**,
pas `3` (virgule fixe `300000`).

## 4. Résultats réels mesurés

Sortie de `ROSE_SANS_JIT=1 rose briques/ia/demo_align.rose` (oracle Rust) :

```
Verite formelle : 3x-7x -> -4x ; 2x+3x -> 5x ; x+x+x -> 3x
Entrainement : vrai (9 concepts)
[chat|cat|0.99269, chien|dog|0.97956, rouge|red|0.98588, bleu|blue|0.99709]
[maison|house|0.99558, arbre|tree|0.96155]
sim(chat,cat)  = 0.99269
sim(chat,dog)  = 0.73027
sim(rouge,red) = 0.98588
sim(rouge,blue)= 0.75272
mot_proche(chat)  = cat
mot_proche(chien) = dog
mot_proche(maison)= house
[3x-7x|-4x|0.99358, 2x+3x|5x|0.99622, x+x+x|3x|0.99497]
```

**Preuve du lien formel** : les cibles `-4x`, `5x`, `3x` ne sont pas écrites en
dur dans la démonstration ; elles sont calculées par `simplifier()` avant la
construction du corpus, puis l'IA retrouve exactement ces paires avec des
scores supérieurs à 0,99. Le test 34 vérifie en plus que
`sim(3x-7x, -4x) > sim(3x-7x, 5x) + 0,05`.

## 5. Validation (commandes et preuves)

```bash
cd <worktree>
rose verif briques/ia/alignement.rose briques/ia/demo_align.rose briques/tests_alignement.rose
ROSE_SANS_JIT=1 rose briques/tests_alignement.rose     # 39/39
ROSE_SANS_JIT=1 rose briques/ia/demo_align.rose
bash briques/ia/valider_align.sh                       # protocole complet
```

| Contrôle | Résultat mesuré |
|---|---|
| `rose verif` (3 fichiers) | 3/3 vérifiés |
| Banc d'alignement | **39/39 cas verts** |
| Démo | 6 paires bilingues + 3 paires formelles correctes |
| ELF self-host C0 | `rc=0`, sortie **octet-pour-octet** égale à l'oracle (md5 `a8a7f956…`) |
| Point fixe émetteur | `b3ed9262dd54776a6dbd07bc12368d0e` × 2 |
| PE32+ émetteur Rose pur | `4096` octets, `PE STRUCTUREL VALIDE` |
| Protocole complet | `bash briques/ia/valider_align.sh` → **VERDICT : OK** |
| `.rs` / poids HuggingFace | aucun modifié, aucun téléchargement |

## 6. Self-host C0

Le moteur self-hosté n'interprète pas `importer` : on **concatène** les sources
(`reseau.rose` + `alignement.rose` sans ligne `importer` + corps du programme),
comme pour les autres briques. Les variantes pures `al_modele_creer` /
`al_aligner_modele` n'utilisent ni table globale ni fichier.

Mesuré avec `/tmp/opencode/final_moteur.elf` (8 mots, 0 itération — sorties par
`>>`, car `afficher` n'écrit rien sous C0) :

```
8
4
[chat|cat|0.98485, chien|dog|0.97144]
cat
0.98485
0.97234
```

Sortie **octet-pour-octet identique** à l'oracle Rust (`md5 a8a7f95661cc6b1280b48e72b488e23a`
des deux côtés). Cela couvre le tokenizer, la construction du modèle, les
plongements, l'alignement, le plus proche voisin et la similarité exacte.

Trois pièges C0 rencontrés et corrigés dans la brique (tous mesurés) :

1. `ia_set` sur le **dernier** élément d'une liste entièrement nulle boucle
   sans fin. Les vecteurs one-hot et cibles sont donc construits par
   `joindre`, jamais par `ia_set` sur une liste de zéros.
2. Deux variables initialisées avec le **même littéral** `[0]` partagent la
   liste sous C0 (`ids` et `cls` se retrouvaient entrelacés). Le vocabulaire,
   les concepts et le tampon d'exemples partent de littéraux distincts.
3. L'entraînement complet reste sur l'oracle Rust : 6 itérations sur 8 mots
   dépassent 180 s sous C0 (et 20 itérations sur 12 mots dépassent 300 s).
   La brique `reseau.rose` seule reste validée sur une itération self-host
   (`IA_LEGERE.md` §9) ; le point fixe de l'émetteur est inchangé.

## 7. Limites nommées

1. **Vocabulaire fixe** : les mots du corpus définissent l'espace ; un mot
   inconnu reçoit une empreinte déterministe à deux bits (aucune sous-division
   en sous-mots, pas de tokenisation BPE).
2. **Pas de sous-mots** : `3x-7x` est un jeton entier (le tiret n'est pas un
   séparateur) ; `x+x+x` et `3x` sont des jetons distincts.
3. **Précision** : virgule fixe exacte, `1/E = 10⁻⁵`. `ia_dec(score, 5)` donne
   la décimale tronquée ; les scores sont reproductibles au bit près.
4. **Concepts ≤ 16** avec `d = 4` (code binaire sur 4 bits). Au-delà, les codes
   se répètent ; il faut augmenter `al_dim()`.
5. **Apprentissage** : la rétropropagation accumule les gradients sur tout le
   batch sans normalisation : le pas doit décroître quand le corpus grandit
   (pas `3` pour 9 concepts ; pas `1` mesuré trop lent, pas `10` divergentes à
   13 concepts). Aucun Adam, aucune normalisation par lots.
6. **Alignement best-match** : chaque mot de phrase1 choisit son meilleur
   voisin dans phrase2 ; ce n'est pas un couplage global un-à-un (pas de
   Hongroise). Les doublons de phrase2 peuvent recevoir plusieurs mots.
7. **Self-host** : l'inférence (tokenizer → plongements → alignement) est
   bit-identique sur C0, mais l'entraînement complet y est trop lent (voir §6).
8. **JIT Rust** : comme pour `reseau.rose`, utiliser `ROSE_SANS_JIT=1` (bug
   mesuré des appels imbriqués de fonctions typées). Aucune modification du
   moteur Rust n'a été faite.
9. **Scratch local** : l'API à deux arguments lit/écrit
   `/tmp/opencode/alignement_modele.txt` ; deux processus qui entraînent
   simultanément des corpus différents se marcheraient dessus. Les variantes
   `*_modele` évitent ce fichier.

## 8. Fichiers

- `briques/ia/alignement.rose` — brique (dépend uniquement de `reseau.rose`)
- `briques/ia/demo_align.rose` — démonstration bilingue + formel
- `briques/tests_alignement.rose` — 39 tests
- `briques/ia/valider_align.sh` — protocole de validation reproductible
- `rose/docs/IA_ALIGNEMENT.md` — cette documentation

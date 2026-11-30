# PLOCK — assistant compact en Rose pur, entraîné localement

**PLOCK n'est PAS un grand modèle de langage.** C'est un assistant compact,
deterministe et honnête, entièrement écrit en Rose, qui possède :

1. de **vrais poids appris** par `reseau_apprendre` (`briques/ia/reseau.rose`),
   sauvegardés sur disque puis rechargés pour décider ;
2. une **base de connaissances** de 160 entrées structurées (`savoir.bud`) ;
3. des **outils Rose réels** : `simplifier` (calcul formel), le journal
   réversible (`rev_pousse_txt` / `rev_depile_txt` / `rev_dec_etat`) et
   `reseau_avant` (inférence).

Elle ne génère **aucune phrase** : elle restitue une entrée exacte de la base,
le résultat d'un outil Rose, ou un refus explicite « Je ne sais pas » avec son
score. Aucun téléchargement, aucun poids HuggingFace touché, aucun `.rs`
modifié. Verrou C0 occupé pendant ce chantier : C0, ELF et PE **non mesurés**.

---

## 1. Architecture

```
question
   │
   ├─ détection d'outil  ──> simplifier(...) | rev_* | reseau_avant(...)
   │                          réponse CALCULÉE, confiance 1.00000, source=outil
   │
   └─ poids chargés (plock.net)
        └─ reseau_avant(net, embed(question))  ──> vecteur appris (8 dims)
              └─ score dense × recouvrement de mots  ──> plus proche savoir.bud
                    └─ réponse exacte + confiance + source-module
                    └─ seuil non atteint ──> « Je ne sais pas » (score 0.00000)
```

### Fichiers

| Fichier | Rôle |
|---|---|
| `briques/ia/reseau.rose` | MLP en virgule fixe, `reseau_apprendre`, sauvegarde/charge (réutilisé, non modifié) |
| `briques/ia/plock_poids.rose` | `pp_entrainer`, `pp_emb`, `pp_scores`, `pp_similarite` |
| `briques/ia/plock_entrainer.rose` | lanceur : entraîne puis écrit `plock.net` |
| `briques/ia/poids/plock.net` | **vrais poids**, fichier texte de nombres décimaux |
| `briques/ia/plock_charge.rose` | recharge et prouve l'identité octet pour octet |
| `briques/ia/savoir.bud` | 160 entrées : `concept`, `question`, `reponse`, `source` |
| `briques/ia/savoir.rose` | accesseurs Rose pur via `compilateur/lecteur_bud.rose` |
| `briques/ia/plock_outils.rose` | outils + RAG léger (dense appris + sparse) |
| `briques/ia/plock_repl.rose` | conversation, contexte, score et source affichés |
| `briques/ia/demo_plock.rose` | transcript réel de 13 échanges |
| `briques/tests_plock.rose` | 56 assertions |

`compilateur/moteur_complet.rose` **n'a pas été modifié** : pas de commande
`rose plock`. La conversation se fait par `rose plock_repl.rose`.

---

## 2. Poids réels

| Propriété | Valeur mesurée |
|---|---|
| Chemin | `briques/ia/poids/plock.net` |
| Taille | **1 435 octets** |
| md5 | **`53f82739935c21ec1561b337bdad24ca`** |
| Valeurs | 216 (dont en-tête `L=2, d0=8, d1=12, d2=8`) |
| Tâche apprise | reconstruire son propre vecteur d'entrée (autoencodeur) sur 48 questions prélevées dans `savoir.bud` |
| Erreur avant | `120.30003` |
| Erreur après 30 itérations | `19.96627` (÷6) |
| Poids différents de l'initialisation | oui |
| Aller-retour sauvegarder→charger→sauvegarder | **octet pour octet identique** (comparaison de `lire_texte`, plus forte que le md5) |

Pourquoi un autoencodeur et pas un classifieur 16 classes ? Mesuré dans ce
worktree : le classifieur 16 sorties plafonnait à 7/48 sur son propre jeu après
20 itérations (près du hasard), avec des scores non exploitables. La tâche de
reconstruction a une cible exacte et vérifiable, et sa sortie apprise sert
réellement de vecteur de requête au RAG. C'est un constat, pas une promesse.

### Régénérer les poids

```bash
cd <racine du dépôt>
ROSE_SANS_JIT=1 /home/clausake/Stefan/ROSE/rose/rose briques/ia/plock_entrainer.rose
md5sum briques/ia/poids/plock.net
```

Aucun réseau n'est téléchargé : seul `reseau_apprendre` produit le fichier.
Les poids sont déterministes (initialisation LCG en Rose pur).

---

## 3. Base de connaissances

`briques/ia/savoir.bud` : **160 entrées**, domaines couverts (10 par concept) :
Rose général, variables/types, fonctions/contrôle, arithmétique exacte,
chaînes/listes, CLI/REPL, calcul formel, réversibilité, réseaux/poids,
alignement/plongements, compilation, self-host/C0, ELF/PE, WASM/Android/web,
briques/jardins, méta/honnêteté.

Format générique, données seules, aucun projet applicatif :

```bud
nb: 160
entrees: [
  { concept: 0, question: "qu est ce que rose", reponse: "...", source: "README.md" },
  ...
]
```

Le lecteur générique `compilateur/lecteur_bud.rose` aplatit en paires
`entrees.N.champ=valeur` ; `savoir.rose` n'ajoute que des accesseurs.

---

## 4. Commandes

```bash
R=/home/clausake/Stefan/ROSE/rose/rose

# un message, réponse immédiate
ROSE_SANS_JIT=1 $R briques/ia/plock_repl.rose "qu est ce que rose"

# conversation multi-tours
ROSE_SANS_JIT=1 $R briques/ia/plock_repl.rose < messages.txt

# démo complète (connaissances + outils + refus)
ROSE_SANS_JIT=1 $R briques/ia/demo_plock.rose

# banc de tests
ROSE_SANS_JIT=1 $R briques/tests_plock.rose
```

`quitter`, `quit` et `fin` arrêtent la boucle ; `encore` rejoue la dernière
question (un nouveau calcul est fait depuis les poids, aucune phrase mémorisée).

### Limite d'entrée standard, mesurée

`lire_texte("/dev/stdin")` est implémenté par `mmap` : il fonctionne avec un
**fichier régulier** (`< messages.txt`) mais rend **0 octet** sur un tube
(`printf … | rose …`), un here-string ou un terminal. Le moteur n'a aucune
primitive « lire une ligne de texte ». La voie interactive réelle est donc le
message passé en argument. Aucune commande `rose plock` n'a été ajoutée.

---

## 5. Transcript réel (commande exécutée)

```
$ ROSE_SANS_JIT=1 $R briques/ia/demo_plock.rose
════════════════════════════════════════════════════════════════════
PLOCK — assistant compact : 160 entrees, 216 poids appris, outils Rose
════════════════════════════════════════════════════════════════════
POIDS : briques/ia/poids/plock.net relu du disque (aucun telechargement).

MOI  : qu est ce que rose
PLOCK : Rose est un langage de programmation en francais a arithmetique exacte.
       [confiance=0.85779 | source=README.md | savoir]

MOI  : comment declarer une fonction
PLOCK : En Rose : fn carre(x) { retour x * x } ; les types sont facultatifs.
       [confiance=0.76796 | source=references/syntaxe.md | savoir]

MOI  : simplifie 3x-7x
PLOCK : simplifier("3x-7x") = -4x
       [confiance=1.00000 | source=outil Rose (calcul reel) | outil]

MOI  : 3x-7x
PLOCK : simplifier("3x-7x") = -4x
       [confiance=1.00000 | source=outil Rose (calcul reel) | outil]

MOI  : etat de x avant
PLOCK : etat avant = v:0 (journal reversible depile)
       [confiance=1.00000 | source=outil Rose (calcul reel) | outil]

MOI  : qu est ce qu un plongement
PLOCK : Un plongement est un vecteur de nombres representant un mot.
       [confiance=0.25446 | source=briques/ia/alignement.rose | savoir]

MOI  : comment sauvegarder des poids
PLOCK : reseau_sauvegarder(r, chemin) ecrit les poids en nombres decimaux separes par des espaces.
       [confiance=0.69144 | source=briques/ia/reseau.rose | savoir]

MOI  : qu est ce que la reversibilite
PLOCK : La reversibilite permet d annuler une operation et de retrouver l entree.
       [confiance=0.85779 | source=briques/reversible/reversible.rose | savoir]

MOI  : qu est ce qu un ELF
PLOCK : ELF est le format executable natif sous Linux.
       [confiance=0.79511 | source=compilateur/emetteur_elf.rose | savoir]

MOI  : qu est ce que le self host
PLOCK : Le self-host fait tourner Rose ecrit en Rose sur le moteur Rose.
       [confiance=0.50467 | source=compilateur/moteur_complet.rose | savoir]

MOI  : parles tu allemand
PLOCK : Je ne sais pas : aucune entree de la base ne depasse le seuil.
       [confiance=0.00000 | source=aucune | refus]

MOI  : qu est ce que wasm
PLOCK : WASM est un format de bytecode pour le navigateur.
       [confiance=0.85779 | source=rose/docs/WASM.md | savoir]

MOI  : quitter
PLOCK : Au revoir ! Merci d avoir teste PLOCK.

════════════════════════════════════════════════════════════════════
FIN : 13 echanges. Assistant compact en Rose pur, pas un LLM.
```

---

## 6. Validation

| Contrôle | Résultat |
|---|---|
| `rose verif` sur les 8 fichiers Rose livrés | `vérifié`, rc=0 |
| `ROSE_SANS_JIT=1 rose briques/tests_plock.rose` | **56/56 cas**, rc=0 |
| `ROSE_SANS_JIT=1 rose briques/ia/plock_charge.rose` | Identité octets `oui`, poids égaux `oui`, erreur 120.30003 → 19.96627 |
| `ROSE_SANS_JIT=1 rose briques/ia/demo_plock.rose` | rc=0, 13 échanges |
| Point fixe `rose rir compilateur/emetteur.rose` × 2 | `b3ed9262dd54776a6dbd07bc12368d0e` × 2, 263 520 o, `cmp=0`, stderr 0 o |
| C0 / ELF / PE / parité 141 | **non mesurés** (verrou C0 détenu par un autre agent) |

---

## 7. Limites exactes

- **Pas un LLM** : 216 poids, 8 dimensions de features (buckets de mots par
  modulo 8), aucune génération de texte, aucune compréhension du langage.
- Le RAG est **hybride** : le score dense vient du réseau appris chargé du
  disque ; un recouvrement de mots départage les entrées dont les 8 buckets
  se recouvrent. Sans le dense, le classement changerait — les tests 33-40 le
  vérifient par la réponse exacte et la source.
- 160 entrées seulement : hors base, PLOCK refuse au lieu d'inventer.
- Le vecteur d'entrée est un sac de mots hashed : il ne capte ni l'ordre ni la
  grammaire. C'est une limitation assumée et mesurée.
- Le REPL ne peut pas lire un tube ni un terminal (voir §4).
- Aucun résultat n'est revendiqué pour le moteur C0 autohébergé, ELF ou PE.

## Addendum du 30/11/2026 — parler à PLOCK

Un lanceur est fourni : `scripts/parler-rose.sh` (exécutable).

```sh
scripts/parler-rose.sh "qu est ce que rose"
scripts/parler-rose.sh "simplifier 3x-7x"
scripts/parler-rose.sh < messages.txt      # fichier RÉGULIER, pas un tube
```

Il force `ROSE_SANS_JIT=1`. **Mesuré sur le binaire présent** : avec le JIT,
la boucle de conversation casse après la première réponse
(`joindre attend une liste` sur `joindre($CTX, $question)`) ; en interprète
pur, les tours s'enchaînent (2 tours / 1 outil / 1 refus dans la démo).
Le tube (`printf … | …`) reste inutilisable : `lire_texte("/dev/stdin")` est
un mmap et rend 0 octet hors fichier régulier. La voie interactive fiable est
le **message en argument**.

Correction du 30/11 dans `plock_outils.rose` : `simplifier` (10 lettres) est
reconnu avant `simplifie` (9). Auparavant, « comment simplifier 3x - 7x »
donnait `simplifier("r 3x - 7x") = -7x + 3rx` ; il rend désormais
`simplifier("3x - 7x") = -4x`. Le banc PLOCK reste **56/56**.

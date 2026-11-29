# INVERSES_REVERSIBLES.md — Rose exécutable à l'envers par instructions inverses

**Constat daté : 29/11/2026.** Ce document décrit le second mécanisme de
réversibilité de Rose, **complémentaire** du journal de versions décrit dans
`LANGAGE_REVERSIBLE.md`. Tout est écrit en **Rose pur** : aucun `.rs`, aucune
modification de `rose/src/`.

---

## 1. Différence avec le journal (les deux coexistent)

| | Journal de versions (`reversible.rose`) | Inverses explicites (`inverses.rose`) |
|---|---|---|
| Unité | état complet `E=(M,F)` avant chaque instruction | **une instruction inverse par opération** |
| `inv(i)` | `restore(pop(J))`, unique mais sans rapport avec `i` | instruction sémantique dédiée à `i` |
| Non-injectivité | résolue par la version sauvegardée | résolue par l'ancienne valeur portée par l'inverse |
| Coût | copie complète de l'état à chaque étape | un code court par opération |
| Mode | `rose reversible` / `inverser` (modes 1/2/3) | `rose renverser` / `trace-inverses` (modes 4/5) |
| Rôle | **filet de sécurité** : restauration même si l'inverse est imparfait | exécution réellement à l'envers, vérifiable ligne par ligne |

Le journal n'est **pas remplacé** : dans `exec_fn`, la garde du journal est
devenue `$rev_mode < 4`, et la trace d'inverses est générée seulement pour
`$rev_mode >= 4`. Les modes 1/2/3 restent inchangés. Les refus statiques et
dynamiques (`rev_cause_statique`, `call_prim`) s'appliquent aux deux.

Quand utiliser l'un ou l'autre :

- **Vérifier qu'un programme est réversible quoi qu'il arrive** (effets non
  déclarés, appels de fonctions auxiliaires, erreur dans une inverse) → journal.
- **Comprendre / auditer comment chaque opération s'annule**, ou rejouer le
  programme à l'envers sans transporter l'état complet → inverses.
- Les deux produisent la même propriété observable :
  `md5(canonique(E₀)) == md5(canonique(E₀'))`.

---

## 2. Sémantique formelle

Soit `⟦i⟧ : E → E` l'effet de l'instruction `i` et `inv(i)` son inverse.

```
E₀ --i₁ … i_N--> E_N                         (exécution avant)
T   = [ inv(i₁), …, inv(i_N) ]               (trace, dans l'ordre d'exécution)
E_N --inv(i_N) … inv(i₁)--> E₀' = E₀         (exécution à l'envers)
```

La propriété exigée est la **round-trip propriété** :

```
∀i,  ⟦inv(i)⟧(⟦i⟧(E)) = E        (sur l'état observable E = (M,F))
```

pour toute opération réversible. Pour une opération **non injective**,
`inv(i)` porte l'ancienne valeur : `x = 0` n'a pas d'inverse calculable depuis
son résultat seul, mais `A|slot|ancien` a une inverse parfaite. C'est exactement
le point que le journal résout par un snapshot et que la trace résout par une
valeur sauvegardée **dans l'inverse** — sans transporter tout l'état.

### Format d'un code inverse

```
code  = TAG "|" champ "|" champ
champ = longueur_décimale ":" octets        (longueur en points de code)
```

Tout champ est longueur-préfixé : un fichier peut contenir `|` ou `:`, le
décodage reste non ambigu. `inv_decode(c) = [tag, a, b]` (liste à sentinelle).
La trace est une liste à sentinelle de codes ; `inv_executer(m, t)` la parcourt
**de la fin vers le début**.

---

## 3. Table des inverses `inv(i)`

| Opération Rose | Effet `⟦i⟧` | Code `inv(i)` | Application |
|---|---|---|---|
| `$x = e` (générique, non injectif) | `M[x] ← ⟦e⟧` | `A\|abs\|ancien` | `M[abs] ← ancien` |
| `$x = $x + k` (k littéral ou slot) | `M[x] ← M[x] + k` | `P\|abs\|k` | `M[abs] ← M[abs] − k` |
| `$x = $x - k` | `M[x] ← M[x] − k` | `M\|abs\|k` | `M[abs] ← M[abs] + k` |
| `joindre($l, v)` | `l ← l ++ [v]` | `J\|abs` | `l ← retirer(dernier(l))` |
| `inserer($l, ix, v)` | insertion en `ix` | `I\|abs\|ix` | `supprimer(l, ix)` |
| `supprimer($l, ix)` | retrait en `ix` | `D\|abs\|pos\|v` | `inserer(l, pos, v)` |
| `ecrire_texte(f, b)` / `ecrire_bytes` | octets de `f` | `F\|chemin\|ancien` | réécriture **octet-exacte** de l'ancien contenu |
| `si (c) { … }` | branche exécutée | `C\|condition` | `inv_si(c, état) = état` : la condition est réappliquée sur l'état déjà restauré par les inverses du corps |
| boucle `pour`/`tant_que` (n itérations) | n corps | `L\|n` + inverses du corps | `inv_boucle(corps, n)` : n itérations du corps inversé, de la dernière à la première |
| `afficher`, `>>` | observation stdout | — | hors état observable `E` |

`abs` est l'index absolu du slot (`glob_idx` pour un global, `base + ix` pour
un local), calculé par `inv_abs_slot` / `inv_abs_nom` exactement comme
`read_slot` / `write_slot`. Les inverses arithmétiques utilisent l'arithmétique
exacte native de Rose (`entier`) : pas de débordement, même au-delà de 2⁶⁴.

---

## 4. Implémentation

| Fichier | Rôle |
|---|---|
| `briques/reversible/inverses.rose` | bibliothèque PURE : `inv(i)`, codes, trace, `inv_executer`, canonique, refus |
| `briques/reversible/patcher_inverses.py` | câblage idempotent dans `compilateur/moteur_complet.rose` (Python hors moteur, aucun `.rs`) |
| `compilateur/moteur_complet.rose` | `exec_fn` génère un code par opcode ; CLI `renverser` / `trace-inverses` |
| `briques/tests_inverses.rose` | 31 cas sur l'oracle, **journal désactivé** |
| `briques/reversible/exemple_inverses_pur.rose` | preuve md5 par les inverses seuls, sans moteur |
| `briques/reversible/exemple_inverses.rose` | démonstration moteur : avant / trace / après |

### Commandes

```
moteur_complet.elf renverser       prog.rose   # avant, puis exécution à l'envers
moteur_complet.elf trace-inverses  prog.rose   # affiche la suite d'inverses générée
rose briques/tests_inverses.rose               # 31/31, oracle Rust, sans journal
```

`renverser` écrit trois empreintes canoniques et la trace :

```
/tmp/opencode/rev_etat_<hash>.initial.etat
/tmp/opencode/rev_etat_<hash>.final.etat
/tmp/opencode/rev_etat_<hash>.restaure.etat
/tmp/opencode/rev_etat_<hash>.trace.txt
```

`trace-inverses` affiche en plus, sur stdout, une ligne `n CODE` par inverse
exécutée. Aucun cache du moteur n'est utilisé en mode réversible (`rev_actif`).

---

## 5. Preuves

### 5.1 Bibliothèque pure (journal désactivé)

`briques/reversible/exemple_inverses_pur.rose`, mesuré le 29/11/2026 sur
l'oracle Rust 0.1.93 :

| Étape | Fichier | md5 |
|---|---|---|
| initial | `inv_pure_initial.etat` | `724c39661923eeea5322ebdef6f15c0f` |
| après 3 `+3`, 1 affectation non injective, 2 `joindre`, 1 écriture | `inv_pure_final.etat` | `082caecd6319ddd04c2fb07a22c858a5` |
| après rejeu des inverses seuls | `inv_pure_restaure.etat` | `724c39661923eeea5322ebdef6f15c0f` |

`initial == restauré` octet pour octet ; `final` diffère. Aucun appel au
journal : la trace est construite par `inv_ajouter`, rejouée par `inv_executer`.

### 5.2 Non-injectivité

`x = 0` appliqué à `x = 9` puis inversé par `A|1|i:9` rend `i:9` : l'inverse ne
peut pas être déduit du résultat `0`, il porte l'ancienne valeur. Cas couvert
par `tests_inverses.rose` (`appliquer-A`, `liste-inserer`, `fichier-retour-octets`).

### 5.3 Accumulation en boucle

Dix `x = x + 3` produisent dix codes `P|1|3`. Le rejeu inverse soustrait 3 dix
fois : `i:30 → i:0`. Cas `boucle-aller` / `boucle-retour`. Pour une boucle à
corps composé, `inv_boucle(corps, n)` retourne `n` copies du corps inversé ;
cas `boucle-inverse-6` / `-aller` / `-retour` (`i:0 → i:27 → i:0`).

### 5.4 Fichiers

Une écriture est inversée par `F|chemin|ancien`, avec longueurs préfixées. Le
contenu ancien doit être **copié** (`sous_chaine(s, 0, longueur(s))`) car
`lire_texte` peut rendre une vue sur un tampon réutilisé : sans copie, une
écriture suivante modifierait l'inverse lui-même. `rev_lire_fichiers` fait déjà
cette copie ; `exemple_inverses_pur.rose` la fait explicitement.

### 5.5 Moteur auto-hébergé

Le moteur génère les inverses dans `exec_fn`, **avant** chaque opcode, en
comparant les fichiers suivis à leur valeur à la borne précédente et en
analysant les jetons RIR de l'instruction courante. La preuve est faite à la fin
du principal : `inv_executer` rejoue la trace sur l'état final, puis les trois
canonicalisations sont écrites. Le journal reste disponible en modes 1/2/3.

Mesuré le 29/11/2026 sur `moteur_complet.elf` (3 699 896 octets, md5
`c01f88db5ba4a09d188da8a2d2e505de`, compilé par `C0_new.elf`) :

| Étape | Empreinte md5 |
|---|---|
| `renverser` initial = restauré | `d9fe03cc7544b034eb76ed05a3d32a62` |
| `renverser` final | `aafefbcd60106050f4b396f2bf91ded9` |
| journal `reversible` initial = restauré | `2c8d2d3639deb8846c2cf95b3486002e` |

La trace de 30 codes contient bien les inverses sémantiques : `A` (affectations
non injectives), `P` (`x = x + 3`, `k = k + 1`), `M` (`x = x - 1`), `J`
(`joindre`), `F` (écritures), `C` (`si`), `L` (itérations de boucle). Exemple :

```
 9 P|1:3|1:3
26 M|1:3|1:1
29 J|1:4|0:
30 F|27:/tmp/opencode/inv_demo.etat|9:version-1
```

⚠ `eval_expr` rend `[position_suivante, valeur]` : le générateur doit lire
`$rv[2]`, pas `$rv[1]` (sinon les accumulations retombent sur le code générique
`A`). Correction mesurée dans la trace ci-dessus.

---

## 6. Ce qui reste irréversible (refus explicite, rc = 3)

Aucun repli silencieux : la cause exacte est écrite sur stderr avec le préfixe
`Rose : erreur — Réversible — ` et le code de sortie est **3**.

| Opération | Cause exacte |
|---|---|
| `temps()`, `millisecondes()`, `ms()`, `time()`, `duree()`, `horloge()` | `horloge : <nom>() lit une source extérieure non reproductible` |
| `graine()`, `hasard()`, `prng()`, `remplir_hasard()` | `aléa matériel : <nom>() utilise une entropie externe non reproductible` |
| `socket()`, `http()`, `url()`, `fetch()`, `curl()`, `réseau()` | `réseau : <nom>() est une E/S externe non journalisable` |
| fichier non déclaré | `I/O externe non suivie : ecrire_texte("<chemin>") — déclarez rev_suivre("<chemin>")` |
| `quitter()` | `sortie anticipée irréversible : quitter()` |
| `afficher_erreur()` | `sortie stderr irréversible : afficher_erreur()` |
| `importer` hors bibliothèque `*.rose` | `importer : source externe non journalisée` |
| `<<` (saisie clavier) | `saisie clavier irréversible : << (entrée externe)` |
| `inverser()` sans version (journal) | `inverser() : journal vide — aucune version à restaurer` |
| échec d'un cas de test | `tests d'inverses : cas en échec` |

**Limite de couverture assumée (cause de non-réversibilité, pas un refus)** :
la trace d'inverses est générée dans le cadre du **principal**. Les effets
produits *à l'intérieur* d'une fonction utilisateur appelée depuis le principal
ne génèrent pas leurs propres codes `A`/`P`/`J`, car `exec_fn` est réentrant et
la trace est locale au cadre. Les écritures de fichiers sont tout de même
couvertes (détection par comparaison aux bornes du principal). Pour un
programme à fonctions auxiliaires à effets de bord sur la mémoire, utiliser le
**journal** (filet de sécurité) : c'est précisément la raison pour laquelle les
deux mécanismes coexistent.

Les opérations sur des valeurs non entières dans une accumulation (`x = x * k`,
`x = x / k`, rationnels, flottants) retombent sur l'inverse générique
`A|slot|ancien`, qui est exact mais n'exprime pas d'égalité algébrique.

**Limite d'outillage (rc = 1, pas un refus de réversibilité)** : le moteur G5
résout un chemin d'`importer` relatif **depuis le dossier du programme**, même
quand il est déjà lisible depuis le répertoire courant. Ainsi
`moteur_complet.elf reversible briques/tests_reversible.rose` échoue sur
`briques/reversible/briques/reversible/reversible.rose` (chemin doublé) avec
`Fonction 'rev_enc' inconnue`. Le mécanisme de journal lui-même est intact :
`briques/reversible/journal_noimport.rose`, sans import, prouve
`initial = restauré` sur le même ELF. C'est une raison de plus de garder les
deux mécanismes et de tester le journal sans import dans le moteur auto-hébergé.

---

## 7. Validation

`briques/reversible/valider_inverses.sh` rejoue, avec preuves datées :

1. `rose verif` sur la bibliothèque, les tests, l'exemple pur et le moteur patché
   (l'exemple `exemple_inverses.rose` est exécuté par le moteur, pas par
   l'oracle : `rev_suivre` n'existe que dans le moteur) ;
2. `rose briques/tests_inverses.rose` → `31/31 cas réussis`, rc=0 ;
3. `md5` initial = restauré, final différent (exemple pur, journal désactivé) ;
4. compilation C0 du moteur patché sous `flock -x /tmp/opencode/c0-build.lock`
   et garde-fou 12 Go — **ne pas appeler** `build_moteur_sans_rust.sh` ici :
   il RÉGÉNÈRE `compilateur/moteur_complet.rose` depuis les modules et écraserait
   le patch. On compile directement le source patché avec `C0_new.elf`
   (2 186 884 octets, artefact déjà validé sur cette source) :
   `timeout 10800 C0_new.elf compilateur/moteur_complet.rose > moteur_complet.elf`.
   `C0_141.elf` a échoué (rc=1, ELF vide) après ~60 min sur les 961 Ko patchés ;
5. `moteur.elf renverser` / `trace-inverses` sur l'exemple, preuves md5 et trace non vide ;
6. refus rc=3 (horloge, réseau, I/O externe) ;
7. parité self-host : 141 programmes, 139 conformes, 0 divergent, 2 bloqués
   (`t107_hof_var`, `t55_liste_imbriquee`, refusés des deux côtés), verdict 0 ;
8. point fixe `b3ed9262dd54776a6dbd07bc12368d0e` (dump RIR de `emetteur.rose`) ;
9. PE32+ structurel valide (émetteur Rose pur).

Aucun résultat n'est presumé : chaque étape imprime sa commande, son rc et son
hash. Verdict mesuré le 29/11/2026 : `VERDICT : OK` (16 contrôles PASS, 0 BLOQUÉ),
rc=0. Le rapport final du chantier consigne les mesures réelles.

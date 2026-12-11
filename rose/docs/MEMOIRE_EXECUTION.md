# MEMOIRE_EXECUTION — mémoire à l'exécution du moteur auto-hébergé

**Date** : 2026-12-11 · **Statut** : mesures faites, prototypes mesurés, diffs non commités.
**Périmètre** : consommation mémoire de l'interpréteur Rose auto-hébergé quand il exécute un programme Rose.
Aucun fichier de code du dépôt n'est modifié par ce document : les prototypes vivent dans
`/tmp/opencode/memo_exec/` (volatile), les diffs sont prêts à appliquer.

---

## 0. Verdict en une page

**Mesuré.** Pour trois programmes raisonnables exécutés par le moteur self-host `fix23`
(ELF G5 compilé par C0) :

| programme | fix23 (interprète) | oracle Rust | AOT G5 natif (même runtime !) |
|---|---:|---:|---:|
| boucle de calcul (20 000 tours) | **264,9 Mio** | 8,4 Mio | **0,18 Mio** |
| jointure de listes (800 ajouts + 800 lectures) | **88,0 Mio** | 7,4 Mio | **0,18 Mio** |
| appels (2 000 appels de fonction) | **136,1 Mio** | 8,4 Mio | **0,18 Mio** |

L'écart avec l'AOT G5 est décisif : **le même runtime, la même source, le même compilateur C0**,
seul le passage par l'interpréteur coûte ~1 500× la mémoire du programme natif. Le problème
n'est donc pas l'allocateur en soi (AOT G5 vit très bien dessus) mais **le volume d'allocations
par opération que l'interpréteur produit**.

**Attribution mesurée** (pente entre deux N, démarrage soustrait) : un tour de boucle RIR
coûte **9,0 Kio** ; chaque addition interprétée **+4,4 Kio** ; chaque appel de fonction
**96 Kio à 146 Kio** (croissant) ; un ajout à une liste sérialisée **21,8 Kio** (croissant
linéairement avec la taille) ; une lecture `$l[k]` **103 Kio** ; une insertion de table
**150 Kio**. Ces trois opérations sur structures sont **super-linéaires** (quadratiques en
pratique) : le coût par opération croît avec la taille de la structure.

**Mécanismes prototypés et mesurés** dans un laboratoire G5 natif (mêmes primitives du
runtime que l'interpréteur, listes et tables HÔTES) :

| mécanisme | avant | après | gain |
|---|---:|---:|---:|
| liste : chaîne sérialisée → liste hôte amortie | 21,8 Kio/ajout | **0,00** | ∞ (plat) |
| lecture de liste : scan sérialisé → index | 103,0 Kio/lecture | **0,00** | ∞ (plat) |
| table : chaîne sérialisée → table hôte | 150,4 Kio/insertion | **0,04** | ~3 700× |
| cadre d'appel : `lset` (copie) → trie persistant 16-aire | 145,6 Kio/appel | **1,60** | **91×** |
| cadre d'appel : journal (design a3) | 145,6 Kio/appel | **~0,0** | ∞ (mais lecture O(K)) |
| GC : `gc_rose.rose` existant | — | **ne tourne pas sous G5** | inutilisable tel quel |
| GC : pool à capacité fixe (même idée, entier seul) | linéaire | **plat à 0,19 Mio** | borné |

**Réponse honnête.** Atteindre « quelques Mo » est prouvé possible pour les programmes
qui font des listes/tables (mécanismes mesurés à ~0 Kio/op, contre 20 à 150 Kio) et pour
les programmes à nombreux appels (91×). Ce n'est **pas** atteint aujourd'hui pour la boucle
de calcul : son coût est réparti sur l'évaluation (`eval_expr`) et l'arithmétique décimale,
qui allouent des chaînes à chaque nœud sans qu'aucun mécanisme au niveau Rose puisse les
récupérer (l'allocateur bump ne libère jamais). Pour cela il faut soit un **GC dans le
runtime G5** (hors périmètre : C0), soit une **refonte des valeurs** (listes plates au lieu
de chaînes sérialisées, valeurs taguées au lieu de chaînes). Le reste du présent document
donne les preuves, les diffs de ce qui gagne, et l'état exact de ce qui reste.

---

## 1. Méthode

### 1.1 Engines comparés

| nom | binaire | rôle |
|---|---|---|
| `fix23` | `…/rose-release-0198-build/fix23.elf` (ELF G5 aarch64, 3 941 609 o) | le moteur self-host mesuré |
| `oracle` | `~/Stefan/ROSE/rose/target/release/rose` | référence de SORTIE correcte (moteur Rust) |
| `aot G5` | `fix23.elf aot prog.rose -o prog.elf` | même runtime G5, programme compilé nativement : plancher mémoire atteignable |

### 1.2 Harnais et pièges neutralisés

`/tmp/opencode/memo_exec/bench.py` : `fork`/`exec`, `wait4` pour `ru_maxrss`, CPU non épinglé
(la machine est au repos), un processus à la fois. Tous les processus dont les chiffres
figurent ici restent sous 4 Gio (le plus gros rapporté : 509 Mio) ; une mesure exploratoire
non retenue (ajout 30 000 fois à une liste sérialisée) a dépassé ce plafond avant de
planter en SIGSEGV et n'apparaît pas dans ce document.

**Piège n° 1 : le cache de résultat.** Le moteur mémorise sur disque la sortie sous la clé
`hash(source) + arguments`. Relancer la MÊME source rend 0,00 s / 7,4 Mio (mesuré). Chaque
tirage écrit donc une source unique (commentaire `# rep <uuid>` en tête) ; le hash couvre
tous les octets, commentaire compris (vérifié : même source → 0,001 s ; commentaire ajouté
→ 0,126 s).

**Piège n° 2 : le repli à valeurs constantes.** Un programme pur sans entrée peut être
évalué à la compilation par l'oracle (d'où ses 0,002 s) ; ce n'est pas un problème pour les
mesures fix23, qui interprète réellement.

**Piège n° 3 : la mesure de RSS par `fork` depuis un parent Python.** `ru_maxrss` du fils
inclut l'instant qui précède `exec` : il est plancheré par le RSS du parent (~8,5 Mio). Pour
les petits programmes, le RSS est donc mesuré par `/usr/bin/time -f "%M %e"` sur le fils
(voir `lab.py`). Les grandes mesures (> 20 Mio) ne sont pas affectées.

### 1.3 Laboratoire G5 : mesurer les mécanismes SANS reconstruire l'interpréteur

Un mécanisme (trie, journal, pool GC) écrit en Rose, exécuté par l'INTERPRÉTEUR, subit le
modèle « valeurs = chaînes sérialisées » de l'interpréteur : ses listes ne sont pas des listes
hôtes, la mesure serait fausse. Le laboratoire compile donc chaque prototype par C0
(`fix23.elf aot`) en ELF aarch64 natif : le programme tourne alors sur **le même runtime G5
que l'interpréteur** (mêmes `joindre` amorti en place, mêmes tables hôtes, même allocateur
bump), sans interpréteur entre les deux. C'est la mesure fidèle du mécanisme, isolée du
modèle de valeurs de l'interpréteur. Le seul biais restant est celui du programme-support
(petit programme droit), pas du runtime.

---

## 2. AVANT mesuré : les trois programmes de référence

Sources dans `/tmp/opencode/memo_exec/` (`refs.py`, `r2.rose`). Sorties vérifiées identiques
entre fix23 et l'oracle.

**R1 — boucle de calcul** (`$x = 0; $i = 0; tant_que ($i < 20000) { $x = $x + 3; $i = $i + 1 }`)

| engine | temps | pic RSS | sortie |
|---|---:|---:|---:|
| fix23 | 0,246 s | **264,9 Mio** | 60000 |
| oracle Rust | 0,002 s | 8,4 Mio | 60000 |
| AOT G5 natif | 0,00 s | **0,18 Mio** | 60000 |

**R2 — jointure de listes** (`joindre($l, chaine($i))` × 800, puis somme par `$l[$j]`)

| engine | temps | pic RSS | sortie |
|---|---:|---:|---:|
| fix23 | 1,663 s | **88,0 Mio** | 319600 |
| oracle Rust | 0,004 s | 7,4 Mio | 319600 |
| AOT G5 natif | 0,00 s | **0,18 Mio** | 319600 |

**R4 — appels de fonction** (`fn f($a) { si ($a < 0) { retour 0 }; retour $a + 1 }` × 2 000)

| engine | temps | pic RSS | sortie |
|---|---:|---:|---:|
| fix23 | 0,083 s | **136,1 Mio** | 2000 |
| oracle Rust | 0,002 s | 8,4 Mio | 2000 |
| AOT G5 natif | 0,00 s | **0,18 Mio** | 2000 |

⚠ `fix23.elf` (09/12 16:16) précède le correctif « détachement du cadre » DÉJÀ PRÉSENT
dans `compilateur/moteur_complet.rose` (09/12 22:24) et documenté dans `PERF_EXECUTION.md`
§4.2 : R4 mesure donc l'état d'avant ce correctif. Le correctif du dépôt donne déjà
24 Mio à 4 000 appels et 81 Mio à 16 000 (88× mesuré dans le document cité).

**R3 — récursion** (`somme(n) = n + somme(n-1)`, profondeur 100) : fix23 8,4 Mio / 0,003 s,
oracle 8,4 Mio / 0,002 s (sortie 5050). À cette profondeur l'interpréteur n'est pas encore
pénalisé ; le coût des cadres apparaît avec le NOMBRE d'appels (R4), pas la profondeur.

---

## 3. Attribution mesurée

### 3.1 Par opération (fix23, pente entre deux N)

Programme : `$x = 0; $i = 0; tant_que ($i < N) { <corps>; $i = $i + 1 }`, N = 5 000/10 000.

| corps ajouté | Kio/op | µs/op |
|---|---:|---:|
| (rien : condition + compteur) | 8,96 | 8,02 |
| `$x = 1` | +1,9 | |
| `$x = $i` (lecture + écriture) | +1,7 | |
| `$x = $x + 1` | +4,4 | |
| `$x = $x + $i` | +4,6 | |
| `$x = $i * 2` | +5,7 | |
| `si ($i > 3) { $x = 0 }` | +5,7 | |
| 10 additions déroulées | 53,9 (≈ 5,4/addition) | |

Le cadre `$m` n'est PAS le terme dominant d'une boucle simple : ajouter 10 puis 50 globaux
(qui allongent `$m` et donc chaque `lset`) ne change le tour que de 9,0 → 10,1 Kio. Le coût
est dans l'évaluation : chaque nœud RIR évalué alloue des listes de résultat et des chaînes.

### 3.2 Cadre réel : chaque appel coûte, et de plus en plus

| forme | mémoire |
|---|---|
| fonction pure, MÊME argument (coups de cache) | 8,15 → 10,57 Mio (N = 1 000 → 2 000), linéaire |
| fonction pure, arguments DISTINCTS | 39,8 / 133,9 / 486,2 Mio (N = 1 000 / 2 000 / 4 000), **quadratique** |
| fonction IMPURE (aucun cache), même coût de calcul | 45,6 / 145,4 / 509,2 Mio, **quadratique aussi** |
| appel dans une boucle (doc `PERF_EXECUTION.md`) | 132 Kio/appel à N = 3 000 |

Le troisième point tranche l'attribution : la mémoïsation n'est PAS la cause de la
croissance quadratique (sans cache du tout, le coût est le même). Le cache explique
seulement que les appels à argument RÉPÉTÉ soient linéaires : un coup de cache
court-circuite `call_fn_direct`. Le coupable est le cadre : chaque appel copie la
mémoire (`lset` au détachement, `pack_ret` au retour) et, sans détachement effectif,
le segment mort reste dans `$m` partagé. Un plafond de cache plus petit ne change
donc rien aux appels à arguments distincts.

### 3.3 Par primitive de structure (fix23)

| primitive | Kio/op | remarque |
|---|---:|---|
| `lst_append` (ajout à une liste sérialisée) | 21,8 (n ≈ 450) | croît avec n (recopie complète) |
| `lst_get` (`$l[k]`) | 103,0 (n ≈ 300) | scan + copies |
| `tab_set` (insertion de table) | 150,4 (n ≈ 150) | recopie complète de la table |
| `lset` d'un cadre de 32 slots | 0,96 | recopie complète |

### 3.4 Ce qui explique les 9 Kio du tour de boucle

Lecture du code (`compilateur/interpreteur_rir.rose`) : `eval_expr` (1213) alloue
`$res = [""]` puis 2 `joindre` PAR NŒUD évalué, et chaque opérande est un appel récursif qui
refait pareil ; `write_slot` (932) passe par `lset` (54) qui recopie tout `$m` ; `pack_ret`
(1479) recopie tout `$m` à chaque retour ; l'arithmétique `badd`/`bmul` construit ses
résultats chiffre par chiffre en concaténant à gauche (`chiffre + $r`), et `digit_at` relit
par `sous_chaine` (scan UTF-8 depuis le début). Sous G5, `+` COPIE et l'allocateur bump ne
libère jamais : chaque allocation intermédiaire reste dans le RSS pour toujours
(`G5_MEMOIRE.md` §1, `G5_ABI_VALEURS.md` §5).

---

## 4. Mécanismes : protocole et mesures

Tous compilés par `fix23.elf aot` et exécutés en natif G5 (`lab.py`). Chaque variante fait
le même travail logique ; on mesure le RSS à deux N et on divise par ΔN.

### 4.1 (b) Réduire les recopies

#### Listes et tables

| variante | travail | N | pic RSS | Kio/op |
|---|---|---:|---:|---:|
| `ser_append` (modèle actuel : chaîne `l:<n>|…`) | ajouter N éléments | 300/600 | 8,6 → 15,0 Mio | **21,81** |
| `flat_append` (liste hôte `joindre`) | idem | 3 000/6 000 | 8,63 → 8,63 | **0,00** |
| `ser_get` | lire N éléments | 200/400 | 8,5 → 28,6 Mio | **103,01** |
| `flat_get` | idem par index | 3 000/6 000 | 8,49 → 8,49 | **0,00** |
| `ser_table` | insérer N clés | 100/200 | 3,1 → 17,8 Mio | **150,43** |
| `flat_table` (table hôte) | idem | 3 000/6 000 | 0,19 → 0,31 | **0,04** |

C'est la preuve du levier n° 1 : la représentation SÉRIALISÉE coûte O(n) par opération ;
la structure hôte coûte O(1) amorti. C'est exactement la « refonte des valeurs » restante.

#### Cadre d'appel

| variante | N | Kio/op |
|---|---:|---:|
| `lset_cadre` (cadre de 32 slots, `lset` par écriture) | 2 000/4 000 | 0,96 |
| `trie_cadre` (trie persistant 16-aire, copie de chemin) | 2 000/4 000 | **0,56** |
| `appels_lset` (le `$m` PARTAGÉ grandit à chaque appel, comme le bug actuel) | 300/600 | **145,61** |
| `appels_trie` (racine persistante, cadre = racine) | 300/600 | **1,60** |
| `journal` (design a3 : 2 entiers ajoutés par écriture) | 3 000/6 000 | **~0,0** |

Contrôle à plus grand N : `flat_append` à N = 50 000/100 000 rend **0,02 Kio/op**
(croissance linéaire de la liste elle-même, 8 octets par élément) — la structure hôte est
bien O(1) par opération.

**91× de moins par appel** pour le trie à ces N, et l'écart croît avec N (le premier est
quadratique, le second linéaire). Le journal est encore plus économe mais sa lecture est
O(écritures depuis la base) : il exige une compaction par cadre pour rester borné.

### 4.2 (a) Brancher le GC existant

#### Constat sur `gc_rose.rose` (mesuré, trois moteurs, même source)

| moteur | résultat du test minimal (`gc_nouveau`, `gc_save`, 1 `gc_allouer(42)`, `gc_lire`, `gc_restore`) |
|---|---|
| oracle Rust | `0, 42, 0` — **correct** |
| fix23 (interprète) | `0, 0, 0` — **silencieusement inopérant** : les tables y sont des chaînes sérialisées, les mutations internes ne se propagent pas |
| AOT G5 natif | `0, 1610646384, 0` — **valeur fausse** (le retour dynamique de `gc_allouer` est du déchet) ; dans la boucle `gc_save`/16 allocations/`gc_restore` : **SIGSEGV (139)** |

Conclusion : le GC existant ne peut pas être « branché » tel quel. Il est sémantiquement
correct (oracle) mais ne s'exécute pas correctement une fois compilé par C0/G5. En outre,
même réparé, il ne récupère que les cases qu'il gère : les chaînes allouées par l'ABI (chaque
`+`, chaque `sous_chaine`) restent dans le bump pour toujours.

#### Ce que donnerait un GC réparé : pool à capacité fixe

Pour prouver que l'idée BORNE quand même la mémoire, un pool entier-seul (64 cases réutilisées
en rond, écriture `supprimer`+`inserer` comme `gc_set`) a été mesuré :

| variante | N | pic RSS |
|---|---:|---:|
| `pool_borne` | 3 000/6 000 | **0,19 → 0,19 Mio (plat)** |
| `pool_borne_haut` | 30 000/60 000 | **0,19 → 0,19 Mio (plat)** |

La mémoire est plate : le pool ne grandit plus après le pic, même 10× plus loin. C'est la démonstration du
mécanisme ; la limite est qu'il ne gère que des entiers, pas les chaînes des valeurs.

### 4.3 Constats annexes

- **`tampon` inutilisable sous G5** : un programme AOT qui écrit 16 octets (`tampon_pose`)
  puis les relit (`tampon_case`) somme **0** au lieu de 1 160. Confirmé indépendamment du
  prototype concurrent cité dans `REFONTE_MEMOIRE_DESIGN.md` §1.5. La réutilisation de
  tampons comme mécanisme est donc bloquée aujourd'hui.
- **Pas d'affectation par index, pas de listes de listes** (`REFONTE_MEMOIRE_DESIGN.md` §3.0) :
  la seule écriture en place possible est `joindre` sur une liste plate et `inserer`/
  `supprimer` sur une table.

---

## 5. AVANT / APRÈS sur les trois programmes

Deux niveaux, à ne pas confondre :

### 5.1 Mesuré (mécanisme isolé, runtime G5 identique)

| programme | part fautive mesurée | avant | après (mécanisme) |
|---|---:|---:|---:|
| R2 listes | ajout/lecture de liste | 21,8 / 103,0 Kio/op | **0,00** (liste hôte) |
| R4 appels | cadre par appel | 145,6 Kio/appel | **1,60** (trie) |
| R1 boucle | évaluation + arithmétique | 9,0 Kio/tour | **aucun mécanisme mesuré ne la réduit** |

### 5.2 Projeté sur l'interpréteur complet [ESTIMATION, non mesuré de bout en bout]

| programme | avant | après refonte values + cadre | verdict |
|---|---:|---:|---|
| R1 boucle 20 000 | 264,9 Mio | ~265 Mio | **objectif « quelques Mo » NON atteint** : il faut un GC runtime |
| R2 listes 800 | 88,0 Mio | ~15 Mio | tend vers les Mo ; reste la machinerie d'évaluation |
| R4 appels 2 000 | 136,1 Mio | ~10 Mio | tend vers les Mo (le détachement déjà dans la source donne 24 Mio à 4 000 appels ; le trie mesure 91× de plus sur le cadre) |

La projection R2/R4 soustrait la part mesurée au niveau des primitives et laisse la
machinerie de boucle mesurée (9 Kio/tour). Elle n'a PAS été re-mesurée sur un moteur
reconstruit (voir §7). R1 est le contre-exemple honnête : la boucle de calcul restera à des
centaines de Mio tant que le runtime n'aura pas de GC.

---

## 6. Diffs prêts à appliquer

### 6.1 Gagnant immédiat (petit, sûr) — `diff_pack_ret_moteur.patch` + `diff_pack_ret_interpreteur.patch`

Appliqué à une copie de `compilateur/moteur_complet.rose` (et le même bloc dans
`interpreteur_rir.rose:1479`), validé sous l'oracle : l'interpréteur patché exécuté par le
moteur Rust rend `30` sur le test `appels` (identique à l'oracle direct) ; la variante
portant EN PLUS le plafond de cache rend de même `30` sur `appels` et `375` sur `purs`
(413 à 465 s par test, machine chargée).

```diff
--- a/compilateur/moteur_complet.rose
+++ b/compilateur/moteur_complet.rose
@@ -6547,10 +6547,11 @@
 # ── Exécution : rend [Dummy, valeur_de_retour, mémoire...] ────────────
 fn pack_ret($v: chaine, $m: liste<chaine>) -> liste<chaine> {
+  # MÉMOIRE (interpreteur_rir.rose:1479) : tous les appelants ne lisent que
+  # $pr[1] (la valeur de retour) ; recopier toute la mémoire $m derrière
+  # coûtait O(|m|) ajouts alloués à CHAQUE retour de fonction.
   $r = [""]
   joindre($r, $v)
-  $k = 1
-  tant_que ($k < longueur($m)) { joindre($r, $m[$k]); $k = $k + 1 }
   retour $r
 }
```

Justification : tous les appelants de `pack_ret` (`moteur_complet.rose:7670, 7672, 7753,
8065, 8071, 8079, 8107, 8115`) ne lisent que `$pr[1]` ; la mémoire retournée n'est jamais
lue (vérifié : les trois seuls consommateurs de `call_fn`, 6347, 6536 et 27797, ne lisent
que `$pr[1]` et `$mc_final` n'est jamais relu).

*Écarté du diff :* réduire `$cache_cap` de 1024 à 64. Mesuré sans gain : les appels à
arguments distincts restent quadratiques même SANS mémoïsation (§3.2) ; le plafond ne borne
que le stockage du cache, pas le coût du cadre.

### 6.2 Le gros gagnant (cadre) : trie persistant

Mesuré 91× sur la boucle d'appels. L'intégration touche `read_slot`/`write_slot`/
`read_var`/`write_var`/`call_fn`/`pack_ret`/`exec_fn`/`eval_expr` (le paramètre `$base`
devient une racine `$r`). Prototype complet et mesuré (compilé G5) : `lab.py` section
`TRIE` (`pf_lire`/`pf_ecrire`). Il n'est PAS fourni en diff complet ici : il traverse 61
références à `$m` et doit être validé sous l'oracle avant tout build (§7).

Variante minimale à budget mémoire moindre : le **journal** (`lab.py` section `journal`,
~0 Kio/écriture), avec `$base = longueur($jsl)` par cadre, `write_slot` = append,
`read_slot` = scan depuis la fin jusqu'à `$base`, `pack_ret` = `["", $v]`. Sa lecture est
O(écritures du cadre) : il faut une compaction.

---

## 7. Ce qui reste, et pourquoi je ne l'ai pas mesuré de bout en bout

**Ce qui est mesuré** : les trois programmes de référence sous fix23 et sous l'oracle ; le
RSS natif AOT G5 des mêmes programmes ; la pente par opération de chaque primitive ; les
mécanismes en laboratoire G5 ; les trois moteurs sur `gc_rose` ; les tampons.

**Ce qui est estimé** : le RSS de l'interpréteur après refonte (§5.2), obtenu en soustrayant
les parts mesurées au niveau des primitives.

**Pourquoi pas d'A/B sur un moteur reconstruit** : `moteur_complet.rose` (source
autoritative) est plus RÉCENT que `fix23.elf` (22:24 contre 16:16 le 09/12) : un A/B contre
fix23 confondrait mon patch avec les changements déjà présents dans la source. Il faudrait
DEUX builds C0 complets (~40 min chacun d'après `PERF_EXECUTION.md`, 4 Go de pic), soit plus
que le budget disponible. Le petit diff (§6.1) est validé sous l'oracle ; le trie est mesuré
isolément en G5 natif.

**Ce qu'il faudrait encore, dans l'ordre** :
1. **Refonte des valeurs** : listes et tables plates (listes/tables hôtes) au lieu de chaînes
   sérialisées. C'est le levier n° 1 (mesuré 20 à 150 Kio/op → ~0). Elle change le type des
   valeurs (union dynamique) et traverse tout `interpreteur_rir.rose`.
2. **Cadre** : racine persistante (trie) ou journal compacté. Mesuré 91×.
3. **GC dans le runtime G5** : seule voie pour la boucle de calcul et pour borner vraiment
   (l'allocateur bump ne libère jamais). Exige de changer C0.
4. **Arithmétique** : `badd`/`bmul` en base 10⁹ sur listes d'entiers au lieu de concaténer
   des chaînes chiffre par chiffre.

---

## 8. Annexe : fichiers et commandes

Tout dans `/tmp/opencode/memo_exec/` (volatile) :

| fichier | contenu |
|---|---|
| `bench.py` | harnais fork/wait4 + injection d'uuid |
| `suite.py` | pente par primitive de l'interpréteur |
| `lab.py` | laboratoire G5 (compile chaque variante par `fix23.elf aot`) |
| `refs.py`, `r2.rose` | programmes de référence |
| `moteur.rose` | copie de `compilateur/moteur_complet.rose` |
| `moteur_patch.rose` | copie avec les diffs §6.1 |
| `diff_pack_ret_moteur.patch`, `diff_pack_ret_interpreteur.patch` | les diffs §6.1 (dry-run `patch -p1` vérifié) |
| `valider.py` | validation d'un moteur sous l'oracle Rust |

Reproduire une mesure de référence :

```bash
C0=/home/clausake/.local/share/opencode/rose-release-0198-build/fix23.elf
OR=/home/clausake/Stefan/ROSE/rose/target/release/rose
python3 bench.py <<< '$x = 0
$i = 0
tant_que ($i < 20000) { $x = $x + 3
 $i = $i + 1 }
>> $x'
```

Reproduire le laboratoire :

```bash
python3 lab.py ser_append flat_append appels_lset appels_trie gc tampon
```

---

## 9. Chemin borné (fix25) : décomposition, prototypes, chiffrage 1 Mo / 512 Ko

_11/12/2026. Toute cette section est re-mesurée avec `fix25.elf` (ELF G5,
3 944 589 o, 11/12 15:23), sous `systemd-run --user --scope -p MemoryMax=4G
-p MemorySwapMax=0`. Les bancs et résultats bruts sont dans
`/tmp/opencode/memo2/` (volatile) : `run.py` (moteur), `lab.py`
(laboratoire G5 natif, `fix25.elf aot`), `sample.py` (smaps), résultats
`lab/lab_results.json`. Aucune valeur des sections 1 à 8 n'est recopiée :
les chiffres ci-dessous sont ceux de fix25. Le dépôt n'est pas modifié (hors
cette section de document) : les prototypes sont des copies dans
`/tmp/opencode/memo2/`._


### 9.1 Décomposition du pic d'une boucle de calcul

Programme `$x = 0; $i = 0; tant_que ($i < N) { <corps>; $i = $i + 1 }`.
Le RIR (fix25 `rir`) contient 4 ops par tour : `saut_si_faux (bin < slot i
entier N)`, deux `affect (bin + …)` et `saut` ; soit 9 nœuds `eval_expr` par
tour (3 nœuds par expression binaire × 3 expressions).

| N | pic RSS (Kio) | Kio/tour marginal |
|---:|---:|---:|
| 5 000 | 68 336 | 13,38 (5k→10k) |
| 10 000 | 135 216 | 13,58 (10k→20k) |
| 20 000 | 271 056 | |

Corps variés (N = 20 000, ou N = 2 000 pour 10 additions ; démarrage
soustrait) :

| corps | Kio/tour | Δ vs boucle nue |
|---|---:|---:|
| (aucun, seul `$i = $i + 1`) | 9,07 | — |
| `$x = 1` | 10,98 | +1,91 |
| `$x = $i` | 10,81 | +1,74 |
| `$x = $x + 3` | 13,44 | +4,37 |
| `$x = $x + $i` | 13,79 | +4,72 |
| `$x = $i * 2` | 14,79 | +5,72 |
| 10 additions déroulées | 5,24 par addition | |
| 48 globales en plus | 15,71 | +2,30 |

**Attribution.** Les trois plus gros postes mesurés :

1. **La machinerie d'évaluation/exécution** : 9,07 Kio/tour pour la boucle
   nue (condition, une addition, écriture de slot, saut), soit 68 % du tour
   complet. Un modèle fidèle du même tour, écrit avec les VRAIES fonctions
   extraites de `moteur_complet.rose` (`eval` de feuille littérale, feuille
   slot, nœud binaire `val_add`/`val_cmp` de `moteur_complet.rose`, `lset`,
deux écritures) mesure
   **3,14 Kio/tour** : l'évaluation et l'arithmétique expliquent donc 23 %
   du tour, et ~10,3 Kio/tour restent dans le dispatch `exec_fn`, la
   récursion `eval_expr`, les conversions de jetons et les appels de
   fonctions auxiliaires (mesuré par différence, non attribué plus finement
   sans instrumenter un moteur reconstruit).
2. **L'arithmétique et l'étiquetage des valeurs en chaînes**
   (`badd`/`vi`/`bnorm`/`vtag`/`vpay`/`sous_chaine`) : **0,66 Kio par
   addition** mesuré au laboratoire G5 (`i:0 + i:3` répété, opérandes de 4 à
   6 chiffres) ; **10,88 Kio** avec l'ancien chemin rationnel de la copie
   `interpreteur_rir.rose` (`rat_make` + `bgcd` + `bmul` par addition) que
   `moteur_complet.rose` a déjà corrigé (ligne 5682, « chemin rapide i/i »).
3. **Les copies de cadre** : `lset` recopie tout `$m` à chaque écriture de
   slot, **32 o par slot** (mesuré : 0,99 Kio pour |m| = 32, 3,98 Kio pour
   |m| = 128) ; sur la boucle, 48 globales de plus coûtent +2,30 Kio/tour.
   En appels, ce poste est quadratique : le prototype `cadre_lset` mesure
   445 Kio/appel à N = 500/1000 (et l'écart croît avec N), tandis que le
   moteur fix25 mesure 18 352 Kio pour 2 000 appels réels.

Le RSS se décompose (smaps, un seul processus) en : **pages de code
fichier ~2,0-2,5 Mio** (constantes, mesurées : 2 064 Kio à 20k tours,
2 576 Kio à 100k) et **tas anonyme** : 259 932 Kio à 20k tours, 712 704 Kio
à 100k. Autrement dit **99 % de la croissance est le tas (allocateur bump)**,
pas le code. Le segment RW de l'ELF est un tas virtuel de **128 Gio**
(`p_memsz = 0x2000000000`) dont seul le touché est résident.


### 9.2 Prototypes de mécanismes bornés (laboratoire G5 natif)

Chaque variante est compilée par `fix25.elf aot` en ELF aarch64 natif : elle
tourne sur le même runtime G5 que l'interpréteur (mêmes listes/tables hôtes,
même allocateur bump), sans interpréteur entre les deux. Pente entre deux N,
démarrage AOT (192 Kio) soustrait.

| mécanisme | variante | N1 / N2 | Kio/op |
|---|---|---:|---:|
| cadre d'appel | `lset` sur `$m` qui grandit (modèle actuel, 32 slots) | 500 / 1 000 | **445,44** |
| cadre d'appel | pile de 8 cadres fixes en table, réutilisation | 20k / 40k | **0,024** |
| cadre d'appel | idem, valeur entière (mécanisme seul) | 20k / 40k | **0,000** |
| cadre d'appel | journal (append, sans compaction) | 20k / 40k | 0,048 |
| temporaires `eval_expr` | `$res = [""]` + 2 `joindre` par nœud | 20k / 40k | **0,144** |
| temporaires `eval_expr` | canal de retour en table fixe | 20k / 40k | **0,000** |
| pool de valeurs | réutilisation des cases, entiers | 20k / 40k | **0,000** |
| pool de valeurs | idem, chaînes FRAÎCHES (`chaine($i)`) | 20k / 40k | 0,024 |
| pool de valeurs | idem, chaînes INTERNÉES (cache 0..255) | 20k / 40k | **0,000** |
| mini-boucle | modèle actuel (liste + lset + badd) | 500 / 1 000 | 0,640 |
| mini-boucle | modèle borné (canal + table fixe + entiers) | 20k / 40k | **0,000** |

Contrôles à grand N : `cadre_pile` (entier) et `pool_int` restent à
**192 Kio à 800 000 tours** ; `boucle_bornee` à **192 Kio à 200 000 tours** ;
`lset` à 128 slots : 3,98 Kio/écriture ; `sous_chaine` 0,024, `+` de chaînes
0,024, lecture de liste 0,000.

Trois constats décisifs pour le design :

- **Réutiliser les cases ne libère pas les chaînes.** Un pool de 64 slots
  réutilisés en rond reste plat pour des entiers (0,000) et pour des chaînes
  internées (0,000), mais **croît de 24 o/opération pour des chaînes
  fraîches** : chaque `chaine($i)` alloue une chaîne neuve que l'allocateur
  bump ne rend jamais, même quand sa case de table est réutilisée. Un pool ne
  borne donc la mémoire que si les VALEURS sont des entiers immédiats ou des
  chaînes internées (ensemble fini).
- **`inserer` sans `supprimer` fuit** : ré-écrire la même clé sans supprimer
  d'abord croît de 0,038 Kio/op (mesuré 800 → 1 760 Kio à 25k/50k) ; avec
  `supprimer` d'abord, plat à 50 000 tours. Tout pool doit faire `supprimer`
  puis `inserer`.
- **Un cadre d'appel peut être à coût nul** : une table mutable à capacité
  fixe, réutilisée, ne coûte rien par appel (contre 445 Kio avec `lset`
  croissant, ~18 000× à N = 1 000 et l'écart croît).


### 9.3 Un programme de calcul simple, de bout en bout

| exécution | N | pic RSS |
|---|---:|---:|
| interpréteur fix25, R1 | 20 000 | 271 056 Kio |
| interpréteur fix25, programme vide | — | **2 800 Kio** |
| AOT G5 (`fix25.elf aot`), R1 | 20 000 | **192 Kio** |
| AOT G5, R1 | 1 000 000 | **192 Kio** |
| interpréteur fix25, 2 000 appels | 2 000 | 18 352 Kio |
| interpréteur fix25, récursion | profondeur 100 | 7 792 Kio |

Le même programme, compilé nativement sur **le même runtime G5**, tient en
192 Kio et ne grandit plus d'un octet de 20 000 à 1 000 000 de tours : les
entiers y sont des immédiats tagués et la boucle n'alloue rien. C'est le
plafond atteignable quand les valeurs cessent d'être des chaînes ; ce n'est
pas une mesure de l'interpréteur, qui paie 13,4 Kio par tour.


### 9.4 Chiffrage : tenir en ~1 Mo, tenir en ~512 Ko

Deux lectures, à ne pas confondre : **mémoire de données** (tas de
l'interpréteur) et **RSS total** (code + données). Les tailles ci-dessous
sont en Kio.

**Budget de données fixes** (moteur avec les mécanismes ci-dessus) :

| poste | taille | étiquette |
|---|---:|---|
| état statique anonyme du moteur au démarrage (2 800 − ~2 576 de code fichier) | ~224 | estimé par différence (smaps) |
| pile de cadres (16 × 16 slots, table mutable) | ~16 | estimé |
| canal d'évaluation + pool + cache de chaînes internées | ~20 | estimé |
| jetons/RIR d'un petit programme | ~8 | estimé |
| **plancher de données** | **~268** | **estimé** |

Le code (pages fichier, ~2,5 Mio) et la pile native sont hors de ce budget.
Budget de données restant : 512 − 268 = **244 Kio** (512 Ko),
1 024 − 268 = **756 Kio** (1 Mo).

| scénario | plancher Kio | Kio/tour | tours en 512 Ko | tours en 1 Mo |
|---|---:|---:|---:|---:|
| fix25 nu (mesuré) | 2 800 | 13,4 | **0** (dépassé au démarrage) | **0** |
| canal + pile de cadres + `val_add` raw, valeurs encore en chaînes (hybride, estimé) | ~268 | ~11,7 | ~21 | ~64 |
| + valeurs entières immédiates (0 croissance, mesuré au labo) | ~268 | **0** | illimité | illimité |
| + GC d'arène de 128 Ko (non disponible) | ~396 | 0 net | illimité | illimité |

Interprétation honnête :

- **~1 Mo de données : faisable** pour un programme de calcul, mais seulement
  avec la refonte des valeurs (entiers immédiats) + pile de cadres + canal ;
  le plancher estimé (~268 Kio) laisse ~750 Kio de marge. Étiquettes :
  mécanismes mesurés isolément, plancher **estimé**, ensemble **non mesuré de
  bout en bout**.
- **~512 Ko de données : faisable mais serré** (~250 Kio de marge) dans les
  mêmes conditions. Pour la cible réelle `.nwa` (≈ 220 Kio de tas disponible
  d'après `NWA_NUMWORKS.md`), le plancher estimé est au-dessus : il faudrait
  de plus élaguer les tables statiques du moteur (estimé, non mesuré).
- **RSS total : ni 1 Mo ni 512 Ko ne sont atteignables avec ce moteur** :
  le démarrage seul mesure 2 800 Kio, et le code fait ~3,9 Mo. Pour la
  calculatrice, la voie réaliste est l'AOT/`.nwa` (192 Kio mesurés en AOT G5
  pour la boucle complète), pas l'interpréteur.
- Sans valeurs immédiates, un programme qui manipule des chaînes neuves reste
  non borné : il faut alors un **GC dans le runtime** (l'allocateur bump ne
  libère jamais, et `gc_rose.rose` ne peut pas récupérer les chaînes allouées
  par l'ABI G5).


### 9.5 Verdict

**Faisable avec un simple correctif : NON.** Le meilleur correctif local
mesuré (`val_add` « raw », −64 o par addition, −10 % de l'arithmétique) ne
gagne que ~1 % du pic de la boucle. Les deux mécanismes qui gagnent vraiment
sont structurels : **pile de cadres mutable** (445 → 0 Kio/appel) et **canal
de retour d'`eval_expr`** (0,144 → 0 Kio/nœud), et ils ne suffisent toujours
pas pour les programmes à chaînes sans **valeurs entières immédiates**
(0 Kio/tour mesuré en AOT) ou **GC/arène runtime** (changement C0).

Par ordre de rentabilité mesurée :
1. valeurs entières immédiates (tag + entiers natifs) : supprime l'allocation
   par opération dans les boucles de calcul (0 contre 0,66 Kio/addition) ;
2. pile de cadres à capacité fixe en table mutable : supprime le coût
   quadratique du cadre (0 contre 445 Kio/appel) ;
3. canal de retour d'`eval_expr` : supprime la liste par nœud
   (0 contre 0,144 Kio/nœud) ;
4. GC/arène runtime : seule voie pour les chaînes non internables.


### 9.6 Diffs

`diff_val_add_raw.patch` (petit, mesuré, prêt à appliquer) : dans
`val_add`/`val_sub`/`val_mul`, `vi(badd(…))` devient `"i:" + badd(…)` : `badd`,
`bsub` et `bmul` rendent déjà un résultat `bnorm`é, `vi()` le re-normalisait.
Gain mesuré au labo : 0,664 → 0,600 Kio/addition (−64 o, −10 %).

```diff
-  si ($ta == "i" et $tb == "i") { retour vi(badd(vpay($a), vpay($b))) }
+  si ($ta == "i" et $tb == "i") { retour "i:" + badd(vpay($a), vpay($b)) }
```

Validation : l'équivalence `vi(op(a, b))` ≡ `"i:" + op(a, b)` a été vérifiée
sur le runtime G5 (`fix25.elf aot`) pour **196 couples d'opérandes**
(négatifs, zéros de tête, `-0`, grands) sur `badd`, `bsub` et `bmul` :
**0 divergence**. La validation de bout en bout sous l'oracle n'a pas pu être
faite dans cette session : le cache partagé `/tmp/opencode` du moteur Rust
renvoie une trace absente (`trace_v3_1663028364-…`) pour toute exécution de
`moteur_complet.rose`, et je ne supprime pas les fichiers de cache d'autres
agents.

Les trois mécanismes structurels ne sont pas des diffs d'une ligne et ne sont
PAS fournis comme patches validés ici (aucun moteur reconstruit n'a été mesuré
de bout en bout) : pile de cadres et canal d'évaluation touchent
`read_slot`/`write_slot`/`call_fn`/`exec_fn`/`eval_expr` (16 sites d'appel) et
la refonte des valeurs traverse toute la couche valeur. Ils sont mesurés
isolément au §9.2 et leur intégration reste à valider sous l'oracle.

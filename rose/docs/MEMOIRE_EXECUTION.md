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

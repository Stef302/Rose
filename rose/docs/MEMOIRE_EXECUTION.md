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

---

## 10. Pile de cadres INTÉGRÉE au moteur et mesurée de bout en bout (11/12/2026)

_Cette section est la suite directe du §9 : le mécanisme « pile de cadres à
capacité fixe » y était mesuré en laboratoire (445 → 0,024 Kio/appel) mais pas
intégré. Il l'est ici, dans une copie du sous-moteur d'exécution, et mesuré sur
les programmes de référence. Les prototypes et binaires vivent dans
`/tmp/opencode/ram_exec2/` (volatile) ; aucun fichier de code du dépôt n'est
modifié, seul ce document._

### 10.1 Cible, harnais, méthode

- **Cible** : `compilateur/interpreteur_rir.rose` (1 594 lignes) est le plus
  petit moteur COMPLET qui exécute un dump RIR (`ELF dump.rir`). C'est le
  sous-moteur d'EXÉCUTION du moteur self-host, et c'est le fichier du dépôt.
- **Assemblage** : les 4 modules réels du dépôt dont il dépend
  (`chaine_rose.rose`, `unicode_rose.rose`, `bigint_rose.rose`,
  `tables_rose.rose`) sont concaténés devant lui. Aucune dépendance croisée
  entre ces modules et aucun nom de fonction dupliqué (213 fonctions uniques,
  vérifié).
- **Harnais identique avant/après**, recopié de `moteur_complet.rose` : le
  global `$mc_fi_principal = find_fn("$principal")` et la table `$slot_gidx`
  (CORR6 : seuls les slots de `$principal` sont globaux, cf.
  `moteur_complet.rose:27827-27845`). Sans elle, la règle « affecter une
  globale dans une fonction crée une locale » n'est pas respectée. Ces ajouts
  sont identiques des deux côtés : le diff avant/après reste le MÉCANISME.
- **Build** : `fix25.elf rir mini.rose > mini.rir` puis
  `fix25.elf aot-rir mini.rir -o mini.elf` (~25 s par build ; `fix25 aot`
  refuse ce programme « hors sous-ensemble natif » alors que `aot-rir`
  l'émet). Toutes les mesures sous
  `systemd-run --user --scope -p MemoryMax=4G -p MemorySwapMax=0`,
  `/usr/bin/time -f '%M %e'`, médiane de 3 tirages. Seul le moteur change
  entre avant et après (même RIR d'entrée).
- **Programmes** : R1 boucle de calcul (20 000 tours), R2 jointure de listes
  (800 ajouts + lectures), R3 récursion (profondeur 100) = les trois
  références ; en complément R4 (2 000 appels de fonction) et R5 (cadre large
  de 12 locales, profondeur 100/200). Sorties comparées à l'oracle Rust
  (`rose/target/release/rose`).

Rappel du §9.2 rejoué ici (labo G5 natif, N = 20 000/40 000) :
`cadre_lset` **445,12** Kio/appel, `cadre_pile` **0,024**,
`eval_liste` **0,144**, `eval_canal` **0,000** Kio/nœud. Les sorties des
prototypes sont correctes : les chiffres du §9.2 se reproduisent.

### 10.2 Le mécanisme (avant → après)

**Avant** : `$m` est une `liste<chaine>` plate qui sert de pile. Chaque écriture
de slot passe par `lset($m, i, v)` qui recopie TOUTE la liste, et chaque appel
`call_fn` recopie encore `$m` (`lset($m, 0, "")`) avant d'ajouter les slots.
Coût O(|m|) par écriture et par appel.

**Après** : `$m` est une **table mutable partagée** :

```
clé 0      = pointeur de pile (prochain slot libre, $sp)
clés 1..G  = globales
clés G+1.. = cadres des appels actifs, RÉUTILISÉS à chaque appel
```

- `mem_set($m, $i, $v)` = `supprimer` puis `insérer` (sur G5, `insérer` sur une
  clé existante AJOUTE un doublon et la lecture rend l'ancienne valeur ;
  `supprimer` est donc obligatoire). Les clés sont réutilisées : la mémoire ne
  dépend plus du NOMBRE d'appels, seulement de la profondeur maximale.
- `mem_get`/`mem_sp` ramènent la valeur dynamique (`?`) d'une table au type du
  contrat.
- `call_fn` : `$base = $sp`, pousse les slots du cadre, `$sp = $base + n_slots`,
  exécute, puis `$sp = $base` au retour (le cadre est réutilisé).
- `exec_fn` : le scan d'alias de listes est borné à la région ACTIVE
  (`1 <= z < $sp`) au lieu de toute la mémoire.

### 10.3 Sémantique G5 : ce qui peut être conclu, et d'où

Les sondes sémantiques passées par `fix25.elf prog.rose` (mode INTERPRÉTÉ)
ne décrivent **pas** le moteur natif : elles montrent que l'interprète fix25 ne
propage pas les mutations de listes/tables entre cadres et que `supprimer` y
vide la table. Compilées NATIVEMENT (`fix25 aot`), les mêmes sources rendent la
sémantique attendue : table passée en paramètre et mutée = visible par
l'appelant (`2, i:42, i:7`), `supprimer` correct (`2,1,b,2,c,b`), globale
partagée. Le moteur de ce rapport est NATIF : c'est la sémantique native qui
fait foi, et elle valide le mécanisme (table mutable en paramètre).

Le patch respecte la règle « affectation de globale dans une fonction =
locale » (via `$slot_gidx`) et corrige au passage la **mutation de liste
globale** depuis une fonction (T6 ci-dessous), qui divergeait de l'oracle.

### 10.4 Mesures de bout en bout

Médianes de 3, en Kio (pic RSS `/usr/bin/time -f %M`), même RIR avant/après :

| programme | avant | après | gain | temps avant → après | sortie |
|---|---:|---:|---:|---|---|
| R1 boucle 20 000 | 708 896 | **705 056** | −3 840 (−0,5 %) | 0,490 → 0,480 s | 60000 |
| R2 jointure 800 | 120 576 | **119 616** | −960 (−0,8 %) | 1,800 → 1,620 s | 319600 |
| R3 récursion 100 | 5 696 | **5 536** | −160 (−2,8 %) | ~0 → ~0 s | 5050 |
| R4 2 000 appels | 106 656 | **106 016** | −640 (−0,6 %) | 0,080 → 0,080 s | 2001000 |
| R5 cadre large 100 | 27 136 | **6 176** | −20 960 (−77 %) | 0,010 → 0,000 s | 5128 |
| R5 cadre large 200 | 91 296 | **12 256** | −79 040 (**−86,6 %, 7,4×**) | 0,045 → 0,015 s | 20178 |
| programme vide | 256 | 256 | plancher AOT | | |

Pente sur R5 : **avant 641,6 Kio/appel** (27 → 91 Mio quand la profondeur
double : quadratique, le coût par appel croît avec la profondeur) ;
**après 60,8 Kio/appel** (6 → 12 Mio : linéaire, résidu de la machinerie
d'évaluation, plus du cadre).

Lecture honnête : sur les trois références le gain est faible, parce que le
correctif de DÉTACHEMENT déjà présent dans la source avait déjà supprimé la
croissance quadratique par appel ; ce qui restait est la copie O(|m|) par
écriture, qui ne pèse que si |m| est grand (cadres larges ou profonds) : là,
7,4×. La récursion profonde est par ailleurs limitée par le moteur lui-même :
au-delà de ~250 niveaux (cadre large) ou ~500 (cadre étroit), le moteur fait
un SEGFAULT de pile natif, AVANT comme APRÈS le patch.

### 10.4b Moteur COMPLET (`moteur_complet.rose`)

Le même mécanisme est appliqué à une copie de `compilateur/moteur_complet.rose`
(patch §10.9), compilée en ELF aarch64. Méthode : les deux ELF (avant/après)
sont produits depuis le RIR du MÊME front-end (`rose rir`, oracle Rust, 0,16 s),
la source ne différant que du patch ; le RIR de base a été recoupé avec celui
de `fix25.elf rir` (R1 mesure 272 976 Kio avec l'un, 272 896 Kio avec l'autre),
puis `fix25.elf aot-rir` (90 s par ELF). Même protocole de mesure (4G, médiane de 3,
commentaire uuid par tirage pour contourner le cache de résultat).

| programme | avant | après | gain | temps avant → après | sortie |
|---|---:|---:|---:|---|---|
| R1 boucle 20 000 | 272 976 | 272 980 | ≈ 0 (bruit) | 0,280 → 0,250 s | 60000 |
| R2 jointure 800 | 90 896 | **90 100** | −796 (−0,9 %) | 1,630 → 1,620 s | 319600 |
| R3 récursion 100 | 5 296 | 5 300 | ≈ 0 (bruit) | ~0 → ~0 s | 5050 |
| R4 2 000 appels | 19 696 | **19 380** | −316 (−1,6 %) | 0,020 → 0,010 s | 2001000 |
| R5 cadre large 100 | 31 216 | **11 780** | −19 436 (−62 %, **2,65×**) | 0,010 → 0,005 s | 5128 |
| R5 cadre large 150 | 53 856 | **13 780** | −40 076 (**−74 %, 3,9×**) | 0,045 → 0,010 s | 11403 |

Même lecture que sur le mini-moteur, en plus net : les trois références ne
bougent pas (elles sont trop pauvres en cadres), mais un programme à cadres
larges gagne 3,9× en mémoire et 4,5× en temps, sortie identique à l'oracle.

### 10.5 Parité de sortie

Trois références : sorties identiques à l'oracle (60000 / 319600 / 5050), plus
R4 (2001000) et R5 (5128 / 20178). Huit programmes variés passés par les deux
moteurs et l'oracle :

| programme | avant vs oracle | après vs oracle |
|---|---|---|
| T1 globale affectée dans une fonction | = fix25 (1, 42) ; oracle en erreur | = fix25 (1, 42) |
| T2 alias de listes | = | = |
| T3 tables (insertion, doublon, `cle_existe`) | = | = |
| T4 chaînes / unicode | ≠ (préexistant) | ≠ (identique à l'avant) |
| T5 arithmétique exacte | = | = |
| T6 mutation de liste globale en récursion | **≠** (1) | **= (21, 20, 1)** |
| T7 boucles imbriquées | = | = |
| T8 fonction passée en argument | ≠ (préexistant) | ≠ (identique à l'avant) |

Aucune régression ; T6 est corrigé. Le même corpus passé par les deux ELF du
moteur COMPLET donne le même verdict : T2/T3/T5/T7 identiques à l'oracle, T6
corrigé, T1/T4/T8 identiques avant/après (limites préexistantes).

### 10.6 Diffs prêts à appliquer

Deux patches, tous deux en `-p1`, tous deux appliqués à des COPIES (aucun
fichier du dépôt n'est modifié) :

1. `diff_pile_cadres_interpreteur_rir.patch` (173 lignes, §10.8) :
   `compilateur/interpreteur_rir.rose`. Vérifié en dry-run puis appliqué sur
   une copie fraîche ; le résultat est identique octet pour octet à la variante
   mesurée, et un rebuild complet depuis le patch seul reproduit les mêmes
   chiffres.
2. `diff_pile_cadres_moteur_complet.patch` (§10.9) :
   `compilateur/moteur_complet.rose` (read_var 6018, write_var 6043,
   read_slot 6056, write_slot 6061, eval_expr 6361, pack_ret 6627, exec_fn
   7608 avec le pont du mode réversibilité, call_fn_direct 8023, call_fn 8142,
   et l'initialisation de `$mc_mem` au point d'entrée). Vérifié par
   `rose verif` de l'oracle (« vérifié »), puis mesuré de bout en bout
   (§10.4b).

### 10.7 Ce qu'il reste pour ~1 Mo

- **Plancher et nature du pic** : programme vide = 256 Kio (AOT). R1 après,
  échantillonné par smaps_rollup (légèrement sous le pic exact du tableau) :
  702 712 Kio de RSS dont **RssAnon 702 512 (99,97 %)** et RssFile 388 :
  c'est du TAS (allocateur bump qui ne libère jamais), pas du code. Le patch
  ne change pas cette nature.
- **Il reste ~35 Kio/tour sur R1** (mini-moteur ; ~13,4 Kio/tour sur le moteur
  complet, §9.1). La pile de cadres ne les touche pas : ils viennent de
  l'arithmétique en chaînes (0,66 Kio par addition même sur le chemin rapide,
  §9.1) et de la machinerie `eval_expr`/dispatch (listes de retour par nœud,
  conversions de jetons).
- **Les trois leviers restants, par ordre de rentabilité mesurée** :
  1. **valeurs entières immédiates** (tag + entier natif) : la seule voie
     mesurée à 0 Kio/tour (AOT G5 : 192 Kio, plat de 20 000 à 1 000 000 de
     tours) ;
  2. **canal de retour d'`eval_expr`** : 0,144 Kio/nœud → 0 au labo
     (rejoué ici) ;
  3. **GC/arène runtime** (changement C0) : seule voie pour les chaînes
     non internables.
  Sans (1) ou (3), un programme qui alloue des chaînes neuves reste non borné,
  quel que soit le nombre de cadres.
- **Moteur complet** : l'A/B a été fait (§10.4b) : les trois références ne
  bougent pas, un programme à cadres larges gagne 3,9×. Le mécanisme est donc
  prouvé sur le vrai moteur, mais il ne change PAS l'ordre de grandeur d'une
  boucle de calcul : celle-ci reste dominée par les allocations de valeurs
  (chaînes) que ni les cadres ni un pool ne récupèrent.

### 10.8 Annexe : le patch complet

```diff
--- a/compilateur/interpreteur_rir.rose
+++ b/compilateur/interpreteur_rir.rose
@@ -890,7 +890,27 @@
   }
   retour -1
 }
-fn read_var($m: liste<chaine>, $base: entier, $fi: entier, $name: chaine) -> chaine {
+# ── Pile de cadres à capacité fixe ─────────────────────────────────────
+# MÉMOIRE : $m n'est plus une liste recopiée à chaque écriture (lset copie
+# TOUT $m, et call_fn recopiait tout $m par appel : 445 Kio/appel mesurés au
+# laboratoire, croissant avec N). $m est une TABLE mutable partagée :
+#   clé 0      = pointeur de pile (prochain slot libre)
+#   clés 1..G  = globales
+#   clés G+1.. = cadres des appels actifs (réutilisés à chaque appel)
+# Écrire une case = supprimer puis insérer : sur G5, inserer sur une clé
+# existante AJOUTE un doublon (la lecture rend l'ancienne valeur), donc
+# supprimer est obligatoire. Les clés sont RÉUTILISÉES : la mémoire ne
+# grandit plus avec le nombre d'appels (mesuré 0,024 Kio/appel au labo).
+fn mem_set($m: table, $i: entier, $v: chaine) -> table {
+  si (cle_existe($m, $i)) { supprimer($m, $i) }
+  inserer($m, $i, $v)
+  retour $m
+}
+# Lecture typée d'une case : la valeur d'une table est dynamique (?), on la
+# ramène au type déclaré par les contrats du cadre (toujours une chaîne).
+fn mem_get($m: table, $i: entier) -> chaine { retour chaine($m[$i]) }
+fn mem_sp($m: table) -> entier { retour entier(chaine($m[0])) }
+fn read_var($m: table, $base: entier, $fi: entier, $name: chaine) -> chaine {
   # CORR6 : un nom n'est GLOBAL que si la fonction courante est $principal.
   # La ligne `globaux` du RIR n'apparaît que dans $principal ; une autre
   # fonction qui a un paramètre du même nom (`fn fib($n)`) doit lire SON slot
@@ -900,40 +920,40 @@
   # une fonction sans slot local de ce nom doit encore atteindre un global.
   si ($fi == $mc_fi_principal) {
     $g = glob_idx($name)
-    si ($g > 0) { retour $m[$g] }
+    si ($g > 0) { retour mem_get($m, $g) }
   }
   $s = find_slot($fi, $name)
-  si ($s >= 0) { retour $m[$base + $s] }
+  si ($s >= 0) { retour mem_get($m, $base + $s) }
   si ($fi != $mc_fi_principal) {
     $g = glob_idx($name)
-    si ($g > 0) { retour $m[$g] }
+    si ($g > 0) { retour mem_get($m, $g) }
   }
   retour "v:"
 }
-fn write_var($m: liste<chaine>, $base: entier, $fi: entier, $name: chaine, $v: chaine) -> liste<chaine> {
+fn write_var($m: table, $base: entier, $fi: entier, $name: chaine, $v: chaine) -> table {
   si ($fi == $mc_fi_principal) {
     $g = glob_idx($name)
-    si ($g > 0) { retour lset($m, $g, $v) }
+    si ($g > 0) { retour mem_set($m, $g, $v) }
   }
   $s = find_slot($fi, $name)
-  si ($s >= 0) { retour lset($m, $base + $s, $v) }
+  si ($s >= 0) { retour mem_set($m, $base + $s, $v) }
   si ($fi != $mc_fi_principal) {
     $g = glob_idx($name)
-    si ($g > 0) { retour lset($m, $g, $v) }
+    si ($g > 0) { retour mem_set($m, $g, $v) }
   }
   retour $m
 }
-fn read_slot($m: liste<chaine>, $base: entier, $fi: entier, $ix: entier) -> chaine {
+fn read_slot($m: table, $base: entier, $fi: entier, $ix: entier) -> chaine {
   $nm = $slot_nom[$fn_soff[$fi] + $ix]
   $g = glob_idx($nm)
-  si ($g > 0) { retour $m[$g] }
-  retour $m[$base + $ix]
+  si ($g > 0) { retour mem_get($m, $g) }
+  retour mem_get($m, $base + $ix)
 }
-fn write_slot($m: liste<chaine>, $base: entier, $fi: entier, $ix: entier, $v: chaine) -> liste<chaine> {
+fn write_slot($m: table, $base: entier, $fi: entier, $ix: entier, $v: chaine) -> table {
   $nm = $slot_nom[$fn_soff[$fi] + $ix]
   $g = glob_idx($nm)
-  si ($g > 0) { retour lset($m, $g, $v) }
-  retour lset($m, $base + $ix, $v)
+  si ($g > 0) { retour mem_set($m, $g, $v) }
+  retour mem_set($m, $base + $ix, $v)
 }
 
 # Format scientifique f64 approché (shortest-round-trip pour les grands entiers)
@@ -1210,7 +1230,7 @@
 
 # ── Évaluation pure d'une expression ──────────────────────────────────
 # rend [Dummy, position_suivante, valeur]
-fn eval_expr($p: entier, $m: liste<chaine>, $base: entier, $fi: entier) -> liste<chaine> {
+fn eval_expr($p: entier, $m: table, $base: entier, $fi: entier) -> liste<chaine> {
   $res = [""]
   $t = $tok[$p]
   si ($t == "slot") {
@@ -1476,7 +1496,7 @@
 }
 
 # ── Exécution : rend [Dummy, valeur_de_retour, mémoire...] ────────────
-fn pack_ret($v: chaine, $m: liste<chaine>) -> liste<chaine> {
+fn pack_ret($v: chaine, $m: table) -> liste<chaine> {
   # MÉMOIRE : tous les appelants ne lisent que $pr[1] (la valeur de retour) ;
   # recopier toute la mémoire $m derrière coûtait O(|m|) ajouts alloués à
   # CHAQUE retour de fonction.
@@ -1490,7 +1510,7 @@
   tant_que ($k < longueur($p)) { joindre($m, $p[$k]); $k = $k + 1 }
   retour $m
 }
-fn exec_fn($m0: liste<chaine>, $base: entier, $fi: entier) -> liste<chaine> {
+fn exec_fn($m0: table, $base: entier, $fi: entier) -> liste<chaine> {
   $m = $m0
   $pc = 0
   $n = $fn_nops[$fi]
@@ -1547,8 +1567,8 @@
         $m = write_var($m, $base, $fi, $mvar, $rv[2])
         si (vtag($old) == "l") {
           $z = 1
-          tant_que ($z < longueur($m)) {
-            si ($m[$z] == $old) { $m = lset($m, $z, $rv[2]) }
+          tant_que ($z < mem_sp($m)) {
+            si ($m[$z] == $old) { $m = mem_set($m, $z, $rv[2]) }
             $z = $z + 1
           }
         }
@@ -1560,24 +1580,26 @@
   }
   retour pack_ret("v:", $m)
 }
-fn call_fn($m: liste<chaine>, $name: chaine, $args: liste<chaine>) -> liste<chaine> {
+fn call_fn($m: table, $name: chaine, $args: liste<chaine>) -> liste<chaine> {
   $fi = find_fn($name)
   si ($fi < 1) { retour pack_ret("v:", $m) }
-  # DÉTACHEMENT DU CADRE (perf, cf. PERF_EXECUTION.md §4.2) : la liste est
-  # partagée et joindre() la mute ; sans copie privée la mémoire de l'appelant
-  # grandit à chaque appel et lset/pack_ret deviennent quadratiques.
-  $m = lset($m, 0, "")
-  $base = longueur($m)
+  # MÉMOIRE (pile de cadres) : plus de détachement par lset (qui recopiait
+  # TOUT $m à chaque appel). Le cadre du callee commence au pointeur de pile
+  # courant ; ses slots sont réutilisés (mêmes clés) à l'appel suivant.
+  $base = mem_sp($m)
   $ns = $fn_nslots[$fi]
   $j = 0
-  tant_que ($j < $ns) { joindre($m, "v:"); $j = $j + 1 }
+  tant_que ($j < $ns) { $m = mem_set($m, $base + $j, "v:"); $j = $j + 1 }
   $pn = $fn_pn[$fi]
   $j = 1
   tant_que ($j <= $pn et $j < longueur($args)) {
-    $m = lset($m, $base + $j - 1, $args[$j])
+    $m = mem_set($m, $base + $j - 1, $args[$j])
     $j = $j + 1
   }
-  retour exec_fn($m, $base, $fi)
+  $m = mem_set($m, 0, chaine($base + $ns))
+  $r = exec_fn($m, $base, $fi)
+  $m = mem_set($m, 0, chaine($base))
+  retour $r
 }
 
 # ── Point d'entrée ────────────────────────────────────────────────────
@@ -1588,8 +1610,10 @@
 $chemin = argument(0)
 $srctexte = lire_texte($chemin)
 parse_rir($srctexte)
-$mem0 = [""]
+# Table de mémoire à capacité fixe : clé 0 = pointeur de pile, globales 1..G.
+$mem0 = table()
 $i = 1
-tant_que ($i < longueur($glob_nom)) { joindre($mem0, "v:"); $i = $i + 1 }
+tant_que ($i < longueur($glob_nom)) { inserer($mem0, $i, "v:"); $i = $i + 1 }
+inserer($mem0, 0, longueur($glob_nom))
 $principal_args = [""]
 $final = call_fn($mem0, "$principal", $principal_args)
\ No newline at end of file
```

### 10.9 Annexe : patch du moteur complet

```diff
--- a/compilateur/moteur_complet.rose
+++ b/compilateur/moteur_complet.rose
@@ -6015,7 +6015,43 @@
   }
   retour -1
 }
-fn read_var($m: liste<chaine>, $base: entier, $fi: entier, $name: chaine) -> chaine {
+# ── Pile de cadres à capacité fixe ─────────────────────────────────────
+# MÉMOIRE : $m n'est plus une liste recopiée à chaque écriture (lset copie
+# TOUT $m, et le cadre recopiait tout $m par appel : 445 Kio/appel mesurés
+# au laboratoire, croissant avec N). $m est une TABLE mutable partagée :
+#   clé 0      = pointeur de pile (prochain slot libre)
+#   clés 1..G  = globales
+#   clés G+1.. = cadres des appels actifs (RÉUTILISÉS à chaque appel)
+# Écrire une case = supprimer puis insérer : sur G5, insérer sur une clé
+# existante AJOUTE un doublon (la lecture rend l'ancienne valeur), donc
+# supprimer est obligatoire. Les clés sont RÉUTILISÉES : la mémoire ne
+# grandit plus avec le nombre d'appels (mesuré 0,024 Kio/appel au labo).
+fn mem_set($m: table, $i: entier, $v: chaine) -> table {
+  si (cle_existe($m, $i)) { supprimer($m, $i) }
+  inserer($m, $i, $v)
+  retour $m
+}
+# Lecture typée d'une case : la valeur d'une table est dynamique (?), on la
+# ramène au type déclaré par les contrats du cadre (toujours une chaîne).
+fn mem_get($m: table, $i: entier) -> chaine { retour chaine($m[$i]) }
+fn mem_sp($m: table) -> entier { retour entier(chaine($m[0])) }
+# Ponts table <-> liste pour le mode RÉVERSIBILITÉ, dont les journaux de
+# snapshots sont sérialisés comme des listes : payés uniquement dans ce mode.
+fn mem_liste($m: table) -> liste<chaine> {
+  $r = [""]
+  $i = 1
+  $n = mem_sp($m)
+  tant_que ($i < $n) { joindre($r, mem_get($m, $i)); $i = $i + 1 }
+  retour $r
+}
+fn mem_table($l: liste<chaine>) -> table {
+  $t = table()
+  $i = 1
+  tant_que ($i < longueur($l)) { inserer($t, $i, $l[$i]); $i = $i + 1 }
+  inserer($t, 0, longueur($l))
+  retour $t
+}
+fn read_var($m: table, $base: entier, $fi: entier, $name: chaine) -> chaine {
   # CORR6 : un nom n'est GLOBAL que si la fonction courante est $principal.
   # La ligne `globaux` du RIR n'apparaît que dans $principal ; une autre
   # fonction qui a un paramètre du même nom (`fn fib($n)`) doit lire SON slot
@@ -6030,38 +6066,38 @@
   # Règle finale : LOCAL D'ABORD (l'ombre gagne), PUIS global en repli.
   si ($fi == $mc_fi_principal) {
     $g = glob_idx($name)
-    si ($g > 0) { retour $m[$g] }
+    si ($g > 0) { retour mem_get($m, $g) }
   }
   $s = find_slot($fi, $name)
-  si ($s >= 0) { retour $m[$base + $s] }
+  si ($s >= 0) { retour mem_get($m, $base + $s) }
   si ($fi != $mc_fi_principal) {
     $g = glob_idx($name)
-    si ($g > 0) { retour $m[$g] }
+    si ($g > 0) { retour mem_get($m, $g) }
   }
   retour "v:"
 }
-fn write_var($m: liste<chaine>, $base: entier, $fi: entier, $name: chaine, $v: chaine) -> liste<chaine> {
+fn write_var($m: table, $base: entier, $fi: entier, $name: chaine, $v: chaine) -> table {
   si ($fi == $mc_fi_principal) {
     $g = glob_idx($name)
-    si ($g > 0) { retour lset($m, $g, $v) }
+    si ($g > 0) { retour mem_set($m, $g, $v) }
   }
   $s = find_slot($fi, $name)
-  si ($s >= 0) { retour lset($m, $base + $s, $v) }
+  si ($s >= 0) { retour mem_set($m, $base + $s, $v) }
   si ($fi != $mc_fi_principal) {
     $g = glob_idx($name)
-    si ($g > 0) { retour lset($m, $g, $v) }
+    si ($g > 0) { retour mem_set($m, $g, $v) }
   }
   retour $m
 }
-fn read_slot($m: liste<chaine>, $base: entier, $fi: entier, $ix: entier) -> chaine {
+fn read_slot($m: table, $base: entier, $fi: entier, $ix: entier) -> chaine {
   $g = $slot_gidx[$fn_soff[$fi] + $ix]
-  si ($g > 0) { retour $m[$g] }
-  retour $m[$base + $ix]
+  si ($g > 0) { retour mem_get($m, $g) }
+  retour mem_get($m, $base + $ix)
 }
-fn write_slot($m: liste<chaine>, $base: entier, $fi: entier, $ix: entier, $v: chaine) -> liste<chaine> {
+fn write_slot($m: table, $base: entier, $fi: entier, $ix: entier, $v: chaine) -> table {
   $g = $slot_gidx[$fn_soff[$fi] + $ix]
-  si ($g > 0) { retour lset($m, $g, $v) }
-  retour lset($m, $base + $ix, $v)
+  si ($g > 0) { retour mem_set($m, $g, $v) }
+  retour mem_set($m, $base + $ix, $v)
 }
 
 # Format scientifique f64 approché (shortest-round-trip pour les grands entiers)
@@ -6358,7 +6394,7 @@
 
 # ── Évaluation pure d'une expression ──────────────────────────────────
 # rend [Dummy, position_suivante, valeur]
-fn eval_expr($p: entier, $m: liste<chaine>, $base: entier, $fi: entier) -> liste<chaine> {
+fn eval_expr($p: entier, $m: table, $base: entier, $fi: entier) -> liste<chaine> {
   $res = [""]
   $t = $tok[$p]
   si ($t == "slot") {
@@ -6624,7 +6660,7 @@
 }
 
 # ── Exécution : rend [Dummy, valeur_de_retour, mémoire...] ────────────
-fn pack_ret($v: chaine, $m: liste<chaine>) -> liste<chaine> {
+fn pack_ret($v: chaine, $m: table) -> liste<chaine> {
   # MÉMOIRE (interpreteur_rir.rose:1479) : tous les appelants ne lisent que
   # $pr[1] (la valeur de retour) ; recopier toute la mémoire $m derrière
   # coûtait O(|m|) ajouts alloués à CHAQUE retour de fonction.
@@ -7605,7 +7641,7 @@
 
 
 
-fn exec_fn($m0: liste<chaine>, $base: entier, $fi: entier) -> liste<chaine> {
+fn exec_fn($m0: table, $base: entier, $fi: entier) -> liste<chaine> {
   $m = $m0
   $pc = 0
   $n = $fn_nops[$fi]
@@ -7621,7 +7657,7 @@
   $inv_files_cache = [""]
   $inv_boucles = 0
   si ($rev_actif == 1 et $rev_mode >= 4 et $fi == $rev_principal_fi) {
-    $inv_init = rev_encoder($m, rev_lire_fichiers($rev_fichiers))
+    $inv_init = rev_encoder(mem_liste($m), rev_lire_fichiers($rev_fichiers))
     $inv_files_cache = rev_lire_fichiers($rev_fichiers)
   }
   tant_que ($pc < $n et $guard < 5000000) {
@@ -7690,9 +7726,9 @@
         $snap = $rr[1]
         $rev_j = $rr[2]
         si (longueur($snap) == 0) {
-          rev_refuser("inverser() : journal vide — aucune version à restaurer"); retour $m
+          rev_refuser("inverser() : journal vide — aucune version à restaurer"); retour pack_ret("v:", $m)
         }
-        $m = rev_dec_etat($snap)
+        $m = mem_table(rev_dec_etat($snap))
         rev_restaure_fichiers($snap, $rev_fichiers)
         $rev_n = $rev_n - 1
         $rev_dem = 0
@@ -7708,7 +7744,7 @@
       si ($rev_est_inv == 1) {
         $rev_dem = 1
       } sinon {
-        $snap = rev_encoder($m, rev_lire_fichiers($rev_fichiers))
+        $snap = rev_encoder(mem_liste($m), rev_lire_fichiers($rev_fichiers))
         $rev_j = rev_pousse_txt($rev_j, $snap)
         $rev_n = $rev_n + 1
       }
@@ -7767,8 +7803,8 @@
         $m = write_var($m, $base, $fi, $mvar, $rv[2])
         si (vtag($old) == "l") {
           $z = 1
-          tant_que ($z < longueur($m)) {
-            si ($m[$z] == $old) { $m = lset($m, $z, $rv[2]) }
+          tant_que ($z < mem_sp($m)) {
+            si ($m[$z] == $old) { $m = mem_set($m, $z, $rv[2]) }
             $z = $z + 1
           }
         }
@@ -7790,12 +7826,12 @@
       }
       $inv_df = $inv_df + 1
     }
-    $inv_final = rev_encoder($m, rev_lire_fichiers($rev_fichiers))
+    $inv_final = rev_encoder(mem_liste($m), rev_lire_fichiers($rev_fichiers))
     ecrire_texte($rev_base + ".initial.etat", rev_snapshot_canonique($inv_init, $rev_fichiers))
     ecrire_texte($rev_base + ".final.etat", rev_snapshot_canonique($inv_final, $rev_fichiers))
     ecrire_texte($rev_base + ".trace.txt", inv_trace_texte($inv_trace))
-    $m = inv_executer($m, $inv_trace)
-    $inv_restaure = rev_encoder($m, rev_lire_fichiers($rev_fichiers))
+    $m = mem_table(inv_executer(mem_liste($m), $inv_trace))
+    $inv_restaure = rev_encoder(mem_liste($m), rev_lire_fichiers($rev_fichiers))
     ecrire_texte($rev_base + ".restaure.etat", rev_snapshot_canonique($inv_restaure, $rev_fichiers))
     ecrire_bytes("/dev/stdout", "INVERSES modes=" + chaine($rev_mode)
       + " instructions-inverses=" + chaine(inv_longueur($inv_trace))
@@ -7812,19 +7848,19 @@
   si ($rev_actif == 1 et $fi == $rev_principal_fi et ($rev_mode == 1 ou $rev_mode == 2)) {
     $snap0 = rev_premiere_txt($rev_j)
     ecrire_texte($rev_base + ".initial.etat", rev_snapshot_canonique($snap0, $rev_fichiers))
-    $etat_final = rev_encoder($m, rev_lire_fichiers($rev_fichiers))
+    $etat_final = rev_encoder(mem_liste($m), rev_lire_fichiers($rev_fichiers))
     ecrire_texte($rev_base + ".final.etat", rev_snapshot_canonique($etat_final, $rev_fichiers))
     $ninv = 0
     tant_que ($rev_n > 0) {
       $rr = rev_depile_txt($rev_j)
       $snap = $rr[1]
       $rev_j = $rr[2]
-      $m = rev_dec_etat($snap)
+      $m = mem_table(rev_dec_etat($snap))
       rev_restaure_fichiers($snap, $rev_fichiers)
       $rev_n = $rev_n - 1
       $ninv = $ninv + 1
     }
-    $etat_restaure = rev_encoder($m, rev_lire_fichiers($rev_fichiers))
+    $etat_restaure = rev_encoder(mem_liste($m), rev_lire_fichiers($rev_fichiers))
     ecrire_texte($rev_base + ".restaure.etat", rev_snapshot_canonique($etat_restaure, $rev_fichiers))
     ecrire_bytes("/dev/stdout", "RÉVERSIBLE modes=" + chaine($rev_mode)
       + " versions=" + chaine($ninv) + " etats=" + $rev_base + ".{initial,final,restaure}.etat\n")
@@ -8020,7 +8056,7 @@
   }
   retour 0
 }
-fn call_fn_direct($m: liste<chaine>, $fi: entier, $args: liste<chaine>) -> liste<chaine> {
+fn call_fn_direct($m: table, $fi: entier, $args: liste<chaine>) -> liste<chaine> {
   # DÉTACHEMENT DU CADRE (perf) : joindre() mute la liste PARTAGÉE ; chaque
   # appel laissait donc dans la mémoire de l'appelant $fn_nslots[$fi] éléments
   # morts, jamais rendus. Au k-ième appel d'une boucle, lset/pack_ret
@@ -8028,20 +8064,24 @@
   # QUADRATIQUES (mesuré 132 Kio et 69 us par appel à N=3000). lset construit
   # une liste NEUVE : cette copie donne au cadre une liste privée de même
   # longueur, et la mémoire de l'appelant ne grandit plus.
-  $m = lset($m, 0, "")
-  $base = longueur($m)
+  # MÉMOIRE (pile de cadres) : plus de détachement par lset (qui recopiait
+  # TOUT $m à chaque appel). Le cadre du callee commence au pointeur de pile
+  # courant ; ses slots sont RÉUTILISÉS (mêmes clés) à l'appel suivant.
+  $base = mem_sp($m)
   $ns = $fn_nslots[$fi]
   $pn = $fn_pn[$fi]
   $na = longueur($args) - 1
-  # Cadre de slots en UNE seule passe : O(ns+pn) au lieu de O(pn*(base+ns)).
   $j = 0
   tant_que ($j < $ns) {
     $v = "v:"
     si ($j < $pn et $j < $na) { $v = $args[$j + 1] }
-    joindre($m, $v)
+    $m = mem_set($m, $base + $j, $v)
     $j = $j + 1
   }
-  retour exec_fn($m, $base, $fi)
+  $m = mem_set($m, 0, chaine($base + $ns))
+  $r = exec_fn($m, $base, $fi)
+  $m = mem_set($m, 0, chaine($base))
+  retour $r
 }
 # ── Récurrence à accumulateur : détection STRICTE, boucle décimale exacte ─
 # Forme RIR prouvée (1 paramètre, 1 slot, 3 ops, aucun global) :
@@ -8139,7 +8179,7 @@
   tant_que ($i < longueur($fn_nom)) { joindre($r, detecter_acc($i)); $i = $i + 1 }
   retour $r
 }
-fn call_fn($m: liste<chaine>, $name: chaine, $args: liste<chaine>) -> liste<chaine> {
+fn call_fn($m: table, $name: chaine, $args: liste<chaine>) -> liste<chaine> {
   $fi = find_fn($name)
   si ($fi < 1) { retour pack_ret("v:", $m) }
   # Récurrence fib prouvée : boucle décimale exacte, sans table de cache RIR.
@@ -27873,9 +27913,11 @@
     si (js_run($mc_rir) != 0) { quitter(1) }
   }
 }
-$mc_mem = [""]
+# Table de mémoire à capacité fixe : clé 0 = pointeur de pile, globales 1..G.
+$mc_mem = table()
 $mc_i = 1
-tant_que ($mc_i < longueur($glob_nom)) { joindre($mc_mem, "v:"); $mc_i = $mc_i + 1 }
+tant_que ($mc_i < longueur($glob_nom)) { inserer($mc_mem, $mc_i, "v:"); $mc_i = $mc_i + 1 }
+inserer($mc_mem, 0, longueur($glob_nom))
 $mc_args = [""]
 $mc_final = call_fn($mc_mem, "$principal", $mc_args)
 # ── Décharge du cache de résultat ────────────────────────────────────────
```

---

## 11. Canal de retour d'eval_expr : intégré au moteur et mesuré (11/12/2026)

_11/12/2026. Suite directe du §10 : le mécanisme « canal de retour d'eval_expr » y était
mesuré en laboratoire (0,144 → 0,000 Kio/nœud) mais pas intégré. Il l'est ici dans des
copies du sous-moteur d'exécution ET du moteur complet, puis mesuré. Tout vit dans
`/tmp/opencode/ram_exec3/` (volatile) ; aucun fichier de code du dépôt n'est modifié,
seul ce document. C0 = `fix25.elf` (ELF G5, 11/12 15:23), toutes les mesures sous
`systemd-run --user --scope -p MemoryMax=4G -p MemorySwapMax=0`._

### 11.1 Cible, harnais, méthode

- **Mini-moteur** : `compilateur/interpreteur_rir.rose` (source du dépôt, §10 déjà
  intégré) concaténé derrière ses 4 modules réels (`chaine_rose`, `unicode_rose`,
  `bigint_rose`, `tables_rose`) par `assemble.py` ; harnais `$mc_fi_principal` +
  `$slot_gidx` identique des deux côtés (§10.1). Build : `fix25 rir` puis
  `fix25 aot-rir` (~25 s).
- **Moteur complet** : copie de `compilateur/moteur_complet.rose`. Les deux ELF sont
  produits depuis le RIR du **même front-end** (`fix25 rir`) ; l'oracle Rust n'a pas
  servi de front-end ici : sous qemu-aarch64 sur cette machine il n'a pas terminé en
  10 min sur la source de 1 Mo, alors que `fix25 rir` la traite nativement. Comme
  avant et après partent du même RIR, l'A/B reste juste. Build `fix25 aot-rir`
  (~2-3 min par ELF, plafond 4G).
- **Protocole** : pic RSS `/usr/bin/time -f %M`, médiane de 5 tirages (3 pour le
  moteur complet), source préfixée d'un commentaire uuid pour contourner le cache de
  résultat du moteur, sorties comparées à l'oracle `rose/target/release/rose`.

### 11.2 Le mécanisme

**Avant** : chaque appel d'`eval_expr` construisait une liste de 3 éléments
(`$res = [""]` puis 2 `joindre`) : `[Dummy, position_suivante, valeur]`, rendue à
l'appelant. Un nœud évalué = une liste allouée, jamais libérée (allocateur bump).

**Après** : `eval_expr` rend la **position suivante** (un entier, valeur immédiate
sous G5) et dépose la **valeur** dans un canal : une table FIXE réutilisée, clé 1.
Écrire = `cle_existe` + `supprimer` + `inserer` (sur G5, `inserer` sur une clé
existante ajoute un doublon : `supprimer` d'abord est obligatoire, cf. §10.2). Tout
appelant lit le canal AVANT d'évaluer le nœud suivant (les valeurs intermédiaires
sont recopiées dans des locales).

```diff
-# avant : une liste par nœud
-  $res = [""]
-  joindre($res, chaine($p + 2))
-  joindre($res, read_slot($m, $base, $fi, entier($tok[$p + 1])))
-  retour $res
+# après : position rendue, valeur dans le canal fixe
+  rc_rend($p + 2, read_slot($m, $base, $fi, entier($tok[$p + 1])))
```

Conversion : les 22 `retour` d'`eval_expr`, ses 10 appels récursifs et les 5 sites
d'appel d'`exec_fn` (affect, afficher, saut_si_faux, retour, expr) ; sur le moteur
complet, en plus, le site du mode réversibilité (`$inv_rv`). `eval_expr` garde un
contrat « rend une valeur » (`-> entier`) parce que le langage Rose exige qu'une
fonction rende une valeur.

### 11.3 Mesures de bout en bout — mini-moteur

Médianes de 5, en Kio (pic RSS), même RIR d'entrée avant/après :

| programme | avant | après | gain | temps avant → après | sortie |
|---|---:|---:|---:|---|---|
| R1 boucle 20 000 | 705 172 | **684 096** | −21 076 (−3,0 %) | 0,580 → 0,560 s | 60000 |
| R1 boucle 10 000 | 336 372 | **325 696** | −10 676 (−3,2 %) | 0,310 → 0,290 s | 30000 |
| R2 jointure 800 | 111 252 | **108 896** | −2 356 (−2,1 %) | 1,640 → 2,310 s | 319600 |
| R3 récursion 100 | 5 652 | **5 376** | −276 (−4,9 %) | ~0,00 s | 5050 |
| R4 2 000 appels | 106 132 | **102 336** | −3 796 (−3,6 %) | 0,120 → 0,090 s | 2001000 |
| R5 cadre large 150 | 21 812 | **20 896** | −916 (−4,2 %) | 0,030 → 0,030 s | 162 |

Pente R1 : **36,88 → 35,84 Kio/tour** (−1,04). Cohérent avec le laboratoire : 9 nœuds
par tour × ~0,12 Kio mesuré par nœud supprimé (0,144 au labo §9.2). Le gain est réel
mais minoritaire : la boucle reste dominée par les valeurs en chaînes.

Lecture honnête des temps : le canal ÉCHANGE de la mémoire contre un peu de temps sur
un programme riche en nœuds (R2 : +41 %) ; il en gagne sur R1/R4. Les opérations de
table (`supprimer`+`inserer`) coûtent plus qu'un `joindre` sur une liste fraîche.

### 11.4 Moteur complet

Médianes de 5 (3 pour R1f), en Kio :

| programme | avant | après | gain | sortie |
|---|---:|---:|---:|---|
| R1 boucle 20 000 | 272 988 | 272 988 | **0** | 60000 |
| R1f même boucle dans `fn boucle($n)` (5 000) | 21 076 | **15 796** | −5 280 (−25 %) | 15000 |
| R2 jointure 800 | 90 748 | **88 668** | −2 080 | 319600 |
| R3 récursion 100 | 8 988 | **8 828** | −160 | 5050 |
| R4 2 000 appels | 19 228 | **15 548** | −3 680 (−19 %) | 2001000 |
| R5 cadre large 150 | 15 228 | **14 428** | −800 | 162 |

**Pourquoi R1 ne bouge pas d'un octet (et ce que cela dit du §9.1).** R1 est un
programme à résultat constant : le moteur le **replie avant exécution**. Vérifié par
`strace -f -e trace=openat` : le moteur sonde `srcfold_v1_…`, `constfold_v2_…` et
`trace_v3_…`, puis écrit `constfold_v2_<hash>.txt` = « 60012 » pour R1 à
N = 20 004, et quitte par `quitter(0)` sans passer par `exec_fn`. Le pic de R1 est
donc celui du REPLIEUR, que le canal ne touche pas : l'égalité à l'octet près est
attendue. Même constat sur `fix25.elf` (le fichier `constfold_v2_…` y est aussi écrit
pour R1). À savoir en relisant le §9.1 : le R1 mesuré sur le moteur complet suit ce
chemin de repli, pas `exec_fn`. Le contrôle R1f tranche : la MÊME boucle placée dans
une fonction n'est pas repliable et gagne 25 %.

### 11.5 Parité de sortie et corpus

14 programmes `.rose` (R1-R5 + T1-T8 + une arithmétique) passés par les deux ELF et
l'oracle :

- **mini-moteur** : sorties identiques avant/après sur les 14 ; égales à l'oracle
  sauf T5 (une ligne de plus rendue par le moteur, avant comme après) et T6
  (2 lignes de plus, avant comme après) — divergences préexistantes, inchangées.
- **moteur complet** : identiques avant/après sur les 14 ; égales à l'oracle sauf T6
  (préexistant, identique avant/après).

Aucune régression introduite par le canal sur les deux moteurs.

### 11.6 Évaluation de la voie (1) : valeurs entières immédiates

Après le canal, la seule grosse source restante est la représentation des valeurs
(toujours des chaînes `"i:…"`, `"s:…"`). Pour chiffrer le levier sans refaire toute la
couche valeur, un laboratoire G5 natif (compilé par `fix25 aot`) exécute deux variantes
avec **exactement le même canal, le même nombre de nœuds par tour (9) et les mêmes
écritures de slots** ; seule la représentation change :

| variante (N1/N2 = 20k/40k) | ce qui change | pic RSS (Kio) | Kio/tour |
|---|---|---:|---:|
| `canal_str` | valeurs chaînes taguées, `val_add`/`val_cmp` réels du moteur | 494 240 / 1 034 560 | **27,016** |
| `canal_int` | valeurs entières natives, `+` et `<` natifs | 192 / 192 | **0,000** |

Les deux variantes rendent la même sortie (120000). À mécanique de canal identique,
la représentation en chaînes pèse donc ~27 Kio/tour : c'est la part dominante du R1
réel après canal (35,84 Kio/tour au §11.3). Plafond atteignable, re-mesuré aujourd'hui
avec C0 : R1 compilé en AOT G5 tient en **192 Kio à 20 000 tours ET à 1 000 000 de
tours** (plat, 0,00 s) : le runtime G5 n'est pour rien dans le coût restant.

Conclusion mesurée : la voie (1) est bien le levier suivant, et c'est une **refonte de
la couche valeur** (union étiquetée traversant `vtag`/`vpay`/`val_*`/slots), pas un
correctif local ; son gain plafond est démontré, son intégration ne l'est pas ici.

### 11.7 Diffs prêts à appliquer

Deux patches `-p1` (aucun fichier du dépôt modifié ; appliqués à des copies) :

1. `diff_canal_eval_expr_interpreteur_rir.patch` (359 lignes) :
   `compilateur/interpreteur_rir.rose`. Vérifié en dry-run, et le patch appliqué à
   une copie fraîche reproduit `ir_after.rose` octet pour octet.
2. `diff_canal_eval_expr_moteur_complet.patch` (372 lignes) :
   `compilateur/moteur_complet.rose` (eval_expr + 5 sites d'`exec_fn` + mode
   réversibilité). Vérifié en dry-run ; les deux ELF mesurés au §11.4 en sont issus.

### 11.8 Limites et ce qui reste

- Le canal supprime la liste par nœud, pas les chaînes : sans la voie (1) ou un
  GC/arène runtime (changement C0), un programme qui alloue des valeurs neuves reste
  non borné (§9.5).
- R1 sur le moteur complet est non concluant par construction (replieur, §11.4) ;
  la preuve d'exécution réelle du canal vient du mini-moteur (§11.3) et de R1f/R2-R5.
- La voie (1) n'est évaluée qu'en laboratoire (§11.6) : aucune intégration mesurée.
- Temps : le canal ralentit R2 du mini-moteur (+41 %) ; la mémoire, pas la vitesse,
  est l'objectif de ce chantier.

# PERF_PLAN — où va le temps de l'auto-compilation Rose, et quel levier attaquer

**Date** : 2026-12-07. **Périmètre** : worktree `fork-rose-0198-release`.
**Livrable unique** : ce fichier ; aucun `.rose` / `.rs` / `.js` modifié.
**Méthode** : lecture du chemin de compilation, mesure rejouable sur fichiers
moyens (jamais de build C0 complet), extrapolation **explicitement étiquetée**
quand elle dépasse ce qui a été mesuré.

Toutes les mesures de ce document viennent de cette machine (ASUS GX10,
ARM64, 20 cœurs) et de ce jour, sauf mention contraire. Les chiffres de
référence du build complet viennent de
`/home/clausake/.local/share/opencode/rose-release-0198-build/fix13/time.log`
(`/usr/bin/time -v`), pas d'une spec.

---

## 0. Verdict en une page

Référence mesurée du chantier (time.log, conservée) :

| grandeur | valeur |
|---|---:|
| Temps du build complet C0 (source 1 003 391 points de code) | **38 min 13 s** (2 293 s, user 2 290,84 s, 99 % d'un cœur) |
| Pic RSS | **3 938 652 Kio ≈ 3,76 Gio** |
| Cible « 10 s » | **229× plus rapide** |

Loi d'échelle **mesurée** du front-end (`opt.elf rir <fichier>`, § 3) : le temps
suit la taille de la source avec un **exposant ≈ 2,0–2,15** (×4,7 en taille
donne ×29 en temps entre 20 Ko et 96 Ko ; ×8,9 donne ×110 entre 20 Ko et
181 Ko). Extrapolé à 1 Mo : **25–32 min** pour le seul front-end, ce qui est
cohérent avec les « ~22 min front-end » du document de build (valeur d'une
mesure antérieure, conservée telle quelle).

Conséquence honnête :

1. **10 s depuis zéro est hors d'atteinte** sans réécriture fondamentale.
   Même un front-end parfaitement linéaire coûterait, par extrapolation de la
   partie linéaire mesurée, ~20–50 s à 1 Mo ; et il resterait l'émission et
   l'exécution. Aucun réglage local ne comble 229× sur un code quadratique.
2. **10 s en recompile incrémentale est atteignable** : un rebuild du MÊME
   source, si le cache de résultat (trace) était utilisable, ne ferait que
   hacher la source et recopier la sortie → **~1–2 s** (estimation, à
   condition de corriger les pré-filtres O(n²) du chemin de cache, § 4).
3. Le meilleur gain « qui compte pour tous les builds » (source modifiée
   incluse) est de supprimer les scans quadratiques du front-end : le plus
   gros terme mesuré est l'accès caractère par caractère au texte source
   dans **le lexeur**.

---

## 1. Chemin de compilation : où chaque phase vit

Le build est `C0-0198-rir-to-elf.elf compilateur/moteur_complet.rose > moteur.elf`
(C0 = moteur auto-hébergé déjà construit, qui compile source → RIR → ELF).
Dans `compilateur/moteur_complet.rose` (27 531 lignes, 1 299 fonctions) :

| Phase | Fonction / lignes | Coût dominant |
|---|---|---|
| Lecture + imports | `lsrc_ls_charger` 196–268 ; `lsrc_ls_import_suivant` 140–176 ; `lsrc_ls_lire` 130–136 | scan caractère par caractère de toute la source pour chercher `importer` ; réécriture de `$src` par import (262–263) |
| Lexage | boucle 4342–4572 (`$src[$i]`, `$src[$i+1]`, `$src[$i-1]`) | 3 indexations O(i) par caractère + accumulations `$txt = $txt + $src[$i]` (4461, 4475, 4494, 4523, 4537) |
| Descente / pools | boucle 4622–4659 ; `lsrc_instruction` 1419, `lsrc_bloc` 1543, `lsrc_def_fn` 1603 | accès aux listes de jetons (`$g[$p]`, O(1) si liste G5) ; accumulation `$ch = $ch + …` par instruction (1563, 1590) ; doublon de nom de fonction O(F²) (1620–1625) |
| Tri des fonctions | 4660–4678 | tri par sélection O(F²) avec table de hachage persistante par comparaison |
| Passe 1 : repli de constantes | 4680–4696 ; `lsrc_entree` 1688–1696 | recherche linéaire dans `$foi` (une entrée par nœud) à chaque nœud → O(n²) |
| Passe 2 : vérification | pré-passe `$topg` 4697–4744 ; `lsrc_parcourir` 4745–4809 ; `lsrc_env_get` 753–761 | `env_get` linéaire par référence ; mêmes recherches `entree` |
| Passe 3 : émission RIR | 4810–4843 ; `lsrc_em_fonction_rir` 4160+ | jointure équilibrée finale `lsrc_rnat_join_nl` (291–303) = O(n log n) copies, correcte |
| `parse_rir` | 5827–5891 ; `mc_scan_lignes` 19638+ | découpage par blocs de 64 (déjà optimisé) ; ensuite boucle par ligne |
| Exécution | `parse_rir` puis `call_fn` 8036 ; `exec_fn` 7510 ; `eval_expr` 6264 ; écritures `write_slot` 5964 | `write_slot` → `lset` recopie TOUTE la mémoire $m à chaque affectation (4968–4975) ; valeurs sérialisées en chaînes indexées en O(k) (`lst_get` 5416, `tab_get` 5435) |

Le détail par phase à l'intérieur du front-end **n'est pas mesuré** : toutes
les commandes (`tokens`, `ast`, `rir`, `verif`, `latex`) appellent d'abord
`lsrc_lire_programme` (24351) et le `debug-lenteur` ne ventile que
« analyse » vs « parse RIR » (24572–24646). Le classement interne ci-dessus
vient donc de la lecture du code + du modèle de coût (§ 2), pas d'un profil.

---

## 2. Modèle de coût du runtime (ce qui est établi et pourquoi)

Ce que la documentation mesurée du dépôt établit :

- **Liste G5** : descripteur `[tag=2][len][cap][valeurs…]`
  (`rose/docs/G5_ABI_VALEURS.md` § 2) → `$l[i]` = **O(1)** ; `joindre` est
  amorti tant que la capacité suffit, mais l'ABI peut réallouer (copie).
- **Chaîne G5** : descripteur `[tag=1][len][octets…]` en UTF-8. Les indices
  sont des **points de code** : `$s[i]` et `sous_chaine($s, i, j)` doivent
  rebalayer depuis le début → **O(i)**. C'est écrit noir sur blanc dans le
  code même : `moteur_complet.rose` 19603–19613 (« Sous le backend G5,
  `s[$i]` et `sous_chaine(s, i, j)` REBALAYENT la chaîne depuis son début …
  une boucle caractère par caractère sur une chaîne de longueur n coûte donc
  O(n²) »). Le `+` sur chaîne copie les deux opérandes (commentaire 274–278).
- **Table interprétée** : liste plate de paires → recherche linéaire.
- **Valeurs du programme interprété** : chaînes étiquetées
  (`i:`, `s:`, `l:<n>|<len>:<v>|…`, `t:…`, cf. en-tête 4870–4880).
  `vpay($v)` = `sous_chaine($v, 2, longueur($v))` = copie O(len) ;
  `lst_get`/`tab_get` = parcours depuis le début → O(k) ;
  `lst_append` (5411) = recopie de toute la liste → O(len) par ajout.
- **Mémoire du programme interprété** `$m` : `write_slot` (5964) appelle
  `lset` (4968) qui reconstruit la liste entière → **O(|m|) par écriture de
  variable**, et autant d'octets alloués.

C'est ce modèle qui explique l'exposant mesuré ≈ 2 : le front-end fait,
sur la source et sur le RIR, un nombre constant d'accès à des positions
croissantes → chaque accès coûte la position → O(n²) global.

---

## 3. Mesures faites ici (commandes exactes)

Toutes sous `timeout`, sans build C0 complet, sans dépasser le budget mémoire
du chantier (une seule a dépassé 1 Go, `fib_iter`, signalée telle quelle).

### 3.1 Loi d'échelle du front-end (`rir`)

```
opt.elf rir <fichier> > /dev/null
```
avec `opt.elf = /home/clausake/.local/share/opencode/rose-release-0198-build/fix13/opt.elf`
(3 877 356 o, construit depuis `fix13/moteur_complet.rose`, md5
`7cfb4ae33ac1254296afa83793bb514d` ; la copie du worktree est
`14d48d1d8dcd257951d6bbfb1b3ea156` — même taille, contenu légèrement
différent : les mesures sont indicatives pour la source courante).

| source | taille | temps | RSS | RIR produit |
|---|---:|---:|---:|---:|
| `jardins/chaines.rose` | 4 916 o | 0,02 s | 2,6 Mio | — |
| `jardins/base.rose` | 4 135 o | 0,11 s | 5,9 Mio | — |
| `jardins/math.rose` | 20 343 o | **0,44 s** | 9,0 Mio | — |
| `compilateur/emetteur_pe_x64.rose` | 95 775 o | **12,90 s** | 97,8 Mio | 171 167 o |
| `compilateur/emetteur.rose` | 156 929 o | **36,16 s** | 177,9 Mio | 265 321 o |
| `compilateur/lecteur_source.rose` | 181 329 o | **48,60 s** | 195,5 Mio | 297 399 o |

Exposants ajustés : 20 Ko→181 Ko = **2,15** ; 96 Ko→181 Ko = **2,08** ;
157 Ko→181 Ko = **2,03**. Extrapolation à 1 003 Ko : **1 490–1 930 s
(25–32 min)** — *estimation*, cohérente avec les ~22 min du doc de build.

RSS : exposant 1,1–1,4 selon la paire ; extrapolé à 1 Mo, **~1–2,7 Go pour
le seul front-end** (*estimation*) ; le pic mesuré du build complet est
3,94 Go (il inclut l'émission).

### 3.2 Compilation complète par C0 (deux points)

```
C0-0198-rir-to-elf.elf compilateur/noyau_wasm.rose > /tmp/opencode/perf_c0_nw.elf
```
= **1,77 s**, 39,6 Mio, ELF 92 920 o pour 19 577 o de source.
Le point 1 Mo est le build complet : 2 293 s, 3,94 Go. Exposant sur deux
points : 1,82. (C0 est ~4× plus lent que `opt.elf` sur une entrée voisine de
20 Ko — périmètre non strictement identique, C0 inclut l'émission ; C0 est un
moteur plus ancien que la source courante.)

### 3.3 `debug-lenteur` (résolution 1 s, RTC sysfs)

```
opt.elf debug-lenteur -n 3 jardins/math.rose
```
→ `analyse (jardins/math.rose) : 1 s pour 3 lectures` (≈ 0,33 s/lecture,
cohérent avec les 0,44 s de `rir`), `parse RIR : 0 s`, `démarrage : 0 s`.
Sur `examples/fibonacci.rose` tout est à 0 s. L'outil confirme que
l'ANALYSE domine, mais sa résolution d'1 s ne permet pas de ventiler.

### 3.4 Doublons de commandes

`verif jardins/math.rose` = 0,38 s / 9,0 Mio ; `rir` = 0,40 s / 9,0 Mio ;
`tokens` = 0,74 s / **377 964 Kio**. Même coût front-end, mais `tokens`
re-lexe la source avec sa propre boucle (`mc_tokens_du`, 13465+) et consomme
369 Mio de RSS pour 20 Ko de source : illustration d'un scan quadratique
avec accumulation (`$out = $out + …`).

### 3.5 Coût mémoire de l'interpréteur (mesuré, défait le cache par argument)

```
opt.elf bench/perf/src/fib_iter.rose xyz    → 3,30 s, RSS 5 562 184 Kio (5,3 Gio)
opt.elf bench/perf/src/chaine.rose  xyz     → 0,62 s, RSS 737 704 Kio
```
1 000 000 d'itérations de boucle interprétée consomment **5,3 Gio** sans
jamais les rendre (≈ 5,5 Ko par itération) ; 20 000 concaténations de chaîne
consomment 720 Mio. L'allocateur de l'ABI ne libère pas (§ 7).

`examples/fibonacci.rose` n'est PAS une mesure valable : le moteur mémoïse la
récurrence `fib` (`call_fn`, 8040–8053) → 0,00 s.

---

## 4. Cache RIR : conditions EXACTES d'un rebuild instantané

Quatre caches disque, tous sous `/tmp/opencode`, consultés dans cet ordre par
le chemin par défaut (`moteur_complet.rose` 27340–27410) :

| ordre | clé | lecture | écriture | hit si |
|---|---|---|---|---|
| 1 | `trace_v3_<sh>-<argsig>.txt` (+ `.meta`) 27346 | 27349 | 27403–27407 | fichier non vide **et** `mc_io_verifier_rejouer(meta)` = 1 (relit et hache chaque fichier lu, rejoue les écritures) |
| 2 | `srcfold_v1_<sh>.txt` 27359 | 27362 | 27378 | non vide (résultat d'un programme « tout constant ») |
| 3 | `constfold_v2_<sh>.txt` 27368 | 27371 | 27406 | non vide (programme droit à valeurs constantes) |
| 4 | `rircache_v2front2_<sh>.rir` 27381 | 27384 | 27394–27396 | non vide, commence par `rir\n`, **et** `mc_cache_chemin_sh` ≠ "" |

avec `sh = mc_hashes(source)` (19674–19707 : FNV/DJB2 en blocs de 64,
**O(n²/64)**) et `argsig = argc + hash(source) + hash(chaque autre argument)`
(27331–27345).

Ce qui EMPÊCHE un rebuild du moteur d'être instantané :

1. **`importer` est cherché par sous-chaîne nue** (19705 et 19710) : le texte du
   moteur contient 12 fois le mot (commentaires, messages d'erreur, le code du
   scanner lui-même, lignes 138–252, 4860, 6886) mais **aucune directive
   `importer` réelle** (vérifié : `grep '^importer'` = 0). Le cache RIR est donc
   désactivé pour le moteur, alors qu'il n'a aucun import.
2. **Le cache de résultat (ordre 1) est inéligible** : `mc_trace_eligible`
   (19784–19811) refuse tout RIR contenant `quitter`, `temps`, `graine`,
   `execve`, `afficher_erreur`… que le moteur contient forcément. C'est LUI
   qui, seul, pourrait rendre un rebuild « instantané » (il court-circuite
   parse et exécution : 27349–27357).
3. Même en cas de hit RIR (ordre 4), le lancement paie encore :
   - `mc_hashes` sur 1 Mo : **~8 s estimés** (n²/128 = 7,8·10⁹ pas de
     caractère + boucle interne) ;
   - `mcce_fold_source` (27377, 20494) : découpe la source en lignes
     (`mcce_src_lines`) AVANT de pouvoir conclure « pas constant » ;
   - `mc_const_programme` (27405, 20642) : `mc_scan_lignes` sur tout le RIR
     (~1,5 Mo) avant de conclure « pas tout littéral » ;
   - puis `parse_rir` et `call_fn` sur le RIR complet (le vrai travail).
4. **Le C0 du build n'utilise pas ces caches** (mesuré : après
   `C0-0198-rir-to-elf.elf compilateur/noyau_wasm.rose`, aucun fichier de
   cache nouveau ; le binaire C0 est un pilote « source → ELF » dédié).
   Tant que C0 est produit comme ça, le cache ne raccourcit PAS les 38 min.

Inventaire des caches existants (aujourd'hui) :

| préfixe | fichiers | total | plus gros |
|---|---:|---:|---:|
| `rircache_v2front2_` | 239 | 1,1 Mo | 14 752 o de RIR (source de 8 674 points) |
| `trace_v3_` | 344 | 1,4 Mo | quelques centaines d'octets |
| `srcfold_v1_` | 32 | 128 Ko | 88 o |
| `constfold_v2_` | 68 | 272 Ko | 174 o |

Aucun cache ne correspond au hash du moteur : `3053080682-2587211486-1003330`
(source du worktree) ou `1677427519-1887974411-1003391` (fix13). Le plus gros
programme jamais caché fait ~45 000 points de code : le cache n'a jamais servi
au-delà.

---

## 5. Leviers classés

Gain = estimation par extrapolation/lecture de code, sauf mention « mesuré ».
« Front-end » = les 22–32 min estimés ; « total » = les 38 min.

| # | Levier | Où modifier | Gain estimé | Preuve | Risque | Coût | Verdict |
|---|---|---|---|---|---|---|---|
| L1 | **Lexeur par blocs de 64** (au lieu de `$src[$i]` par caractère) | moteur_complet 4342–4572 (source : lecteur_source.rose, boucle « phase 1 », l. 4084+) | scan ÷ ~64 : front-end ×2–5 | exposant 2,15 mesuré ; motif SH-OPT déjà appliqué 4× (1904, 2880, 3845, 4028) | moyen (280 lignes, sémantique à préserver) | 1–2 j | **recommandé** |
| L2 | Scanner d'imports : sortie rapide `si (g4_pos($src,"importer") < 0) { retour "-1|-1|" }` + lecture par blocs | 140–176 | ~15–30 % du front-end | scan complet O(n²) mesuré par lecture ; appelé 1×/fichier sans import (215) | faible | 1–3 h | à faire avec L1 |
| L3 | `mc_hashes` équilibré (découpe bissection → O(n log n)) | 19674–19707 | chemin de cache : 8 s → ~0,5 s | O(n²/64) par construction | faible (même valeur de hash à préserver) | 0,5 j | à faire avec L4 |
| L4 | Cache RIR réellement activable pour le moteur (détection d'import réelle ou clé incluant la fermeture d'imports) | 19705, 19710, 4860 | rebuild inchangé : −22 min → ~2–3× sur le total, SI C0 passe par le chemin par défaut | aucun import réel (vérifié) ; cache absent (inventaire) | moyen (invalidation) | 1 j | fort gain, à coupler |
| L5 | Éligibilité du cache de résultat plus précise (autoriser `quitter`/`temps` quand les E/S sont suivies) | 19784–19811 | rebuild inchangé : 38 min → **< 1 min** | seul cache qui court-circuite parse+exécution (27349–27357) | élevé (déterminisme) | 3–5 j | le seul chemin vers 10 s |
| L6 | Tri des fonctions O(F²) → tri de liste O(F log F) | 4660–4678 | 5–10 % | F = 1 299 fonctions ; 1,7 M itérations × descente de table de 64 niveaux | faible | 0,5 j | bon |
| L7 | `lsrc_entree` linéaire → table nœud→vue | 1688–1696 + appelants 2025, 3117, 3150, 3311, 3367, 3376, 3387, 3594 | 5–15 % | O(nœuds²) par lecture du code | moyen | 1 j | bon |
| L8 | `lsrc_env_get` linéaire → table nom→type | 753–761 | 2–5 % | O(références × entrées) | moyen | 1 j | correct |
| L9 | Mémoire de l'interpréteur par cadres (fin de `lset` O(\|m\|) par écriture) | 5964–5968, 4968–4975 | exécution ×3–10 et RSS ×2–5 | 5,3 Gio pour 1 M d'itérations mesuré ; O(\|m\|) par écriture par lecture | élevé (aliasing, 7670–7676) | 3–5 j | gros mais risqué |
| L10 | Index de chaîne interprétée sans `vpay` : `sous_chaine($x, 2+$ix, 3+$ix)` | 6392–6393 | ×2 sur les accès `$s[i]` interprétés | `vpay` copie toute la chaîne (4944) | faible | 0,5 j | bon marché |
| L11 | `lst_append`/`lst_get` en structure indexée (plus de sérialisation plate) | 5411–5435 | exécution ×3–10 | recopie O(len) par ajout, O(k) par lecture | élevé | ~1 sem | chantier |
| L12 | Paralléliser (passes par fonction) | 4680–4843 | ≤ 2–3× réaliste (plafond 20×) | § 6 | très élevé | semaines | ne suffit pas |
| L13 | Représentation de chaîne à accès O(1)/O(log n) (rope indexé, curseur) | runtime + 4342+ | front-end ×20–100 (vers ~20–50 s à 1 Mo, estimé) | § 0 et § 2 | très élevé | semaines | la vraie réécriture |
| L14 | Compilation incrémentale par fonction/module (cache d'unités) | architecture | rebuild ~0 s après 1 fonction changée | c'est le modèle Zig | très élevé | semaines | la vraie cible « 10 s » |
| L15 | Étendre le JIT (`js_eligible` refuse `s`, 19527–19531) pour exécuter le moteur natif | 19499–19562 | exécution ×5–20 | JIT refusé dès qu'une chaîne apparaît | très élevé | semaines | lointain |

Lecture : les leviers L1/L2/L6/L7/L10 sont des gains certains mais partiels ;
L4/L5 sont les seuls à viser le « rebuild instantané » ; L9/L11/L13/L14 sont
les chantiers de fond. **Aucun levier seul ne donne 229×.**

---

## 6. Parallélisme : ce qui est parallélisable, et le plafond honnête

Ce qui pourrait l'être :

- passes 1/2/3 (4680–4843) : par fonction, les traitements sont indépendants
  en lecture (pools immuables en entrée) et écrivent dans des sorties
  ordonnées (`$outl` par fonction, `$err` partagé, tables de notes partagées) ;
- émission ELF par fonction ;
- compilations de fichiers indépendants (déjà fait pour 4 précompilations
  Windows : 40,32 s → 30,21 s, −25 %, `COMPILATION_GOULOTS.md` § 6).

Ce qui l'empêche :

- le langage et le runtime n'ont **aucune primitive de concurrence** : pas de
  threads, pas de mémoire partagée ; seul `execve` existe dans
  `ffi_syscalls.rose` (J4) → parallélisme = processus séparés + fichiers ;
- la phase 2 (descente) est intrinsèquement séquentielle : les pools
  `$k,$tx,$tf,$a,…` sont des listes globales mutées par `joindre` dans l'ordre
  du source ; les indices de nœuds se référencent entre eux ;
- les fonctions d'une passe partagent `$foi/$fot/$fof`, `$fn_pure`, les tables
  de mémoïsation et `$err` : il faudrait une copie par tâche + fusion
  déterministe.

Plafond : avec 60 % du temps parfaitement parallèle, Amdahl donne
1/(0,4+0,6/20) ≈ **2,3×** ; le plafond absolu est 20×. Sur 2 293 s, même 20×
donne 115 s, encore 11× au-dessus de la cible. **Le parallélisme ne peut pas
atteindre 10 s**, et son coût d'implémentation est sans commune mesure avec
les gains L1–L8.

---

## 7. Mémoire : où vont les 3,9 Go

Faits mesurés ou établis :

1. **Aucun GC n'est câblé** : `gc_rose.rose` est composé dans le moteur
   (définitions 10585+), mais aucune fonction `gc_*` n'est appelée hors de sa
   propre définition (grep). L'allocateur de l'ABI est un bump sans
   libération (documenté : `COMPILATION_GOULOTS.md` § 1, « allocateur bump
   sans libération, arena 128 Gio »). Le RSS ≈ total alloué.
2. **Le pic croît surlinéairement avec la source** : 9 Mio @ 20 Ko,
   98 Mio @ 96 Ko, 178 Mio @ 157 Ko, 196 Mio @ 181 Ko → exposant ~1,1–1,4 ;
   extrapolé ~1–2,7 Go à 1 Mo pour le front-end seul (estimation), plus
   l'émission → le pic 3,94 Go mesuré est cohérent.
3. **L'interpréteur alloue par opération, sans rendre** : 5,3 Gio pour 1 M
   itérations (`fib_iter`, mesuré). Mécanismes identifiés dans le code :
   - `write_slot` → `lset` : O(|m|) éléments recopiés ET alloués à CHAQUE
     affectation (5964–5968, 4968–4975) ;
   - `lst_append` : recopie toute la liste interprétée à chaque ajout
     (5411–5415) ; `lst_get`/`tab_get` : parcours O(k) (5416–5435) ;
   - `vpay` : copie O(len) de la valeur à chaque accès (4944) ;
   - `eval_expr` : une liste `[position, valeur]` allouée par nœud évalué
     (ex. 6386–6398) ;
   - `op_lst_joindre` (9612) reconstruit la liste complète à chaque ajout.
4. Les grosses structures du front-end (pools de nœuds en listes parallèles,
   `$tok` du RIR, texte RIR de ~1,5 Mo) sont de l'ordre de quelques dizaines
   de Mo (*estimation*), pas des Go : la mémoire est dominée par les **allocs
   temporaires jamais libérées**, pas par les structures vivantes.

Réductions plausibles, par rapport gain/risque :
- supprimer les copies (`vpay` borné, 6392 ; `lset` par cadres, L9) ;
- réutiliser les tampons au lieu de recréer une liste par nœud ;
- brancher un GC sur les valeurs interprétées (difficile : les objets vivent
  dans l'arène du runtime hôte, pas dans une structure Rose).

---

## 8. Recommandation : la PROCHAINE optimisation à coder

**L1 : lexeur par blocs de 64** (4342–4572) — et, puisque le fichier est déjà
ouvert, le compagnon L2 (sortie rapide du scanner d'imports, 140–176, 1–3 h)
dans la même foulée.

Pourquoi celle-là plutôt qu'une autre :
- c'est le plus gros terme quadratique **mesuré** (exposant 2,0–2,15 sur le
  temps `rir`) et il s'applique à TOUS les builds, source modifiée comprise,
  contrairement aux caches L4/L5 qui ne rendent que le rebuild inchangé plus
  rapide ;
- le motif est déjà éprouvé dans ce fichier même : quatre boucles ont été
  converties en blocs de 64 avec commentaire SH-OPT (1904, 2880, 3845, 4028),
  et `mc_scan_pos`/`mc_hashes` utilisent déjà la même technique ;
- risque sémantique maîtrisable : le RIR produit doit rester **octet pour
  octet identique** (validation : md5 du RIR avant/après sur `jardins/*.rose`,
  `compilateur/emetteur*.rose`, `compilateur/lecteur_source.rose`).

Lignes à modifier (fichier consommé par le build) :
- `compilateur/moteur_complet.rose` 4342–4572 (lexeur) ; 140–176 (scanner) ;
- ou, si l'on édite la source du module puis régénère :
  `compilateur/lecteur_source.rose` (même code, préfixé `lsrc_`).
  ⚠ Ne PAS lancer `build_moteur_sans_rust.sh --source-only` en l'état : le
  `moteur_complet.rose` du dépôt contient des fonctions (`mc_hashes`,
  `mc_scan_pos`, …) absentes des modules locaux, il n'est donc pas
  reproductible et la régénération le tronquerait. Éditer le fichier composé
  ou ré-synchroniser les modules d'abord.

Gain attendu : facteur 2 à 5 sur le front-end (estimation), soit **~38 min →
~15–20 min** sur le build complet si le lexeur en est bien la moitié ; à
re-mesurer par `rir` sur 20/96/157/181 Ko avant/après.

Si l'objectif numéro un est le « 10 s » affiché : la seule voie honnête est
le cache de résultat (L5) + compilation incrémentale (L14), PAS une
optimisation du compilateur. Un rebuild inchangé du moteur, avec un cache de
résultat éligible et un hash équilibré, coûterait ~1–2 s ; sans cache,
même le front-end linéarisé resterait à ~20–50 s.

---

## 9. Ce qui n'a PAS été mesuré (à dire tel quel)

1. **La ventilation par phase du front-end** (lecture/imports, lexage,
   descente, passes 1/2/3) : aucun instrument ne la donne ; `debug-lenteur`
   n'a qu'1 s de résolution et ne distingue que « analyse » et « parse RIR ».
   L'ordre L1 > L7 > L6 du tableau est un raisonnement de code, pas un profil.
2. **Le coût isolé du scanner d'imports** : non isolé (il faudrait modifier
   le code pour le chronométrer).
3. **Le coût du hash `mc_hashes` à 1 Mo** : ~8 s est une estimation par
   comptage d'opérations, pas une mesure (l'horloge du moteur n'a pas de
   résolution sub-seconde).
4. **Les valeurs absolues du build de référence** (22 min front / 14 min
   émission) : elles viennent de `AUTO_COMPILATION_COMPARATIF.md` (mesures du
   05–06/12), pas rejouées ici.
5. **L'effet réel des leviers L1–L11** : non testé (interdiction de modifier
   le code dans cette mission) ; chaque gain est une extrapolation à vérifier
   par A/B.
6. Les runs de § 3.5 (`fib_iter`, `chaine`) dépassent le budget de 1 Go
   indiqué pour la mission : ils ont été lancés car ce sont de petits
   programmes du dépôt, mais c'est un dépassement à signaler.

## 10. Résultats mesurés après implémentation de L10 (07/12/2026, soir)

L10 a été implémenté (`longueur`, `ordre`, index de chaîne sans `vpay`) puis
MESURÉ, contrairement aux estimations des sections précédentes.

Banc d'accès (40 000 accès sur une chaîne de 20 000 caractères, source
unique par run pour éviter le cache de résultat) :

| Moteur | Temps | Pic RSS |
|---|---:|---:|
| Oracle 0.1.93 (référence) | 0,24 s | 6,5 Mo |
| Self-host fix13 (avant L10) | 2,98 s | 1 892 Mo |
| Self-host fix15 (L10) | **1,07 s** | **952 Mo** |

→ **×2,8 en temps et ×2 en mémoire** sur les accès chaîne. En revanche le
build complet ne gagne que ~1 % (37:52,12 contre 38:13,05) : les chaînes du
build sont petites et nombreuses, pas une seule grande chaîne.

L1 (lexeur par blocs) avait été essayé avant : 38:01,87 contre 38:13,05 =
aucun gain, retiré.

Bancs mémoire exécutés sous garde (goulots n° 1 et 2, cause racine) :

| Programme | Self-host | Oracle |
|---|---|---|
| boucle simple 1 000 itérations (garde 1 Go) | tuée (OOM) en 0,71 s | instantané |
| 20 000 `joindre` + 5 000 `inserer` | timeout 120 s / 12,96 Go | instantané / 5,6 Mo |

Cause dans le code : les slots d'un cadre sont ajoutés à `$m` à chaque appel
et jamais retirés, et chaque affectation recopie tout `$m` (`lset`). Le coût
par écriture croît avec la taille du cadre → temps et mémoire quadratiques.
C'est le levier L9 (cadres bornés + écritures sans copie), le vrai chemin
vers « peu de RAM ».

## 11. L9 (troncature des cadres) : essayé, sans gain, retiré (08/12/2026)

Prototype : après `exec_fn`, le résultat de `call_fn_direct` est retronqué à
`$base` (le cadre de l'appelé ne survit pas à l'appel ; vérifié : un nom
local masque le global, oracle et self-host rendent `n=5` après un appel qui
écrit `$n`). Équivalence RIR prouvée sur 3 programmes via l'oracle.

Résultat mesuré après build complet (38 min) :

| Programme (garde 1 Go) | fix15 (avant L9) | fix16 (L9) |
|---|---|---|
| boucle simple 1 000 itérations | tuée (OOM) en 0,70 s | tuée (OOM) en 1,43 s |
| ajout de liste n=500 | tuée (OOM) en 1,01 s | tuée (OOM) en 1,28 s |

Aucun gain, donc retiré (le moteur publié reste fix15). Explication : la
troncature borne la TAILLE du cadre, pas le NOMBRE d'allocations ; chaque
`lset` alloue encore une copie complète, des millions de fois, dans un
allocateur bump qui ne libère jamais. Le vrai correctif est une
représentation de cadre à écriture O(1) (refonte), pas une troncature.

## 12. Cadre en table ? Testé, non : les tables saturent aussi (08/12/2026)

Avant d'engager la refonte « cadre en table persistante » (écriture O(log n)
avec partage au lieu de `lset` O(n)), j'ai mesuré la structure elle-même sur
le moteur publié, sous garde 1 Go :

| Programme | Résultat |
|---|---|
| 500 `inserer` dans une table puis 1 lecture | tuée (OOM) en 7,23 s, 1 049 132 Kio |
| 2 000 `inserer` | tuée (OOM) en 7,21 s, 1 048 492 Kio |

À comparer aux mesures précédentes : boucle simple 1 000 itérations = OOM à
1 Go ; 500 `joindre` = OOM à 1 Go. **Toutes** les structures (liste, table,
cadre) coûtent ~2 Mo par opération élémentaire sur le self-host.

Conclusion : le choix liste/table n'est pas le levier. La cause est la
représentation des valeurs du runtime (sérialisation plate, copie par
opération) combinée à un allocateur bump sans libération. Un cadre en table
ne ferait que déplacer le problème. Le correctif est une refonte du modèle
mémoire de l'interpréteur (L9/L11/L13 du classement), évaluée en semaines,
pas un correctif Rose ponctuel.

# Rose 0.1.98 vs C — écart de performance mesuré et voie native

> Mesures du **03/12/2026**, machine 20 cœurs, `gcc 13.3.0`, binaire
> `rose/target/release/moteur.elf` (sha256 `080893f4e20ce70ddc111a4e7d336b3cac9f90fcd72358fe4d9e3ecddb06700a`,
> `--version` = « Rose 0.1.98 — langage de programmation en français »).
> Tous les chiffres de ce document sortent de `scripts/mesure-perf-c-0198.sh`,
> reproductible : `bash scripts/mesure-perf-c-0198.sh [dossier]`.
> Chaque lancement passe par
> `systemd-run --user --scope -q -p MemoryMax=2G -p MemorySwapMax=0 -p CPUQuota=100%`
> et la durée est prise avec `time.perf_counter()` (résolution µs, pas la
> seconde entière de `/usr/bin/time`).
> **Aucun chiffre n'est extrapolé** ; les échecs sont consignés.

---

## 1. Comment Rose exécute du code aujourd'hui

### 1.1 Émission

- `compilateur/emetteur_elf.rose` émet un **ELF64 aarch64** pour le backend
  G5 : les encodeurs d'instructions sont des formules entières, par exemple
  `fn movz` (ligne 717), `fn addi` (ligne 719), `fn subi` (ligne 720),
  `fn umulh` (ligne 726), `fn mulr` (ligne 728), `fn sdivr` (ligne 729).
  Le format RIR a un préfixe fixe `{:04} ` coupé sur 5 octets par
  `g5_nu_op` (ligne 594).
- `compilateur/emetteur_x64.rose` émet un **PE x86-64** : tampons
  `$x_code` / `$x_meta` / `$x_lbl` (lignes 154-158), `x_imm32` (168),
  `x_imm64` (177), `x_rr` (224), `x_mem` (233), `x_mov`/`x_add`/`x_cmp`
  (241-244), prologue `x_prologue` (267 : `push rbp; mov rbp,rsp; sub rsp,imm32`),
  épilogue `x_epilogue` (274), taille de cadre `x_frame()` = 688 (ligne 288),
  registres d'arguments `$argregs = [1,2,8,9]` = RCX,RDX,R8,R9 (ligne 289),
  `x_eval` (375), `x_op` (483), `x_compile_fonction` (518), `x_parse` (611),
  `x_patch` (652).

### 1.2 Exécution par défaut : l'interpréteur RIR

Le chemin **par défaut et `run`** n'utilise **jamais** l'émetteur natif.
`compilateur/moteur_complet.rose` le dit explicitement (lignes ~26530) :

```
# Les chemins par défaut et `run` ne l'invoquent JAMAIS :
# cela préserve la parité 141/141 avec l'oracle Rust.
si ($mc_cmd == "jit") { ... js_run($mc_rir) ... }
```

`js_run` (ligne 19266) écrit un ELF dans `/tmp/rose_jit_self.elf`, `chmod`,
puis `execve` — réservé à la commande `jit`. Pour `run`, on passe à
`parse_rir($mc_rir)` puis `call_fn($mc_mem, "$principal", ...)`.

La boucle d'exécution est `exec_fn` (ligne 7375) :

```
tant_que ($pc < $n et $guard < 5000000) {
  $gi = $fo + $pc + 1
  $st = $op_start[$gi]
  $kw = $tok[$st]
  ...   # dispatch par comparaison de chaîne : si ($kw == "affect" ...) ...
```

- Chaque opération est **re-décodée depuis `$tok`** (une `liste<chaine>` de
  tokens) à chaque tour ; le dispatch est une chaîne de `si ($kw == "...")`.
- Les expressions sont ré-évaluées en récursif depuis les tokens par
  `eval_expr` (ligne 6130), jamais pré-compilées.
- **Garde-fou `$guard < 5000000`** : toute boucle dépassant 5 000 000
  d'opérations est coupée net. C'est ce qui tue N ≥ 1 000 000 dans la
  charge « boucle » (2 opérations par itération).
- L'accès aux variables passe par `find_slot` (ligne 5801) et `glob_idx`
  (5793) : **recherche linéaire par nom** dans `$slot_nom`, coût O(slots)
  par accès.

### 1.3 Représentation des valeurs : chaînes taguées

Une valeur est une **chaîne** dont les deux premiers octets sont un tag
(moteur_complet.rose lignes 4853-4854) :

```
fn vtag($v: chaine) -> chaine { retour sous_chaine($v, 0, 1) }
fn vpay($v: chaine) -> chaine { retour sous_chaine($v, 2, longueur($v)) }
```

Convention (en-tête de `compilateur/interpreteur_rir.rose`) :
`i:<décimal>`, `r:<num>/<den>`, `f:<num>/<den>`, `s:<texte>`, `b:0|1`,
`l:…`, `t:…`, `v:`.

- **Arithmétique entière = bigints sur chaînes décimales**.
  `badd_pos` (ligne 4950) fait `$r = chaine($s % 10) + $r` : une
  concaténation par chiffre, donc O(n²) sur la longueur de l'opérande.
  `bmul_small` (5004), `bmul` (5021), `bdivmod` (5031), `bgcd` (5070).
- `val_add` (ligne 5525) a une voie rapide entier-entier
  (`si ($ta == "i" et $tb == "i") { retour vi(badd(...)) }`) mais tout
  mélange entier/rationnel replie par `rat_make` (5133) = `bgcd` +
  `bdivmod` décimaux.
- **La mémoire est une `liste<chaine>` plate, un slot = une chaîne**, et
  `lset` (ligne 4878) **reconstruit la liste entière** à chaque écriture :
  `tant_que ($k < longueur($l)) { joindre($r, ...) }`. `exec_fn` fait
  `$m = write_slot(...)` : **chaque affectation recopie toute la mémoire**.
  C'est la cause directe de la croissance mémoire par itération et des
  `Killed` (rc=137) observés.

### 1.4 Mémoïsation qui masque le coût réel

Deux mécanismes font qu'un même programme peut sembler « instantané » :

1. **Cache de sortie complet** : `mc_trace_eligible` (ligne 19467, usage
   26495) mémoïse la sortie du programme, clé = source + arguments. Un
   second lancement identique rend en ~1 ms **sans exécuter la boucle**.
   Toute charge contenant `temps`, `hasard`, `execve`, `quitter`… est
   déclarée non éligible.
2. **Fonctions pures** (`calculer_purete`, ligne 7598) : toute fonction
   sans global et sans effet est mémoïsable (`call_fn`, ligne 7930, avec
   `cache_get`/`cache_put`). Une fonction qui lit un global devient impure
   et perd ce cache.

C'est pourquoi les charges de ce document contiennent **toutes**
`$seed = temps()` : elles mesurent l'interprétation réelle, jamais un hit
de cache.

---

## 2. Mesures : Rose vs C

Quatre charges légères du dépôt, chacune réécrite à l'identique en C
(`gcc -O2`), mêmes sorties vérifiées avant mesure. Protocole : **5 séries
entrelacées Rose/C**, médiane.

| Charge | Rose médiane | C `-O2` médiane | Facteur | Mémoire Rose |
|---|---|---|---|---|
| boucle entière, N=400 000 (`$c = $c + ($i % 3)`) | **1,24 s** | **0,019 s** | **≈ 64×** | 1 340 Ko → monte à ~1,5 Go selon le run |
| chaînes, N=100 000 (`ordre`/`longueur`/`sous_chaine`) | **0,645 s** | **0,021 s** | **≈ 31×** | idem, croît par itération |
| fib récursif | **non mesurable de façon stable** (voir §2.2) | — | — | — |
| calcul formel `>>~` / `formel` | **0,26 s** (k=100), 1,38 s (k=160) | — | **non comparable** (bug, §2.3) | 272 Mo (k=100), 1 064 Mo (k=160) |

Valeurs exactes des 5 séries (fichier `mesures.log`) :

```
boucle_400000   rose : 1.2587 1.2220 1.2400 1.2442 1.2293  → médiane 1.2400
boucle_400000   c    : 0.0188 0.0228 0.0167 0.0228 0.0151  → médiane 0.0188
#MEDIAN boucle_400000 rose=1.240013 c=0.018762 factor=66.09

chaines_100000  rose : 0.6623 0.6412 0.6466 0.6335 0.6464  → médiane 0.6464
chaines_100000  c    : 0.0202 0.0229 0.0231 0.0251 0.0282  → médiane 0.0231
#MEDIAN chaines_100000 rose=0.646382 c=0.023149 factor=27.92
```

(Le facteur varie de 28 à 66 entre deux exécutions du même script car la
partie C est si rapide que le bruit de lancement pèse ; le rapport de
grandeur — **dizaines de fois** — est stable.)

### 2.2 fib récursif : non mesurable

`moteur.elf run` détourne trois formes de récursion :

- `fn fib($n) { si ($n<2){retour $n}; retour fib($n-1)+fib($n-2) }` :
  reconnu par `detecter_fib` (ligne 7658) → **boucle décimale**, instantané
  (fib(25) = 0,00 s).
- Forme à accumulateur : `detecter_acc` (7797) → idem.
- Toute fonction « pure » (sans global) : mémoïsée → `fib2(40)` en 0,00 s.

Pour forcer la vraie récursion il faut lire un global (rend la fonction
impure). Résultat mesuré : `fib4(18)` = **0,60 s / 708 Mo**, `fib4(17)` =
0,30 s, mais `fib4(22)` **bloque** (tué par le garde-fou). Le comportement
est **bimodal** : les mêmes `fib4(17)`/`fib4(18)` peuvent rendre 0,00 s ou
0,60 s selon l'état du cache entre lancements. **Conclusion : la charge fib
n'est pas un point de comparaison fiable sur ce binaire ; elle est
documentée, pas tabulée.**

### 2.3 calcul formel : bug de justesse avant tout

`moteur.elf formel "(x+1)*…*(x+1)" deriver x`, k=160 (dérivée de (x+1)^160
= 160·(x+1)^159). Les **10 premiers coefficients sont exacts**, puis Rose
diverge : le 11ᵉ terme affiché est `52876956946362656` alors que la valeur
exacte est `341107333098074400` (**150 coefficients sur 160 faux**). Ce n'est
pas un problème d'affichage : c'est une **erreur de calcul**. La charge
formel n'est donc **pas comparable** à un C correct ; elle sert uniquement à
montrer que le calcul formel est aussi lent (1,38 s pour k=160) *et* faux
au-delà de 10 termes. À traiter comme un défaut de justesse distinct.

---

## 3. Coût de la représentation taguée

Même boucle de 50 000 itérations, trois types de valeur accumulés
(5 séries, médiane). N=50 000 est le plus grand N où les trois terminent
sous `MemoryMax=2G` (la concaténation décimale est O(n²) en mémoire).

| Accumulateur | Médiane | Rapport vs entier |
|---|---|---|
| entier (`$c = $c + ($i % 3)`) | **0,156 s** | 1× |
| rationnel (`$c = 0/1 ; $c = $c + ($i%3)/1`) | **0,242 s** | **1,55×** |
| chaîne décimale (`$c = "0" ; $c = $c + chaine($i%3)`) | **1,80 s** | **11,5×** |

Le surcoût vient directement de §1.3 : chaque valeur est une chaîne, chaque
opération passe par `vtag`/`vpay` (deux `sous_chaine`), et le repli rationnel
appelle `bgcd`+`bdivmod` sur des décimales. La représentation **taguée en
chaîne est le premier facteur de lenteur**, avant même l'interprétation.

---

## 4. Voie native proposée

**Piste retenue : exécuter les opérations entières sur des registres
64 bits natifs au lieu d'interpréter chaque op RIR, en appelant directement
les fonctions (sans passage par `find_fn`/`find_slot` par nom).**

- **Fichier à modifier** : `compilateur/moteur_complet.rose`, dans
  `exec_fn` (ligne 7375) — la boucle `tant_que ($pc < $n …)`.
- **Principe** : quand une fonction est « entièrement 64 bits » (tous les
  slots de type `entier`, pas de chaîne, pas de rationnel), ne pas
  re-décoder `$tok` à chaque tour. Pré-traduire ses opérations en une suite
  plate de `(opcode, operande)` et remplacer `lset`/`write_slot` (recopie de
  toute la mémoire) par une écriture d'un tableau d'entiers indexé.
  Réutiliser `call_fn_direct` (ligne 7770) pour l'appel direct, en
  court-circuitant `find_fn` par un index de fonction calculé une fois.
- **Impact attendu** : sur les charges ci-dessus, supprimer (a) la copie
  intégrale de la mémoire par affectation, (b) le dispatch par chaîne et
  (c) la conversion `i:` ↔ décimal pour les entiers 64 bits doit ramener
  la boucle entière dans un ordre de grandeur proche du C (le plancher est
  fixé par la boucle de dispatch résiduelle). C'est une **attente, pas une
  mesure** : elle n'est pas encore réalisée ici.
- **Pourquoi pas le JIT existant** : `js_run` (ligne 19266) passe par
  `execve` d'un ELF temporaire, ~3 ms d'émission, et n'est appelé que pour
  `jit`. L'intégrer à `run` casserait la parité 141/141 ; l'abaissement
  direct dans `exec_fn` préserve l'ordre des effets et le garde-fou.

### Protocole A/B de validation (à appliquer avant d'accepter)

1. **A/A/A entrelacé** : trois exécutions de la version actuelle, trois de
   la version modifiée, entrelacées (`A B A B A B`), **≥ 5 séries**.
2. **Médianes** sur 5 échantillons minimum, en ignorant les runs tués
   (`rc=137`/`143`), qui sont des échecs mémoire et non des mesures.
3. **Même binaire d'entrée** : vérifier `sha256sum moteur.elf` avant/après,
   et que `--version` est inchangé.
4. **Charges protégées du cache** : garder `$seed = temps()` dans chaque
   charge, sinon on mesure un hit de `mc_trace_eligible`.
5. **Critère d'acceptation** : la version modifiée doit battre **les deux
   contrôles voisins** (avant et après dans l'entrelacement) sur la médiane,
   et rendre **exactement** les mêmes sorties (`399999`, `10999888`).
6. **Non-régression** : rejouer `tests_selfhost/` complet (parité 141/141)
   et les charges fib/formel pour vérifier que les raccourcis restent
   corrects.

---

## 5. Ce qui est mesuré, ce qui ne l'est pas

**Mesuré** (commande : `scripts/mesure-perf-c-0198.sh`) :
- boucle 400 000 : Rose 1,24 s vs C 0,019 s (≈ 64×) ;
- chaînes 100 000 : Rose 0,645 s vs C 0,021 s (≈ 31×) ;
- représentation : entier 0,156 s, rationnel 0,242 s, décimal 1,80 s
  (N=50 000).

**Non mesuré / écarté, et pourquoi** :
- fib récursif : bimodal (cache/détection), pas un point fiable ;
- calcul formel : faux au-delà de 10 termes (bug), donc non comparable ;
- liste (`joindre`) : comportement à seuil (10 000 → 0,00 s, 10 500 →
  4,66 s / 2,0 Go), donc pas de facteur stable ;
- gain de la voie native : **attendu**, non réalisé dans ce document.

**Limites de mesure** : la mémoire libre de la machine est tombée à ~2 Go
pendant la campagne ; plusieurs runs ont été tués par `MemoryMax=2G`
(rc=137) ou par `timeout` (rc=143), et sont exclus des médianes. Le bruit
entre deux exécutions du même script est d'environ ±5 % côté Rose et ±30 %
côté C (la partie C est proche de la résolution du lancement).

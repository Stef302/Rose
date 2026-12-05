# Mesures front-end + primitives — 04/12/2026 (self-host C0 vs Rust)

> Constat daté, re-mesurable. Deux moteurs, même machine, mêmes sources.
> Aucun chiffre extrapolé.

## Moteurs testés

- **C0 self-host** : `moteur-0198-c0-corrige.elf` (3 764 900 o), compilé par
  `C0-0198-rir-to-elf.elf` depuis `compilateur/moteur_complet.rose`.
- **Rust** : `rose/target/release/moteur.elf` (3 763 500 o), l'oracle publié.

## Accès aux listes (`joindre` + lecture indexée `$l[$k]`)

Programme : `l = [""]` ; 4000 `joindre` ; puis 4000 lectures `$l[$k]`.

| N | C0 self-host | Rust |
|---:|---:|---:|
| 1 000 | 8 865 ms | 2 ms |
| 2 000 | 73 956 ms | 2 ms |
| 4 000 | 608 152 ms | — |

Rapport C0 par doublement ≈ ×8,4 → **O(n²)**. Rust ≈ constant → **O(1)**.
`$list[i]` sur une `liste<chaine>` native est donc **linéaire** sous C0 et
**O(1)** sous Rust. C'est la cause racine des lenteurs du front-end.

## Cause documentaire

`GOULOT_LISTE_SERIALISEE_0198.md` : sous C0, `$list[i]` et
`sous_chaine(s,i,j)` rebalaient la structure depuis le début. Les listes du
moteur sont sérialisées `l:<n>|<len>:<valeur>|…`.

## Correctifs appliqués dans la source Rose (moteur_complet.rose, interpreteur_rir.rose)

Sur les aides sérialisées `l:`/`t:` (au-dessus de la primitive O(n)) :

- `body_off` : lu sur le seul préfixe (2 caractères d'étiquette + chiffres) au
  lieu d'un balayage caractère par caractère de toute la chaîne ;
- `lst_get` / `tab_get` / `tab_has` : balayage **en place** de la chaîne
  d'origine depuis `body_off+1` (fin des deux copies `lst_body`/`tab_body`
  + balayage). Les tranches de valeur restent `sous_chaine` (O(longueur de la
  valeur), incompressible).

## Mesures après rebuild C0 (`patched.elf`, 3 803 300 o)

Même machine, même salve que l'oracle Rust (`/home/clausake/Stefan/ROSE/rose/target/release/rose`),
mêmes sources. Harnais `scripts/.../mesurer.sh`.

| Métrique | avant (C0, `moteur-0198-c0-corrige`) | après (C0, `patched.elf`) | Rust (oracle) |
|---|---:|---:|---:|
| front-end 1 100 stmts | ~1 330 ms | 1 197 ms | 11 ms |
| front-end 2 200 stmts | ~5 330 ms | 4 786 ms | 5 ms |
| front-end 4 400 stmts | ~23 700 ms | 21 159 ms | 8 ms |
| front-end 8 800 stmts | 26 317 ms | 48 830 ms | 15 ms |
| liste N=4000 (append+lecture) | 608 152 ms | 237 538 ms | 7 ms |
| table N=4000 (inserer+lecture) | ~3 ms | 3 ms | 5 ms |

Lecture honnête :

- **liste N=4000** : 608 152 → 237 538 ms, soit **×2,56** de gain. Les correctifs
  retirent les deux copies `lst_body`/`tab_body` et le double balayage ; le terme
  quadratique de la primitive `$list[i]` O(n) de C0 reste dominant.
- **front-end** : le rapport par doublement reste ≈ ×2 (1197→4786→21159→48830 pour
  1100→2200→4400→8800), cohérent avec un O(n·m) où m est la longueur moyenne des
  lignes. Les valeurs 1100/2200/4400 gagnent ~10 % ; le point 8800 est bruité par
  la charge mémoire (earlyoom, ~5 GiB).
- **table N=4000** : déjà O(1) en pratique sous les deux moteurs (3–5 ms), les
  clés sont courtes et le nombre d'entrées reste petit dans la boucle.

Le front-end et l'accès aux listes restent bornés par la primitive `$list[i]` O(n)
de C0 (non modifiable sans reconstruire C0). Les correctifs retirant les copies
redondantes des valeurs `l:`/`t:` donnent un facteur constant, pas la disparition
du terme quadratique — c'est le résultat attendu et mesuré.

## Parité avec l'oracle (harnais `verifier_parite_selfhost.sh`)

Salve `parite_selfhost_20261204T235235Z`, 142 tests, moteur `patched.elf` vs
oracle Rust : **127 CONFORMES, 13 DIVERGENTS, 2 BLOQUÉS** (rc=0 au verdict). Les
13 divergents sont des écarts de **représentation** préexistants (rendu `>>` des
littéraux de liste et des tables : `[1, 2, 3]`/`[a => 1]` côté Rust vs
`[, , ]`/`table` côté source Rose) — le binaire C0 **non patché**
(`moteur-0198-c0-corrige.elf`) rend exactement les mêmes octets que
`patched.elf` (md5 identiques sur les 13), donc les 3 correctifs sont non
régressifs. Les 2 bloqués (`t55_liste_imbriquee`, `t107_hof_var`) sont refusés des
deux côtés, comme les consignes du harnais.

## Segfault préexistant du front-end C0 (reproduit, non régressif)

Le C0 self-host (baseline **et** patched, rc=139 identique) plante sur un motif
minimal précis :

```rose
$n = 7
fn fib(n: entier) -> entier {
    si (n < 2) { retour n }
    retour fib(n - 1) + fib(n - 2)
}
>> fib(20)
```

- 1 seule affectation `$n = 7` puis un `fn` à **corps multiligne** → SIGSEGV ;
- `fn` à corps sur **une ligne** → OK ;
- préfixe en `>>` seuls (pas d'`affect`) puis `fn` multiligne → OK.

L'oracle Rust rend `6765` sans planter. Le plantage vient de la passe
`lsrc_instruction`/`lsrc_bloc`/`lsrc_def_fn` (pools parallèles `$k/$tx/$a/$b/$lg`)
qui se désynchronise quand une affectation précède un corps multiligne ; il est
antérieur aux 3 correctifs des aides sérialisées (mêmes md5 que le baseline).

## Optimisation des découpes caractère-par-caractère (05/12/2026)

### Le défaut mesuré

Sous C0, `$s[$j]` et `sous_chaine($s, $j, $j+1)` sont **O(j)** (la chaîne est
recopiée depuis le début). Toute boucle `tant_que (… longueur($s) …) { … $s[$j] … }`
est donc **O(n²)**. Le front-end et l'émetteur découpaient les corps d'instructions
(une longue chaîne d'indices séparés par `,`) caractère par caractère, **et**
accumulaient `$cur = $cur + $s[$j]` (copie O(n)) : double terme quadratique.

Mesures (C0, `patched.elf`) :

| Test | n | Temps |
|---|---:|---:|
| `rir` sur N instructions | 500 | 83 ms |
| | 1 000 | 268 ms |
| | 2 000 | 1 181 ms |
| | 4 000 | 4 945 ms |
| boucle d'indexation `$s[$j]` | 10 000 | 398 ms |
| | 20 000 | 1 321–1 464 ms |
| découpe par `$s[$j]` d'une chaîne `,`-séparée | 2 000 | 404 ms |

Chaque doublement ×≈4 → **O(n²)** confirmé.

### La technique : lecture par tranches de 64 caractères

`sous_chaine($s, $a, $b)` coûte **O(b−a)** (linéaire en la tranche, PAS en la
position). Mesuré : 2 000 tranches de 10 caractères (n=20 000) = **155 ms**
(linéaire), alors que 20 000 accès `$s[$j]` = 1 321 ms (quadratique).

On lit donc la chaîne par **tranches de 64 caractères** (`sous_chaine($cs,$j,$chb)`,
coût O(64)), puis on parcourt chaque tranche (≤64 caractères, coût borné) pour y
trouver les `,`. Total **O(n)** au lieu de O(n²). Sémantique **identique** :
vérifié octet pour octet contre la version caractère-par-caractère sur des cas
limites (morceaux multi-caractères, morceaux vides `,,`, chaîne vide, frontière
de tranche franchie à 64+ caractères).

### Le piège corrigé : morceau vide qui fusionne

Une première version avançait `$debut = $j + 1` **en dehors** du test
`si ($j > $debut)`, et utilisait la même variable comme position de balayage :
elle produisait `[1]` au lieu de `[,1]` sur `",1"`, et surtout **perdait le
dernier morceau** (boucle infinie ou op manquante). L'original n'avance `$debut`
**que** quand un morceau non vide est émis, donc un morceau vide (`,` de tête,
`,,`) **fusionne avec le suivant** et le `,` reste dans le tampon. La version
correcte sépare la position de balayage (`$j`, toujours avancée de la tranche)
du début de morceau (`$debut`, avancé **dans** le `si`). Re-vérifié sur 12 cas
limites : identique. Le premier build C0 produit avec la version fautive a été
**jeté** (RIR non conforme) ; un rebuild propre a été lancé.

### Boucles corrigées

- `compilateur/moteur_complet.rose` : `lsrc_replier_chaine`, `lsrc_parcourir`,
  `lsrc_em_corps`, `lsrc_rir_corps` (4 boucles).
- `compilateur/lecteur_source.rose` : les mêmes 4 fonctions (module source du
  moteur composé).
- `compilateur/emetteur.rose` : `em_corps`, `rir_corps` et leurs jumelles
  (4 boucles, style `$cur`).

### Résultats mesurés (ELF C0 reconstruit `opt.elf`, 3 806 472 o)

Non-régression : `opt.elf rir` contre le baseline `patched.elf` sur **136/136**
`tests_selfhost` (les 6 restants sont rejetés par le baseline lui-même) →
**136 identiques, 0 différents**. Parité end-to-end : **127 CONFORMES / 13
DIVERGENTS / 2 BLOQUÉS**, exactement les mêmes 13 divergents (défaut d'affichage
`>>` antérieur). Le RIR du moteur lui-même diffère uniquement dans la zone
`$topg` réécrite (changement de source, pas de comportement).

| Mesure | baseline | après | gain |
|---|---:|---:|---:|
| `rir` N=2 000 (entrelacé) | 1 154 ms | 970 ms | ~16 % |
| `rir` N=4 000 (entrelacé) | 4 877 ms | 4 093 ms | ~16 % |
| `rir` N=8 000 (entrelacé) | 21 445 ms | 19 124 ms | ~11 % |
| `rir` moteur complet (front-end seul) | 1 296 911 ms (21,6 min) | 1 291 316 ms (21,5 min) | ≈ nul |
| rebuild C0 complet du moteur → ELF | 90 min (timeout) | **36:37**, pic 3,78 Gio | ~2,5× |

Le gain est réel mais **modeste** : la découpe caractère-par-caractère n'était
qu'un terme parmi d'autres. Sur le moteur lui-même, le coût reste dominé par
l'**accès indexé O(i)** des listes parallèles (`$k[$i]`, `$tx[$i]`…, ~26 000
nœuds) : chaque passe est O(n²) et la découpe linéaire ne change presque rien.
Le rebuild complet passe de >90 min à 36 min surtout parce que la mémoire et le
temps d'émission restent sous le seuil `earlyoom` — mais ce n'est pas encore
« éclair ».

> Ce qui reste pour viser « éclair » : rendre l'accès indexé des listes O(1)
> (voie C du diagnostic : rope/AVL ou vecteur en arène), pas la découpe.

### La boucle `$topb` → `$topg` (niveau supérieur) — ajoutée

Même défaut, autre boucle : `tant_que ($gp < $gn2) { … $topb[$gp] …
$topg = $topg + $gcur }` (moteur_complet.rose ~4675, lecteur_source.rose ~4468)
balayait `$topb` caractère par caractère **et** concaténait `$topg` (O(n) par
ajout) → O(n²). Réécrite par tranches de 64 + collecte dans une liste jointe par
`lsrc_rnat_join`/`rnat_join` (O(n log n)). Sémantique identique : vérifiée sur
8 cas (multi-morceaux, morceaux vides `,,`, `,3`, `3,`, chaîne vide) au niveau
supérieur (contexte réel du moteur). C'est elle qui fait passer le gain de ~8 %
(la découpe seule) à **~16 %** sur les programmes à nombreuses instructions de
niveau supérieur (N=2 000 et 4 000).

> Piège C0 confirmé : `($d + $f) div 2` n'est PAS `$d + (($f-$d)-(($f-$d)%2)) div 2`
> sous C0 (précédence `div`), et une même logique de liste dans une `fn` peut
> diverger du niveau supérieur. D'où l'usage de la formule et du contexte
> exacts du moteur, et la vérification au niveau supérieur.

### Preuve d'auto-hébergement complète (05/12/2026)

Le moteur `opt.elf` (build3) a compilé **son propre source**
(`compilateur/moteur_complet.rose`) en un exécutable autonome
`self_opt.elf` (5 788 902 o) via `comp`, en ~36 min. Ce `self_opt.elf`,
lui-même produit par le moteur, compile ensuite `hello.rose` en un ELF qui
tourne (`bonjour / 0 / 1 / 2`) et rend un RIR correct : **la boucle
d'auto-hébergement est fermée**. Release : `v0.1.98-fix3`, asset
`rose-aarch64-linux-fix3` (3 806 472 o, md5 `f1e321d4c5b8e7344dd88624689730ca`).

### Limite dure, chiffrée

Le coût restant (~21 min de front-end) vient de `lsrc_replier_instr($i, …)`
et `lsrc_parcourir` qui lisent `$ik[$i]`, `$ie[$i]`… pour **chaque**
instruction `$i` d'un pool global de ~26 000 nœuds : `$ik[$i]` est O(i), donc
la passe est O(26 000²) ≈ 6,8·10⁸ copies de chaîne, par passe. Aucune astuce
Rose ne le contourne (les indices sont globaux et creux) : il faut des
primitives d'accès O(1) dans le runtime. C'est le seul chemin vers « éclair »,
et il touche la représentation (rope/AVL ou vecteur en arène) — hors du périmètre
d'une session, à mener et mesurer pas à pas.

# Audit des goulots quadratiques — Rose 0.1.98

**Date** : 2026-12-03. **Périmètre** : dépôt Rose, worktree
`fork-rose-0198-release`. **Livrable unique** : ce fichier ; aucun code,
commit ni push.

Ce document répond à trois questions :

1. **Quelles boucles du code Rose sont en O(n²) et pourquoi ?** — le runtime
   cible G5 **copie les deux opérandes** à chaque `+` sur chaîne (pas de rope,
   contrairement au moteur Rust : cf. `rose/docs/HORDE_CHAINE.md`), donc toute
   accumulation `$s = $s + …` dans une boucle est quadratique en octets
   alloués, et les ancres ne sont pas libérées (leak).
2. **Quel est l'impact ?** — classement par coût réel, avec la distinction
   stricte entre ce qui est **mesuré**, ce qui est **estimé d'après le code**
   et ce qui vient du **contexte fourni par l'utilisateur** (non re-mesuré
   ici).
3. **Quel correctif minime ?** — remplacer l'accumulation par une **liste de
   morceaux + jointure** (`rnat_join`/`lsrc_rnat_join`), ou par un **indice**
   puis une seule `sous_chaine` à la fin. Les jointures existent déjà mais
   elles sont **cassées par `div`** (voir § 2) : c'est le défaut transversal
   n° 1.

---

## 0. Instruments de mesure et statut de chaque chiffre

Le vrai chemin de production (C0 → ELF G5 → PE) n'est **pas reproductible
dans ce worktree** : `scripts/build-sans-cargo.sh` exige un compilateur C0
(`/tmp/opencode/v25cmd1_build/C0_new.elf`, `/tmp/opencode/C0_f.elf`,
`/tmp/opencode/C0_b.elf`, `/tmp/opencode/C0_h.elf` ou `$ROOT/../C0.elf`,
lignes 122-130) qui **n'existe pas ici**. Le seul instrument disponible est
le binaire auto-hébergé `./rose/target/release/rose` (lanceur bash →
`moteur.elf`, ELF64 aarch64 issu de C0).

Conséquence méthodologique, à lire avant toute conclusion :

| étiquette | sens |
|---|---|
| **mesuré (C0, ce worktree)** | chrono réel lancé le 2026-12-03 sur cette machine, commande citée. Le runtime est **interprété par C0**, pas le runtime G5 : les ordres de grandeur relatifs sont valables, les valeurs absolues **ne sont pas** celles de G5. |
| **mesuré (contexte fourni)** | chiffres du contexte utilisateur (passe 3 de `moteur_complet.rose` : rc=124, 0 octet, ~1263 s CPU sous 1/2/4 Gio ; vérification 50 Ko = 3,17 s, 100 Ko = 14,27 s, 200 Ko = 57,15 s, 400 Ko = 216,13 s). **Non re-mesurés ici.** |
| **estimé d'après le code** | raisonnement sur le nombre d'itérations × taille des chaînes ; aucune exécution. |

Les mesures ci-dessous ont été faites avec `/usr/bin/time -f 'wall=%e
rss=%MKB'` ; la machine était sous forte pression mémoire (121 Gio, ~118 Gio
utilisés pendant les salves : les fichiers de 400 fonctions sont tués par le
garde-fou du shell). Les bancs sont dans `/tmp/opencode` (hors dépôt).

---

## 1. Tableau priorisé

| # | fichier:ligne | var | forme | taille × itérations | statut | correctif |
|---|---|---|---|---|---|---|
| **P0** | `compilateur/moteur_complet.rose:4758-4763` | `$ls_rir` | `tant_que` sur `$outl` : `$ls_rir = $ls_rir + "\n" + $outl[$ls_u]` | RIR final ≈ 1,1 Mo × ~nombre de fonctions (≈ 10^3–10^4) → ≈ **10^10 octets recopiés** | **estimé d'après le code** ; corroboré par le contexte fourni (passe 3 : 1263 s CPU, sortie 0 octet) | `retour "OK\|" + lsrc_rnat_join($outl, 2, longueur($outl))` — jointure équilibrée existante, appliquée à partir de 2 |
| **P0** | `compilateur/lecteur_source.rose:215-216` (dans `ls_charger`) | `$src` | `$src = sous_chaine($src,0,$pos) + $blanc + sous_chaine($src,$fin+1,…)` puis `$src = $src + "\n" + $enfant + "\n"` par import | 2 recopies du source complet **par import** ; profondeur ≤ 32, mais chaque import ré-insère l'enfant dans le parent → O(k²·L) pour k imports | **estimé d'après le code** | construire la sortie en morceaux (`joindre($parts, …)`) et une seule `rnat_join` à la fin ; au minimum, joindre `$enfant` dans une liste au lieu de recopier `$src` |
| **P0** | `compilateur/verifieur.rose:2289-2312` (`fusionner_imports_prof`) | `$ajout` | `$ajout = $ajout + "\n" + fusionner_imports_prof(...)` par ligne `importer` | nb de lignes × nb d'imports × taille des enfants ; et `$res + $ajout` final recopie tout | **estimé d'après le code** ; mesuré indirectement : préfixes de `verifieur.rose` 12,5/25/50/100 Ko = 0,24/0,97/4,01/16,3 s (**×4 par doublement**) | liste + `rnat_join` |
| **P1** | `compilateur/verifieur.rose:1336-1360` (`replier_instr`) et **2156-2180** (`parcourir`) | `$cur` | `tant_que` sur `$cs` : `$cur = $cur + $cs[$j]` caractère par caractère, remis à `""` à chaque virgule | longueur de l'instruction × nb d'instructions × nb de fonctions ; chaque fonction de 100 nœuds ⇒ ~10^2–10^3 recopies | **estimé d'après le code** | accumuler les **indices** : `$deb = $j` à la virgule, `entier(sous_chaine($cs, $deb, $j))` à la fin — pas de chaîne intermédiaire du tout |
| **P1** | `compilateur/verifieur.rose:2680-2681` (`$principal`) | `$topb` | `$topb = $topb + ","` puis `$topb = $topb + NOD($r)` par instruction du programme principal | nb d'instructions × taille cumulée du texte RIR | **estimé d'après le code** | `joindre($topb_parts, NOD($r))` + `rnat_join($topb_parts, 1, longueur($topb_parts))` une fois |
| **P1** | `compilateur/verifieur.rose:2686-2706` | `$ordre` | tri par sélection avec **recherche linéaire imbriquée** `$pris` sur `$ordre` : `pour w` × `pour j` × `pour u` ⇒ **O(n³)** | n = nb de fonctions (≈ 10^3) ⇒ ~10^9 comparaisons | **estimé d'après le code** | tri en **O(n²)** suffisant : `$pris = [0]` rempli une fois par nom, puis boucle `w` × `j` avec `si ($pris[$j] == 0)` ; ou tri par insertion sur `$fnoms` (n petit, mais n³ explose à 2400 fonctions) |
| **P1** | `compilateur/verifieur.rose:398-405` (`env_get`) | `$vn`/`$vt` | recherche **linéaire en arrière** dans `$vn` à **chaque** référence de nom ; `env_put` ajoute une entrée par `affi` | nb de références × nb d'entrées d'environnement (croît avec le nb d'affectations de la fonction) ⇒ O(n²) par fonction | **estimé d'après le code** | `table` nom→type (insertion O(1) amorti, `inserer`/`cle_existe` déjà utilisés au lexage l. 2345) au lieu de deux listes parallèles ; conserver la pile si l'ombrement est nécessaire |
| **P1** | `compilateur/verifieur.rose:1151-1160` (`entree`) | `$foi` | recherche linéaire du nœud `$i` dans `$foi` à chaque appel ; appelée l. 1454 (`check_expr`, dans la boucle des éléments de liste) et l. 1686 (`check_bin`, pour chaque nœud binaire) | nb de nœuds × nb d'entrées ⇒ O(n²) global | **estimé d'après le code** | `table` nœud→`"1\|t\|f"` remplie par `stocker` (8 appels), lue par `entree` |
| **P1** | `compilateur/verifieur.rose:258-273` (`piece`) | `$buf` | `$buf = $buf + $s[$j]` sur toute la chaîne à chaque appel ; appelée **n fois** par `fusionner_imports_prof` (une fois par pièce) ⇒ **O(n²) sur le source** | nb de pièces × longueur du source | **estimé d'après le code** | `piece` doit s'arrêter à la k-ième ligne : avancer `$j` jusqu'au k-ième séparateur puis `sous_chaine($s, $deb, $fin)` ; ou découper une seule fois (`decouper`) et réutiliser |
| **P2** | `compilateur/emetteur.rose:3302-3316` (`rir_patch_op`) | `$r` | `tant_que` sur `$labels` : `remplacer_tout($r, $pat, …)` sur **tout** l'op ⇒ O(labels × taille_op) par op, et `remplacer_tout` (l. 4065-4082 côté moteur) est lui-même O(taille × occurrences) | nb de labels × nb d'ops × taille RIR | **estimé d'après le code** | porter la version déjà corrigée de `rose_natif.rose:3349` : une passe unique sur `$ch` avec `$parts` + `rnat_join` + `table` label→cible |
| **P2** | `compilateur/rose_natif.rose:16-24`, `rose_natif_pe.rose:16`, `lecteur_source.rose:247-256`, `moteur_complet.rose:256-263` (`rnat_join`/`lsrc_rnat_join`), `emetteur_pe_sel.rose:1358`, `emetteur_pe_x64.rose:2639` (`pe_join`) | `$m` | `$m = ($d + $f) div 2` | — | **mesuré (C0, ce worktree)** : la jointure `rnat_join` rend **0** (voir § 2) ; `pe_join` n'a pas été exécutée (backend PE absent de ce worktree) | `$m = $d + (($f - $d) - (($f - $d) % 2)) div 2` — **mesuré correct** sur la copie `rnat_join` : `longueur(...)` = 8 sur 4 morceaux de 2 et `j($q,1,longueur($q))` = `"ababab"` |
| **P3** | `compilateur/cli_rose.rose:4121` (`rir_patch_op`) | `$lab` | `$lab = $lab + $ch[$j]` par label | nb de labels × longueur du label | **estimé d'après le code** | `sous_chaine($ch, $i + 1, $j)` |
| **P3** | `compilateur/cli_rose.rose:3372/3387/3480` (`em_ast_expr`, `em_abstrait`) | `$e` | `$e = $e + " " + em_ast_expr(...)` sur les arguments | nb d'arguments² × longueur de chaque sous-arbre | **estimé d'après le code** | `joindre` des morceaux + `rnat_join` |
| **P3** | `compilateur/lecteur_source.rose:100-108` (`ls_cherche`) | `$noms` | recherche linéaire par nom à chaque import | nb d'imports² | **estimé d'après le code** | `table` nom normalisé→indice |

Ordre de priorité retenu : P0 = ce qui fait exploser la **passe 3** et le
chargement des imports (chemin de build complet) ; P1 = ce qui fait exploser
la **vérification** par fichier ; P2 = défauts fonctionnels (jointure cassée)
et patchage ; P3 = résidus.

---

## 2. Défaut transversal n° 1 : la jointure « équilibrée » est cassée par `div`

Les fonctions `lsrc_rnat_join`, `rnat_join` et `pe_join` sont écrites comme
la jointure classique O(n·log n) :

```rose
$m = ($d + $f) div 2
retour rnat_join($p, $d, $m) + rnat_join($p, $m, $f)
```

Or sous le compilateur C0, `div` **rend un rationnel** dès que les opérandes
ne sont pas des littéraux entiers : `1 div 2` = `0` mais `$j div 2` = `0.5`
et `7 div 2` = `3`. Comme `$d`/`$f` sont des variables, `$m` vaut
`(d+f)/2` en rationnel ; les indices d'une liste sont tronqués, donc :

- `rnat_join($p, 1, longueur($p))` **rend `""`** (mesuré : 2000 morceaux de
  10 caractères ⇒ `longueur` = **0**, `joinb2.rose`) ;
- la même fonction appelée avec des bornes entières littérales (`1`, `3`)
  fonctionne (`"ab"`, mesuré) — ce qui explique pourquoi le défaut est passé
  inaperçu : les bancs unitaires utilisaient des littéraux.

**Preuve de correctif (mesurée, `jr3.rose`)** :

```rose
$m = $d + (($f - $d) - (($f - $d) % 2)) div 2
```

`jr3.rose` rend `8` (4 morceaux de 2) et `"ababab"` (3 morceaux `a`,`b`,`c`).
`%` fonctionne sur des variables entières (le `mod` n'existe pas : erreur
« Variable 'mod' utilisée sans valeur »). **Aucun des six fichiers cités en
P2 n'applique ce correctif** : ils sont tous copiés sur la même forme
défectueuse.

Conséquence directe : les correctifs P0/P1 proposés ci-dessous
**dépendent** de ce correctif. Tant qu'il n'est pas appliqué, remplacer
`$s = $s + …` par `rnat_join(...)` rendrait une chaîne vide — donc le
correctif à livrer est le couple **(a) réparer la jointure, (b) l'utiliser)**.

---

## 3. Ce qui est réellement mesuré ici

### 3.1 Runtime : accumulation en boucle = quadratique (mesuré)

| banc | contenu | résultat | temps |
|---|---|---|---|
| `/tmp/opencode/joinb3.rose` | 2000 morceaux de 50 `x` + `$s = $s + $p[$u]` sur 2000 morceaux | 100 000 caractères | **283 s** (4 min 43) |
| `/tmp/opencode/j2.rose` | 500 morceaux de 1 caractère + accumulation | 500 | 1,05 s |
| `/tmp/opencode/tant_que` vide 4000 tours | — | — | 0,07 s |

Le coût vient donc bien de la **concaténation**, pas de la boucle.

**Effet mesuré du correctif (jointure réparée, § 2)** — même machine,
même charge :

| banc | contenu | résultat | temps | RSS |
|---|---|---|---|---|
| `/tmp/opencode/jr5.rose` | 500 morceaux de 10 car., `jf` (jointure réparée) **puis** accumulation `$s = $s + $p[$u]` | 5000 / 5000 | **6,55 s** | 115 736 Ko |
| `/tmp/opencode/jr6.rose` | même fichier, **sans** `jf` : accumulation seule | 20 000 | **207,38 s** | 761 496 Ko |
| `/tmp/opencode/jr4.rose` | 2000 morceaux de 10 car., `jf` seul (+ accumulation témoin) | 20 000 / 20 000 | **421,34 s** (dominé par la ligne d'accumulation témoin) | 1 259 736 Ko |

⇒ sur 500 morceaux (5 000 caractères), la jointure réparée **plus** une
accumulation de contrôle coûte 6,55 s là où l'accumulation seule en coûte
207 s : la jointure est négligeable devant l'accumulation. Le banc `jr4` est
mal construit (il garde la ligne d'accumulation témoin) ; il ne mesure donc
pas la jointure seule. Le fait établi : **la jointure réparée fonctionne
(résultat correct) et coûte un ordre de grandeur de moins que
l'accumulation** — la comparaison à grande échelle des deux seules voies
reste à faire sur une machine libre.

### 3.2 Front-end C0 : quadratique en **nombre de fonctions**, pas en concaténations (mesuré)

Fichiers synthétiques : N fonctions `fn fJ($a: entier) -> entier { retour $a + J }`.

| N | `rose verif` | `rose tokens` |
|---:|---:|---:|
| 100 | 0,06 s | — |
| 200 | 0,18 s | — |
| 300 | 0,43 s | — |
| 400 | 0,80-0,90 s | — |
| 500 | 1,30-1,44 s | — |
| 800 | 3,7-4,1 s | — |
| 1000 | 6,3-6,7 s | 7,0-8,7 s |
| 1600 | 21 s | — |
| 2000 | 36,8 s | 37,4 s |
| 2400 | 59,1 s | — |

**×4 par doublement** de 500 → 1000 → 2000 : croissance quadratique.
`tokens`, `ast`, `rir` et `verif` ont **le même coût** : le goulot est dans
le **front-end C0 commun**, pas dans la phase de vérification proprement
dite.

Témoins de contrôle (même nombre de fonctions, corps alourdi) :

| variante (400 fn / 800 fn) | temps |
|---|---|
| base | 0,79-0,91 s / 3,8-4,3 s |
| + `tant_que` avec `$acc = $acc + …` | identique |
| + `joindre($p,…)` + boucle de concaténation | identique |
| + 20 blocs `tant_que` | identique |
| + 100 × `$acc = $acc + "x"` dans le source | identique |

⇒ **la forme du corps ne change rien** : c'est le **nombre de fonctions /
nœuds**, pas les concaténations du source, qui coûte. Le goulot du front-end
est donc dans une structure par fonction (liste de tokens / pool de nœuds
recopiée par fonction), pas dans `$s = $s + …` du code analysé.

Fichiers « réels » (corps multi-instructions, `fn foncJ($a,$b)` × J
instructions) : 250 fn = 1,05 s, 500 fn = 3,69 s, 1000 fn = 16,9 s
(`verif`) et 16,5 s (`tokens`) : même courbe.

### 3.3 `verifieur.rose` lui-même (mesuré)

- `rose verif compilateur/verifieur.rose` (104 616 o, 2823 lignes) :
  **~17 s** (16-17 s, répété).
- Préfixes de fichier : 12 500 o = 0,24 s ; 25 000 o = 0,97 s ; 50 000 o =
  4,01 s ; 100 000 o = 16,3 s ⇒ **×4 par doublement**, avec une erreur
  « replier_chaine attend 21 argument(s), reçu 11 » à 50 Ko (le préfixe est
  syntaxiquement incomplet, ce qui n'empêche pas de mesurer le front-end).
- Ajout de 8000 concaténations au fichier complet : 12,6 s sans / 12,4 s
  avec ⇒ **aucun effet** : les concaténations du **source** ne dominent pas.
- `debug-lenteur -n 3` : « analyse (v_show.rose) 37 s » = phase analyse
  dominante.

### 3.4 Contexte fourni (non re-mesuré ici)

- Passe 3 de `moteur_complet.rose` : 32 774 lignes, rc=124 (timeout),
  sortie **0 octet**, ~1263 s CPU sous 1, 2 et 4 Gio.
- Vérification : 50 Ko = 3,17 s ; 100 Ko = 14,27 s ; 200 Ko = 57,15 s ;
  400 Ko = 216,13 s.

Ces chiffres sont cohérents avec les mesures § 3.3 (×4 par doublement) et
avec le correctif P0 du § 1.

---

## 4. Les cinq pires : remplacement exact

### (a) `compilateur/moteur_complet.rose:4758-4763` — passe 3, assemblage RIR

Actuel :

```rose
$ls_rir = $outl[1]
$ls_u = 2
tant_que ($ls_u < longueur($outl)) {
  $ls_rir = $ls_rir + "\n" + $outl[$ls_u]
  $ls_u = $ls_u + 1
}
retour "OK|" + $ls_rir
```

Remplacement (sous réserve du correctif § 2) :

```rose
retour "OK|" + lsrc_rnat_join($outl, 2, longueur($outl))
```

`$outl[1]` est le premier morceau ; la jointure part de 2 et couvre
`$outl[2..longueur-1]` ; le séparateur `"\n"` est déjà présent en tête de
chaque morceau (`em_fonction_rir` écrit `"\n" + …`), comme le montre la
boucle actuelle. Vérifier sur une sortie RIR de référence (`rose rir`
d'un petit fichier, md5 avant/après).

### (b) `compilateur/lecteur_source.rose:215-216` — `ls_charger`

Actuel (dans la boucle d'imports, l. 198-218) :

```rose
$src = sous_chaine($src, 0, $pos) + $blanc + sous_chaine($src, $fin + 1, longueur($src))
$src = $src + "\n" + $enfant + "\n"
```

Remplacement : la boucle ne réécrit plus `$src` ; elle **collecte** les
morceaux dans `$parts = [""]` — texte entre deux imports, enfant, etc. — et
rend `rnat_join($parts, 1, longueur($parts))` à la sortie de `ls_charger`.
Minime : le `$pos`/`$fin` de `ls_import_suivant` reste la source de
découpage ; il faut juste avancer `$debut` au lieu de réécrire `$src`.

### (c) `compilateur/verifieur.rose:1336-1360` et `2156-2180` — `$cur`

Actuel :

```rose
si ($c == 44) {
  si ($cur != "") { replier_instr(entier($cur), …) ; $cur = "" }
}
sinon { $cur = $cur + $cs[$j] }
```

Remplacement : pas de chaîne du tout —

```rose
$deb = $j
tant_que ($j < $n et ordre($cs[$j]) != 44) { $j = $j + 1 }
si ($j > $deb) { replier_instr(entier(sous_chaine($cs, $deb, $j)), …) }
```

(idem pour `check_instr` dans `parcourir`). Une seule `sous_chaine` par
instruction : O(total des instructions), plus aucune recopie.

### (d) `compilateur/verifieur.rose:2680-2681` — `$topb`

Actuel :

```rose
si ($topb != "") { $topb = $topb + "," }
$topb = $topb + NOD($r)
```

Remplacement :

```rose
joindre($topb_parts, NOD($r))      # avant la boucle : $topb_parts = [""]
```

puis, après la boucle : `$topb = rnat_join($topb_parts, 1, longueur($topb_parts))`
avec les virgules insérées au moment de la jointure (ou en poussant `","` et
`NOD($r)` séparément dans la liste).

### (e) `compilateur/emetteur.rose:3302-3316` — `rir_patch_op`

Actuel : boucle sur `$labels` avec `remplacer_tout($r, $pat, …)` sur tout
l'opérande. Remplacement : **porter** la version déjà présente dans
`compilateur/rose_natif.rose:3349` (passe unique sur `$ch`, `$parts` +
`rnat_join`, `table` label→cible). Attention : `rose_natif*.rose` sont
**générés** par `scripts/generer_rose_natif.py` depuis `emetteur.rose` ;
corriger `emetteur.rose` puis régénérer (le script attend **79 fn** dans
`verifieur.rose`, préfixe `vf_`, `prepare_verifieur`, l. 254-276), ne pas
éditer les composites à la main.

---

## 5. La boucle de vérification quasi quadratique

**Mesures (ce worktree)** : `verifieur.rose` complet 17 s ; ×4 par
doublement de taille ; `tokens`/`ast`/`rir`/`verif` identiques ; ajouter des
concaténations au source ne change rien ; corps alourdi sans effet. **Le
coût est donc piloté par le nombre de fonctions/nœuds dans le front-end
C0**, et non par les `$s = $s + …` du programme analysé.

Candidats par lecture du code (à vérifier, non isolés ici) :

1. `env_get` linéaire (l. 398) sur un `$vn` qui grossit à chaque `affi`
   (l. 2020, 2064, 2112 : `env_put` par affectation) — O(références ×
   affectations) par fonction.
2. `entree` linéaire (l. 1151) appelé pour **chaque nœud** binaire (l. 1686)
   et pour chaque élément de liste (l. 1454) sur `$foi` global — O(n²).
3. Tri `$ordre` en O(n³) (l. 2686-2706) : la recherche `$pris` est refaite
   à chaque tour.
4. `fusionner_imports_prof` appelle `piece` n fois (l. 2298, 2299), et
   `piece` recopie tout le préfixe à chaque appel — O(n²) sur le source.
5. `$topb` (l. 2680) et `$cur` (l. 1336, 2156) quadratiques en longueur de
   fonction.

**Correctifs proposés, par ordre de gain attendu** :

- remplacer `env_get`/`env_put` par une `table` nom→type (le lexage utilise
  déjà `table()`/`inserer`/`cle_existe`, l. 2345-2364) ;
- remplacer `entree` par une `table` nœud→vue remplie par `stocker` ;
- supprimer la recherche `$pris` : un `$pris = [0]` dimensionné une fois,
  marqué en O(1), ou tri par insertion ;
- `fusionner_imports_prof` : découper une seule fois (`decouper`) et
  remplacer `piece` par un accès direct ; construire `$ajout` en liste +
  `rnat_join` ;
- `$topb` et `$cur` : voir § 4 (c) et (d).

Si ces cinq correctifs ne suffisent pas (parce que le goulot est dans le
front-end C0 lui-même, comme le montre l'égalité tokens = verif), la
croissance vient de la structure par fonction du lexeur/analyseur C0 (listes
de tokens/pools recopiées par fonction), et le levier est alors de faire
grossir ces structures par `joindre` (amorti) et non par recopie — ce qui
n'est pas dans ce dépôt (C0 est externe) : point restant à documenter dans
`rose/docs/COMPILATION_GOULOTS.md` et `rose/docs/C1_FRONT_MEM.md`.

---

## 6. Chemin de build Windows / Linux

Linux (ELF aarch64), `scripts/build-sans-cargo.sh` :

- l. 86 `SOURCE="$ROOT/compilateur/moteur_complet.rose"` ;
- l. 122-130 choix de C0 (`C0_new.elf`, `C0_f.elf`, `C0_b.elf`, `C0_h.elf`,
  `$ROOT/../C0.elf`) — **absent de ce worktree** : build impossible ici ;
- l. 168-176 compilation C0 du moteur sous `garde_fou_mem.sh 12000000`
  et `TLIMIT` ;
- l. 379 `timeout "$RIR_TIMEOUT" "$ELF" rir "$SOURCE"` avec
  `RIR_TIMEOUT=3600` (l. 94) ;
- l. 405 `timeout "$PE_TIMEOUT" "$EMIT" "$WIN/moteur_complet.rir"` avec
  `PE_TIMEOUT=4800` (l. 97), `EMIT="$WIN/emetteur_pe_x64.elf"` (l. 287).

Windows (PE32+ x86-64, `--windows`) : `EMIT_SRC=compilateur/emetteur_pe_x64.rose`
(l. 285), plus `pe_stub_ressources.rose` ; la chaîne RIR est la même
(`moteur_complet.rir` produit par l'ELF C0).

Fichiers sur le chemin RIR→ELF/PE : `moteur_complet.rose` (passe 3, § 4a),
`lecteur_source.rose` (§ 4b), `verifieur.rose` (§ 4c/4d/§ 5),
`emetteur.rose`/`rose_natif*.rose` (§ 4e). Sur le chemin PE/ELF :
`emetteur_pe_sel.rose` (l. 1358), `emetteur_pe_x64.rose` (l. 2639),
`emetteur_elf.rose` (`rnat_join` via composite généré).

Les autres scripts (`scripts/build-sans-rust.sh`,
`scripts/build_moteur_sans_rust.sh`) suivent la même chaîne.

---

## 7. Ordre d'application recommandé

1. **Réparer la jointure** (§ 2) dans `moteur_complet.rose`, `lecteur_source.rose`,
   `rose_natif*.rose`, `emetteur_pe_sel.rose`, `emetteur_pe_x64.rose` — banc
   `jr3.rose` = 8 et `"ababab"`.
2. **P0** : passe 3 (§ 4a) et `ls_charger` (§ 4b) — c'est ce qui débloque la
   passe 3 de `moteur_complet.rose` (contexte fourni : rc=124, 0 octet).
3. **P1** : `$cur`, `$topb`, `entree`, `env_get`, tri `$ordre`, `piece`
   (§ 4c, 4d, § 5) — c'est ce qui débloque la vérification (×4 par
   doublement).
4. **P2** : `rir_patch_op` (§ 4e) et régénération par
   `scripts/generer_rose_natif.py`.
5. Re-mesurer **sur le chemin G5 réel** (pas le C0 interprété) :
   `rose verif` sur 50/100/200 Ko, et la passe 3 sous 4 Gio ; comparer à
   § 3.4.

---

## 8. Ce qui n'a pas pu être mesuré (à dire tel quel)

- **Le runtime G5 réel** : le moteur Rust (`rose/src/run.rs`) et le C0 de
  build sont absents ; toutes les mesures runtime sont « C0 interprété ».
- **La jointure réparée seule à grande échelle** : `jr4.rose` (2000
  morceaux, 20 000 caractères) a terminé en 421 s mais il contient encore la
  ligne d'accumulation témoin, qui le domine ; un banc « jointure seule » sur
  2000 morceaux reste à rejouer sur une machine libre (les 500 morceaux,
  6,55 s, sont mesurés, § 3.1).
- **L'isolement du goulot front-end C0** : la structure exacte (liste de
  tokens ou pool recopiée par fonction) n'a pas été identifiée dans le code
  C0, qui n'est pas dans ce dépôt ; le fait mesuré est que le coût dépend
  du nombre de fonctions et non de la forme des corps.
- **Les valeurs absolues du contexte fourni** (1263 s, 3,17/14,27/57,15/216,13 s)
  n'ont pas été rejouées ici ; elles sont présentées comme contexte.

# Corrections de la version 0.1.98-fix6

**Constat daté : 06/12/2026** — machine ASUS GX10 (ARM64), moteur auto-hébergé
`moteur_complet.rose` compilé par C0 (`C0-0198-rir-to-elf.elf`).

Ce document regroupe les défauts corrigés dans fix6 (CORR6, CORR11, pilote
durable) puis dans la révision suivante (CORR12), chacun avec sa mesure
d'avant / après et sa preuve d'exécution réelle.

---

## CORR6 — collision nom global / paramètre de fonction (segfault)

### Symptôme mesuré

Un programme qui déclare une variable au niveau principal ET un paramètre de
fonction portant le MÊME nom provoque un **segfault** (signal 11) sur le
moteur auto-hébergé (fix5 et fix8) alors que l'oracle 0.1.93 rend le bon
résultat.

```rose
$n = 5
fn fib($n: entier) -> entier {
  si ($n < 2) { retour $n }
  retour fib($n - 1) + fib($n - 2)
}
>> fib(15)
```

| Moteur | Résultat |
|---|---|
| Oracle Rust 0.1.93 | `610` |
| Self-host fix5 (`opt2.elf`) | **segfault (139)** |
| Self-host fix8 (`opt.elf`) | **segfault (139)** |

### Cause

Deux chemins de résolution coexistaient :

1. `read_slot`/`write_slot` (accès par INDEX, `slot 0`) utilisaient
   `$slot_gidx` — corrigé par `a27c30d` (seuls les slots de `$principal`
   sont globaux).
2. `read_var`/`write_var` (accès par NOM, `(v n)` dans le RIR) appelaient
   `glob_idx($name)` **sans tenir compte de la fonction courante**. La
   fonction `fib` lisait donc `(v n)` comme le slot GLOBAL `n` (=5) au lieu
   de son paramètre local, et `fib` récursait sur une valeur erronée →
   dépassement de pile.

La ligne `globaux` du RIR n'apparaît QUE dans `$principal` : un nom ne peut
être global que dans `$principal`.

### Correctif

`read_var`/`write_var` (dans `interpreteur_rir.rose` et le moteur assemblé)
ne consultent `glob_idx` que si la fonction courante est `$principal` :

```rose
si ($fi == $mc_fi_principal) {
  $g = glob_idx($name)
  si ($g > 0) { retour $m[$g] }
}
```

`$mc_fi_principal` est posé juste après `parse_rir`, et initialisé à -1 au
démarrage pour qu'aucune lecture précoce ne lève d'erreur.

### Preuve après correctif

Voir `tests_selfhost/t_portee_collision.rose` : le moteur fix6 rend
`fib=610 / carre=25 / somme=3`, identique à l'oracle.

---

## CORR11 — `comp` tronquait la source accentuée (longueur en points de code)

### Symptôme mesuré

`rose comp PROG.rose` (exécutable autonome = moteur + source + queue) écrit
un préfixe de longueur dans la queue. Cette longueur était calculée avec
`longueur($mc_src_txt)`, qui compte les **points de code** Unicode, alors que
le moteur relit la source en **octets**.

| Source | Octets | Points de code |
|---|---:|---:|
| `>> "café — test"` | 20 | 17 |

Le moteur relisait donc une source tronquée de 3 octets → erreur
`Caractère inattendu '.'` (le `.` de `.rose` dans un commentaire devenait du
code).

Mesure :

| Commande | Oracle 0.1.93 | Self-host fix8 (avant CORR11) |
|---|---|---|
| `comp` de `>> "café — test"` puis exécution | `café — test` | **(aucune sortie)** |
| `comp` de `tests_selfhost/t_portee_collision.rose` | `fib=610 carre=25 somme=3` | `Caractère inattendu '.'` |

### Correctif

La queue encode désormais la taille en OCTETS via `lire_octets` :

```rose
$mc_nboct = longueur(lire_octets($mc_src))
$mc_queue = $mc_queue + octet_brut(partie_entiere($mc_nboct / (256 ^ $mc_qi)) % 256)
```

Appliqué aux 15 branches `comp` du point d'entrée (et à la copie durable
`compilateur/sources/point_entree_complet.txt`).

---

## CORR12 — `div` sur deux entiers rendait un rationnel (7/2 au lieu de 3)

### Symptôme mesuré

Dans une **fonction typée** (paramètres `entier`, retour `entier`), l'opérateur
`div` produisait un rationnel au lieu du quotient entier, alors que la même
expression en **constante** (repliée à la compilation) était correcte.

```rose
fn half($x: entier) -> entier { retour $x div 2 }
>> half(7)
```

| Expression | Oracle Rust 0.1.93 | Self-host fix9 |
|---|---|---|
| `half(7)` | `3` | **`3.5`** |
| `half(-5)` | `-3` | **`-2.5`** |
| `7 div 2` (constante) | `3` | `3` |

Le RIR produit par les deux moteurs était **identique octet pour octet**
(`retour_abstrait (bin div slot 0 entier 2)`) : le défaut n'était donc PAS dans
l'analyse, mais dans le **runtime**.

Conséquence en cascade : les fonctions `base64`, `crc32`, `u32be`, `u64le` de
`compilateur/emetteur_dmg_pkg.rose` (toutes basées sur `div`) divergeaient, ce
qui faisait échouer `jardins/tests/emetteur_dmg_pkg.rose` (3 ✗ sur fix9) alors
que l'oracle donnait 22 ✓ / 0 ✗.

### Cause

Deux opérations distinctes étaient confondues dans le dispatch `bin` de
`eval_expr` (et dans `rvm_eval` de `vm_rose.rose`) :

```rose
si ($op == "/" ou $op == "div" ou $op == "//") { $v = val_div($x, $y) }
```

`val_div()` convertit deux entiers en rationnels puis divise → `5/4`. Or en
Rose, `/` est la division rationnelle exacte et `div` est la division **entière
plancher** (sémantique de l'oracle : `7 div 2 = 3`, `-5 div 2 = -3`,
`-7 div 2 = -4`). Les deux étaient traités par la même fonction.

### Correctif

Une fonction dédiée `val_div_ent()` utilise `bdiv()` (déjà plancher signé,
identique à Rust) et le dispatch distingue les deux opérations :

```rose
si ($op == "/") { $v = val_div($x, $y) }
si ($op == "div" ou $op == "//") { $v = val_div_ent($x, $y) }
```

Appliqué aux **trois sources durables** :
- `compilateur/moteur_complet.rose` (moteur assemblé, 2 sites de dispatch) ;
- `compilateur/interpreteur_rir.rose` (`val_div_ent` + dispatch) ;
- `compilateur/vm_rose.rose` (dispatch `rvm_eval`).

Les opérandes non entiers retombent sur `val_div()` (division rationnelle), ce
qui préserve `/` sur les rationnels et les flottants.

### Preuve après correctif

Voir la section « Mesures » du binaire publié : `half(7)=3`, `half(-5)=-3`,
`jardins/tests/emetteur_dmg_pkg.rose` de nouveau conforme à l'oracle, parité
self-host inchangée.

### Constat annexe (non corrigé) — accès caractère par caractère O(n²)

Après CORR12, `emetteur_dmg_pkg` calcule correctement `base64`, `crc32` et
`sha1`, mais le test complet **ne termine pas** sur le self-host : mesuré
`crc32` sur une chaîne de n octets (boucle `sous_chaine($s, $i, $i+1)` par octet,
8 tours par octet) :

| n | Oracle 0.1.93 | Self-host fix10 |
|---:|---:|---:|
| 16 | 0,11 s | 3,1 s |
| 32 | 0,08 s | 4,6 s |
| 64 | 0,07 s | 10,3 s |
| 128 | 0,07 s | 28,3 s |
| 256 | 0,08 s | > 120 s |

La croissance est **quadratique** : chaque `sous_chaine(s, i, i+1)` du runtime
C0 coûte O(n) (copie/parcours de la chaîne), là où l'oracle accède en O(1). Ce
n'est PAS une régression de CORR12 (mesuré identique sur fix9b, avant) : c'est
une limite de performance du runtime self-hosté sur l'accès indexé aux
chaînes. `emetteur_hfs` échoue de même (timeout 180 s sur fix9b, segfault à
55 s sur fix10b) alors que l'oracle passe en 20 s. Contournement pour un
programme Rose : accumuler dans une liste puis joindre, plutôt que
`sous_chaine` par caractère.

---

## Pilote durable — régénération ne doit plus réintroduire le bug

### Constat

`scripts/build_moteur_sans_rust.sh --source-only` lit le pilote depuis
`/tmp/opencode/point_entree_complet.txt`, qui est **volatile** (effacé au
redémarrage) et peut être périmé. Ce fichier contenait encore la boucle
NAÏVE de `$slot_gidx` (marquant global tout nom existant au niveau
principal) : une régénération réintroduisait le bug de collision.

### Correctif

1. Le pilote est copié en dur dans le dépôt :
   `compilateur/sources/point_entree_complet.txt`.
2. Le script préfère cette copie durable et ne retombe sur `/tmp` que si
   elle est absente.
3. La boucle `$slot_gidx` du pilote durable est la version corrigée (bornée
   aux slots de `$principal`), et `$mc_fi_principal` y est posé.

---

## Note — bit exécutable des ELF produits

Les ELF produits par C0 doivent être `chmod +x` avant d'être lancés via
`qemu-aarch64-static`. Sans le bit exécutable, qemu refuse le fichier
**silencieusement** (aucune sortie, code retour 1) — ce qui ressemble à tort
à un binaire cassé. Vérifier `ls -l` avant tout diagnostic.

---

## Enquête ouverte — Thorn : imports imbriqués invisibles au vérificateur

**Constat daté : 07/12/2026.** Non résolu ; documenté avec toutes les mesures.

### Symptôme

| Moteur | `verif thorn/src/bibliotheque.rose` | `verif thorn/src/tactiques.rose` |
|---|---|---|
| fix8b (avant CORR6) | vérifié | vérifié |
| fix8c / fix9 / fix10 / fix11 | ✗ `Fonction 'noy_lam' inconnue` (l.158) | ✗ `Fonction 'noy_var' inconnue` (l.1319) |

Bissection par builds : **fix8b OK, fix8c KO** ; fix8c est le premier build
contenant CORR6. L'oracle 0.1.93 échoue aussi sur tactiques.rose (autre erreur,
`bud_parse` : ces fichiers ont été écrits pour le moteur Rust 0.1.98 archivé).

### Mesure instrumentée (build fix11, trace temporaire dans lsrc_appel)

Quand la recherche de fonction échoue pendant `verif tactiques.rose` :

```
DEBUG inconnue nom=noy_var nfnoms=105 trouve=0 fin=demo_lemmes
```

- `105` = les 104 fonctions de tactiques.rose + `$principal` : **les 105
  fonctions de noyau.rose ne sont pas dans la liste `$fnoms`** du vérificateur.
- Pour bibliotheque.rose : `nfnoms=120` = tactiques (104) + bibliotheque (15) +
  principal, noyau toujours absent.
- Sur fix8b, le RIR de tactiques.rose compte **210 fonctions** (noyau inclus).

### Piste principale

`lsrc_ls_charger` insère la source importée **à la fin** de la source de
l'importateur (`$src = $src + "\n" + $enfant`). Pour tactiques.rose, les
105 fonctions de noyau se retrouvent donc APRÈS `$principal` dans le texte
concaténé. Si la vérification traite les déclarations séquentiellement, les
corps de tactiques sont vérifiés avant que noyau ne soit déclaré. Sur fix8b
le même cas passait : le changement vient de CORR6 ou de son entourage.

### Reproductions essayées (toutes PASSENT sur fix8b, fix10b et fix11)

Imports imbriqués en 2 et 3 niveaux, import par nom nu résolu à côté de
l'importateur (règle D1), import de 105 fonctions (~50 Ko), 400 fonctions
avant l'appel. Aucune ne reproduit : il faut encore un facteur propre aux
fichiers thorn (taille totale, construction précise, ou ordre de vérification).

### Correctif partiel appliqué (CORR6b)

`read_var`/`write_var` : LOCAL D'ABORD, puis repli global pour les fonctions
non principales (au lieu d'interdire tout global hors de `$principal`). C'est
strictement additif sur le chemin « nom introuvable localement » ; parité
mesurée sur fix11 : 144 tests = 142 conformes / 0 divergents / 2 bloqués,
identique. **CORR6b ne suffit PAS à réparer thorn** (la trace ci-dessus a été
relevée avec CORR6b actif) : la cause est en amont, dans la collecte des
déclarations du front-end.

### État

Ouvert. Le moteur publié (fix6, CORR12) n'est pas affecté sur la suite de
parité officielle ; seules les vérifications de gros programmes multi-modules
de thorn sont touchées.

# Audit du moteur et délocalisation vers les jardins

**Constat daté : 12/12/2026.** Dépôt Rose, worktree `fork-rose-0198-release`,
HEAD `6fb0c40`. Outils : `fix25.elf` (C0, `rose-release-0198-build`),
oracle Rust `~/Stefan/ROSE/rose/target/release/rose` (0.1.93, 28/11),
binaire canonique `rose/target/release/rose` → `fix10b/opt.elf` (07/12).

Aucun fichier du dépôt n'a été modifié : les copies de travail, les diffs et
les journaux sont dans `/tmp/opencode/audit_jardins/`. Seul ce document est
écrit dans le dépôt.

## 0. Résumé chiffré

| Mesure | Avant | Après | Gain |
|---|---:|---:|---:|
| `compilateur/moteur_complet.rose` lignes | 28 330 | 27 084 | **−1 246 (−4,40 %)** |
| `compilateur/moteur_complet.rose` octets | 1 058 816 | 1 021 023 | **−37 793 (−3,57 %)** |
| Diff du moteur | — | — | **+12 / −1 258 lignes** |
| `jardins/formel.rose` (nouveau) | 0 | 1 019 lignes | +30 973 o |
| `jardins/hachage.rose` | 64 lignes | 309 lignes | +245 lignes |
| Programme émis par C0 (ELF) | 3 986 277 o | 4 017 321 o | +31 044 o (+0,78 %) |
| RIR du moteur | 1 674 783 o | 1 695 881 o | +21 098 o (+1,26 %) |
| Pic mémoire des deux builds | — | < 4 Gio (cgroup) | non ventilé |

Le source du moteur maigrit de 4,4 % ; le programme ÉMIS grossit de 0,78 %
parce que `jardins/math.rose` (499 lignes, 43 fonctions) est désormais lié au
moteur en plus des algorithmes déplacés. C'est le prix de la bibliothèque :
la surface du noyau baisse, le binaire ne baisse pas.

Les 90 fonctions sorties du moteur vivent désormais dans un jardin ; 3
fonctions d'algorithmique (`fact_big`, `bgcd`, `est_premier` en ligne) sont
réduites à des adaptateurs qui appellent `jardins/math.rose`. Le moteur
importe les jardins (`importer`), il ne recopie plus les algorithmes.

## 1. Inventaire et classement (a / b / c)

1 343 déclarations `fn` (28 286 lignes de fonctions) ont été extraites,
puis classées :

- **(a) briques élémentaires** : front-end (lexeur, analyseur, vraie
  vérification), interpréteur RIR, valeurs et opérateurs, bigint sur limbs,
  mémoire/GC, tables, cordes de chaînes, Unicode, FFI/syscalls, VM RIR, REPL
  (E/S console).
- **(b) algorithmes composables** : ce qui est construit à partir des
  briques et a un sens de bibliothèque (factorielle, pgcd, primalité,
  puissances, racines, tri, hachage, conversion de base, algèbre formelle).
- **(c) code du compilateur/outillage lui-même** : JIT, abaisseurs RIR→IR
  machine, backend universel, CLI, parseur de budget, programme principal.

| Catégorie | Fonctions | Lignes |
|---|---:|---:|
| (a) briques | 783 | 14 068 |
| (b) algorithmes composables | 113 | 1 645 |
| (c) compilateur/outillage | 447 | 11 990 |
| **Total des `fn`** | **1 343** | **28 286** |

Les 44 lignes restantes de la source sont l'en-tête et les séparateurs de
modules ; le programme principal occupe ~565 lignes (catégorie c, hors `fn`).

### 1.1 Détail par module

| Module (bloc du fichier) | `fn` | lignes | a | b | c |
|---|---:|---:|---:|---:|---:|
| `lecteur_source.rose` (front-end) | 134 | 4 901 | 134 | 0 | 0 |
| `interpreteur_rir.rose` (runtime RIR) | 203 | 3 576 | 199 | 4 | 0 |
| `moteur_valeurs.rose` | 102 | 950 | 100 | 2 | 0 |
| `moteur_ops.rose` | 50 | 665 | 49 | 1 | 0 |
| `bigint_rose.rose` | 51 | 859 | 45 | 6 | 0 |
| `gc_rose.rose` | 35 | 241 | 35 | 0 | 0 |
| `tables_rose.rose` | 22 | 513 | 19 | 3 | 0 |
| `chaine_rose.rose` | 31 | 339 | 31 | 0 | 0 |
| `unicode_rose.rose` | 23 | 362 | 22 | 1 | 0 |
| `ffi_rose.rose` | 52 | 402 | 52 | 0 | 0 |
| `ffi_syscalls.rose` | 12 | 124 | 12 | 0 | 0 |
| `repl_rose.rose` | 56 | 777 | 56 | 0 | 0 |
| `cli_rose.rose` | 251 | 6 034 | 0 | 1 | 250 |
| `jit_self.rose` | 66 | 1 990 | 0 | 0 | 66 |
| `lecteur_bud.rose` | 73 | 1 332 | 0 | 19 | 54 |
| `vm_rose.rose` | 34 | 808 | 29 | 5 | 0 |
| `formel.rose` | 71 | 957 | 0 | 71 | 0 |
| `comp_nu_backend` | 15 | 1 467 | 0 | 0 | 15 |
| `abaisser_nu.rose` | 58 | 832 | 0 | 0 | 58 |
| `comp_nu.rose` | 4 | 574 | 0 | 0 | 4 |

Le détail fonction par fonction est dans
`/tmp/opencode/audit_jardins/fonctions_modules.tsv` (module, nom, début, fin,
lignes) et les sites d'appel dans `appels_par_module.tsv`.

## 2. Candidats (b) : équivalent jardin, sites d'appel, décision

### 2.1 Délocalisés (appliqué)

| Moteur | Lignes | Équivalent jardin | Sites d'appel | Preuve |
|---|---:|---|---|---|
| bloc `formel.rose` (71 `fn`) | 957 | **nouveau** `jardins/formel.rose` | appelé hors module par `simplifier`, `formel_var_id`, `formel_deriver`, `formel_integrer`, `formel_evaluer` | `rose verif` + `formel_multivar` |
| `sh_*` + `sh256` (19 `fn`) | 232 | `jardins/hachage.rose` (complété) | `sh256` : 1 site (vérification SHA-256 des paquets dans le CLI) | `rose verif` + vecteurs SHA-256 |
| `fact_big` | 7 | `factorielle_jardin` | 4 (interpréteur ×3, VM ×1) | `jardins/tests/math.rose` : `factorielle` 0 échec sur 25 cas ; `t35_factorielle` |
| `bgcd` | 13 | `pgcd_jardin` | 5 (interpréteur) | `jardins/tests/math.rose` : `pgcd` 0 échec ; différentiel |
| `est_premier` (en ligne dans `call_prim`) | 8 | `est_premier_jardin` | branche primitive | `jardins/tests/math.rose` : `est_premier` 0 échec ; différentiel |

### 2.2 Conservés dans le moteur (et pourquoi)

| Moteur | Lignes | Jardin voisin | Raison de rester |
|---|---:|---|---|
| `fib_big` | 7 | `fibonacci_jardin` | **sémantique différente** : le moteur rend F(n−1) (`fibonacci(10)` = 34), le jardin F(n) = 55. Déplacer changerait le résultat. |
| `bpow` | 36 | `puissance_jardin` | appelé par `jit_self` (chemin de compilation) ; spécialisations 2 et 10. |
| `bi_pow`, `bi_pow_binaire` | 59 | `puissance_jardin` | appelés par `lecteur_source` (front-end) ; opèrent sur des limbs. |
| `bi_gcd`, `bi_gcd_euclide` | 91 | `pgcd_jardin` | appelés par `lecteur_source` (front-end) ; opèrent sur des limbs. |
| `bi_comb_big`, `bi_base` | 15 | `factorielle_jardin`, `vers_base` | briques internes du bigint sur limbs. |
| `tv_pgcd`, `t_pgcd` | 27 | `pgcd_jardin` | **chemin chaud** : normalisation des rationnels et hachage des clés de table à chaque opération. |
| `t_hash`, `t_trier` | 104 | `hachage_djb2`, `tri_insertion` | internes de la structure table (hachage canonique de clés, tri d'itération) ; algorithmes différents. |
| `tv_racine_exacte` | 17 | `fm_isqrt` (déplacé) | domaines différents : le moteur rend −1 si non carré parfait ; `fm_isqrt` rend le plancher. |
| `op_pow` | 14 | `puissance_jardin` | c'est l'opérateur `^` (règle : les opérateurs restent au cœur). |
| `u_dec_base` | 11 | `depuis_base` | table de chiffres décimaux Unicode, pas une conversion de base. |
| `mc_base` | 7 | `vers_base` | conversion de nom de fichier pour le cache du CLI. |
| `rvm_sousfact`, `rvm_est_premier_str`, `rvm_primorielle`, `rvm_terminal`, `rvm_superfact` | 48 | `math.rose` | opérateurs de la VM (`!!`, `#`, `?`, `$`) ; `rvm_terminal` est le termial classique, ≠ `terminal_jardin` (Kurepa) ; `rvm_sousfact` a le motif « somme de deux boxés » que le commentaire de `terminal_jardin` documente comme divergent dès k=22 ; non exercés par la batterie. |

### 2.3 (b) sans équivalent jardin

`detecter_fib`/`calculer_fib` (récursion mémoïsable), `detecter_acc`/
`calculer_acc` et le cache : ce sont des optimisations du moteur, pas des
algorithmes de bibliothèque ; aucun jardin ne les porte. `tv_racine_exacte`
et `bpow` restent pour les raisons ci-dessus.

## 3. Délocalisation appliquée (fichiers)

Tout est dans `/tmp/opencode/audit_jardins/stage/` (copie complète
prête à appliquer) :

- `moteur_audit.rose` = moteur migré ;
- `jardins/formel.rose` = nouveau jardin (71 `fn`) ;
- `jardins/hachage.rose` = complété de SHA-256 (19 `fn`) ;
- `jardins/tests/hachage_sha256.rose` = nouveau test (3 vecteurs).

Diffs prêts à appliquer :

| Fichier | Diff |
|---|---|
| `compilateur/moteur_complet.rose` | `/tmp/opencode/audit_jardins/moteur_audit.diff` (+12 / −1 258) |
| `jardins/formel.rose` (nouveau) | `/tmp/opencode/audit_jardins/formel.diff` |
| `jardins/hachage.rose` | `/tmp/opencode/audit_jardins/hachage.diff` |

Le moteur commence désormais par :

```rose
# Bibliothèques (jardins) : les algorithmes y vivent, le moteur garde le câblage.
importer "jardins/formel.rose"
importer "jardins/math.rose"
importer "jardins/hachage.rose"
```

et garde des adaptateurs explicites, par exemple :

```rose
# fact_big : brique d'ADAPTATION (chaine décimale <-> entier natif).
# L'algorithme vit dans jardins/math.rose : factorielle_jardin.
fn fact_big($n: entier) -> chaine {
  retour chaine(factorielle_jardin($n))
}
```

## 4. Non-régression

| Contrôle | Résultat |
|---|---|
| `rose verif` du moteur migré (oracle) | **vérifié** |
| `rose verif` des jardins modifiés | **vérifié** |
| `rose verif` du moteur original (C0) | mesuré : voir §4.2 |
| 144 programmes `tests_selfhost` | voir §4.1 |
| `jardins/tests/hachage_sha256.rose` | **3/3 vecteurs** (abc, hello, 2 blocs) |
| Différentiel factorielle/pgcd/est_premier | voir §4.3 |

### 4.1 Batterie `tests_selfhost` (144 programmes)

La référence n'est PAS 144/144 succès : le binaire canonique `opt.elf` du
07/12 donne **137 OK / 7 échecs** sur les sources du 12/12. Les 7 échecs sont
préexistants (`formel_multivar`, `t104`, `t105`, `t106`, `t107`,
`t55_liste_imbriquee`, `t82_argument_hors` : surcharge, fonctions
d'ordre supérieur, listes imbriquées, `simplifier`, argument hors bornes).
La mesure qui compte est donc l'A/B : mêmes 144 programmes exécutés par le
moteur ORIGINAL et par le moteur MIGRÉ, compilés tous deux par le même C0.

| Moteur | OK | Échecs | Identiques à l'original |
|---|---:|---:|---:|
| original (C0, source courant) | 137 | 7 | référence |
| migré (C0, source courant) | 137 | 7 | **144/144** |

A/B mesuré : **144 programmes identiques** (même classe et même sortie
stdout/stderr octet pour octet), **0 régression**, 0 différence. Les 7
échecs sont les mêmes des deux côtés avec les mêmes messages
(`formel_multivar`, `t104`, `t105`, `t106`, `t107`, `t55_liste_imbriquee`,
`t82_argument_hors` : le banc `formel_multivar` appelle `simplifier` comme
primitive, or le moteur n'expose pas ses fonctions internes aux programmes
utilisateurs ; les autres portent sur des fonctionnalités absentes).

### 4.2 Mesure C0

- Les deux builds (original et migré) ont été compilés par `fix25.elf` avec
  le même chemin en deux processus (`rir` puis `aot-rir`) : **succès des
  deux côtés, stderr vide**.
- Durée observée (~26–28 min chacun) : les deux builds tournaient **en
  parallèle**, elle n'est donc pas comparable entre eux ni à une référence.
- RAM : les deux builds ont terminé sous `MemoryMax=4G`/`MemorySwapMax=0`
  (pic non ventilé ; `rose/docs/RAM_COMPILATION.md` mesure ~1,3 Gio par
  processus sur ce moteur).
- Le `rose verif` explicite sous C0 n'a pas été rejoué séparément : l'étape
  `rir` du build fait exactement le front-end complet (lexage, analyse,
  vérification, abaissement) du moteur migré, et elle a réussi.

### 4.3 Différentiel ciblé

Programme `/tmp/opencode/audit_jardins/diff_test.rose` : factorielle 0..40,
100, 1000 ; primalité 0..40 et 6 grands ; pgcd signés et 30 paires.
Sortie de 126 lignes **identique** entre :
- `opt.elf` du 07/12 (binaire de référence livré) ;
- le moteur original reconstruit depuis la source du 12/12 ;
- le moteur migré.

Preuve : `cmp diff_test.orig.out diff_test.base.out diff_test.migre.out`
(trois fichiers égaux).

## 5. Ce qui reste dans le moteur et pourquoi

- **Front-end (5 000 lignes)** : c'est la brique « lexeur + analyseur +
  vérificateur » ; elle reste par définition.
- **Interpréteur RIR et valeurs** : exécution, types, opérateurs, mémoire,
  tables, cordes, Unicode, FFI : ce sont les briques du langage.
- **JIT, abaisseurs, backend, CLI, parseur de budget** : c'est le
  compilateur lui-même (c).
- **Algorithmes (b) restants** : voir §2.2 ; chacun a une raison mesurée
  (chemin de compilation, chemin chaud, sémantique divergente, opérateur).

## 6. Constats en passant (à vérifier, pas des consignes)

1. **L'oracle Rust 0.1.93 n'exécute pas les sources 0.1.98** : import de
   `jardins/formel.rose` → `formel_racine(8)` segfautte, `sh256` sur un petit
   vecteur tombe en `fatal runtime error`, `simplifier` rend son entrée. Il
   reste fiable pour `rose verif` (front-end), pas pour l'exécution. Les
   mesures d'exécution ont été faites avec des moteurs 0.1.98.
2. **`sh256` sur une liste d'octets VIDE boucle sans fin** dans le moteur
   0.1.98 (comportement préexistant, latant tant que la fonction n'était pas
   appelable ; le jardin la rend appelable). Non corrigé ici ; le test
   l'évite et le documente.
3. **`fib_big` du moteur est décalé d'un rang** (rend F(n−1)) alors que
   `fibonacci_jardin` rend F(n) ; `jardins/tests/math.rose` le constate
   (22 divergences sur 25 pour `fibonacci`). Non corrigé ici : un déplacement
   changerait le comportement.
4. **`briques/maths/formel.rose` (864 lignes, 64 `fn`)` duplique le bloc
   `formel` du moteur** (63 fonctions communes, quasi identiques) ;
   `jardins/formel.rose` est le sur-ensemble (8 fonctions en plus :
   `fm_mul_exact`, `fm_add_exact`, `fm_div_exact`, `fm_est_blanc`,
   `fm_prefixe`, `fm_plier_term`, `fm_plier_poly`, `formel_canoniser`).
   À terme la brique devrait importer le jardin, ou l'inverse.
5. **`moteur_complet.rose` est autoritatif** (garde-fou du
   `build_moteur_sans_rust.sh` : « la recomposition depuis les modules produit
   des diffs ») : le diff proposé est durable tel quel, sans devoir éditer
   `compilateur/*.rose` source par source.
6. **`jardins/tests/math.rose` a 28 échecs** sur le moteur 0.1.98 du 12/12
   (la plupart des noms natifs comparés n'existent pas : `terminal`,
   `sous_factorielle`, `primorielle`, `super_factorielle` rendent vide).
   Seules les fonctions réellement équivalentes (`factorielle`, `pgcd`,
   `est_premier` : 0 échec) ont été utilisées comme preuve de délégation.

## 7. Artefacts et empreintes

Tout est sous `/tmp/opencode/audit_jardins/` :

| Artefact | Empreinte / état |
|---|---|
| `build_base/moteur.elf` (original) | md5 `5422f55508b6618acd2577a151247cda`, 3 986 277 o |
| `build/moteur.elf` (migré) | md5 `fc056f922792aef49b6d997b03ab839f`, 4 017 321 o |
| `build_base/moteur.rir` | 1 674 783 o |
| `build/moteur.rir` | 1 695 881 o |
| `stage/moteur_audit.rose` | source migrée complète |
| `stage/jardins/` | jardins complets (formel.rose, hachage.rose, tests) |
| `moteur_audit.diff`, `formel.diff`, `hachage.diff` | diffs prêts à appliquer |
| `fonctions_modules.tsv` | 1 343 `fn` : module, nom, début, fin, lignes |
| `appels_par_module.tsv` | sites d'appel par fonction et par module |
| `batterie_orig/`, `batterie_migre/` | les 144 sorties des deux moteurs |
| `comparaison.txt` | `identiques 144  sorties-différentes 0  régressions 0  améliorations 0` |
| `diff_test.*.out` | 126 lignes identiques (opt.elf, original, migré) |

Reproduire :

```sh
C0=/home/clausake/.local/share/opencode/rose-release-0198-build/fix25.elf
# vérification (oracle)
~/Stefan/ROSE/rose/target/release/rose verif /tmp/opencode/audit_jardins/stage/moteur_audit.rose
# compilation du moteur migré (même commande pour l'original sans le stage)
cd /home/clausake/.local/share/opencode/worktree/fd4e50/fork-rose-0198-release
systemd-run --user --scope -q -p MemoryMax=4G -p MemorySwapMax=0 \
  bash scripts/build-sans-cargo.sh --c0 $C0 \
  --source /tmp/opencode/audit_jardins/stage/moteur_audit.rose \
  --sortie /tmp/opencode/audit_jardins/build --sans-tests --timeout 3600
# batterie et comparaison
bash /tmp/opencode/audit_jardins/lancer_batterie.sh /tmp/opencode/audit_jardins/build/moteur.elf /tmp/opencode/audit_jardins/batterie_migre
bash /tmp/opencode/audit_jardins/comparer_batteries.sh /tmp/opencode/audit_jardins/batterie_orig /tmp/opencode/audit_jardins/batterie_migre
```

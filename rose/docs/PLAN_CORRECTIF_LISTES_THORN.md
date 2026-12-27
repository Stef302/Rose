# Plan correctif « listes » — Thorn / tests_syntaxe.rose (Rose 0.1.98)

**Constat daté : 17/12/2026.** Moteur de test : `/tmp/rose-aarch64-test`
(ELF aarch64 statique, 3 944 589 o, md5 `3a8ecc40497f1d237506baae03541b5c`,
identique à `rose-release-0198-build/fix25.elf`). Comparaisons aussi faites sur
`fix5/fix8b/fix9/fix11/fix12/fix13/fix15/fix16/fix17` et `fix10b` (le binaire
référencé par `rose/target/release/rose`).

## Verdict

**NON VIABLE en l'état, sous les contraintes données** (pas de modification du
moteur, pas de build lourd, test avec le moteur publié). Deux raisons
indépendantes, toutes deux mesurées :

1. `tests_noyau.rose` **ne peut pas** atteindre `REUSSIS=165 / ECHOUES=0` avec
   un moteur publié : il donne `163/2`, et les 2 échecs exigent `cles()`
   corrigé, qui n'existe que dans la **source** du moteur (commit `495ba3a`),
   **sans binaire publié correspondant**.
2. `tests_syntaxe.rose` **bloque** parce que le parseur Thorn est écrit pour une
   sémantique de tables **par référence** (la mutation d'un état passé en
   argument remonte à l'appelant), alors que le moteur G5 documente que
   l'affectation dans une fonction est **LOCALE**. Ce n'est **pas** le bug de
   listes partagées supposé au départ.

Aucun code n'est commité (branche « non viable »). Ce document tient lieu de
plan.

---

## 1. Le cadrage initial (« bug de listes partagées ») est incorrect

`rose/docs/BUG_TESTS_SYNTAXE_0198.md` attribue le blocage de P2 (après P1) aux
listes vides `[""]` qui partageraient leur stockage. Mesure : le blocage a
lieu **déjà sur P1 seul**, sans P2 avant, et la cause n'est le partage de
stockage mais la **sémantique de mutation** du moteur. Repro (moteur publié) :

```rose
importer "thorn/src/analyse.rose"
>> "debut"
$src1 = "théorème identite : pour_tout X : type, X -> X\npreuve\n  par reflexivite\n"
$decls1 = analyser_fichier($src1)   # ← BLOQUE (timeout), P1 seul
>> "fin"
```

Sortie : `debut` puis blocage (exit 124 sous `timeout`). Identique sur fix10b,
fix17 et fix25. Donc ce n'est pas une corruption d'état **entre** programmes.

## 2. Blocage réel n° 1 — `valeurs()` / `cles()` rendent `vide`

```rose
$tab = table()
inserer($tab, 0, "a")
inserer($tab, 1, "b")
$v = valeurs($tab)
>> chaine(type($v))        # → "vide"   (attendu : "liste")
>> chaine($v[0] == "a")    # → vrai
>> chaine($v[0] == "zzz")  # → vrai  ← un `vide` compare égal à TOUT
>> chaine($v[0] == "")     # → vrai
```

Conséquence directe dans Thorn : `syl_lexe` (lexeur.rose) construit les jetons
avec `inserer($tab, $k, $t)` puis `retour valeurs($tab)`. Donc `T["j"]` est
`vide` alors que `T["n"]` vaut le bon nombre de jetons (mesuré : `T["n"]=14`,
`T["j"]` type `vide`). `syl_brut` fait `S["j"][$p]` sur un `vide` → `syl_courant`
rend toujours `""`.

`longueur()` sur un champ-table contenant une liste lève aussi
`« longueur: une liste, une chaîne ou une table est attendue, reçu ? »` ;
l'indexation directe `$tab["j"][0]`, elle, fonctionne. Tout correctif doit
donc éviter `longueur($T["j"])`.

**État du correctif moteur.** La source `compilateur/moteur_complet.rose`
branches bien `cles()`/`valeurs()` dans `call_prim` (l. 8123‑8159, commit
`495ba3a` « cles()/valeurs() rendaient une liste vide »). **Aucun binaire publié
ne contient ce correctif** : mesuré `type(valeurs(table)) == "vide"` sur fix5,
fix8b, fix9, fix11, fix12, fix13, fix15, fix16, fix17, fix10b **et** fix25 ;
fix18→fix24 sont des ELF de 0 o (builds échoués). Il faudrait **rebuilder** le
moteur depuis la source — ce que la consigne « pas de build lourd » exclut.

## 3. Blocage réel n° 2 — mutation locale = LOCALE (sémantique G5 voulue)

Le moteur documente lui-même ce comportement (`compilateur/moteur_complet.rose`
l. 5539‑5540, à propos de `$mc_trace_buf`) :

> « Liste globale (et non chaîne) : sous le backend G5 une affectation dans une
> fonction est LOCALE, alors que `joindre` mute bien la liste globale. »

Mesure (moteur publié) — un helper qui mutue son argument ne remonte pas à
l'appelant :

```rose
fn avance($S) { inserer($S, "p", $S["p"] + 1) }
fn boucle($S, $n) {
  $iter = 0
  tant_que ($S["p"] < $n) {
    $iter = $iter + 1
    si ($iter > 50) { >> "BOUCLE INFINIE"; retour $iter }
    avance($S)                       # ← ne modifie PAS le $S de l'appelant
  }
  >> "terminee"; retour $iter
}
$S = table(); inserer($S, "p", 0)
boucle($S, 5)                        # → « BOUCLE INFINIE »
```

C'est exactement la structure de `analyser_fichier` / `syl_tactiques` :
`syl_avance(S)` fait `inserer(S, "p", S["p"] + 1)` ; comme la mutation ne
remonte pas, `S["p"]` reste à 0 dans la boucle de l'appelant → `S["p"] < S["n"]`
reste vrai indéfiniment. **C'est le hang.**

À ne pas confondre avec `joindre` : `joindre($l, $x)` **mute bien** la liste en
place, même dans une fonction (mesuré : `$a = ["x"]`, `joindre($a,"y")` →
`longueur` 1→2, `$a[1]="y"`). Mais c'est justement le mécanisme du bug de
partage : toutes les listes sémant `[""]` partagent leur stockage, donc un
`joindre` sur l'une affecte les autres (voir `BUG_LISTES_PARTAGEES_0198.md`).

## 4. La voie de contournement EXISTE — sémantique-valeur (déjà prouvée par noyau)

Le motif « thread de l'état par valeur de retour » **fonctionne** sur le moteur
publié (mesuré : la boucle termine, `p` atteint `n`) :

```rose
fn avance($S) { retour inserer($S, "p", $S["p"] + 1) }
fn boucle($S, $n) {
  $iter = 0
  tant_que ($S["p"] < $n) { $iter = $iter + 1; $S = avance($S) }
  >> "terminee iter=" + chaine($iter); retour $iter
}
```

C'est précisément la restructuration déjà appliquée à `thorn/src/noyau.rose`
par le commit `7bba34c` (environnements d'alpha-équivalence passés de listes à
chaînes immuables ; état threadé par valeurs de retour, accès défensifs via
`type()`/`cle_existe()`). C'est la raison pour laquelle `tests_noyau` atteint
163/165 alors que `tests_syntaxe` bloque : **noyau a été porté en
sémantique-valeur, analyse/lexeur non.**

Deux faits complémentaires mesurés qui bornent la réécriture :

- Les **littéraux de liste** de tables sont indépendants et comparables :
  `$l1 = [mk("r")]`, `$l2 = [mk("r")]` → `$l1 == $l2` rend `vrai`,
  `$l1[0]["nom"] == "r"` rend `vrai`. Le fichier de test peut donc construire
  ses valeurs attendues avec des littéraux au lieu de `valeurs($pr1)`.
- En revanche ` $l = joindre($l, "a") ` (affectation de la valeur de retour de
  `joindre`) lève `« Impossible d'affecter une valeur sans type »`, et
  `$l: liste<chaine> = []` lève `« Variable 'l' utilisée sans valeur »`. La
  construction **incrémentale** de liste par affectation est donc bloquée par le
  système de types ; il faut passer par des littéraux ou `joindre` en instruction
  nue sur une liste non partagée.

## 5. Ce qu'il faudrait pour débloquer (options)

### Option A — Rebuilder le moteur depuis la source corrigée
Rebuilder `compilateur/moteur_complet.rose` (qui contient déjà le fix
`cles()`/`valeurs()` de `495ba3a`) en un ELF aarch64 publié.
- **Résout** : blocage n° 1 (`valeurs`/`cles`) et les 2 échecs « contexte table »
  de `tests_noyau` → `165/0` redevient atteignable.
- **Ne résout PAS** : blocage n° 2. La source serialize les tables en chaînes
  (`tab_set` rend une nouvelle chaîne, l. 6522) ; la sémantique « affectation
  locale = LOCALE » est structurelle. `analyser_fichier` bloquerait quand même.
- **Coût** : build (exclu par la consigne « pas de build lourd ») + il faudrait
  en plus une correction de sémantique des tables-références, donc un nouveau
  correctif moteur — or la consigne interdit de toucher au moteur.

### Option B — Réécriture Thorn en sémantique-valeur (miroir de `7bba34c`)
Porter `thorn/src/analyse.rose` + `thorn/src/lexeur.rose` (et le cas échéant
`thorn/tests_syntaxe.rose`) au même style que `noyau.rose` :
1. **Threader l'état `S` par valeur de retour** : chaque fonction qui fait
   avancer le parseur (`syl_avance`, `syl_attend`, `syl_expr`, `syl_app`,
   `syl_atom`, `syl_lieurs`, `syl_lambda`, `syl_pi`, `syl_existe`,
   `syl_tactique_*`, `syl_tactiques`, `syl_preuve`, `syl_declaration`,
   `analyser_source`, `analyser_fichier`) rend le nouvel `S` ; les appelants font
   `S = f(S)`. Les fonctions qui rendent un **terme** en plus de l'état stockent
   le terme dans `S` (ex. `S["v"]`) et rendent `S` (Rose n'a qu'un seul retour).
2. **Supprimer tout `valeurs()`/`cles()`** : construire les listes de jetons /
   de déclarations par **littéraux** ou accumulation `joindre` sur des listes non
   partagées ; lire les champs via `type()`/`cle_existe()` (défensif, comme
   `noy_champ`/`noy_champ_liste`).
3. **`tests_syntaxe.rose`** : remplacer `valeurs($pr1)`… par des littéraux
   (`[mk_par("reflexivite")]`, …) — les littéraux de tables sont indépendants et
   comparables (mesuré, §4).
- **Résout** : le hang de `tests_syntaxe` (P1‑P8) **sans toucher au moteur**.
- **Coût / risque** : ~25 fonctions à retravailler dans `analyse.rose`, chacune
  avec un risque de régression subtil ; à valider au fur et à mesure par
  `verif` + petits fichiers (pas de build). Gain possible mais chantier long.
- **Ne résout PAS** seul `tests_noyau 165/0` (les 2 échecs « contexte table »
  dépendent de `cles()` côté moteur → restent à 163/2 sans Option A).

### Option C — Attendre un moteur Rose corrigeant les deux
Un moteur où (a) `cles()`/`valeurs()` rendent une vraie liste **et** (b) les
tables sont des références mutables (mutation visible par l'appelant). C'est la
seule voie qui rende `tests_syntaxe` **et** `tests_noyau 165/0` verts sans
réécriture Thorn. Hors de portée immédiate.

## 6. Recommandation

Sous les contraintes actuelles (moteur publié figé, pas de build, pas de
modification moteur) : **ne pas tenter de commit de code**. Le prérequis
« `tests_noyau` = 165/0 » est **inatteignable** (blocage moteur, §2/§5‑A), donc
l'objectif global tel qu'énoncé ne peut pas être rempli.

Si l'objectif est restreint à « `tests_syntaxe` tourne P1‑P8 sans bloquer »,
alors la seule voie est l'**Option B** (réécriture sémantique-valeur de
`analyse.rose`/`lexeur.rose`, calquée sur `noyau.rose`/`7bba34c`). C'est
faisable (motif prouvé, §4) mais long et risqué ; à lancer en connaissance de
cause, sachant que `tests_noyau` restera à 163/2 tant que le moteur ne sera pas
rebuildé.

## 7. Preuves (repros minimales, toutes sur `/tmp/rose-aarch64-test`)

| # | Affirmation | Repro | Résultat mesuré |
|---|-------------|-------|-----------------|
| P1 | `valeurs()` rend `vide` | `type(valeurs(table{a,b}))` | `"vide"` |
| P2 | un `vide` compare égal à tout | `$v[0]=="a"`, `=="zzz"`, `==""` | `vrai`, `vrai`, `vrai` |
| P3 | `T["j"]` vide mais `T["n"]` correct | `lexer_table(src)` | `T["n"]=14`, `type(T["j"])="vide"` |
| P4 | mutation d'arg fonction = locale | helper `inserer($S,…)` + boucle | `BOUCLE INFINIE` |
| P5 | thread par retour fonctionne | `fn f($S){retour inserer($S,…)}` + `$S=f($S)` | boucle termine, `p=n` |
| P6 | `joindre` mute en place | `$a=["x"]; joindre($a,"y")` | `len 1→2`, `$a[1]="y"` |
| P7 | littéraux de tables indépendants | `[mk("r")] == [mk("r")]` | `vrai` |
| P8 | affectation `joindre` bloquée par types | `$l = joindre($l,"a")` | `Impossible d'affecter une valeur sans type` |
| P9 | `analyser_fichier` bloque (P1 seul) | `analyser_fichier(src1)` | timeout (exit 124) |
| P10 | aucun moteur publié n'a le fix `valeurs` | fix5…fix17, fix10b, fix25 | `vide` partout |
| P11 | `tests_noyau` = 163/2 | `rose thorn/tests_noyau.rose` | `REUSSIS=163 ECHOUES=2` (échecs « contexte table », exigent `cles()`) |
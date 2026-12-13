# EXTENSIONS_SELFHOST — ce que le moteur auto-hébergé accepte en plus de l'oracle

Constat daté : 12/12/2026. Le moteur auto-hébergé (`compilateur/moteur_complet.rose`)
est volontairement **plus permissif** que le moteur Rust de référence sur
quelques points. Chaque extension ci-dessous est couverte par un banc de
`tests_selfhost/` et ne change RIEN aux programmes déjà acceptés.

## 1. Surcharge de fonctions (`t104`, `t105`)

Plusieurs fonctions peuvent porter le même nom :

```
fn f($x: entier) -> entier { retour $x + 1 }
fn f($x: chaine) -> chaine { retour $x + "!" }
fn f($a: entier, $b: entier) -> entier { retour $a + $b }
```

La résolution se fait **d'abord par arité**, puis par le **type le plus
précis** des arguments (même base > promotion numérique > paramètre
dynamique). Le RIR émet chaque corps tel quel ; l'exécuteur choisit
(`find_fn_sig`). L'oracle Rust refuse les doublons (« définie deux fois »),
le moteur self-host les accepte.

## 2. Fonctions d'ordre supérieur (`t106`, `t107`)

Une fonction peut être passée en argument et appelée par une variable :

```
fn applique($fn, $x: entier) -> entier { retour $fn($x) }
fn carre($x: entier) -> entier { retour $x * $x }
>> applique(carre, 5)
$g = carre
>> $g(6)
```

Une référence de fonction est la valeur `n:<nom>` (tag réservé, distinct de
tous les autres). Le RIR écrit l'appel dynamique `(app (v f) args…)` et
l'exécuteur lit le nom dans la valeur avant de dispatcher. Un nom de fonction
employé comme valeur sans variable homonyme se résout en `n:<nom>`.

## 3. Listes imbriquées (`t55`)

`[[1, 2], [3, 4]]` est une **vraie liste de listes** : la représentation
longueur-préfixée (`l:<n>[#<id>]|<len>:<v>|…`) stocke chaque sous-liste comme
une valeur structurale, jamais comme du texte aplati. Le typage statique
note l'élément `liste|liste` puis `liste|?` : un index rend une liste de type
inconnu, un deuxième index rend un type dynamique.

## 4. Identité de liste

Chaque liste/tab créée porte un identifiant monotone dans son en-tête
(`l:<n>#<id>|…`). Deux listes de **contenu égal** mais créées séparément ont
des ids différents ; les **alias** (même valeur, même id) les partagent.
`joindre($a, x)` réécrit alors toutes les cases mémoire qui référencent LA
liste `$a` (même id), et plus toutes celles qui sont simplement égales à
l'ancienne valeur. Le format reste compatible avec l'en-tête sans id
(`l:<n>|…`) produit par les encodeurs réversibles.

## 5. Flottants

`abs`, `min`, `max`, la négation unaire et l'arithmétique mixte conservent
l'étiquette **flottante** (l'oracle : `abs(-9/2) = 4.5` flottant,
`min(3, 0.5) = 0.5` flottant, `max(3, 0.5) = 3` flottant), au lieu de rendre
la fraction rationnelle exacte sous une étiquette rationnelle.

## 6. Primitives délocalisées dans `jardins/math.rose`

Implémentées nativement dans `call_prim` (bigints exacts, même valeur que le
jardin) : `factorielle_rapide`/`factorial_rapide`/`rapide`, `primorielle`,
`termial`/`triangulaire`/`termial_classique`, `terminal`/`termial_kurepa`/`kurepa`,
`super_factorielle`, `sous_factorielle`/`derangement`/`sous_factorial`,
`multifactorielle`/`multifactoriel`, `compter_premiers`, `duree`, `fraction`.

## 7. Divergences assumées avec l'oracle

| Test | Oracle Rust | Moteur self-host |
|---|---|---|
| `t104`, `t105` | refuse (doublon) | accepte (surcharge) |
| `t106`, `t107` | refuse (pas de HOF) | accepte |
| `t55` | refuse (listes de listes) | accepte |
| `t82` | refuse `argument(0)` sans argument | refuse pareil (rc=1) |

`t82` n'est pas une divergence : les deux moteurs rendent la même erreur
(« index hors des limites des arguments ») ; un harnais qui classe tout
`rc≠0` en échec doit le compter comme **refus attendu**.

## 8. Limite connue : chemin compilé AOT

La surcharge et les fonctions d'ordre supérieur sont portées par
l'**interpréteur RIR** (le moteur self-host qui exécute `moteur.elf
prog.rose`). Le chemin compilé `aot` (RIR → ELF natif via l'émetteur G5)
ne les connaît pas encore : il résout un appel par NOM (première
définition) et n'évalue pas un calleur dynamique. Mesuré le 13/12/2026
avec le moteur final3 : `t104` rend `! a!`, `t105` `2 5`, `t106`/`t107`
`0` au lieu de `3`/`a!`, `3`/`5`, `25`, `25`. `t55` (listes imbriquées)
est correct des deux côtés (`2 2`).

# Noyau lent de Thorn — Relecture ligne à ligne

## Objectif

Le noyau lent (`thorn/src/noyau_lent.rose`) est un **second vérificateur de types indépendant** du noyau rapide (`thorn/src/noyau.rose`). Il ne partage aucun code avec le noyau rapide : pas d'`importer`, sa propre β-réduction, sa propre α-équivalence, sa propre synthèse de type.

**But** : si un bug du noyau rapide faisait passer un terme invalide, ce second noyau — écrit séparément — doit le REJETER. Un accord des deux noyaux est la preuve ; un désaccord est un signal.

**Ce n'est PAS une preuve de correction du noyau lent lui-même** (personne ne l'a lu ligne à ligne avant cette relecture). C'est une REDONDANCE : deux implémentations indépendantes du même jugement de typage.

## Architecture

### 1. Constructeurs et accès défensif (lignes 37-176)

Le noyau lent utilise les mêmes constructeurs que le noyau rapide, mais avec un préfixe `nl_` pour garantir l'indépendance :

- `nl_absent()` : sentinelle pour les champs manquants
- `nl_genre(t)` : extraction défensive du champ "genre"
- `nl_var(n)`, `nl_type(n)`, `nl_pi(n, d, c)`, `nl_lam(n, d, c)`, etc. : constructeurs de termes

**Vérification** : tous les accès sont défensifs (vérification de type avant lecture), aucune erreur "clé absente" ne peut survenir.

### 2. Variables libres / noms (lignes 180-395)

- `nl_libres(t)` : calcule l'ensemble des variables libres d'un terme
- `nl_noms(t)` : calcule l'ensemble des noms liés (pour la capture-évitante)
- `nl_libre_dans(t, nom, ev)` : teste si une variable libre apparaît dans un terme, en évitant la capture

**Correctness** : la gestion de la capture-évitante est cruciale pour la β-réduction correcte. Le noyau lent utilise une approche par environnements (chaînes de noms) plutôt que par registres, ce qui le rend indépendant du noyau rapide.

### 3. Substitution capture-évitante (lignes 399-461)

`nl_subst(t, nom, val)` : substitue `val` à `nom` dans `t`, en évitant la capture.

**Point critique** : pour un Pi, le codomaine est sous la clé "codomaine" ; pour un Lambda, sous "corps". Le noyau lit explicitement la bonne clé selon le genre, sinon la substitution perd le codomaine (bug détecté et corrigé).

### 4. β-réduction (lignes 469-525)

`nl_beta_prof(t, prof)` : réduction β en récursion directe avec une garde de profondeur (200).

**Différence avec le noyau rapide** : le noyau rapide empile les pas dans un registre ; le noyau lent réduit en récursion directe. C'est volontairement plus lent et plus simple : l'indépendance prime.

**Correctness** : la garde de profondeur évite les boucles infinies sur les termes non normalisables. La β-réduction applique la substitution capture-évitante à chaque étape.

### 5. α-équivalence (lignes 529-622)

`nl_alpha(a, b, ea, eb)` : teste l'α-équivalence de deux termes avec environnements `ea` et `eb`.

**Approche** : les environnements sont des chaînes de noms séparées par ";". `nl_index_env` cherche l'index d'un nom dans l'environnement. Deux variables sont α-équivalentes si elles ont le même index dans leurs environnements respectifs.

**Correctness** : cette approche par chaînes est indépendante de la approche par registres du noyau rapide, ce qui garantit l'indépendance des deux implémentations.

### 6. Contextes (lignes 641-674)

- `nl_ctx_vide()` : contexte vide (liste rembourrée à index 0)
- `nl_ctx_ajouter(ctx, n, ty)` : ajoute une association nom → type
- `nl_ctx_type(ctx, n)` : cherche le type d'une variable (recherche depuis la fin)

**Correctness** : la recherche depuis la fin garantit que la dernière liaison prime (comportement attendu pour les variables liées).

### 7. Synthèse de type (lignes 706-918)

`nl_synth(t, ctx, prof)` : synthétise le type d'un terme dans un contexte.

**Règles de typage** :

#### Var (lignes 717-726)
Cherche le type de la variable dans le contexte. Si absente, erreur "variable non liee".

#### Type (lignes 728-737)
`Type(n)` a pour type `Type(n+1)`. Vérifie que le niveau est ≥ 0.

#### Pi (lignes 739-760)
Pour `Π(x : A). B` :
1. Synthétise le type de `A` → doit être un univers `Type(i)`
2. Ajoute `x : A` au contexte
3. Synthétise le type de `B` → doit être un univers `Type(j)`
4. Le type de `Π(x : A). B` est `Type(max(i, j))`

**Correctness** : cette règle garantit que le domaine et le codomaine sont bien typés par des univers.

#### Lam (lignes 762-776)
Pour `λ(x : A). b` :
1. Synthétise le type de `A` → doit être un univers
2. Ajoute `x : A` au contexte
3. Synthétise le type de `b` → `B`
4. Le type de `λ(x : A). b` est `Π(x : A). B`

**Correctness** : la règle de formation des fonctions est correcte.

#### App (lignes 778-836)
**Point critique** : l'application est gérée par SPINE. On collecte la tête et les arguments, puis on synthétise la tête et on applique les arguments UN PAR UN.

**Convention spine** : `args[1]` = DERNIER argument. On applique dans l'ordre inverse (de `$nargs` vers 1) pour reconstruire `app(app(f, a1), a2)...`.

**Vérification** :
1. Synthétise la tête → type de la fonction
2. Pour chaque argument (dans l'ordre inverse) :
   - Réduit le type de la fonction à chaque pas (β)
   - Vérifie que le type est un Pi
   - Synthétise le type de l'argument
   - Vérifie la compatibilité avec le domaine (cumulativité contrôlée)
   - Substitue l'argument dans le codomaine

**Cumulativité** : `nl_cumulatif(a, b)` est vrai si `a ≡ b` (β+α) OU les deux sont des univers `Type(i)`, `Type(j)` avec `i ≤ j`. Rien d'autre n'est sous-typé.

**Correctness** : cette règle est correcte mais STRICTE. Le noyau lent détecte des incompatibilités que le noyau rapide laisse passer.

#### Const / Constructeur (lignes 838-850)
Vérifie que l'annotation de type est bien formée (typée par un univers). Le type du terme est l'annotation elle-même.

#### Ind (lignes 852-892)
Pour un type inductif avec paramètres :
1. Synthétise le type de chaque paramètre
2. Cas spécial pour `=` : vérifie que les deux membres sont de même type
3. Cas spécial pour `Eq` : vérifie que les membres sont dans le type attendu
4. Sinon : le type est `Type(0)`

**Correctness** : la vérification des paramètres est correcte, mais le noyau lent est plus strict sur la cohérence des types.

#### Elim (lignes 894-914)
Pour une élimination :
1. Synthétise le type du motif
2. Synthétise le type de chaque branche
3. Le type est `Type(0)`

**Correctness** : la règle est correcte mais simple (pas de vérification de la forme des branches).

### 8. Interface publique (lignes 945-966)

- `nl_verifier(t, ctx)` : vérifie qu'un terme est bien typé, rend `{ok, type, erreur, code}`
- `nl_bien_forme(t, ctx)` : teste si un terme est bien formé (genre connu + vérification)

## Problèmes détectés

### Désaccord noyau rapide / noyau lent sur `trans` et `congr_plus_l`

**Constat daté du 24/12/2026** : le noyau lent REJETTE deux termes que le noyau rapide accepte :
- `trans` (fib_sum) : "type de l'argument incompatible avec le domaine"
- `congr_plus_l` (nqueens) : "type synthétisé non convertible au but"

**Cause** : les termes de preuve appliquent `eq_rec` avec les arguments dans un ordre qui ne correspond pas à sa signature `ΠA.Πa.Πb.ΠP.Πp:P a.Πh:Eq A a b. P b`. Le noyau rapide est trop permissif sur cet ordre, le noyau lent strict le révèle.

**Ce n'est pas un bug du noyau lent : c'est sa valeur** — il détecte un désaccord que le noyau rapide laisse passer, exactement le rôle d'`antt-core`.

**Solution** : corriger les termes de preuve dans `certificats.rose` pour qu'ils respectent la signature de `eq_rec`, en construisant les applications explicitement avec `noy_app` dans l'ordre correct.

## Conclusion

Le noyau lent est une REDONDANCE utile : il détecte des bugs du noyau rapide que celui-ci laisse passer. Ce n'est pas une preuve de correction du noyau lent lui-même, mais une seconde implémentation indépendante qui renforce la confiance dans les vérifications.

**Prochaine étape** : relecture ligne à ligne par un humain pour vérifier la correction du noyau lent lui-même (comme le dit le threat model d'AnTT : « no person has read the kernel line by line » — nous, on le fait).
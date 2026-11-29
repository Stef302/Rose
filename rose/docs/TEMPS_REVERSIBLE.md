# TEMPS_REVERSIBLE.md — interroger un état ancien sans rejouer le programme

**Constat daté : 29/11/2026.** Ce document décrit la troisième brique de
réversibilité de Rose, en **Rose pur** : aucun `.rs`, aucune modification de
`rose/src/`. Elle complète `LANGAGE_REVERSIBLE.md` (journal de versions) et
`INVERSES_REVERSIBLES.md` (inverses explicites).

## 0. Affirmation

**Rose est un langage de programmation réversible.** Au sens où, sur l'état
observable `E = (mémoire du programme, octets des fichiers suivis)` :

- toute opération instrumentée possède un inverse explicite (`inv(i)`), et
  rejouer la trace en sens restaure `E₀` octet pour octet ;
- un journal de versions fournit un filet de sécurité indépendant ;
- **un état passé peut être interrogé à tout moment, à un index quelconque,
  sans rejouer le programme ni ses inverses** (ce document).

Ce que cela couvre : les affectations, les accumulations `+k` / `−k` sur
entiers exacts, `joindre`/`inserer`/`supprimer` sur listes taguées, les
fichiers suivis (restauration octet-exacte), les marqueurs de `si` et de
boucle. Ce que cela **ne couvre pas** (limites mesurées, documentées dans
`INVERSES_REVERSIBLES.md`) : les effets de bord produits dans une fonction
auxiliaire appelée depuis le principal (la trace est locale au cadre), les
opérations non injectives autres que celles dont l'inverse porte l'ancienne
valeur, et les E/S non déclarées (refusées, rc=3).

## 1. Problème résolu

Dans `inverses.rose`, le code `A|slot|ancien` porte l'ancienne valeur et
`P|slot|k` / `M|slot|k` portent un delta. Ces valeurs sont donc **déjà dans la
trace**, mais pour lire `x` il y a 5 changements il fallait exécuter les
inverses depuis la fin. De même, le journal de `reversible.rose` contient
toutes les versions, mais il fallait dépiler jusqu'à la bonne.

`temps.rose` ajoute un **index temporel** : chaque changement est daté au
moment où il se produit dans une trace de valeurs autodélimitée (le *chrono*).
Lire l'état à l'indice `t` devient un accès indexé, en temps constant après
décodage, sans appel à `inv_executer` ni à `inv_appliquer_code`. La seule
arithmétique utilisée est l'addition/soustraction **vers l'avant** des deltas
(`inv_additionner` / `inv_soustraire` de `inverses.rose`), jamais
l'application d'un inverse.

Point sémantique important : un code `A` ne porte que **l'ancienne** valeur.
Il ne peut donc pas être projeté vers l'avant tout seul ; c'est précisément
pour cela que la nouvelle valeur est notée dans le chrono au moment du
changement. Un code `P`/`M`, lui, est un delta réversible dans les deux sens
et peut être projeté (`tmp_chrono_depuis_deltas`).

## 2. Représentations

| Nom | Forme | Signification |
|---|---|---|
| valeur | chaîne taguée `i:42`, `s:texte`, `l:0|` | voir `inverses.rose` |
| chrono | `rev_enc(["", v₀, v₁, …, v_N])` | `v_t` = valeur après `t` changements |
| journal | pile `rev_pousse_txt` de `rev_encoder(["", v], [""])` | un snapshot avant chaque changement + un initial |
| variable | `["", nom, journal, chrono, inv]` | liste<chaine> à sentinelle, les deux mécanismes ensemble |

Toutes les fonctions sont **pures** : elles reçoivent les données et rendent
de nouvelles valeurs. `tmp_changer` rend un nouvel objet ; l'appelant
l'affecte (`$x = tmp_changer_delta($x, 1, "3")`). C'est la règle G5 du moteur
auto-hébergé.

## 3. API

| Fonction | Signature | Rôle |
|---|---|---|
| `tmp_trace` | `(v₀) -> chaine` | chrono initial, indice 0 = `v₀` |
| `tmp_noter` | `(chrono, v) -> chaine` | ajoute une valeur datée |
| `tmp_journal_pousser` | `(pile, v) -> chaine` | empile un snapshot de `v` |
| `tmp_variable` | `(nom, v₀) -> liste<chaine>` | crée l'objet variable |
| `tmp_changer` | `(variable, nv, code) -> liste<chaine>` | note un changement dans les 3 structures |
| `tmp_changer_delta` | `(variable, slot, delta) -> liste<chaine>` | changement `+delta` avec code `P` |
| **`inv_etat_a`** | `(chrono, index) -> chaine` | **état à l'index donné, sans exécuter les inverses** |
| `tmp_etat_journal` | `(pile, pas) -> chaine` | même état, par le journal |
| **`rev_etat`** | `(variable, pas) -> chaine` | **valeur il y a `pas` changements, vérifiée sur les deux mécanismes** |
| **`inv_historique`** | `(variable) -> liste<chaine>` | **toutes les valeurs successives** |
| **`inv_est_avant`** | `(chrono, index, variable, valeur) -> booleen` | **prédicat de vérification** |
| `tmp_accord` | `(variable, pas) -> booleen` | vrai si journal et chrono concordent |
| `tmp_changements` | `(variable) -> entier` | nombre de changements |
| `tmp_valeur_courante` | `(variable) -> chaine` | dernière valeur |
| `tmp_chrono_depuis_deltas` | `(inv, ancre) -> chaine` | projette une trace de deltas en chrono |

Conventions :

- `index` = indice temporel, `0` = état initial, `N` = état après `N`
  changements. Un index hors bornes rend `""`.
- `pas` = nombre de changements remontés ; `pas = 1` est l'état juste avant
  le dernier changement, `pas = N` l'état initial. `pas < 1` ou `pas > N`
  rend `""`.
- `rev_etat` rend `""` en cas de désaccord journal/trace : jamais une valeur
  fausse. `tmp_accord` permet de tester explicitement l'accord.
- `inv_est_avant` accepte `15` (entier décimal) ou `i:15` (valeur taguée).

## 4. Sémantique formelle

Soit `v_t` la valeur après `t` changements, et `T` le chrono.

```
inv_etat_a(T, t) = T[t]                  (accès direct, 0 ≤ t ≤ N)
rev_etat(V, p)   = inv_etat_a(V.chrono, N − p)
                 = tmp_etat_journal(V.journal, p)        quand les deux
                                                        s'accordent
inv_historique(V) = [v₀, v₁, …, v_N]     (liste à sentinelle)
inv_est_avant(T, t, nom, a) = (inv_etat_a(T, t) == tag(a))
```

Le journal contient `N+1` snapshots : `s₀` (initial), `s₁` (après 1), …,
`s_(N−1)`. Le sommet après `N` changements est donc `s_(N−1) = v_(N−1)`,
ce qui donne exactement `pas = 1`; dépiler `pas−1` fois donne `v_(N−pas)`.

Propriété d'accord, vérifiée sur les 10 pas de la variable de test :

```
∀p ∈ [1..N],  tmp_etat_journal(journal, p) == inv_etat_a(chrono, N − p)
```

## 5. Intégration au moteur

`briques/reversible/patcher_temps.py` (idempotent, Rose pur + Python hors
moteur) insère la bibliothèque dans `compilateur/moteur_complet.rose` après
le patch inverses et ajoute les signatures dans `lsrc_std_sig` :

```
si ($nom == "inv_etat_a" ou $nom == "rev_etat") { retour "chaine|tout,entier" }
si ($nom == "inv_historique") { retour "liste|tout" }
si ($nom == "inv_est_avant") { retour "booleen|tout,entier,tout,tout" }
```

Les fonctions restent définies en source (les signatures ne sont qu'une
filet pour le vérificateur du moteur). Aucun `.rs` n'est touché. Ne pas
appeler `build_moteur_sans_rust.sh` après le patch : il régénérerait le
source et écraserait les deux patches.

## 6. Preuves mesurées

Commandes et sorties réelles (oracle Rust `rose 0.1.73`, worktree `v33temps`) :

```
rose verif briques/reversible/temps.rose        -> vérifié
rose verif briques/tests_temps.rose             -> vérifié
rose verif briques/reversible/exemple_temps.rose -> vérifié
rose briques/tests_temps.rose                  -> TEMPS : 43/43 cas réussis
```

Démo (`rose briques/reversible/exemple_temps.rose`), variable `x` qui change
10 fois de `+3` :

```
Rose est un langage de programmation réversible.
Historique complet de x (indice 0 = initial) :
[, i:0, i:3, i:6, i:9, i:12, i:15, i:18, i:21, i:24, i:27, i:30]
État ancien précis — il y a 5 changements (indice de trace 5) :
i:15
État ancien vérifié sur les DEUX mécanismes (pas 5) :
i:15
Accord journal/trace : vrai
Prédicat inv_est_avant(trace, 5, x, 15) : vrai
```

Interrogations demandées aux pas 1, 5, 9, 10 (sortie de test) :

```
OK rev-etat-pas1   -> i:27
OK rev-etat-pas5   -> i:15
OK rev-etat-pas9   -> i:3
OK rev-etat-pas10  -> i:0
```

Autres contrôles :

- moteur self-hosté (ELF C0) : `/tmp/opencode/v33temps_build/moteur_complet_final.elf`
  (3 717 796 octets, md5 `a1aa3937c10c4f20bee4b4d6f69a3c88`) compilé depuis le
  source patché par `C0_new.elf` sous `flock -x /tmp/opencode/c0-build.lock` et
  garde-fou 12 Go ; `elf briques/reversible/tests_temps_inline.rose` -> `43`
  (les 43 cas, bibliothèques fournies en source car l'ELF n'expose pas ses
  fonctions internes au programme utilisateur, et n'imprime pas `afficher`) ;
- parité self-host : `tests=141  CONFORMES=139  DIVERGENTS=0  BLOQUES=2`,
  verdict `0 cas où Rose self-hosté se trompe sur un programme que Rust accepte` ;
- point fixe : `rose rir compilateur/emetteur.rose` × 2 -> `b3ed9262dd54776a6dbd07bc12368d0e` deux fois ;
- PE structurel (émetteur Rose pur) : `PE STRUCTUREL VALIDE : machine=0xaa64 optional=0x020b sections=.text,.data,.pdata` ;
- `rose verif compilateur/moteur_complet.rose` reste **bloqué par un défaut
  préexistant et indépendant** de ce chantier : l'oracle Rust 0.1.73 ne
  connaît pas `lire_octets` (`Fonction 'lire_octets' inconnue`, ligne ~5840),
  y compris sur le source non patché. Le moteur auto-hébergé, lui, compile et
  exécute ce source.

### Limite G5 rencontrée et corrigée

Le moteur auto-hébergé utilise des slots **globaux par nom** : un compteur
d'appel nommé `$k` écrasait le paramètre `$k` de `inv_additionner($v, $k)`, ce
qui rendait tous les changements égaux à `i:0` dans l'ELF, alors que l'oracle
Rust donnait `i:3 … i:30`. Les compteurs ont été renommés (`$compteur` dans
les tests et la démo, `$ct` dans `tmp_chrono_depuis_deltas`) ; mesure après
correction : **43/43 sur l'ELF**. C'est une contrainte du moteur G5, pas de
la sémantique du temps réversible.

## 7. Fichiers

- `briques/reversible/temps.rose` — bibliothèque Rose pur ;
- `briques/tests_temps.rose` — 43 cas ;
- `briques/reversible/exemple_temps.rose` — démo historique + état ancien ;
- `briques/reversible/tests_temps_inline.rose` — 43 cas pour l'ELF self-host ;
- `briques/reversible/valider_temps.sh` — protocole complet (verif, 43/43,
  démo, ELF, PE, point fixe, parité 141) ;
- `briques/reversible/patcher_temps.py` — intégration au moteur ;
- `compilateur/moteur_complet.rose` — moteur patché (patch marqué `PATCH TEMPS`).

## 8. Verdict du protocole

`bash briques/reversible/valider_temps.sh` -> **VERDICT : OK** (11 contrôles
PASS, 0 BLOQUÉ), rc=0, le 29/11/2026. Le rapport complet est conservé dans
`/tmp/opencode/v33temps_build/validation_finale.txt`.

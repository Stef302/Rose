# Front-end Rose en parallèle par shards (mesuré 08/12/2026)

Source : `compilateur/moteur_complet.rose` au commit `516487d` (27 794 lignes,
1 330 fonctions de premier niveau). C0 : fix20. Machine : GX10, 20 cœurs,
121 Gio, partagée avec d'autres agents.

## Principe

Le vérificateur Rose a besoin des SIGNATURES de toutes les fonctions, mais
vérifie chaque corps indépendamment. On découpe donc la source en K shards :
chaque shard contient toutes les fonctions (en-tête), les corps réels d'un
sous-ensemble, et un corps neutre pour les autres. Les RIR produits sont
réassemblés dans l'ordre du RIR monolithique, puis l'émetteur série produit
l'ELF (`aot-rir`).

Outils : `scripts/decouper_shards.py` (découpeur, LPT sur la taille des
corps, stubs typés), `/tmp/opencode/shards/run_shards.py` et
`reassembler.py`.

## Mesures

| Configuration | Front-end (critique) | RSS par shard | Accél. front-end | + émetteur série (751 s) | Accél. totale |
|---|---|---|---|---|---|
| Monolithique | **1449,4 s** (24:09) | 1,18 Gio | 1× | **2200,5 s** (36:40) | 1× |
| K=2, 2 en parallèle | **569,2 s** | 654 / 775 Mio | **2,55×** | 1320,3 s (22:00) | **1,67×** |
| K=4, 4 en parallèle | **288,4 s** | 436–585 Mio | **5,0×** | 1039,6 s (17:20) | **2,12×** |

Plancher fixe par shard (tous corps en stubs) : 99,5 s, 241 Mio (parsing des
signatures + niveau supérieur). Sous la contrainte « 2 shards max », K=4/par=2
= 2 vagues ≈ 576 s, soit le même temps que K=2.

## Preuve d'égalité

- RIR réassemblé **octet pour octet identique** au monolithique
  (1 647 013 o), 1331/1331 blocs identiques pour K=2 et K=4.
- ELF assemblé (3 939 333 o) : `version` répond, **12/12** tests de
  `tests_selfhost` donnent la même sortie que C0.
- `$principal` identique dans tous les shards (110 195 o, vérifié aussi avec
  un shard 100 % stubs) : le niveau supérieur ne dépend pas des corps.
- Prototypes : `jardins/math.rose` K=2 → RIR et ELF identiques ;
  `thorn/src/noyau.rose` → 105/105 blocs identiques.

## Plafond et suites

L'émetteur série (751 s, 3,12 Gio) est 57 % du build K=2 et 72 % du K=4 :
l'accélération totale plafonne à ≈ 2,6× même avec un front-end infiniment
parallèle. Au-delà il faut **paralléliser l'émetteur** (layout fixe en deux
passes, car les adresses d'étiquettes dépendent de la longueur émise).

Étapes pour un build officiel : intégrer `--shards K --par P` dans le script
de build avec un **cache par shard** (md5(shard) + md5(C0)), un garde-fou
comparant le RIR réassemblé à une référence, et un repli monolithique au
moindre écart.

## Bout-en-bout re-mesuré (09/12/2026) : chaîne build_shards.sh

Après le correctif `g4_lignes` (émission 751 s → 61 s), la chaîne complète
`scripts/build_shards.sh` (découpe K=2, 2 shards en parallèle sous garde
1,5 Go, réassemblage vérifié contre le RIR monolithique, émission) a été
mesurée sur GX1 avec fix22 comme C0 :

| Build | Total | ELF |
|---|---|---|
| Monolithique fix22 | 28 min 47 s | 3 939 673 o |
| **Par shards K=2** | **12 min 5 s** (725 s) | 3 939 673 o |
| Référence fix20/fix21 (avant g4) | 38-40 min | 3 939 332 o |

**Preuve d'identité** : sha256 du binaire produit par shards =
`196274b809e94b6096c33b7d72c01a489aeed4c1d998b4b4915f59cb98215411`,
exactement celui du build monolithique fix22 : la parallélisation ne change
pas un octet du résultat. Le garde-fou `--reference` (RIR réassemblé comparé
au monolithique bloc à bloc) passe : aucun écart.

Réduction totale depuis l'origine : 38 min 41 s → 12 min 5 s, soit **×3,2**.

### K=4 (même méthode, garde 900 Mo/shard)

| Build | Total |
|---|---|
| **Par shards K=4, par=4** | **6 min 47 s** (407 s = 345 s front-end + 62 s émission) |

Sha256 du binaire K=4 = `196274b809e94b6096c33b7d72c01a489aeed4c1d998b4b4915f59cb98215411`,
toujours identique au monolithique. **Réduction totale : 38 min 41 s → 6 min 47 s
(×5,7)**, sans changer un octet du résultat. Le plancher fixe par shard
(~99 s : parsing des signatures + niveau supérieur) devient dominant : K=8
n'apporterait guère plus.

La voie est intégrée : `scripts/build_moteur_sans_rust.sh --shards K --par P`
(avec `--reference` optionnel ; sans référence, un RIR de référence est généré
une fois puis gardé en cache).

# Mémoire du front-end du moteur Rose

Mesures du 09/12/2026 sur `compilateur/moteur_complet.rose` (27 800 lignes,
1 041 991 octets) compilé par le C0 de la release 0198 (`fix22.elf`).
Point de départ constaté : **27 min 46 s et 1,24 Go de pic RSS** pour
`fix22.elf rir compilateur/moteur_complet.rose`.

Toute mesure a été faite sous `systemd-run --user --scope -p MemoryMax=2G
-p MemorySwapMax=0`, `PAR=2` au plus, sur des copies dans
`/tmp/opencode/ram_fe/` ; le moteur du dépôt n'a pas été modifié.

## Instruments

- **fix22.elf** (C0 de la 0198) : exécute le moteur G5 réel ; pic RSS lu par
  `/usr/bin/time -v`. C'est la référence « vraie mémoire ».
- **oracle** (`rose run` / `rose interprete` du Rose 0.1.93) : exécute une
  COPIE instrumentée du moteur avec des marqueurs VmRSS aux frontières de
  phases. Sert à l'attribution, pas à la valeur absolue (runtime Rust).
- **micro-étalons** : petits programmes Rose compilés en ELF G5 par fix22
  (`rir` puis `aot-rir`) pour mesurer le coût unitaire des primitives.
- **shards officiels** : `/tmp/opencode/visible/t/shards/shard_0..3.rose`
  (K=4, `scripts/decouper_shards.py`).

## 1. Loi d'échelle (fix22, `rir`)

| programme | source | pic RSS | temps |
|---|---:|---:|---:|
| `jardins/math.rose` | 20,3 Ko | 9,1 Mo | 0,5 s |
| `compilateur/verifieur.rose` | 104,6 Ko | 116,8 Mo | 19,5 s |
| shard_0 du moteur | 502,1 Ko | 434,2 Mo | 5 min 29 |
| `moteur_complet.rose` | 1 042 Ko | **1 240 Mo** | 27 min 46 |

Exposant mémoire global entre 20 Ko et 1 Mo : **≈ 1,25**
(`log(1240/9,1)/log(1042/20,3)`), soit un régime *superlinéaire* : une part
linéaire énorme (~1,2 Ko de RSS par octet de source) plus des termes
quadratiques démontrés ci-dessous.

Familles synthétiques (même outil) :

| famille | N | source | pic RSS |
|---|---:|---:|---:|
| fonctions vides `fn fN() {}` | 500 | 6,9 Ko | 22,8 Mo |
| | 1 000 | 13,9 Ko | 79,9 Mo |
| | 2 000 | 28,9 Ko | 328,5 Mo |
| | 4 000 | 58,9 Ko | 1 247,2 Mo |
| variables distinctes `$vN = N` | 1 000 | 11,8 Ko | 37,8 Mo |
| | 2 000 | 25,8 Ko | 127,7 Mo |
| | 4 000 | 53,8 Ko | 477,8 Mo |
| instructions `$x = N` | 1 000 | 8,9 Ko | 15,2 Mo |
| | 4 000 | 38,9 Ko | 60,1 Mo |
| | 10 000 | 98,9 Ko | 154,7 Mo |

Les deux premières familles **quadruplent** quand N double : loi `m ≈ 78·N²`
octets pour les fonctions, `m ≈ 30·N²` pour les variables distinctes.
La troisième est linéaire (~15,5 Ko par instruction).

## 2. Attribution par phase

### Oracle, moteur instrumenté (runtime Rust)

| phase | shard_0 (478 Ko) | fn_2000 (100 Ko) |
|---|---:|---:|
| chargement du moteur | ~60 Mo | ~60 Mo |
| lexage | +50 Mo | +15 Mo |
| descente (pools) | +11 Mo | +3,3 Mo |
| tri | +0,3 Mo | +0,4 Mo |
| repli | +0,2 Mo | +0,0 Mo |
| vérification | +4,3 Mo | +2,7 Mo |
| émission RIR + assemblage | +107 Mo | +27 Mo |

### G5, par familles (injection d'erreur pour couper le pipeline)

| programme | descente+tri | repli+vérif | émission |
|---|---:|---:|---:|
| 10 000 instructions (99 Ko) | 80,9 Mo | 24,6 Mo | 49,2 Mo |
| 4 000 variables distinctes (54 Ko) | 32,1 Mo | 8,2 Mo | **437,5 Mo** |
| 2 000 fonctions vides (69 Ko) | ~330 Mo | ~13 Mo | ~0 Mo |

Lecture : pour du code « plat », la descente domine ; pour des variables
distinctes, l'émission explose ; pour des fonctions, la descente/le tri
domine. `fix22` ne libère jamais (allocateur bump `g5_alloc_inline`), donc
le pic est la SOMME des allocations de toutes les phases.

## 3. Structures identifiées

1. **Tri des fonctions par sélection, O(n²) comparaisons de chaînes**
   (`moteur_complet.rose` ~4660). `lsrc_cmp_str` indexe `$a[$i]` et `$b[$i]` :
   chaque indexation alloue une chaîne d'un caractère, jamais libérée.
   Mesuré sur 2 000 fonctions : 328 Mo pour des noms `f0…f1999`,
   **1 174 Mo** avec 10 caractères de préfixe commun, 327 Mo avec des
   noms à première lettre distincte. Sur les **1 330 noms réels** de ce
   moteur, le tri coûte **116,7 Mo** (banc isolé G5).
2. **Lignes `noms` et `globaux` construites par auto-concaténation**
   (`$lgn = $lgn + …` par slot) : O(slots²) octets. Pour 4 000 variables,
   l'émission pèse 437 Mo (tableau ci-dessus). Même défaut que `$topb`,
   déjà corrigé par join équilibré, mais laissé ici.
3. **`env_put` sans déduplication** (`joindre($vn, $nom)` inconditionnel) :
   l'environnement global grossit d'une entrée par occurrence, et les
   listes d'environnement sont la variable quadratique n° 2.
4. **Auto-concaténation de chaînes en général** : le `+` du runtime G5
   copie les deux opérandes et ne libère rien. Micro-mesure : 24,5 / 97,8 /
   391,0 Mo pour 5 000 / 10 000 / 20 000 ajouts à une chaîne croissante =
   ×4 par doublement. Tout `s = s + morceau` en boucle est un puits O(n²).
   Exemple mesuré : 1 000 littéraux de 1 000 caractères = **1 759 Mo**.
5. **Coût diffus par nœud** : ~5 Ko par nœud de pool (variable, littéral,
   opérateur, instruction), réparti descente 52 %, émission 32 %,
   vérif/repli 16 % pour du code plat. C'est la part majoritaire du 1,24 Go
   et elle n'a pas de cause unique.
6. **Listes de jetons** : 1 000 000 de `;` = 166 Mo, soit ~165 octets par
   jeton. Ce n'est PAS le poste dominant (175 k jetons estimés pour le
   moteur ≈ 30 Mo).

## 4. Correctif retenu : tri fusion à la place du tri par sélection

Copie corrigée : `/tmp/opencode/ram_fe/moteur_tri_fixe.rose` (non commitée,
`/tmp` volatil). Le tri par sélection est remplacé par un tri fusion
itératif sur les indices, à comparaisons inchangées (`lsrc_cmp_str`) :

```
$ordre = [0]
$nn = longueur($fnoms)
$src_i = [0]
$w = 1
tant_que ($w < $nn) { joindre($src_i, $w); $w = $w + 1 }
$larg = 1
tant_que ($larg < $nn - 1) {
  $dst_i = [0]
  $debut = 1
  tant_que ($debut < $nn) {
    $mil = $debut + $larg
    si ($mil > $nn) { $mil = $nn }
    $fin = $debut + 2 * $larg
    si ($fin > $nn) { $fin = $nn }
    $i = $debut
    $j = $mil
    tant_que ($i < $mil ou $j < $fin) {
      si ($j >= $fin ou ($i < $mil et lsrc_cmp_str($fnoms[$src_i[$i]], $fnoms[$src_i[$j]]) <= 0)) {
        joindre($dst_i, $src_i[$i])
        $i = $i + 1
      } sinon {
        joindre($dst_i, $src_i[$j])
        $j = $j + 1
      }
    }
    $debut = $fin
  }
  $src_i = $dst_i
  $larg = $larg * 2
}
$u = 1
tant_que ($u < longueur($src_i)) { joindre($ordre, $src_i[$u]); $u = $u + 1 }
```

### Mesures avant / après

**G5, banc isolé sur les 1 330 noms réels du moteur** (même `cmp_str`, même
liste, ELF G5) :

| | pic RSS | temps | hachage de la permutation |
|---|---:|---:|---:|
| tri par sélection (avant) | **116,7 Mo** | 1,02 s | 710274419 |
| tri fusion (après) | **3,0 Mo** | < 0,01 s | 710274419 |

La permutation est identique (même hachage, mêmes premier/dernier index).

**Oracle sur une copie du moteur** (`rose interprete copie rir prog`) :

| entrée | RIR avant | RIR après | md5 | pic RSS avant | pic RSS après | temps avant | temps après |
|---|---|---|---:|---:|---:|---:|---:|
| math.rose | 20 417 o | 20 417 o | `53a3250bab8e336c9b47a0b0562df3c2` | 63 324 Ko | 63 476 Ko | 1,1 s | 1,1 s |
| fn_2000.rose | 257 843 o | 257 843 o | `7b457b54ac30acca1bbe633b038e1947` | 104 032 Ko | 106 080 Ko | 40,8 s | **26,4 s** |

Le RIR est identique octet pour octet ; le temps baisse de 35 % à 2 000
fonctions ; le pic RSS de l'oracle ne bouge pas (voir verdict).

## 5. Verdict honnête

- Le tri fusion économise **~117 Mo sur 1 240 Mo (~9 %) pour ce moteur**
  (mesuré en G5 sur les noms réels), et **plus de 99 % du pic** pour des
  programmes à 2 000+ fonctions (1 174 Mo → quelques Mo).
- L'oracle ne montre PAS le gain mémoire : son runtime Rust ne fuit pas
  comme le runtime G5 (allocateur bump sans libération). Il valide en
  revanche l'ÉGALITÉ du RIR (md5) et un gain de temps de 35 %. Le gain
  mémoire ne peut être prouvé que par la mesure G5 ci-dessus.
- Les autres quadratiques identifiés (lignes `noms`/`globaux`, `env_put`
  sans déduplication, auto-concaténations) ne changent pas le RIR et
  restent à corriger séparément ; la ligne `noms` a été testée de la même
  façon (RIR identique, oracle 112 724 → 112 516 Ko, aucun gain visible
  côté Rust, mais 437 Mo d'émission en G5 pour 4 000 variables).
- La majorité du 1,24 Go reste un **coût diffus d'allocation** (~5 Ko par
  nœud) sans cause unique : le traiter demande une refonte de la
  représentation (interning, chaînes évitées dans les boucles chaudes),
  pas un correctif ponctuel.

## Reproductibilité

Tout est dans `/tmp/opencode/ram_fe/` (volatil) :
`instrumenter.py`, `sonde2.py`, `mesurer.sh`, `micro_gen.py`,
`micro_run.sh`, `tri_vieux.rose`, `tri_nouveau.rose`,
`moteur_tri_fixe.rose`, `moteur_noms_fixe.rose`, `mes/*.time`,
`instrB3.*`, `instrB4.*`, `fn2000_avant/apres.*`.

Note annexe : `prof_200/800/2000` (expressions imbriquées) terminent en
SIGSEGV (rc=139) sur le moteur G5 ; la commande `tokens` de fix22 est
inutilisable comme sonde (640 Mo pour 200 fonctions, à cause du dump
construit par concaténation).

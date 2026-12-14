# AOT automatique de `run` : exécution native avec repli exact

Constat daté du 14/12/2026. Mesures avec le moteur auto-hébergé
`moteur_b10.elf` (source de ce dépôt), comparé à l'oracle Rust
`rose/target/release/rose` 0.1.93, protocole strict : `taskset` sur un cœur,
6 échantillons entrelacés, sources salées (cache de résultat contourné),
médianes, RSS par `wait4`, charge machine notée (~7,5).

## 1. Principe

`run` (et le mode par défaut) compile le programme en ELF natif aarch64 avec
l'émetteur G5 déjà embarqué dans le moteur, puis l'exécute par `execve`.
L'ELF est mis en cache sous `aotelf_v1_<empreinte RIR>.elf` (le cache RIR
rend le RIR disponible en ~ms). La sortie native est **tamponnée** dans un
tampon de 1 Mio en tête du tas (`0x60008000` : `[longueur][octets…]`) :

* sortie normale : le tampon est vidé sur stdout à la sortie (ou sur
  `quitter(n)`) ;
* **repli** : tout cas non prouvé jette le tampon et exécute le script
  `aotbail_v1_<empreinte>.sh` qui rejoue le programme par l'interpréteur
  (`interprete`) : résultat exact garanti, jamais de sortie dupliquée.

Le script de repli est réécrit à chaque lancement (il porte les arguments
courants). Le chemin du moteur vient de `argv[0]` (primitive
`chemin_moteur`, routine G5) ; en bootstrap (C0 ne connaît pas encore la
routine), le moteur se copie une fois depuis `/proc/self/exe` vers
`/tmp/opencode/aotmoteur_v1.elf` (marqueur `.ok` de 2 octets vérifié à
chaque lancement).

## 2. Gardes (tout échec = repli, jamais un résultat faux)

| Situation | Garde |
|---|---|
| `%` sur grand entier, ou diviseur nul | étiquette 3 testée / `cmp #0` |
| `*` sur grand entier, produit hors ±(2^60-1) ou débordement i64 | `SMULH` + contrôle de plage |
| `+` / `-` débordant | **aucune** : `bigadd`/`bigneg` exacts en natif |
| `chaine()` d'une liste ou d'un grand entier | test d'étiquette |
| `==`/`!=` sur liste ou table | test d'étiquette |
| index de liste hors bornes | `cmp index, len ; b.hs` |
| affichage d'une liste atteignant l'imprimeur générique | test d'étiquette |
| tampon plein | comparaison de longueur avant copie |
| négation d'un entier extrême | `SUBS` + `b.vs` |

La porte statique `mc_aot_auto_possible` refuse en amont (interprété) :
flottants, rationnels, complexes, irrationnels, `tampon`, `argument`,
`lire` clavier, `ecrire` fichier, surcharges, valeurs de fonction,
`puissance`/`factorielle`/`fibonacci`/`est_premier`/`pgcd`, `temps`,
`bin /`, `bin //`, `bin div`, `bin ^`, booléens littéraux, littéraux
entiers hors de ±(2^59-1), affichage d'une comparaison (le tag booléen
est indistinguable du tag entier en natif).

## 3. Ce qui a changé dans le moteur

* `moteur_complet.rose` :
  - mode d'émission `$g5_run_aot` : tampon de sortie (réservation au
    prologue, append `g5_emit_tampon`, vidage `g5_emit_vider`, repli
    `g5_emit_repli`), sorties de `g5_emit_print` et `g5_emit_quit` ;
  - gardes ci-dessus dans `g5_op` (`%`, `*`), `g5_emit_ch`, `g5_emit_idx`,
    `g5_emit_cmp_value`, `g5_emit_plist`, `g5_emit_bigneg`,
    `g5_emit_entier` ;
  - `g5_emit_chemin_moteur` (argv[0] -> chaîne Rose) et la primitive
    `chemin_moteur` ;
  - `run` : bloc AOT AVANT les replis de constantes (mesuré : 186 ms de
    passes de repli RIR avant l'AOT, supprimées du chemin), porte
    statique en UN balayage, cache ELF, script de repli, `execve` ;
  - `g5_emit_cat` : copie 8 octets par 8 octets (au lieu d'octet par
    octet) — chaîne interprétée 0,17 s -> 0,09 s, RSS 218 -> 158 Mio.

## 4. Mesures (N et protocole du banc `subq_perf`)

| domaine | Rust | Rose (run AOT) | Rose/Rust | RSS Rose |
|---|---:|---:|---:|---:|
| boucle | 2,7 ms | 2,8 ms | 1,05 | 10,7 Mio |
| appel | 3,2 ms | 2,9 ms | 0,90 | 10,7 Mio |
| liste | 2,7 ms | 2,9 ms | 1,11 | 10,7 Mio |
| chaine | 3,4 ms | 16,6 ms | 4,94 | 47,8 Mio |
| table | 2,4 ms | 2,9 ms | 1,23 | 10,7 Mio |
| recursif | 2,6 ms | 2,9 ms | 1,09 | 10,7 Mio |
| fibiter | 2,2 ms | 3,0 ms | 1,41 | 10,7 Mio |
| exact | 3,2 ms | 137,3 ms | 43,6 | 221,7 Mio |

`exact` replie dès le premier produit > 2^60 (le natif n'a pas de
multiplication multi-limbes) : c'est le temps de l'interpréteur, pas du
natif. Sur ces petits N, la surcharge fixe du moteur (démarrage ~1 ms +
lecture de source + hachages + cache RIR + `execve` + démarrage de l'ELF)
domine le calcul.

Le calcul PUR natif (ELF direct, sans moteur) est 3 à 7 fois plus rapide
que Rust sur les mêmes programmes (boucle 0,49 ms contre 3,5 ms ; recursif
0,89 contre 1,58 ; table 0,74 contre 1,27 à N du banc). C'est la surcharge
fixe, pas le calcul, qui limite les petits programmes.

## 5. Levenshtein (demande du 13/12)

Même source Rose : DP deux lignes, chaînes de 300/280 caractères, 6
répétitions.

| moteur | temps | rapport à Rust |
|---|---:|---:|
| Rust (oracle) | 419 ms | 1,00 |
| Rose interprété | 428,6 s | 1022 |
| Rose `run` AOT | replie (produit LCG > 2^60) -> 428,6 s | 1022 |
| ELF natif direct (sans gardes) | 97,7 ms | **0,24** |

Levenshtein est **beaucoup plus loin** de Rust que les autres domaines
parce qu'il combine les deux faiblesses mesurées de l'interpréteur :
`lst_get` est O(position) et `lst_append` recopie toute la chaîne de la
liste à chaque ajout (mémoire O(n²) : mesuré 4000 ajouts = 317 Mio), donc
la DP en O(n²) cellules devient O(n³) en travail de chaîne. Le RSS mesuré
le confirme : 49,5 Gio pour 6 répétitions. En revanche le code NATIF est
4,3× plus rapide que Rust : c'est exactement la cible idéale pour le
levier « valeurs de liste mutables » (une liste-valeur deviendrait un
identifiant vers une liste native, `lst_get`/`lst_append` en O(1)).

## 6. Limites connues et preuves

* `*` sans promotion multi-limbes : le programme replie, résultat exact
  mais lent (mesuré ci-dessus).
* `tampon`/`tampon_pose`/`tampon_case` ne sont pas implémentés à
  l'exécution : `crible` rend 0 au lieu de 2262 **dans les deux moteurs**
  (manque fonctionnel, pas une régression AOT).
* Récursion profonde en natif : la pile du processus limite (N=10000 du
  domaine récursif -> sortie vide). L'interpréteur, lui, tient.
* Tables natives à balayage linéaire : O(n²) sur les grandes tables
  (mesuré 30000 insertions = 192 ms contre 4,6 ms à Rust).

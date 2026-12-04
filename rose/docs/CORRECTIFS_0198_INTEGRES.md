# Correctifs intégrés au moteur 0.1.98 (04/12/2026)

## État

`compilateur/moteur_complet.rose` contient désormais les quatre correctifs
SH15/SH16/SH17/SH18, prepares hors depot puis integres le 04/12/2026.
La release publiee `v0.1.98` (9 assets, tag `758ade3a`) reste **intacte** :
aucun asset n'a ete ecrase. Une reconstruction complete est necessaire
avant toute republication.

## Les quatre correctifs

| # | Defaut | Cause | Correctif |
|---|---|---|---|
| SH15 | marqueur `bloc` refuse par `aot-rir` | `bloc` (= N instructions) est un marqueur sans effet : l'emetteur l'ignore deja | accepter `bloc` comme no-op |
| SH16 | branches decalees de 4 octets | `g5_mark` rendait `$p - 1` (mot **deja** emis) alors que `g5_emit` rend `longueur - 1` (mot **qui vient** d'etre emis) | `g5_mark` rend `$p` |
| SH17 | SIGSEGV sur somme de flottants decimalx | le pli de constante du front-end utilisait l'arithmetique flottante **native**, qui corrompt la pile sous l'ELF C0 | `lsrc_replier_expr` retourne `"0"` (pas de pli) des qu'un binaire porte un drapeau flottant ; le RIR replie en rationnel exact a l'execution |
| SH18 | tous les `BL` visent `0x4000ac` | en Rose 0.1.98, la mutation d'une globale faite **dans une fonction** ne persiste pas : `g5_next()` rendait toujours 1, toutes les etiquettes valaient 1, seul le dernier `g5_mark` survivait | compteur d'etiquettes pur et disjoint ; compteur local dans `g5_parse`; etiquettes runtime persiste es dans une liste **litterale top-level** `$g5_RL` lue par index |

## Mesures de validation (moteur C0 corrige `m6.elf`)

- `--version` : `Rose 0.1.98` — OK
- emetteur : **BL=58 060, broken=0** (avant : 47 988 `BL` casses vers `0x4000ac`)
- programme minimal `g4.rose` : ELF produit, **BL=18, broken=0**, affiche `l=0`, rc=0
- parite self-host : **142 tests, 140 conformes, 0 divergents, 2 bloques**
  (les 2 bloques sont refuses par les deux moteurs : t107 fonction inconnue,
  t55 listes imbriquees non supportees) — **0 erreur self-host**, verdict RC=0

## Auto-hebergement

`m6.elf` (C0) a recompilé sa propre source sans Rust :

| Etape | Temps | RSS max | Resultat |
|---|---|---|---|
| `rir moteur-fix6-compact.rose` | 18 min 07 | 1 114 Mo | 1 584 735 octets de RIR |
| `aot-rir self6.rir` | 11 min 38 | 2 940 Mo | `self6.elf`, 3 782 177 octets |
| `self6.elf --version` | — | — | OK |
| `blcheck.py self6.elf` | — | — | BL=58 060, broken=0 |

`self6.elf` compile et execute correctement `g4.rose` (`l=0`, rc=0).

## Goulot restant : front-end quadratique

Mesures du 04/12 (N fonctions triviales, `rir` vers `/dev/null`) :

| N | temps (s) | RSS (Mo) |
|---|---|---|
| 800 | 2,49 | 47,8 |
| 1 600 | 14,90 | 165,6 |
| 3 200 | 98,63 | 601,8 |
| source compacte reelle | 1 022 | 1 114 |

Croissance ≈ O(N²) sur les deux moteurs (C0 et Rust, ecart 2-6 %) : le goulot
est **algorithmique** (recherche lineaire de symboles), pas le backend.
Cause identifiee : listes serialisees + `lst_get` lineaire. Un travail
d'indexation est en cours.

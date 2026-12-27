# Pollen — front-end Rose rapide (expérimental)

## Pourquoi

Le compilateur actuel (`compilateur/moteur_complet.rose`) met **~27 min** à
produire le RIR du source complet (30 369 lignes), soit < 145 lignes/s, avec un
comportement **superlinéaire** mesuré :

| entrée | lignes | débit |
|---|---:|---:|
| `analyseur.rose` | 1 281 | 628 l/s |
| `verifieur.rose` | 2 825 | 170 l/s |
| `moteur_complet.rose` | 30 369 | < 145 l/s |

Le goulot n'est **pas** l'émission (`aot-rir` est rapide) mais le **front-end**
(lexage → analyse → vérification → RIR). Goulots quadratiques identifiés dans
`RAPPORT_FRONT_QUADRATIQUE.md` :

| fonction | complexité | correctif |
|---|---|---|
| `fusionner_imports_prof` | O(S²) | fusion une passe, table de positions |
| tri par sélection + « pris » | O(F³) | tri fusion (déjà écrit ailleurs) |
| `check_appel` (2 scans `$fnoms`) | O(C×F) | table `nom→indices` |
| `entree` (scan `$foi`) | O(E×K) | table `indice→vue` |
| `env_get`/`env_put` | O(R×V) | tables dédupliquées |

## Objectif de Pollen

Un front-end **auto-hébergé en Rose** qui produit le **même RIR** que le
compilateur actuel (équivalence vérifiée octet pour octet, protocole A/A/A),
mais **sans** les goulots ci-dessus, pour que le build du moteur passe de
~27 min à quelques secondes. L'émission G5 existante (`aot-rir`) est réutilisée
telle quelle (elle est correcte et rapide).

## État

- [x] `lex.rose` : lexer une passe produisant `ligne:col type texte`, équivalent
      au `tokens` actuel (validé sur 6/8 domaines du banc ; plus robuste que la
      commande actuelle sur `tri`/`stack` où celle-ci échoue en vérification).
- [ ] `parse.rose` : parseur → AST.
- [ ] `rir.rose` : AST → RIR + vérification avec tables (check_appel, entree, env).
- [ ] équivalence RIR vs compilateur actuel sur les 8 programmes du banc.

## Constat mesuré (26/12/2026) — le lexer n'est PAS le goulot

Le lexer Pollen en Rose **interprété** est **5× plus lent** que le lexer natif
compilé du moteur (1000 lignes : 10.5 s vs 2.07 s). Un front-end écrit en Rose
et interprété ne peut pas battre le lexer natif compilé : c'est structurel.

**Donc Pollen ne doit pas réécrire le lexer.** Le vrai goulot (rapport
`RAPPORT_FRONT_QUADRATIQUE.md`) est dans la **vérification** (quadratique), pas
le lexage (linéaire). L'approche utile est de **cibler la vérification** :
repporter les motifs correctifs déjà écrits ailleurs (tri fusion, tables
`cle_existe`/`inserer`, `rnat_join`) dans les fonctions quadratiques du
compilateur actuel, plutôt que de réinventer un front-end complet en Rose.

Le lexer Pollen reste utile comme **oracle de tokens** indépendant pour valider
l'équivalence lexicale (6/8 domaines identiques au bit près).

## Utilisation

    /tmp/opencode/release_fix86/moteur.elf interprete pollen/lex.rose < source.rose

`lex.rose` lit le source sur stdin (ou en argument) et écrit les tokens.
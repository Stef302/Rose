# PRIMITIVE_LIRE_OCTETS — lecture binaire exacte dans le moteur Rose

Constat daté, mesuré le 28/11/2026. Ce document décrit la primitive native
`lire_octets` ajoutée au **moteur** (interpréteur Rust, moteur auto-hébergé et
backend G5), pas seulement à la brique `briques/io/octets.rose`.

## 1. Pourquoi

`lire_texte(chemin)` reste **inchangé** : il valide l'UTF-8 et, sur un fichier
dont les octets ne sont pas UTF-8 valides, retombe sur
`String::from_utf8_lossy` (`rose/src/run.rs::ChaineRep::depuis_fichier`). Un
octet `0xFF` lu puis réécrit ne rend donc pas `0xFF`. La lecture d'un fichier
binaire arbitraire ne peut pas passer par une chaîneRose.

`lire_octets(chemin)` lit les octets **bruts** et rend une `liste<entier>` dont
chaque case est un entier exact `0..255`. Aucun décodage, aucun remplacement,
aucun format applicatif (ni `.bin`, ni scène, ni DONUT) n'est impliqué.

## 2. API

```
lire_octets(chemin: chaine) -> liste<entier>     # 0..255, un entier par octet
```

Exemple générique :

```
$o = lire_octets("/tmp/donnees.bin")
si (longueur($o) == 0) { afficher("fichier vide") }
afficher(chaine($o[0]) + " " + chaine($o[1]))
```

Écriture symétrique : Rose n'a pas besoin de nouvelle primitive pour écrire.
Deux voies exactes, déjà éprouvées :

* `ecrire_bytes(chemin, chaine_doctets)` avec `oct_vers_brut(o)` de
  `briques/io/octets.rose` (`octet_brut` est intercepté par le backend G5) ;
* `ecrire_binaire(chemin, liste_de_decimales)` sous l'interpréteur Rust
  (`interp.rs` convertit chaque entier de la liste en un octet).

## 3. Où la primitive est implémentée

| Couche | Fichier | Rôle |
|---|---|---|
| Interpréteur Rust | `rose/src/interp.rs` | `std::fs::read`, `Valeur::liste_de` (un `Valeur::z(octet)` par octet) |
| Typeur Rust | `rose/src/front.rs` | entrée std `lire_octets: chaine -> liste` |
| Moteur auto-hébergé | `compilateur/moteur_complet.rose` (`call_prim`, `lsrc_std_sig`) | convertit la liste Rose en valeur RIR `l:…` |
| Sources du moteur | `compilateur/interpreteur_rir.rose`, `compilateur/lecteur_source.rose` | mêmes ajouts, pour régénération |
| Backend G5 | `g5_emit_lire_octets` dans `emetteur_elf.rose`, `cli_rose.rose`, `rose_natif.rose`, `moteur_complet.rose` | `openat/fstat/read/close` puis descripteur de liste `[tag=2][len][cap][ptr]` avec entiers `octet << 3` |
| Générateur | `scripts/generer_rose_natif.py` | injecte la signature `liste|chaine` dans le front-end du composite (jamais dans `emetteur.rose`, point fixe préservé) |

`lire_texte` n'est modifié nulle part ; `ecrire_binaire` et `octet_brut`
gardent leur sémantique historique.

## 4. Limites

* Taille maximale `2^28` octets (alignée sur la borne historique de
  `lire_texte`). Au-delà : `erreur_runtime("fichier trop volumineux (…)")`
  côté Rust.
* Fichier illisible : erreur d'exécution côté Rust ; une liste **vide** côté
  backend G5 (ce backend ne sait pas signaler d'erreur de lecture). Ce cas
  n'est pas un chemin de parité ; les tests portent sur un fichier existant.
* La lecture est **complète** (tout le fichier en mémoire) : pas de flux, pas
  de lecture partielle par offsets.
* Windows : le backend PE n'émet pas encore cette routine (chantier Linux /
  ELF). Le primitif Rust, lui, est disponible sur toutes les plateformes.

## 5. Remplacer une lecture C par Rose

Avant (C) :

```c
FILE *f = fopen(chemin, "rb");
fseek(f, 0, SEEK_END); long n = ftell(f); rewind(f);
unsigned char *buf = malloc(n); fread(buf, 1, n, f); fclose(f);
```

Après (Rose) :

```
$buf = lire_octets(chemin)
$n = longueur($buf)
```

`$buf[k]` est l'octet `k`, exactement, y compris `0x80`/`0xFF`. Le reste du
traitement peut utiliser `oct_normaliser`, `oct_somme`, `oct_egaux` de la
brique sans aucun encodage intermédiaire.

## 6. Test et preuves

Voir `briques/tests_lire_octets.rose` : fixture `00 7f 80 ff fe`, lecture,
contrôle des cinq entiers, réécriture, relecture de la copie.

Commandes :

```
rose verif briques/tests_lire_octets.rose
ROSE_SANS_JIT=1 rose briques/tests_lire_octets.rose
$C0 briques/tests_lire_octets.rose > tests_lire_octets.elf && ./tests_lire_octets.elf
bash scripts/verif_corpus.sh --rose-bin … --moteur …        # parité 141
```

## 7. Résultats mesurés (28/11/2026)

### Vérification statique

```
rose verif briques/tests_lire_octets.rose                 -> vérifié
rose verif compilateur/moteur_complet.rose                -> vérifié
rose verif compilateur/rose_natif.rose                    -> vérifié
rose verif compilateur/lecteur_source.rose                -> vérifié
rose verif compilateur/emetteur_elf.rose                  -> vérifié
rose verif compilateur/cli_rose.rose                      -> vérifié
rose verif compilateur/verifieur.rose                     -> vérifié
```

### Point fixe de l'émetteur (inchangé)

```
rose rir compilateur/emetteur.rose                     = b3ed9262dd54776a6dbd07bc12368d0e
rose compilateur/emetteur.rose compilateur/emetteur.rose = b3ed9262dd54776a6dbd07bc12368d0e
```

### Preuve octet pour octet

Exécution du banc sous l'interpréteur Rust (JIT et `ROSE_SANS_JIT=1`) et sous
l'ELF G5 : `TESTS LIRE_OCTETS VERTS : 10 contrôles, 00 7f 80 ff fe exacts`,
rc=0 dans les trois cas. Les deux fichiers (`…_source.bin` et `…_copie.bin`)
sont identiques :

```
od -An -tx1 -v …_source.bin    -> 00 7f 80 ff fe
od -An -tx1 -v …_copie.bin     -> 00 7f 80 ff fe
cmp source copie               -> identique
md5sum source copie            -> eb5e747ec37491b0e3ccb20b3c152cbc (les deux)
```

Le contrôle décisif est l'octet `0xFF` : `lire_texte` le remplace par
l'UTF-8 de `U+FFFD` (`ef bf bd`), `lire_octets` rend exactement `255`.

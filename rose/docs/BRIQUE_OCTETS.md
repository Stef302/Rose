# Brique #4 — Type `octets` et E/S binaire exacte

**État : ✅ écriture exacte livrée et prouvée octet pour octet ; lecture exacte nécessite une source d'octets injectée (limitation documentée).**

## Cause du problème

`lire_texte(chemin)` mappe le fichier puis, si les octets ne sont pas un UTF-8
valide, retombe sur `from_utf8_lossy` (`rose/src/run.rs:455-510`). Un octet
`0xFF` est donc remplacé par trois octets UTF-8 de remplacement. Mesure réelle :

```
fichier de 5 octets : 00 7f 80 ff ff
>> longueur(lire_texte(fichier))  → 5 caractères
>> longueur(octets(lire_texte(fichier))) → 11 octets
```

## Brique

`briques/io/octets.rose` : un `octets` est une `liste<entier>` dont chaque
case est dans 0..255. Aucun format de fichier, aucun OS.

- `oct_normaliser(v)` (modulo positif), `oct_exact(source)` (copie contrôlée) ;
- `oct_depuis_chaine(s)` — UTF-8 exact, encodé en Rose pur avec `ordre()` et
  des entiers (`"Aé"` → `[65,195,169]`) ; `octets()`/`tampon_case` font
  SEGFAULT sous C0/G5 (mesuré même sur `octets("A")`), ils sont donc évités ;
- `oct_vers_decimal(o)` — chaînes décimales pour `ecrire_binaire`, sans passer
  par `caractere()` qui encoderait 128+ en deux octets UTF-8 ;
- `oct_ecrire(chemin, o)` — écriture exacte : `ecrire_bytes` + `octet_brut`
  (interception G5) quand `temps() == 0`, `ecrire_binaire` + décimales sinon ;
  le choix vient d'une donnée de backend, jamais d'un nom d'OS ;
- `oct_lire_texte(chemin)` — **adaptateur** pour fichiers UTF-8 valides
  uniquement, jamais présenté comme une lecture binaire ;
- `oct_egaux`, `oct_somme` — contrôle et empreinte déterministe.

Pour un fichier arbitraire, l'appelant fournit les octets bruts à `oct_exact`
(c'est le point d'injection générique : la brique ne connaît ni `open`, ni
`read`, ni aucun syscall).

## Preuve

```
$ ROSE_SANS_JIT=1 rose verif briques/tests_octets.rose
vérifié
$ ROSE_SANS_JIT=1 rose briques/tests_octets.rose
TESTS OCTETS VERTS : 14 contrôles, octets >= 128 exacts à l'écriture
$ od -An -tx1 /tmp/octets_test.bin
 00 7f 80 ff ff
$ C0=2db168b907b4a874712857d3957fd078 ; $C0 briques/tests_octets.rose > o.elf
$ ./o.elf
TESTS OCTETS VERTS : 14 contrôles, octets >= 128 exacts à l'écriture  (rc=0)
```

Le fichier écrit contient exactement les cinq octets demandés, y compris
`128` et `255`. Sortie interpréteur et sortie ELF identiques octet pour octet.
Sous C0, la lecture-adaptateur produit 7 octets altérés au lieu des 11 de
l'oracle Rust : le test ne fixe pas la longueur corrompue, seulement le fait
que la voie texte n'est pas une lecture binaire.

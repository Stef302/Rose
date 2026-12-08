# Toolchain x86_64 écrite en Rose (sans zig, sans LLVM)

**Constat daté : 07/12/2026.** Mesures prises sur ASUS GX10 (ARM64, 121 Go
unifiés), moteur auto-hébergé 0.1.98.

## 1. Pourquoi zig apparaissait

Le chemin x86_64 documenté jusqu'ici était :

```
Rose (.rose) → transpileur C99 (en Rose) → zig cc -target x86_64-linux-musl
```

Zig n'était **que** le compilateur C hôte : cette machine est aarch64, sans
sysroot x86_64 (`/usr/x86_64-linux-gnu` absent, pas de `gcc-cross`), et
`zig cc` embarque les en-têtes et la libc musl de la cible. `zig cc` est
cependant clang/LLVM sous le capot.

## 2. Ce qui existe en Rose pur

`emetteur_elf.rose` contient `emettre_elf_print($sortie, $texte, $code_sortie,
$expr_texte, $cible)` : il écrit **lui-même** l'en-tête ELF64 et les
instructions de la cible, en Rose.

| Cible | ISA | Dépendances externes |
|---|---|---|
| `aarch64` (défaut) | ARM64 | aucune |
| `x86_64` | x86-64 (syscalls `write`/`exit` directs) | aucune |

## 3. Preuve mesurée (oracle 0.1.93, outil Rose autonome)

```
rose run emetteur_x86.rose sortie_x64 "bonjour x86 depuis Rose" x86_64
  rose: sortie_x64 produit (binaire ELF x86_64, 4169 octets)
file sortie_x64
  ELF 64-bit LSB executable, x86-64, statically linked, no section header
qemu-x86_64-static ./sortie_x64
  bonjour x86 depuis Rose          (exit 0)

rose run emetteur_x86.rose sortie_arm "bonjour arm depuis Rose" aarch64
  rose: sortie_arm produit (binaire ELF autonome, 4152 octets)
qemu-aarch64-static ./sortie_arm
  bonjour arm depuis Rose          (exit 0)
```

La même source Rose produit donc **deux ISA différents**, sans compilateur
externe.

## 4. Intégration au moteur : commande `comp-print`

La fonction est intégrée à `compilateur/moteur_complet.rose` et exposée :

```
rose comp-print prog.rose [-o sortie.elf] [--target aarch64|x86_64]
```

Elle alimente l'émetteur avec `mc_const_rir` : elle couvre les programmes dont
le résultat est une **constante entière** (même famille que `comp-nu`). Pour du
code général, `rose aot` reste la voie (aarch64).

## 5. Limites honnêtes

- `comp-print` n'émet que « afficher la constante + code de sortie » : ce
  n'est pas un moteur complet x86_64.
- **Piège mesuré (corrigé dans l'émetteur)** : `caractere($v)` avec `$v > 127`
  produit l'encodage UTF-8 sur DEUX octets sur le self-host (`caractere(199)`
  = `c3 87`, longueur 2) alors que l'oracle 0.1.93 rend UN octet (`c7`) ;
  identique sur fix5, fix10b et fix12. Écrire du code machine avec
  `caractere` produit donc un ELF qui segfault (mesuré : signal 11 en
  x86_64, instruction illégale en aarch64). La primitive d'octet BRUT du
  moteur est `octet_brut` (celle qu'utilise `comp-nu`, dont la sortie
  contient bien des octets simples `0x8b`, `0xb8`…) ; l'émetteur l'utilise
  désormais pour tous les octets binaires.
- `rose comp-nu` produit déjà du **vrai code machine x86_64** (vérifié : 52
  octets pour `>> 6 * 7`, décodés `mov rax,42 … syscall`), mais **sans runtime
  ni enveloppe ELF** : ce n'est pas un exécutable autonome (documenté).
- Pour un moteur x86_64 complet (interpréteur exécutable), il faudrait lier le
  runtime `rose/runtime/x86_64.bin` au code abaissé et construire l'ELF : non
  fait à ce jour.
- La branche x86_64 de `ea_rir_vers_elf` (le backend G5 complet) n'existe pas :
  seul l'émetteur « programme d'affichage » est câblé.

## 6. Re-mesure 08/12 : octet_brut dans l'émetteur ELF (régression corrigée)

Le correctif `caractere` → `octet_brut` de l'émetteur n'avait jamais été
commité : le binaire fix13 l'avait, les sources fix15/fix18 non, et l'ELF
x86_64 produit par ces dernières contenait `48 c3 87` (UTF-8 de U+00C7) au
lieu de `48 c7 c0` → SIGSEGV sous qemu. Re-appliqué (61 remplacements) et
vérifié sur fix20 : `48 c7 c0`, affiche `42`, exit 0.

## 7. Pourquoi le WASM reste invalide sur le self-host (mesuré 08/12)

Même après `sw_octet = octet_brut`, le module wasm produit par le moteur
self-hosté est invalide : la section mémoire est `01 00 80` au lieu de
`01 80 02 80 02` (Node : « reached end while decoding initial size »).
L'encodage LEB128 de 256 pages contient un octet `80` suivi d'un `02` :
sur le self-host, la manipulation de chaînes ré-encode les séquences
d'octets invalides en UTF-8, donc du binaire arbitraire ne survit pas aux
opérations `+`/`longueur`/`sous_chaine`. L'ELF x86_64 fonctionne car ses
octets binaires apparaissent isolément et sont écrits sans re-normalisation.
Conclusion : rendre le wasm self-host fiable exige un type « octets » brut
dans le runtime (pas une chaîne), ce qui rejoint la refonte du modèle de
valeurs de `REFONTE_MEMOIRE_DESIGN.md`.

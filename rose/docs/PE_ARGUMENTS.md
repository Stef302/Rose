# Arguments de la ligne de commande dans l'émetteur PE x64

État : 10/12/2026. Chantier `argument(i)` / `nb_arguments()` pour la cible
Windows PE32+ x86-64 (emetteur_pe_x64.rose). Le présent document décrit le
correctif, la méthode de vérification et les limites mesurées.

## 1. Problème

L'émetteur PE émettait deux stubs morts :

```
si ($nom == "nb_arguments") { x_movimm(0, 0) }
si ($nom == "argument") {
  x_movimm(1, 0); x_movimm(2, 0); x_movimm(8, 0)
  x_call_lbl($h_make_str)
}
```

`nb_arguments()` rendait donc `0` et `argument(i)` une chaîne vide : un
programme Windows qui lit ses arguments n'affiche rien.

`GetCommandLineA` était déjà importé (IAT KERNEL32, indice 10, adresse
`0x140005158` sur le PE de test) et n'était appelé nulle part.

## 2. Sémantique de référence (moteur ELF AArch64)

`compilateur/moteur_complet.rose`, `g5_emit_argument` et `g5_emit_nbargs` :

- `argument(i)` est **0-based APRÈS le nom du programme** : `argument(0)` est
  le premier argument utilisateur (`argv[1]` côté POSIX).
- Bornes : `i < 0` ou `i >= argc - 1` ⇒ message sur stderr
  `Rose : erreur — index hors des limites des arguments\n`
  (tiret cadratin U+2014, UTF-8 `e2 80 94`), puis sortie code 1.
- `nb_arguments()` = `max(argc - 1, 0)`.

## 3. Correctif

### 3.1 Découpage de la ligne de commande

Sous Windows, le processus reçoit **une seule** chaîne (nom du programme +
arguments) ; il faut la re-découper. `h_scan` applique les règles canoniques
de `CommandLineToArgvW` / CRT MSVC :

- séparateurs : espace et tabulation, hors guillemets ;
- `"` bascule le mode « cité » ; un guillemet en mode cité le referme ;
- run de `n` barres obliques :
  - suivi de `"` : `n/2` barres littérales, puis si `n` est pair le guillemet
    bascule le mode cité, si `n` est impair le guillemet est littéral ;
  - non suivi de `"` : les `n` barres sont littérales ;
- une chaîne `""` produit un jeton vide ;
- à la fin de la ligne (NUL) le jeton en cours se termine.

`h_scan` est partagé par les deux primitives :

| entrée | signification |
|---|---|
| `RCX` | ligne de commande ANSI (NUL-terminée) |
| `RDX` | jeton visé, brut (`-1` = compter seulement) |
| `R8`  | tampon de sortie (jeton visé, dé-quoté/dé-échappé) |

| sortie | signification |
|---|---|
| `RAX` | nombre de jetons (argc, nom du programme inclus) en mode comptage |
| `R9`  | longueur traitée du jeton visé, `-1` s'il n'existe pas |

Le fait d'être la cible s'appelle `emit` ; `len` n'est incrémenté que pour
elle. Cadre 160 o, slots `-8..-120`, `R9` réservé à la constante 0 pendant
toute la boucle (index des accès octet), aucun appel interne.

### 3.2 `argument(i)`

1. `i = RCX >> 3` (entier Rose étiqueté), `i < 0` ⇒ erreur.
2. `GetCommandLineA` (IAT 10), `strlen`, puis `HeapAlloc(strlen + 1)`.
3. `h_scan(ligne, i + 1, tampon)` ; `R9 < 0` ⇒ erreur.
4. `ncp` = nombre d'octets non-continuation UTF-8, `noct = R9`.
5. `h_make_str(tampon, ncp, noct)` puis `HeapFree(tampon)`.
6. Retour : pointeur Rose étiqueté (`| 1`).

Le chemin d'erreur écrit le message octet par octet dans le cadre
(`mov byte [rbp+disp], imm8`), appelle `GetStdHandle(-12)`, `WriteFile` puis
`ExitProcess(1)`. Cadre 320 o : message en `-224`, espace d'ombre
`-320..-289`, 5e argument Win64 en `-288`.

### 3.3 `nb_arguments()`

`GetCommandLineA` → `h_scan(ligne, -1, 0)` → `RAX = argc` →
`max(argc - 1, 0)` → `<< 3`.

### 3.4 Dispatch des primitives

Bug préexistant découvert pendant le chantier : les étiquettes
`$prim_*_lbl` valent toutes `0` (seules quatre étaient affectées, après la
compilation des fonctions). Tout appel de primitive marque donc le label 0,
et l'`inserer` du moteur natif AOT garde la **première** clé : tous les appels
tombaient sur le premier stub émis (`longueur`). Mesuré :
`argument`/`nb_arguments` → stub `longueur` dans le PE.

Le correctif minimal affecte `$prim_argument_lbl` et `$prim_nbargs_lbl`
**avant** `x_compile_fonction`. Les autres primitives restent sur le label 0
(bug préexistant, hors mission) : voir §6.

## 4. Vérification

Chaîne C0 : `fix23.elf rir emetteur_arg.rose` puis
`fix23.elf aot-rir e.rir -o emetteur_arg.elf` (≈ 16 s + 1 s sous
`systemd-run --user --scope -p MemoryMax=4G -p MemorySwapMax=0`).

### 4.1 Structurelle

`scripts/verifier_pe_registre.py` sur le PE produit par
`prog.rose` (`>> argument(1)` / `>> nb_arguments()`) :

```
OK magic_MZ / signature_PE / machine_0x8664 / optional_magic_PE32plus
OK deux_dll_importees / KERNEL32 / ADVAPI32 / KERNEL32_16_imports
OK ADVAPI32_separe / SystemFunction036 / RegOpenKeyExW
OK RegSetValueExW_import / IAT_directory_couvre_les_deux_tables
OK appel_FF15_vers_RegSetValueExW_IAT
RESULTAT 14/14
```

Imports KERNEL32 complets (dont `GetCommandLineA` en indice 10), inchangés.

### 4.2 Exécution réelle du code x64 (qemu-x86_64-static)

Le PE ne s'exécute pas sur cet hôte (wine AArch64, pas de WoW64), mais le
code x64 émis est du code machine pur, exécutable sous `qemu-x86_64-static`
dans un harnais ELF x86-64 freestanding (clang --target=x86_64-linux-gnu,
`ld.lld -static`, dans /tmp/opencode/arg_pe, hors dépôt).

- `h_scan` extrait du PE (1089 octets, `.text` à sa VA d'origine) : **66 cas
  sur 66** (comptage, chaque jeton, jeton hors bornes, guillemets, barres
  obliques, jeton vide, ligne vide, espaces de tête/fin, guillemet non fermé).
- Stubs complets `argument`/`nb_arguments` : le `.text` et le `.data` du PE
  sont mappés à leurs adresses d'origine (`mmap MAP_FIXED`), l'IAT Win32 est
  remplie de fausses fonctions (`GetCommandLineA`, `GetProcessHeap`,
  `HeapAlloc`, `HeapFree`, `GetStdHandle`, `WriteFile`, `ExitProcess`), puis
  les vrais stubs sont appelés. Résultat : **TOUS LES STUBS OK**.
  Cas couverts : `argument(0..1)`, hors bornes `2` et `-1` (message exact
  `Rose : erreur — index hors des limites des arguments\n` et
  `ExitProcess(1)` vérifiés octet pour octet), `nb_arguments` pour
  `prog.exe alpha "deux mots"` = 2, `prog.exe` = 0, ligne vide = 0,
  `a b c d` = 4, règles `\\"`, `\"`, `"a b"`, `""`.

### 4.3 Régression auto-hébergée

L'émetteur modifié émet un PE à partir de son propre RIR
(`emetteur_arg.elf e5.rir > self5.exe`) : 242 688 o en ≈ 41 s, sans erreur,
et le vérificateur rend 14/14. C'est le même type d'objet que `rose.exe`.

## 5. Artefacts

| artefact | taille | md5 |
|---|---|---|
| PE de test (`prog5.exe`) | 17 408 o | `b92f9a574a2cee2a478ce797c3b598ff` |
| PE auto-hébergé (`self5.exe`) | 242 688 o | `d5ae79e3ef63c8296e5863222e8c8044` |
| émetteur ELF AArch64 | 284 057 o | `9d85119eb176a2bb62db1864d2df0e6f` |

Le diff complet est `emetteur_argument.diff` (392 lignes ajoutées,
8 supprimées, hors ce document).

## 6. Limites honnêtes

1. **Exécution Windows réelle non faite ici** : la preuve locale est
   structurelle + exécution du code x64 sous qemu avec IAT factice. La preuve
   finale doit être un runner Windows (pas de wine AMD64 sur cet hôte).
2. **Encodage** : `GetCommandLineA` rend la page de code ANSI du système, pas
   de l'UTF-8. `ncp` est calculé comme le nombre d'octets non-continuation
   UTF-8, ce qui est exact pour l'ASCII et pour de l'UTF-8, mais faux pour des
   arguments non-ASCII dans une page de code ANSI (cp1252…) : même hypothèse
   ASCII que le reste des helpers PE (`GetCurrentDirectoryA`, etc.).
3. **Jeton 0** : le nom du programme est découpé comme n'importe quel jeton.
   `CommandLineToArgvW` a des règles spéciales pour `argv[0]` (espaces de
   tête, guillemets littéraux) ; un chemin de programme contenant des espaces
   doit être entre guillemets (cas normal d'un lancement Windows).
4. **Dispatch des autres primitives** : les 23 autres primitives du
   catalogue partagent toujours le label 0 et tombent sur le stub
   `longueur` (bug préexistant, mesuré dans ce PE). Tant qu'il n'est pas
   corrigé, `rose.exe` peut rester faux pour d'autres primitives
   (`lire_texte`, `chaine`, `entier`…) même si `argument`/`nb_arguments`
   sont maintenant corrects. Correctif global possible : affecter
   `$prim_*_lbl = x_new()` à toutes les primitives avant
   `x_compile_fonction`, mais c'est un autre chantier (`mesure` nécessaire :
   les autres stubs n'ont jamais été exercés).
5. **Bug préexistant `x_stq_rsp`** : SIB `0x2C` (`[rsp+rbp]`) au lieu de
   `0x24` (`[rsp]`). Non corrigé ici (hors mission) ; le nouveau code utilise
   `xh_stq_rsp` local, correct. Les chemins existants qui utilisent
   `x_stq_rsp` (création/lecture/écriture de fichiers) restent affectés.
6. Le tampon brut alloué par `argument` est libéré par `HeapFree` après
   `h_make_str` ; aucune fuite par appel.

## 7. Reproduction

```sh
# build de l'émetteur (C0)
fix23.elf rir emetteur_arg.rose > e.rir
fix23.elf aot-rir e.rir -o emetteur_arg.elf

# RIR d'essai
printf '>> argument(1)\n>> nb_arguments()\n' > prog.rose
fix23.elf rir prog.rose > prog.rir

# PE + vérification structurelle
./emetteur_arg.elf prog.rir > prog.exe
python3 scripts/verifier_pe_registre.py prog.exe
```

Les harnais d'exécution (tokenizer 66 cas, stubs complets) sont dans
`/tmp/opencode/arg_pe` (volatil) : `gen_harness2.py`, `harness.c`, `blob.s`
et `harness_stub.c`, exécutés par `qemu-x86_64-static`.

# UNIVERSALITE — une seule source Rose, quatre cibles (ELF / PE / WASM / Android)

**Chantier v28pe, constat daté du 29/11/2026.** Worktree exclusif
`/tmp/opencode/v28pe`, branche `v28pe`, HEAD de départ `11ce385`.
Aucun PE n'est exécuté ici : l'hôte est **aarch64**, il n'existe ni Windows,
ni Wine AMD64, ni WoW64 sur cette machine. La validation du PE est
**structurelle** (en-têtes, imports, désassemblage, `verifier-res.py`).

## 1. Audit ELF ↔ PE des primitives natives G5

Légende : ✅ = routine réellement émise ; ⚠ = routine émise mais remplacée
par une valeur constante ; ❌ = absente du catalogue.

| Primitive | ELF (G5/AArch64) | PE avant | PE après | Détail / cause de l'écart résiduel |
|---|---|---|---|---|
| `longueur` | ✅ | ✅ | ✅ | identique |
| `joindre` | ✅ | ✅ | ✅ | identique |
| `sous_chaine` | ✅ | ✅ | ✅ | identique |
| `chaine` | ✅ | ✅ | ✅ | identique |
| `entier` | ✅ | ✅ | ✅ | identique |
| `ordre` | ✅ | ✅ | ✅ | identique |
| `caractere` | ✅ | ✅ | ✅ | identique |
| `partie_entiere` | ✅ | ✅ | ✅ | identique |
| `table` / `inserer` / `supprimer` / `cle_existe` | ✅ | ✅ | ✅ | tables réelles des deux côtés |
| `quitter` | ✅ | ✅ | ✅ | `ExitProcess` via IAT |
| `afficher_erreur` | ✅ | ✅ | ✅ | `GetStdHandle` + `WriteFile` |
| `flottant` | ✅ (sérialisation décimale) | ✅ | ✅ | identique |
| `argument` | ✅ (borne + stderr) | ❌ chaîne vide | ❌ chaîne vide | écart restant : absence de parsing de `GetCommandLineA` |
| `nb_arguments` | ✅ (`argc` brut) | ❌ `0` constant | ❌ `0` constant | même cause |
| `lire_texte` | ✅ `openat`/`read` | ❌ chaîne vide | ✅ `CreateFileA`+`GetFileSize`+`ReadFile`+`CloseHandle` | comblé |
| `lire_octets` | ✅ `openat`/`read` | ❌ absente | ✅ liste d'octets bruts | comblé |
| `ecrire_bytes` | ✅ `open`/`write` | ❌ chaîne vide | ✅ `CreateFileA`+`WriteFile`+`CloseHandle` | comblé |
| `ecrire_texte` | ✅ | ❌ chaîne vide | ✅ même routine que `ecrire_bytes` | comblé |
| `ecrire_binaire` | ❌ (liste non couverte) | ❌ absente | ✅ liste → octets | comblé côté PE |
| `temps` | ❌ absente | ⚠ alias de `hasard`/`GetTickCount64` | ✅ `GetTickCount64` dédié | comblé côté PE ; reste absent côté ELF |
| `hasard` | ✅ xorshift64 réel | ⚠ `GetTickCount64` (pas aléatoire) | ✅ `RtlGenRandom` (ADVAPI32), repli xorshift | comblé |
| `prng` | ✅ alias | ❌ absente | ✅ alias de `hasard` | comblé |
| `graine` | ✅ état global | ❌ `0` constant | ✅ état global `.data` | comblé |
| `repertoire` | ❌ (convention `"."`) | ❌ absente | ✅ `GetCurrentDirectoryA` | interception du nom de fonctionRose |
| `creer_repertoire` | ❌ refus explicite `-1` | ❌ absente | ✅ `CreateDirectoryA` | interception du nom de fonction Rose |
| `octet_brut` | ✅ | ✅ | ✅ | identique |
| `abs` / `min` / `max` / `type` | ✅ | ❌ absentes | ❌ absentes | hors périmètre I/O de ce chantier |
| `mmap` / `mprotect` / `chmod` / `execve` | ✅ syscalls | ❌ absentes | ❌ absentes | pas d'équivalent Win32 direct retenu |
| `gc_*` (5 primitives) | ✅ | ❌ absentes | ❌ absentes | le GC s'appuie sur `mmap` (Linux-only) |
| grands entiers `> 64 bits` | ✅ multi-limbes | ❌ | ❌ | changement d'ABI des valeurs (tag `n<<3`) |

**Bilan** : 23 primitives partagées auditées ; 7 écarts d'E/S corrigés,
2 écarts (`argument` / `nb_arguments`) restent ouverts avec cause nommée,
les écarts mémoire/GC restent hors périmètre.

## 2. Ce qui a été ajouté

### `compilateur/emetteur_pe_x64.rose`

- **Imports Win32 réels**, deux descripteurs dans la table d'imports :
  - `KERNEL32.DLL` (16) : `GetStdHandle`, `WriteFile`, `ExitProcess`,
    `GetProcessHeap`, `HeapAlloc`, `HeapFree`, `CreateFileA`, `ReadFile`,
    `CloseHandle`, `GetFileSize`, `GetCommandLineA`, `GetTickCount64`,
    `GetCurrentDirectoryA`, `SetCurrentDirectoryA`, `CreateDirectoryA`,
    `GetTempPathA` ;
  - `ADVAPI32.DLL` (1) : `SystemFunction036` = `RtlGenRandom`.
  L'ILT et l'IAT sont décalées à `0x60` / `0xF0`, les noms à `0x180`, les
  noms de DLL à `0x3A0`. `x_patch()` résout les 17 appels IAT.
- **Helpers émis en code machine x64** (aucun stub) :
  `x_emit_path_buf`, `x_emit_read_file` (texte / octets),
  `x_emit_write_file` (texte / liste), `x_emit_clock`, `x_emit_random`,
  `x_emit_seed`, `x_emit_dir_current`, `x_emit_dir_create` ;
  encodeurs génériques associés (`x_and_imm8`, `x_shl`/`x_shr`/`x_sar`,
  `x_ldq`, `x_stq`, `x_ldbyte_idx`, `x_stbyte_idx`, `x_ldq_idx`, `x_stq_idx`).
- **Convention de répertoire** : `x_compile_fonction` intercepte les noms
  `repertoire` et `creer_repertoire` et émet l'appel Win32 à la place du
  corps Rose générique. Même source, comportement natif par cible.
- **Section `.rsrc` vide mais valide** (512 octets, arbre à zéro) : le PE
  passe désormais `installateur/velopack/verifier-res.py` comme un PE lié.

### `briques/systeme/`

| Fichier | Rôle |
|---|---|
| `machine.rose` | profils déclaratifs `elf`, `pe`, `wasm`, `android` ; `machine_depuis_bud`, `machine_supporte` |
| `primitives.rose` | `sys_lire_texte`, `sys_lire_octets`, `sys_ecrire_texte`, `sys_ecrire_octets`, `sys_temps`, `sys_graine`, `sys_hasard`, `sys_afficher`, `sys_repertoire`, `sys_creer_repertoire` |
| `profils.bud` | la machine active est une donnée, pas une branche dans le code |
| `../tests_systeme_universel.rose` | pilote unique, imprimé identiquement sur les quatre cibles |

Rose n'ayant pas de modules, les fichiers se concatènent :

```sh
cat compilateur/lecteur_bud.rose \
    briques/systeme/machine.rose briques/systeme/primitives.rose \
    briques/tests_systeme_universel.rose > /tmp/tests_systeme_universel.rose
```

⚠ Piège Rose mesuré : ne pas réutiliser un nom de paramètre (`$chemin`) comme
variable globale de pilote après avoir appelé une fonction qui l'utilise ;
cela rendait `lire_texte("")`. Le pilote utilise `$fichier_test`.

## 3. Comment tester sur chaque plateforme

| Cible | Commande | Attendu |
|---|---|---|
| Interpréteur / JIT (Linux) | `rose /tmp/tests_systeme_universel.rose` | 9 lignes, `TESTS SYSTEME UNIVERSEL VERTS` |
| ELF self-hosté (C0) | `C0 /tmp/tests_systeme_universel.rose > t.elf && chmod +x t.elf && ./t.elf` | sortie identique à l'interpréteur |
| PE32+ AMD64 (Windows) | `rose rir /tmp/tests_systeme_universel.rose > t.rir` puis `./emetteur_pe_x64_nat.elf t.rir > t.exe` ; lancer `t.exe` sous Windows x64 | mêmes lignes ; `repertoire=` contient le chemin réel |
| WASM | `rose transpile /tmp/tests_systeme_universel.rose` puis charger dans `rose/web/` | `fichiers=0`, `temps=0`, `hasard=0`, `sortie=1` |
| Android (ELF64 AArch64) | compiler le `.rose` avec le frontend Android du dépôt (`android-rose/`) | identique à ELF (profil `android`) |

Sur PE, le pilote doit être lancé depuis un répertoire accessible en
écriture (`universel_test.bin` est relatif). Sur WASM, la partie fichiers
est refusée explicitement : le profil ne déclare pas la capacité `fichiers`.

## 4. Preuves de validation

Voir la section « Preuves » du rapport final (tailles, md5, magic `MZ`,
machine `0x8664`, imports résolus, `verifier-res.py`). Aucune exécution de PE
n'a eu lieu : la vérification est structurelle et binaire.

## 5. Limites exactes

- Le PE émis n'est **pas lancé** ici (hôte aarch64) : les appels Win32 sont
  vérifiés par la table d'imports et le désassemblage, pas à l'exécution.
- `argument` / `nb_arguments` restent des stubs sur PE (cause §1).
- `repertoire` sur ELF/WASM/Android rend `"."` : c'est une convention
  portable explicite, pas une interrogation du système.
- Les primitives GC / `mmap` / grands entiers ne sont pas portées vers PE.

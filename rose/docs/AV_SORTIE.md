# AV du PE Windows rose.exe : analyse des dumps

**Date** : 2026-12-11. **Dépôt** : worktree `fork-rose-0198-release`.
**Exe analysé** : `docs/telechargements/rose.exe` = `/tmp/opencode/win_build/rose.exe`,
md5 `3d56982c380768a6357f6f4bb7712aed`, SizeOfImage 0x2a9000 (6 dumps sur 8 ont un
`.text` identique octet pour octet à cet exe ; les 2 plus anciens sont un build
antérieur mais présentent la même classe de faute).

## TL;DR

Les AV ne sont **ni une corruption de tas, ni un accès à un pointeur `-1`**.
`ExceptionInformation = [0, 0xffffffffffffffff]` est la signature d'un **#GP**
(General Protection Fault) transformé en `STATUS_ACCESS_VIOLATION` : les
instructions fautives sont des `movaps`/`movdqa` sur une adresse de pile **non
alignée 16**.

**Cause racine** : `x_frame_fn()` (`compilateur/emetteur_pe_x64.rose:499`) ne
garantit pas que la taille de cadre soit un multiple de 16. Le prologue émis est
`push rbp` (8 octets) puis `sub rsp, n` : pour que RSP soit 16-aligné au point
d'appel (ABI Win64), `n` doit être multiple de 16. Pour `$principal`
(n_slots = 281), `n = 8*281 + 48 = 2296 = 0x8f8 ≡ 8 (mod 16)` : tous les appels
partent avec `rsp ≡ 8 (mod 16)` au lieu de `0`. Le décalage se propage dans
ntdll/KERNELBASE jusqu'au premier `movaps` sur tampon de pile.

Correctif d'une ligne vérifié (voir §7) : arrondir `$n` à 16.

## 1. Inventaire des dumps

| dump | exe | faute | instruction | contexte |
|---|---|---|---|---|
| `dump_rose/…200212.dmp` | build antérieur | `ntdll+0x786bb` | `movaps [rbp+0x170], xmm0` | rbp ≡ 8 |
| `dump_rose2/…223546.dmp` | build antérieur | `KERNELBASE+0x8307e` | `movdqa [rbp+0x10], xmm0` | sortie `ExitProcess` |
| `dump_rose3/…080614.dmp` | courant | `KERNELBASE+0x8307e` | `movdqa [rbp+0x10], xmm0` | sortie `ExitProcess` |
| `dump_rose3/…080615.dmp` | courant | `KERNELBASE+0x8307e` | `movdqa [rbp+0x10], xmm0` | sortie `ExitProcess` |
| `dump_rose3/…080615-1.dmp` | courant | `ntdll+0x786bb` | `movaps [rbp+0x170], xmm0` | chemin `CreateFileA` |
| `dump_rose4/…080752.dmp` | courant | `ntdll+0x120747` | `movaps [rcx+0x200], xmm6` | page heap, capture de pile |
| `dump_rose4/…080752-1.dmp` | courant | idem | idem | idem |
| `dump_rose4/…080753.dmp` | courant | idem | idem | idem |

Les 3 dumps page heap tombent à la même adresse `ntdll+0x120747` avec les mêmes
valeurs de registres hors adresses (pile et tas) : `rax=0, rsi=r10=0x10000b,
rdi=0, r8=0x100000, r12=5, r13=0x25, r14=0` ; `rcx=rbx` et `rcx ≡ 8 (mod 16)`
dans les trois.

## 2. Méthode

- **Parseur minidump** (`/tmp/opencode/av_sortie/mdmp.py`) : en-tête MDMP,
  répertoire de streams, ThreadList, ModuleList, ExceptionStream + CONTEXT
  AMD64, MemoryList/Memory64List (lecture mémoire par plages).
- **Unwinder x64** (`/tmp/opencode/av_sortie/unwind.py`) : pour chaque trame,
  lecture de `.pdata`/`.xdata` de l'image **telle que mappée dans le dump**
  (`peimg.py`), application des codes `UNWIND_INFO` (`PUSH_NONVOL`,
  `ALLOC_SMALL/LARGE`, `SET_FPREG`, `SAVE_NONVOL`, chaînage), PC de recherche =
  adresse de retour − 1 pour les trames suivantes. C'est l'algorithme
  équivalent à `RtlVirtualUnwind`/`UsePdataToFindReturnAddress`, pas un
  balayage de pile.
- **Désassemblage** : capstone (x86-64) sur les octets relus dans le dump, ou
  `llvm-objdump` sur `rose.exe` pour le code de l'exe (identique au dump).
- **Symboles** : table d'export de chaque DLL lue dans le dump ; les noms
  affichés (`RtlSetBits+0x35a`, …) sont des `export+offset` approximatifs
  (l'export le plus proche), pas des symboles PDB.

## 3. Chaîne d'appels complète (dump page heap, `080752.dmp`)

Déroulée par `.pdata`, du haut (faute) vers le bas (appelant) :

```
#00 ntdll!RtlCaptureContext+0xd7        rip=ntdll+0x120747   rsp=0xb39e5fe138
#01 ntdll!RtlVirtualUnwind2+0x2e9       rip=ntdll+0x0f7a9
#02 ntdll!RtlWalkFrameChain+0x2a       rip=ntdll+0x0396da
#03 ntdll!RtlCaptureStackBackTrace+0x42 rip=ntdll+0x039652
#04 ntdll (interne tas)                 rip=ntdll+0x05ef7a
#05 verifier.dll                       rip=verifier+0x4fcb
#06 verifier.dll                       rip=verifier+0x2675
#07 ntdll (interne tas)                 rip=ntdll+0x05f657
#08 ntdll (interne tas)                 rip=ntdll+0x061e6a
#09 ntdll!RtlAllocateHeap+0xf01         rip=ntdll+0x01ea31
#10 ntdll!RtlAllocateHeap+0xad4         rip=ntdll+0x01e604  rbp=0xb39e5ff7c0
#11 rose.exe+0x1027                    rip=rose+0x1027     rsp=0xb39e5feec8
```

Lecture : le page heap (`verifier.dll`) capture la pile de chaque allocation
(`RtlCaptureStackBackTrace` → `RtlWalkFrameChain` → `RtlVirtualUnwind` →
`RtlCaptureContext`). La trame #11 est le **retour de l'appel `HeapAlloc`** de
`$principal` :

```
140001000: 55                    push rbp
140001001: 48 89 e5              mov rbp, rsp
140001004: 48 81 ec f8 08 00 00  sub rsp, 0x8f8        ← 8 mod 16 !
14000100b: ff 15 …               call [GetProcessHeap]
140001011: 48 8b c8              mov rcx, rax
140001014: 48 31 d2              xor rdx, rdx
140001017: 49 b8 18 00 …         mov r8, 0x18
140001021: ff 15 …               call [HeapAlloc]      ← retour = 0x140001027
```

La première allocation du moteur (descripteur de 24 octets) suffit à déclencher
la capture de pile, donc l'AV. C'est pour cela que le page heap ne change pas
la cause : il rend seulement la faute immédiate.

### Pourquoi `movaps` faute

```
ntdll+0x120730: push rcx          ; CONTEXT *
ntdll+0x120732: pushfq
ntdll+0x120733: sub rsp, 0x28
ntdll+0x120747: movaps [rcx+0x200], xmm6     ; FAUTE
```

`movaps` exige une adresse 16-alignée. Mesures du dump :
`rsp(faute) = 0xb39e5fe138`, donc `rsp(entrée) = 0xb39e5fe138 + 0x38 = 0xb39e5fe170 ≡ 0 (mod 16)`
alors qu'une entrée de fonction correcte vaut `8 (mod 16)` ; `rcx = 0xb39e5fe1d8 = rsp(entrée)+0x68 ≡ 8 (mod 16)`.
Avec une pile correcte, `rcx` serait aligné. Le `#GP` est rapporté en
`0xC0000005` avec adresse `-1`.

## 4. Les deux autres sites de faute : même mécanisme

`KERNELBASE+0x8307e` (`dump_rose2`, `version`/`info`) :

```
KERNELBASE+0x82fe0: mov [rsp+0x10], rbx ; mov [rsp+0x20], rsi
                    push rbp ; push rdi ; push r12 ; push r14 ; push r15   (= 40 o)
                    lea rbp, [rsp-0x1040]
                    mov eax, 0x1140 ; call __chkstk ; sub rsp, rax
KERNELBASE+0x8307e: movdqa [rbp+0x10], xmm0     ; FAUTE
```

Chaîne : `rose.exe+0x2a4cff` (wrapper `quitter` : `sub rsp,0x40` puis
`call [ExitProcess]`) → `ExitProcess` → `RtlExitUserProcess` →
`LdrShutdownProcess` → … → `movdqa`. Avec l'ABI respectée, `rbp` serait
`≡ 0 (mod 16)` ; mesuré `0xda09ffdd08 ≡ 8`. Même conclusion : l'appelant
(rose) a passé une pile décalée de 8.

`ntdll+0x786bb` (`080615-1`, exécution d'un programme) :

```
ntdll+0x78550: … push rbp ; push r12 ; push r13 ; push r14 ; push r15
               lea rbp, [rsp-0x1b0] ; sub rsp, 0x2b0
ntdll+0x786bb: movaps [rbp+0x170], xmm0          ; FAUTE
```

Chaîne : `rose.exe+0x2a351b` → `CreateFileA` → KERNELBASE → ntdll. `rbp`
mesuré `≡ 8` au lieu de `0`.

**Tous les sites de faute sont des `movaps`/`movdqa` sur tampon de pile, et
tous les `rbp`/`rcx` mesurés valent 8 modulo 16.**

## 5. Cause racine dans l'émetteur

`compilateur/emetteur_pe_x64.rose` :

```
fn x_frame_fn($f: entier) -> entier {
  $n = 8 * $x_fnslot[$f] + 48
  si ($n < 2048) { $n = 2048 }
  retour $n
}
```

- `$principal` du moteur a `n_slots 281` (RIR : `/tmp/opencode/fix23/t/assemble.rir:32338`),
  d'où `0x8f8`, exactement le `sub rsp` lu dans le dump.
- 281 est impair ⇒ `8*281` ≡ 8 (mod 16) ; 48 est multiple de 16 ⇒ cadre ≡ 8.
- Les autres cadres sont des constantes multiples de 16 (64, 80, 96, …, 688,
  2048) : sur les 1407 prologues `push rbp; mov rbp,rsp; sub rsp,…` de l'exe,
  **un seul** est non aligné : celui de `$principal` (`0x8f8`). Mais comme c'est
  le point d'entrée, tous les appels de tout le processus héritent du décalage
  (chaque prologue préserve la parité : entrée 0 → push → 8 → sub (multiple de
  16) → 8).
- Toute fonction à nombre impair de slots ≥ 250 reproduirait le défaut.

## 6. Défauts secondaires (n'excluent pas la cause principale)

### 6a. La section `.pdata` ne contient pas le RUNTIME_FUNCTION

`$data_sz = 1024` (la section `.data` fait 0x400 octets) mais les offsets sont
calculés avec `512` :

```
$off_pdata = $off_data + 512          # tombe DANS .data
$rva_pdata = align($rva_data + 512)
```

`$pd` est écrit après `$dat` (1024 o) : le vrai RUNTIME_FUNCTION atterrit à
`$off_data + 1024`, c'est-à-dire là où l'en-tête déclare `.rsrc`. Vérifié sur
l'exe : à l'offset déclaré `.pdata`, on lit les noms d'imports
(`cessHeap`, `HeapAlloc`, `HeapFree`…) ; le vrai contenu
(`00 10 00 00 | d0 54 2a 00 | 18 70 2a 00 | … | 01 0b 04 00 …`) est à
`0x2a4e00`, offset déclaré `.rsrc`. Dans le dump, l'annuaire d'exceptions pointe
donc sur des chaînes d'imports : aucune trame rose.exe ne peut être déroulée
par Windows (notre unwinder s'arrête d'ailleurs à `#11`, `[rsp]` y valant 0).

### 6b. Un seul RUNTIME_FUNCTION pour tout `.text`, avec `x_frame()` = 688

L'entrée couvre `[.text, .text+text_len)` et décrit un prologue de 11 octets
avec `sub rsp, 688`. C'est faux pour les fonctions à cadre 2048 et pour
`$principal` (0x8f8/0x900) : même avec 6a corrigé, le déroulement exception
serait faux pour la majorité des fonctions. Le correctif propre est une entrée
par fonction avec son `UNWIND_INFO` (chantier séparé ; non fait ici).

Ces deux défauts ne causent pas l'AV : celle-ci a lieu dans ntdll/KERNELBASE
avant toute activité d'exception côté rose.

## 7. Reproduction sous Wine (préfixe `.preuve_exec_win`)

Le préfixe amd64 prémonté fonctionne via
`qemu-x86_64-static -L .preuve_exec_win/wine-amd64 …/wine64`. PE réduit généré
par l'émetteur (programme : `ecrire_bytes`, `lire_texte`, table, `2+2`), avec un
RIR à `n_slots 251` pour rendre `x_frame_fn` non aligné :

| cadre de `$principal` | prologue | résultat wine |
|---|---|---|
| `0x808` (8 mod 16, émetteur actuel) | `48 81 ec 08 08 00 00` | **blocage**, aucun affichage, `rc=124` (timeout 40 s) |
| `0x810` (émetteur corrigé §8 patch 01) | `48 81 ec 10 08 00 00` | `bonjour54`, `rc=0` |

Le même écart est observé en passant `0x800 → 0x808` sur un PE à 2 slots.
Wine ne reproduit pas l'AV Windows exacte (son ntdll n'utilise pas `movaps` sur
les mêmes tampons) : sous Wine le symptôme est un blocage, mais la différence
A/B prouve que le décalage de 8 change bien le comportement.

## 8. Diffs corrigés proposés

### Patch 01 (cause de l'AV) : arrondir le cadre à 16

Fichier : `/tmp/opencode/av_sortie/patch_01_frame_align.diff`

```diff
 fn x_frame_fn($f: entier) -> entier {
   $n = 8 * $x_fnslot[$f] + 48
   si ($n < 2048) { $n = 2048 }
+  # ABI Win64 : RSP doit être 16-aligné AU POINT D'APPEL. Le prologue fait
+  # push rbp (8 octets) puis sub rsp, n : n doit donc être multiple de 16,
+  # sinon tous les appels de la fonction (et de ses callees) sont décalés de 8.
+  $r = $n % 16
+  si ($r != 0) { $n = $n + 16 - $r }
   retour $n
 }
```

Vérifié : émetteur reconstruit depuis la source patchée avec `fix23.elf`
(`rir` + `aot-rir`), PE généré pour `n_slots 251` → prologue
`48 81 ec 10 08 00 00` (`0x810`) et `bonjour54` sous Wine.

### Patch 02 (défaut secondaire) : offsets de `.pdata`

Fichier : `/tmp/opencode/av_sortie/patch_02_pdata_offsets.diff`

```diff
-  $off_pdata = $off_data + 512
+  $off_pdata = $off_data + $data_sz
   $off_rsrc = $off_pdata + 512
-  $rva_pdata = partie_entiere(($rva_data + 512 + 4095) / 4096) * 4096
+  $rva_pdata = partie_entiere(($rva_data + $data_sz + 4095) / 4096) * 4096
```

Vérifié : le PE produit a `.pdata` à l'offset 0x4400 qui contient bien
`00 10 00 00 c3 4b 00 00 18 60 00 00 …` (RUNTIME_FUNCTION + UNWIND_INFO), et
`.rsrc` se déplace à 0x4600 ; le PE s'exécute toujours (`bonjour54`, rc=0).

## 9. Limites honnêtes

- L'exe complet n'a **pas** été reconstruit avec les patchs (≈ 90 min de
  génération) : la preuve finale sur le moteur complet revient au demandeur.
  La preuve ici est : dumps + désassemblage + arithmétique d'alignement +
  A/B Wine sur PE réduits + reconstruction de l'émetteur.
- Wine ne produit pas la même AV que Windows (blocage au lieu de #GP) : il ne
  reproduit que le changement de comportement dû au décalage.
- Les deux dumps du 10/12 viennent d'un build antérieur de rose.exe (`.text`
  différent) ; ils montrent la même classe de faute, ce qui indique que le
  défaut existait déjà.
- La reconstruction exacte des trames ntdll repose sur `.pdata` des DLL
  du dump (présent et complet), mais les noms de fonctions affichés sont des
  `export+offset` approximatifs.
- Le page heap ne contient ici **aucun bloc corrompu à chercher** : la faute se
  produit pendant l'enregistrement de la trace d'allocation, avant la création
  du bloc. La piste « métadonnées page heap » ne s'applique donc pas à ce cas.

## 10. Artefacts (volatils)

`/tmp/opencode/av_sortie/` : `mdmp.py`, `peimg.py`, `unwind.py`,
`patch_01_frame_align.diff`, `patch_02_pdata_offsets.diff`, `fixes.diff`,
`chain_pageheap.txt`, `chain_version_exit.txt`, `chain_exec.txt`,
`orig.rose`/`fix.rose`/`f1.rose`/`f2.rose`, `wine/` (PE de test A/B).

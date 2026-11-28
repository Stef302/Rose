# Brique #5 — Opérations SIMD génériques dans le backend universel

**État : ✅ module WASM SIMD valide et exécuté, sans shader ni matériel nommé.**

## Ajout au backend

`compilateur/backend_universel.rose` (modification ciblée, une seule) :

- 4 opérations abstraites ajoutées en fin de table (codes stables 21..24) :
  `vset` (splat d'un lane i32), `vadd`, `vmul`, `vstore` ;
- `bu_arity` étendue ; `bu_encoder_table` n'annonce ces codes **que** pour la
  famille pile (WASM SIMD) — les autres cibles les refusent proprement ;
- le profil `bu_cible("wasm")` déclare `simd=1`, `vreg_base=8`, `nvregs=8`
  (données, jamais de `si cible == wasm` dans la logique de traduction) ;
- `bu_pile_encode` émet le préfixe `0xFD` + opcode LEB :
  `i32x4.splat`=17, `i32x4.add`=134 (0x86), `i32x4.mul`=146 (0x92),
  `v128.store`=11 (0x0B) ;
- l'enveloppe WASM déclare 8 locaux `v128` (type 0x7B) **uniquement** quand la
  suite utilise réellement une op SIMD : les modules sans SIMD conservent leur
  taille historique (88 octets dans `briques/tests_backend.rose`).

## Appel depuis Rose

Une suite abstraite quelconque :

```
bu_ajouter($seq, bu_operation("imm", [0, 3]))
bu_ajouter($seq, bu_operation("vset", [8, 0, 0]))
bu_ajouter($seq, bu_operation("imm", [1, 4]))
bu_ajouter($seq, bu_operation("vset", [9, 1, 0]))
bu_ajouter($seq, bu_operation("vadd", [10, 8, 9]))
bu_ajouter($seq, bu_operation("vmul", [11, 8, 9]))
bu_ajouter($seq, bu_operation("vstore", [2, 10, 0]))
```

`briques/tests_simd.rose` vérifie les codes, les opcode bytes et écrit le
module via la brique d'octets exacts (sous l'interpréteur Rust, `octet_brut`
de `bu_emettre` rend `caractere(v)` = UTF-8 sur 2 octets pour v >= 128).

## Preuve

```
$ sed '/^fn octet_brut(v: entier) -> chaine {/,/^}/d' \
    compilateur/backend_universel.rose > /tmp/simd_prog.rose
$ cat briques/io/octets.rose briques/tests_simd.rose \
    >> /tmp/simd_prog.rose
$ ROSE_SANS_JIT=1 rose /tmp/simd_prog.rose
TESTS SIMD VERTS : 10 contrôles, module WASM SIMD de 136 octets
$ node -e "...WebAssembly.validate(fs.readFileSync(...))..."
size 137 valid true
$ node -e "...WebAssembly.instantiate(...).exports.f()..."
f() = 3
$ C0=2db168b907b4a874712857d3957fd078 ; $C0 simd_prog.rose > simd.elf ; ./simd.elf
TESTS SIMD VERTS : 10 contrôles, module WASM SIMD de 136 octets  (rc=0)
$ node -e "...WebAssembly.validate(...)"    # module réécrit par l'ELF C0
valid true
SIMD instructions executed, no trap
$ cat compilateur/backend_universel.rose briques/tests_backend.rose > /tmp/.../prog.rose
$ ROSE_SANS_JIT=1 rose /tmp/.../prog.rose | tail -1
TOTAL 30/30
```

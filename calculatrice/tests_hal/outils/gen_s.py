#!/usr/bin/env python3
# gen_s.py -- reconstitue rose_app.s à partir de code.bin + manifeste.
# Entrée : manifeste sur stdin (lignes ENTRY/EXTERN/POOL du pilote Rose).
# Sortie : rose_app.s (octets en .byte, mots de pool en .word symbole).
import sys

manifest = sys.stdin.read().splitlines()
entry = None
pool = {}
noms = {}
for line in manifest:
    if line.startswith("ENTRY "):
        entry = int(line.split()[1])
    elif line.startswith("EXTERN "):
        _, idx, nom = line.split()
        noms[int(idx)] = nom
    elif line.startswith("MOV "):
        _, pos, ext = line.split()
        pool[int(pos)] = int(ext)

code = open("code.bin", "rb").read()
assert entry is not None, "manifeste sans ENTRY"
assert entry < len(code), "ENTRY hors du code"

out = [".syntax unified", ".thumb", ".text",
       ".eabi_attribute 26, 1  @ ABI_enum_size = packed",
       ".eabi_attribute 28, 1  @ ABI_VFP_args = AAPCS VFP",
       ".eabi_attribute 10, 8  @ FP_arch = ARMv8-a FP-D16",
       ".eabi_attribute 27, 1  @ ABI_HardFP_use = single precision"]
i = 0
while i < len(code):
    if i == entry:
        out += [".thumb_func", ".globl rose_executer", "rose_executer:"]
    if i in pool:
        assert i % 2 == 0, "movw non aligné: %d" % i
        out.append("movw r3, #:lower16:" + noms[pool[i]])
        out.append("movt r3, #:upper16:" + noms[pool[i]])
        i += 8
        continue
    j = i
    while j < len(code) and j not in pool and not (j == entry and i < entry):
        j += 1
    for k in range(i, j, 16):
        out.append(".byte " + ", ".join("0x%02x" % b for b in code[k:min(k + 16, j)]))
    i = j
if entry == len(code):
    out += [".thumb_func", ".globl rose_executer", "rose_executer:"]

open("rose_app.s", "w").write("\n".join(out) + "\n")
utilises = sorted(set(noms[e] for e in pool.values()))
print("rose_app.s : %d octets, entrée %d, %d mot(s) de pool, externes %s"
      % (len(code), entry, len(pool), ",".join(utilises)))

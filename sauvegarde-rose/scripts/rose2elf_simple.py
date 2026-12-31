#!/usr/bin/env python3
"""
Émetteur ELF aarch64 simple et correct pour Rose.

Supporte le cas d'usage principal :
  fn $principal() { afficher("texte") }

Usage:
    python3 rose2elf_simple.py programme.rose sortie.elf
"""
import struct
import sys
import re

# ── Encodage aarch64 ──────────────────────────────────────────────────

def movz(rd, imm):
    return 0xD2800000 | ((imm & 0xFFFF) << 5) | rd

def adr(rd, offset):
    imm = offset & 0x1FFFFF
    op = (imm & 0x1FFFFC) << 3
    op |= (imm & 0x3) << 29
    return 0x10000000 | op | rd

def svc():
    return 0xD4000001

def stp(rt, rt2, rn, imm):
    return 0xA9800000 | ((imm & 0x7F) << 15) | (rt2 << 10) | (rn << 5) | rt

def ldp(rt, rt2, rn, imm):
    return 0xA8C10000 | ((imm & 0x7F) << 15) | (rt2 << 10) | (rn << 5) | rt

def ret():
    return 0xD65F03C0

# ── Extraction des chaînes ────────────────────────────────────────────

STRING_RE = re.compile(r'afficher\s*\(\s*"([^"]*)"\s*\)')

def extract_strings(source):
    """Extrait les chaînes passées à afficher()."""
    strings = []
    for m in STRING_RE.finditer(source):
        strings.append(m.group(1))
    return strings

# ── Construction du code machine ──────────────────────────────────────

def build_code(strings):
    """
    Construit le code machine pour :
      stp x29, x30, [sp, #-16]!   ; sauvegarde
      mov x29, sp                  ; frame pointer
      # Pour chaque afficher("texte") :
      mov x0, #1                   ; fd = stdout
      adr x1, string_i             ; x1 = adresse de la chaîne
      mov x2, #len                 ; x2 = longueur
      mov x8, #64                  ; syscall write
      svc #0
      # Fin :
      mov x0, #0                   ; code de retour = 0
      ldp x29, x30, [sp], #16      ; restauration
      ret                          ; retour
      # Puis les chaînes
    """
    code = []
    # Prologue
    code.append(stp(29, 30, 31, -16))
    code.append(0x910003FD)  # mov x29, sp (add x29, sp, #0)
    
    # Pour chaque chaîne, émettre un write
    string_offsets = []
    for i, s in enumerate(strings):
        # mov x0, #1 (stdout)
        code.append(movz(0, 1))
        # adr x1, string_i (sera patché plus tard)
        code.append(adr(1, 0))  # placeholder
        string_offsets.append(len(code) - 1)  # index de l'instruction adr
        # mov x2, #len
        code.append(movz(2, len(s.encode('utf-8'))))
        # mov x8, #64 (write)
        code.append(movz(8, 64))
        # svc #0
        code.append(svc())
    
    # mov x0, #0 (exit code 0)
    code.append(movz(0, 0))
    # mov x8, #93 (exit)
    code.append(movz(8, 93))
    # svc #0
    code.append(svc())
    
    # Calculer les offsets des chaînes
    code_size = len(code) * 4
    str_data = b''
    for i, s in enumerate(strings):
        str_offset = code_size + len(str_data)
        # PatchER l'instruction adr
        idx = string_offsets[i]
        rel_offset = str_offset - (idx * 4)
        code[idx] = adr(1, rel_offset)
        str_data += s.encode('utf-8') + b'\x00'
    
    # Pad à 4 octets
    while len(str_data) % 4 != 0:
        str_data += b'\x00'
    
    code_bytes = b''.join(struct.pack('<I', insn) for insn in code)
    return code_bytes + str_data

# ── Construction ELF ──────────────────────────────────────────────────

def build_elf(code: bytes, base=0x400000) -> bytes:
    e_ident = b'\x7fELF' + bytes([2, 1, 1, 0]) + b'\x00' * 8
    e_type = struct.pack('<H', 2)
    e_machine = struct.pack('<H', 183)
    e_version = struct.pack('<I', 1)
    e_entry = struct.pack('<Q', base + 0xB0)
    e_phoff = struct.pack('<Q', 64)
    e_shoff = struct.pack('<Q', 0)
    e_flags = struct.pack('<I', 0)
    e_ehsize = struct.pack('<H', 64)
    e_phentsize = struct.pack('<H', 56)
    e_phnum = struct.pack('<H', 1)
    e_shentsize = struct.pack('<H', 0)
    e_shnum = struct.pack('<H', 0)
    e_shstrndx = struct.pack('<H', 0)
    
    elf_header = e_ident + e_type + e_machine + e_version + e_entry + e_phoff + e_shoff + e_flags + e_ehsize + e_phentsize + e_phnum + e_shentsize + e_shnum + e_shstrndx
    
    total_size = 0xB0 + len(code)
    
    p_type = struct.pack('<I', 1)
    p_flags = struct.pack('<I', 5)
    p_offset = struct.pack('<Q', 0)
    p_vaddr = struct.pack('<Q', base)
    p_paddr = struct.pack('<Q', base)
    p_filesz = struct.pack('<Q', total_size)
    p_memsz = struct.pack('<Q', total_size)
    p_align = struct.pack('<Q', 0x1000)
    
    phdr = p_type + p_flags + p_offset + p_vaddr + p_paddr + p_filesz + p_memsz + p_align
    
    padding = b'\x00' * (0xB0 - len(elf_header) - len(phdr))
    
    return elf_header + phdr + padding + code

# ── Main ──────────────────────────────────────────────────────────────

def main():
    if len(sys.argv) != 3:
        print("Usage: python3 rose2elf_simple.py programme.rose sortie.elf")
        sys.exit(1)
    
    src_file = sys.argv[1]
    out_file = sys.argv[2]
    
    with open(src_file, 'r') as f:
        source = f.read()
    
    strings = extract_strings(source)
    if not strings:
        print("Erreur: aucune chaîne afficher() trouvée")
        sys.exit(1)
    
    code = build_code(strings)
    elf = build_elf(code)
    
    with open(out_file, 'wb') as f:
        f.write(elf)
    
    print(f"ELF produit: {out_file} ({len(elf)} octets)")
    print(f"  Chaînes: {strings}")

if __name__ == '__main__':
    main()

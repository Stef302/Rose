#!/usr/bin/env python3
"""Contrôle structurel d'un PE32+ produit par l'émetteur Rose pur.

Usage : python3 briques/reversible/verifier_pe.py fichier.exe
Vérifie : magic MZ/PE, machine, optional header PE32+, sections bornées dans
le fichier, point d'entrée dans une section exécutable. Aucune exécution
Windows n'est nécessaire (contrôle structurel, pas fonctionnel).
"""
import struct
import sys
from pathlib import Path


def check(path):
    d = Path(path).read_bytes()
    assert d[:2] == b'MZ', 'magic MZ absent'
    pe = struct.unpack_from('<I', d, 0x3C)[0]
    assert d[pe:pe + 4] == b'PE\0\0', 'signature PE absente'
    machine, nsec = struct.unpack_from('<HH', d, pe + 4)
    assert machine in (0xAA64, 0x8664), 'machine ni aarch64 ni x86-64'
    opt = pe + 24
    magic = struct.unpack_from('<H', d, opt)[0]
    assert magic == 0x20B, 'optional header pas en PE32+'
    entry = struct.unpack_from('<I', d, opt + 16)[0]
    size_opt = struct.unpack_from('<H', d, pe + 20)[0]
    sec0 = opt + size_opt
    sections = []
    for i in range(nsec):
        o = sec0 + 40 * i
        name = d[o:o + 8].rstrip(b'\0').decode('ascii', 'replace')
        vsize, va, rawsize, rawptr = struct.unpack_from('<IIII', d, o + 8)
        chars = struct.unpack_from('<I', d, o + 36)[0]
        assert rawptr + rawsize <= len(d), 'section %s hors fichier' % name
        sections.append((name, va, vsize, rawptr, rawsize, chars))
    ex = [s for s in sections if s[5] & 0x20000000]
    assert ex, 'aucune section exécutable'
    assert any(s[1] <= entry < s[1] + max(s[2], s[4]) for s in ex), \
        'point d entrée hors section exécutable'
    return machine, magic, [s[0] for s in sections]


if __name__ == '__main__':
    m, magic, names = check(sys.argv[1])
    print('PE STRUCTUREL VALIDE : machine=0x%04x optional=0x%04x sections=%s' %
          (m, magic, ','.join(names)))

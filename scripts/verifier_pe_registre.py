#!/usr/bin/env python3
"""Vérification STRUCTURELLE d'un PE32+ émis par compilateur/emetteur_pe_x64.rose.

Contrôle, sans exécuter le binaire (l'hôte est aarch64) :
  * signature MZ / PE, machine 0x8664, optional magic 0x20B ;
  * DEUX descripteurs d'import (KERNEL32.DLL, ADVAPI32.DLL), chacun avec sa
    propre ILT/IAT terminée par un nul (un seul tableau partagé ferait
    résoudre RegSetValueExW depuis KERNEL32) ;
  * ADVAPI32 contient réellement RegOpenKeyExW et RegSetValueExW ;
  * au moins une instruction FF 15 (call [rip+disp32]) vise l'entrée IAT de
    RegSetValueExW : l'appel est ÉMIS, pas seulement importé.

Usage : python3 scripts/verifier_pe_registre.py fichier.exe
Sortie : une ligne « OK <n>/<n> » ou « ECHEC ... », rc 0 / 1.
"""
import struct
import sys


def u16(d, o):
    return struct.unpack_from('<H', d, o)[0]


def u32(d, o):
    return struct.unpack_from('<I', d, o)[0]


def main(path):
    d = open(path, 'rb').read()
    checks = []

    def check(name, ok):
        checks.append((name, bool(ok)))
        print(('OK   ' if ok else 'ECHEC ') + name)

    check('magic_MZ', d[:2] == b'MZ')
    if len(d) < 128:
        print('ECHEC fichier trop court')
        return 1
    pe = u32(d, 60)
    check('signature_PE', d[pe:pe + 4] == b'PE\0\0')
    machine, nsec = u16(d, pe + 4), u16(d, pe + 6)
    opt = pe + 24
    check('machine_0x8664', machine == 0x8664)
    check('optional_magic_PE32plus', u16(d, opt) == 0x20B)

    secs = []
    for i in range(nsec):
        o = opt + 240 + i * 40
        name = d[o:o + 8].rstrip(b'\0').decode('ascii', 'replace')
        vs, va, rs, ptr = struct.unpack_from('<IIII', d, o + 8)
        secs.append((name, va, vs, ptr, rs))

    def r2o(rva):
        for _n, va, vs, ptr, rs in secs:
            if va <= rva < va + max(vs, rs):
                return ptr + (rva - va)
        return None

    imp_rva = u32(d, opt + 112 + 8)
    iat_rva = u32(d, opt + 112 + 12 * 8)
    iat_sz = u32(d, opt + 112 + 12 * 8 + 4)
    o = r2o(imp_rva)
    tables = {}
    dlls = []
    if o is not None:
        for k in range(8):
            oft, _ts, _fw, nm, ft = struct.unpack_from('<IIIII', d, o + k * 20)
            if not ( oft or nm):
                break
            p = r2o(nm)
            if p is None:
                break
            dll = d[p:d.index(b'\0', p)].decode('ascii', 'replace')
            dlls.append(dll)
            names = []
            q = r2o(oft)
            if q is not None:
                j = 0
                while j < 64:
                    ent = struct.unpack_from('<Q', d, q + j * 8)[0]
                    if ent == 0:
                        break
                    np_ = r2o(ent)
                    if np_ is None:
                        break
                    names.append(d[np_ + 2:d.index(b'\0', np_ + 2)].decode('ascii', 'replace'))
                    j += 1
            tables[dll] = (names, oft, ft)
    check('deux_dll_importees', len(dlls) == 2, )
    check('KERNEL32', 'KERNEL32.DLL' in dlls)
    check('ADVAPI32', 'ADVAPI32.DLL' in dlls)
    kn = tables.get('KERNEL32.DLL', ([], 0, 0))[0]
    an = tables.get('ADVAPI32.DLL', ([], 0, 0))[0]
    check('KERNEL32_16_imports', len(kn) == 16)
    check('ADVAPI32_separe', all(x not in kn for x in ('SystemFunction036', 'RegSetValueExW')))
    check('SystemFunction036', 'SystemFunction036' in an)
    check('RegOpenKeyExW', 'RegOpenKeyExW' in an)
    check('RegSetValueExW_import', 'RegSetValueExW' in an)

    # Entrée IAT de RegSetValueExW (indice dans la table ADVAPI32).
    idx = an.index('RegSetValueExW') if 'RegSetValueExW' in an else -1
    adv_ft = tables.get('ADVAPI32.DLL', ([], 0, 0))[2]
    target = adv_ft + 8 * idx if idx >= 0 else -1
    check('IAT_directory_couvre_les_deux_tables', iat_sz >= 8 * (len(kn) + len(an) + 2))

    text_va = secs[0][1] if secs else 0
    text_ptr = secs[0][3] if secs else 0
    calls = 0
    for i in range(text_ptr, len(d) - 6):
        if d[i] == 0xFF and d[i + 1] == 0x15:
            disp = struct.unpack_from('<i', d, i + 2)[0]
            rip = text_va + (i + 2 - text_ptr) + 4
            if rip + disp == target:
                calls += 1
    check('appel_FF15_vers_RegSetValueExW_IAT', calls > 0)

    ok = sum(1 for _n, v in checks if v)
    print('RESULTAT %d/%d' % (ok, len(checks)))
    return 0 if ok == len(checks) else 1


if __name__ == '__main__':
    if len(sys.argv) != 2:
        print('usage: verifier_pe_registre.py fichier.exe')
        sys.exit(2)
    sys.exit(main(sys.argv[1]))

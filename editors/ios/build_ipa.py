#!/usr/bin/env python3
"""
Assemble l'IPA Rose pour iOS à partir de la source editors/ios/.

Produit un IPA STRUCTURELLEMENT CORRECT mais NON SIGNÉ et NON INSTALLABLE :

  Payload/RoseApp.app/
      RoseApp                     Mach-O 64-bit arm64 PLACEHOLDER
      Info.plist                  plist complet (clés injectées par Xcode comprises)
      PkgInfo                     « APPL???? »
      NOTE.txt                    dit clairement ce que ce bundle n'est pas
      AppIcon*.png                icônes (le catalogue Xcode compile en Assets.car)
      web/                        moteur WASM + glue + page, hors-ligne

HONNÊTETÉ : sans Xcode/macOS, le binaire RoseApp n'est PAS le code Swift
compilé. C'est une coquille Mach-O arm64 valide (en-tête + __TEXT + __text).
Aucune signature Apple n'est fabriquée : ni _CodeSignature, ni
embedded.mobileprovision. AltStore/Sideloadly ne peuvent pas transformer
ce stub en application. Le vrai IPA signé se construit sur macOS
(cf. editors/ios/README.md et rose/docs/IOS_BUILD.md).

Le script se vérifie lui-même à la fin (zipfile, plistlib, md5 des
ressources web, en-tête Mach-O) et sort en erreur si l'archive est mauvaise.

Usage : python3 editors/ios/build_ipa.py
"""
import hashlib
import os
import plistlib
import shutil
import struct
import sys
import tempfile
import zipfile

# REPO = racine du dépôt : editors/ios/build_ipa.py → 3 niveaux au-dessus
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
IOS = os.path.join(REPO, 'editors', 'ios')
APP = os.path.join(IOS, 'RoseApp')
WEB = os.path.join(APP, 'web')
OUT_DIR = os.path.join(REPO, 'docs', 'telechargements')
IPA_PATH = os.path.join(OUT_DIR, 'Rose-0.1.98.ipa')
EXE_NAME = 'RoseApp'
BUNDLE = 'RoseApp.app'


def align(x, a):
    return (x + a - 1) & ~(a - 1)


# --------------------------------------------------------------------------
# Mach-O arm64 placeholder
# --------------------------------------------------------------------------
def build_macho():
    MH_MAGIC_64 = 0xfeedfacf
    CPU_TYPE_ARM64 = 0x0100000c
    CPU_SUBTYPE_ARM64_ALL = 0
    MH_EXECUTE = 0x2
    MH_PIE = 0x200000
    MH_TWOLEVEL = 0x80
    LC_SEGMENT_64 = 0x19
    LC_LOAD_DYLINKER = 0xe
    LC_MAIN = 0x80000028
    LC_UUID = 0x1b
    VM_PROT_READ = 0x1
    VM_PROT_EXECUTE = 0x4
    PAGE_SIZE = 0x4000
    SECTION_64_FMT = '<16s16sQQIIIIIIII'
    SECTION_64_SIZE = struct.calcsize(SECTION_64_FMT)

    def section64(sectname, segname, addr, size, offset, align_log2, flags):
        return struct.pack(SECTION_64_FMT,
            sectname.encode('ascii').ljust(16, b'\x00'),
            segname.encode('ascii').ljust(16, b'\x00'),
            addr, size, offset, align_log2, 0, 0, flags, 0, 0, 0)

    def segment64(name, vmaddr, vmsize, fileoff, filesize, maxprot, initprot, sections=b''):
        nsects = len(sections) // SECTION_64_SIZE
        cmdsize = struct.calcsize('<II16sQQQQiiII') + len(sections)
        return struct.pack('<II16sQQQQiiII',
            LC_SEGMENT_64, cmdsize, name.encode('ascii').ljust(16, b'\x00'),
            vmaddr, vmsize, fileoff, filesize, maxprot, initprot, nsects, 0) + sections

    def dylinker(path):
        p = path.encode('ascii') + b'\x00'
        size = align(12 + len(p), 8)
        return (struct.pack('<III', LC_LOAD_DYLINKER, size, 12) + p).ljust(size, b'\x00')

    def lc_uuid(u):
        return struct.pack('<II16s', LC_UUID, 24, u)

    def lc_main(entryoff, stacksize=0):
        return struct.pack('<IIQQ', LC_MAIN, 24, entryoff, stacksize)

    code = struct.pack('<II', 0xd2800000, 0xd65f03c0)  # mov x0,#0 ; ret
    code_len = align(len(code), 16)
    code = code.ljust(code_len, b'\x00')
    TEXT_FLAGS = 0x80000400
    header_size = struct.calcsize('<IiiIIIII')
    dyl = dylinker('/usr/lib/dyld')
    uu = lc_uuid(b'\x52\x6f\x73\x65\x41\x70\x70\x00\x00\x00\x00\x00\x00\x00\x00\x01')
    seg_pagezero = segment64('__PAGEZERO', 0, 0x100000000, 0, 0, 0, 0)
    text_cmd_size = struct.calcsize('<II16sQQQQiiII') + SECTION_64_SIZE
    linkedit_cmd_size = struct.calcsize('<II16sQQQQiiII')
    mn_size = 24
    sizeofcmds = len(seg_pagezero) + text_cmd_size + linkedit_cmd_size + len(dyl) + len(uu) + mn_size
    text_fileoff = align(header_size + sizeofcmds, 16)
    text_vmaddr = PAGE_SIZE
    text_filesize = code_len
    linkedit_fileoff = align(text_fileoff + text_filesize, 16)
    sect = section64('__text', '__TEXT', text_vmaddr, code_len, text_fileoff, 4, TEXT_FLAGS)
    seg_text = segment64('__TEXT', text_vmaddr, align(text_filesize, PAGE_SIZE),
                         text_fileoff, text_filesize,
                         VM_PROT_READ | VM_PROT_EXECUTE, VM_PROT_READ | VM_PROT_EXECUTE, sect)
    seg_linkedit = segment64('__LINKEDIT', text_vmaddr + align(text_filesize, PAGE_SIZE),
                             PAGE_SIZE, linkedit_fileoff, 0, VM_PROT_READ, VM_PROT_READ)
    mn = lc_main(text_fileoff, 0)
    header = struct.pack('<IiiIIIII', MH_MAGIC_64, CPU_TYPE_ARM64, CPU_SUBTYPE_ARM64_ALL,
                         MH_EXECUTE, 6, sizeofcmds, MH_PIE | MH_TWOLEVEL, 0)
    out = bytearray()
    out += header + seg_pagezero + seg_text + seg_linkedit + dyl + uu + mn
    out += b'\x00' * (text_fileoff - len(out))
    out += code
    out += b'\x00' * (linkedit_fileoff - len(out))
    return bytes(out)


# --------------------------------------------------------------------------
# Contenu du bundle
# --------------------------------------------------------------------------
NOTE = """\
NOTE.txt - RoseApp.app (bundle structurel de demonstration)
===========================================================

Ce bundle N'EST PAS une application iOS utilisable :

- L'executable « RoseApp » est un PLACEHOLDER : un Mach-O arm64 minimal
  (en-tete + segment __TEXT + instruction « mov x0,#0; ret »), PAS le code
  Swift/SwiftUI du projet editors/ios/RoseApp.xcodeproj.
- Cet IPA n'est PAS signe par Apple : aucun certificat, aucune signature
  codesign, aucun provisioning profile (pas de _CodeSignature, pas de
  embedded.mobileprovision).
- Les ressources web (web/) et les icones sont reelles, mais sans binaire
  compile UIKit/WebKit n'est jamais charge.

AltStore, Sideloadly ou un certificat Apple ne peuvent donc PAS rendre cet
IPA utilisable : re-signer un stub sans code ne produit pas l'application
(au mieux elle se ferme immediatement, au pire iOS refuse l'installation).
La signature ad-hoc eventuelle d'un outil de sideloading ne change rien :
il n'y a aucun code Swift a executer.

Pour obtenir une vraie application :
  1. compiler editors/ios/RoseApp.xcodeproj avec Xcode sur macOS ;
  2. signer avec votre equipe Apple Developer ;
  3. archiver puis exporter un IPA signe (voir rose/docs/IOS_BUILD.md).

Le moteur Rose embarque (web/rose.wasm + glue JS) est complet et testable
dans un navigateur : ouvrir web/index.html dans Safari ou Chrome.
"""


def info_plist_ipa(source_plist, a_des_icones):
    """Info.plist de l'IPA : source + clés qu'Xcode injecte normalement."""
    with open(source_plist, 'rb') as f:
        info = plistlib.load(f)
    # Injectées par Xcode pendant la compilation (ProcessInfoPlistFile).
    info['CFBundleSupportedPlatforms'] = ['iPhoneOS']
    info['MinimumOSVersion'] = '15.0'
    info['UIDeviceFamily'] = [1, 2]
    if a_des_icones:
        # Icônes livrées en PNG libres (pas d'Assets.car compilé) :
        # c'est l'ancien mécanisme CFBundleIconFiles qui les référence.
        info['CFBundleIcons'] = {
            'CFBundlePrimaryIcon': {'CFBundleIconFiles': ['AppIcon60x60']},
        }
        info['CFBundleIcons~ipad'] = {
            'CFBundlePrimaryIcon': {'CFBundleIconFiles': ['AppIcon76x76']},
        }
    info.pop('CFBundleIconName', None)  # seulement valable avec Assets.car
    return plistlib.dumps(info, fmt=plistlib.FMT_XML, sort_keys=False)


def copier_web(app_dir):
    noms = sorted(os.listdir(WEB)) if os.path.isdir(WEB) else []
    if not noms:
        raise SystemExit('ERREUR : editors/ios/RoseApp/web/ est vide ou absent')
    os.makedirs(os.path.join(app_dir, 'web'), exist_ok=True)
    for nom in noms:
        src = os.path.join(WEB, nom)
        if os.path.isfile(src):
            shutil.copy2(src, os.path.join(app_dir, 'web', nom))
    return noms


def copier_icones(app_dir):
    icon_src = os.path.join(APP, 'Assets.xcassets', 'AppIcon.appiconset', 'AppIcon-1024.png')
    if not os.path.exists(icon_src):
        print('AVERTISSEMENT : icône absente :', icon_src)
        return False
    shutil.copy2(icon_src, os.path.join(app_dir, 'AppIcon-1024.png'))
    try:
        from PIL import Image
    except ImportError:
        print('AVERTISSEMENT : Pillow absent, seules AppIcon-1024.png est livrée')
        return True
    im = Image.open(icon_src)
    tailles = {'AppIcon60x60@2x.png': 120, 'AppIcon60x60@3x.png': 180,
               'AppIcon76x76@2x~ipad.png': 152}
    for nom, px in tailles.items():
        im.resize((px, px), Image.LANCZOS).save(os.path.join(app_dir, nom), 'PNG')
    return True


# --------------------------------------------------------------------------
# Assemblage + vérification
# --------------------------------------------------------------------------
def sha256_fichier(chemin):
    h = hashlib.sha256()
    with open(chemin, 'rb') as f:
        for bloc in iter(lambda: f.read(1 << 20), b''):
            h.update(bloc)
    return h.hexdigest()


def assembler():
    os.makedirs(OUT_DIR, exist_ok=True)
    stage = tempfile.mkdtemp(prefix='rose-ipa-', dir='/tmp/opencode')
    app_dir = os.path.join(stage, 'Payload', BUNDLE)
    os.makedirs(app_dir, exist_ok=True)

    # 1. Exécutable placeholder.
    exe = build_macho()
    exe_path = os.path.join(app_dir, EXE_NAME)
    with open(exe_path, 'wb') as f:
        f.write(exe)
    os.chmod(exe_path, 0o755)

    # 2. Info.plist (source Xcode + clés de build) et PkgInfo.
    avec_icones = copier_icones(app_dir)
    with open(os.path.join(app_dir, 'Info.plist'), 'wb') as f:
        f.write(info_plist_ipa(os.path.join(APP, 'Info.plist'), avec_icones))
    with open(os.path.join(app_dir, 'PkgInfo'), 'wb') as f:
        f.write(b'APPL????')

    # 3. Ressources web (moteur WASM + glue + base64 + page).
    copier_web(app_dir)

    # 4. Note honnête dans le bundle.
    with open(os.path.join(app_dir, 'NOTE.txt'), 'w', encoding='utf-8') as f:
        f.write(NOTE)

    # 5. Zipper en IPA (aucune signature fabriquée).
    if os.path.exists(IPA_PATH):
        os.remove(IPA_PATH)
    with zipfile.ZipFile(IPA_PATH, 'w', zipfile.ZIP_DEFLATED) as z:
        for racine, _, noms in os.walk(stage):
            for nom in sorted(noms):
                chemin = os.path.join(racine, nom)
                arc = os.path.relpath(chemin, stage).replace(os.sep, '/')
                z.write(chemin, arc)
    shutil.rmtree(stage)
    return IPA_PATH


def verifier(ipa):
    """Vérifie l'IPA produit ; lève SystemExit si un contrôle échoue."""
    erreurs = []
    with zipfile.ZipFile(ipa) as z:
        bad = z.testzip()
        if bad:
            erreurs.append('CRC invalide : %s' % bad)
        noms = z.namelist()
        if len(noms) != len(set(noms)):
            erreurs.append('entrées dupliquées dans le zip')
        for n in noms:
            if not (n.startswith('Payload/%s/' % BUNDLE)):
                erreurs.append('entrée hors bundle : %s' % n)
        info = plistlib.loads(z.read('Payload/%s/Info.plist' % BUNDLE))
        for cle in ('CFBundleExecutable', 'CFBundleIdentifier', 'CFBundleVersion',
                    'CFBundleShortVersionString', 'MinimumOSVersion',
                    'CFBundleSupportedPlatforms', 'UIDeviceFamily'):
            if cle not in info:
                erreurs.append('Info.plist : clé %s absente' % cle)
        if info.get('CFBundleIdentifier') != 'fr.stef302.rose':
            erreurs.append('bundle id = %r' % info.get('CFBundleIdentifier'))
        if info.get('CFBundleShortVersionString') != '0.1.98':
            erreurs.append('version = %r' % info.get('CFBundleShortVersionString'))
        if info.get('CFBundleExecutable') not in noms and \
                'Payload/%s/%s' % (BUNDLE, info.get('CFBundleExecutable')) not in noms:
            erreurs.append('CFBundleExecutable introuvable dans l\'archive')
        if info.get('CFBundleSupportedPlatforms') != ['iPhoneOS']:
            erreurs.append('CFBundleSupportedPlatforms = %r' %
                           info.get('CFBundleSupportedPlatforms'))
        note = z.read('Payload/%s/NOTE.txt' % BUNDLE).decode('utf-8', 'replace')
        if 'macOS' not in note or 'AltStore' not in note:
            erreurs.append('NOTE.txt ne mentionne pas macOS/AltStore')
        # Exécutable : Mach-O 64 arm64.
        exe = z.read('Payload/%s/%s' % (BUNDLE, EXE_NAME))
        if len(exe) < 32:
            erreurs.append('exécutable tronqué')
        else:
            magic, cputype, _, _, _, _, _, _ = struct.unpack('<IiiIIIII', exe[:32])
            if magic != 0xfeedfacf:
                erreurs.append('exécutable : pas un Mach-O 64 (magic %#x)' % magic)
            if cputype != 0x0100000c:
                erreurs.append('exécutable : cpu %#x ≠ arm64' % cputype)
        # Ressources web : identiques aux sources.
        for nom in sorted(os.listdir(WEB)):
            src = os.path.join(WEB, nom)
            if not os.path.isfile(src):
                continue
            chemin = 'Payload/%s/web/%s' % (BUNDLE, nom)
            if chemin not in noms:
                erreurs.append('web/%s absent de l\'IPA' % nom)
                continue
            with open(src, 'rb') as f:
                if hashlib.md5(f.read()).digest() != hashlib.md5(z.read(chemin)).digest():
                    erreurs.append('web/%s diffère de la source' % nom)
        nb_fichiers = len(noms)

    if erreurs:
        for e in erreurs:
            print('ÉCHEC :', e)
        raise SystemExit(1)
    print('VÉRIFICATION IPA : OK (%d fichiers, zipfile.testzip, plistlib, '
          'Mach-O arm64, web identique aux sources)' % nb_fichiers)


def main():
    ipa = assembler()
    verifier(ipa)
    taille = os.path.getsize(ipa)
    print('IPA :', ipa)
    print('  taille :', taille, 'o')
    print('  sha256 :', sha256_fichier(ipa))


if __name__ == '__main__':
    main()

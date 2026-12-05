import struct, zlib, hashlib, os, sys

def be16(v): return struct.pack('>H', v)
def be32(v): return struct.pack('>I', v)
def be64(v): return struct.pack('>Q', v)

# ---------- gzip with DEFLATE "stored" blocks (level 0), no compression library ----------
def gzip_stored(data, mtime=0):
    out = bytearray(b'\x1f\x8b\x08\x00')
    out += struct.pack('<I', mtime)          # MTIME (LE)
    out += b'\x00\x03'                       # XFL=0, OS=3
    n = len(data); i = 0
    if n == 0:
        out += b'\x01\x00\x00\xff\xff'
    else:
        while True:
            c = data[i:i+65535]; i += len(c)
            last = 1 if i >= n else 0
            out.append(last)                 # BFINAL(1) BTYPE=00 stored
            out += struct.pack('<HH', len(c), (~len(c)) & 0xFFFF)
            out += c
            if last: break
    out += struct.pack('<II', zlib.crc32(data) & 0xFFFFFFFF, n & 0xFFFFFFFF)  # CRC32, ISIZE
    return bytes(out)

# ---------- zlib wrapper with stored deflate (for the xar TOC) ----------
def zlib_stored(data):
    out = bytearray(b'\x78\x01')             # CMF/FLG (valid, no preset dict, fastest)
    n = len(data); i = 0
    if n == 0:
        out += b'\x01\x00\x00\xff\xff'
    else:
        while True:
            c = data[i:i+65535]; i += len(c)
            last = 1 if i >= n else 0
            out.append(last)
            out += struct.pack('<HH', len(c), (~len(c)) & 0xFFFF)
            out += c
            if last: break
    out += struct.pack('>I', zlib.adler32(data) & 0xFFFFFFFF)   # ADLER32 (BE)
    return bytes(out)

# ---------- cpio odc ----------
def odc(name, data, mode=0o100644, ino=1, mtime=0, nlink=1):
    nm = name.encode() + b'\0'
    return (b'070707' + b'%06o'%0 + b'%06o'%ino + b'%06o'%mode + b'%06o'%0
            + b'%06o'%0 + b'%06o'%nlink + b'%06o'%0 + b'%011o'%mtime
            + b'%06o'%len(nm) + b'%011o'%len(data) + nm + data)

def payload_cpio(files):
    out = bytearray()
    for i,(name,data,mode) in enumerate(files, start=1):
        out += odc(name, data, mode=mode, ino=i)
    out += odc('TRAILER!!!', b'', ino=0)
    return bytes(out)

# ---------- xar ----------
def xar(entries, alg='sha1', store_toc=False):
    """entries: [(name, data, mode_str, gz_bool)]
       Heap layout: [toc digest][entry bytes...]. The <checksum><offset> is a heap offset."""
    hlen = 20 if alg=='sha1' else 32
    heap = bytearray(b'\0'*hlen)             # reserve digest at heap offset 0
    recs = []
    for name, data, mode, gz in entries:
        stored = gzip_stored(data) if gz else data
        off = len(heap)
        heap += stored
        recs.append(dict(name=name, data=data, stored=stored, off=off, mode=mode, gz=gz,
                         usize=len(data), slen=len(stored)))

    lines = ['<?xml version="1.0" encoding="UTF-8"?>', '<xar>', ' <toc>',
             f'  <checksum style="{alg}">', '   <offset>0</offset>',
             f'   <size>{hlen}</size>', '  </checksum>']
    for idx,r in enumerate(recs, start=1):
        lines += [f'  <file id="{idx}">', f'   <name>{r["name"]}</name>', '   <type>file</type>',
            f'   <mode>{r["mode"]}</mode>', '   <uid>0</uid>', '   <gid>0</gid>',
            '   <user>root</user>', '   <group>wheel</group>', f'   <size>{r["usize"]}</size>',
            '   <data>', f'    <offset>{r["off"]}</offset>', f'    <size>{r["usize"]}</size>',
            f'    <length>{r["slen"]}</length>',
            f'    <extracted-checksum style="{alg}">{hashlib.new(alg, r["data"]).hexdigest()}</extracted-checksum>',
            f'    <archived-checksum style="{alg}">{hashlib.new(alg, r["stored"]).hexdigest()}</archived-checksum>']
        if r['gz']: lines.append('    <encoding style="application/x-gzip"/>')
        lines += ['   </data>', '  </file>']
    lines += [' </toc>', '</xar>']
    toc_xml = ('\n'.join(lines) + '\n').encode()
    toc_z = zlib_stored(toc_xml) if store_toc else zlib.compress(toc_xml, 9)
    digest = hashlib.new(alg, toc_z).digest()
    heap[0:hlen] = digest
    header = b'xar!' + be16(28) + be16(1) + be64(len(toc_z)) + be64(len(toc_xml)) + be32(1 if alg=='sha1' else 2)
    assert len(header)==28
    return header + toc_z + bytes(heap)

if __name__ == '__main__':
    payload = gzip_stored(payload_cpio([
        ('./usr', b'', 0o40755),
        ('./usr/local', b'', 0o40755),
        ('./usr/local/bin', b'', 0o40755),
        ('./usr/local/bin/rose', b'#!/bin/sh\necho rose\n', 0o100755),
        ('./usr/local/share/rose/README', b'Rose pure pkg\n', 0o100644),
    ]))
    pkg_info = (b'<?xml version="1.0" encoding="utf-8"?>\n'
        b'<pkg-info format-version="2" identifier="org.rose.cli" version="0.1.98" '
        b'install-location="/" auth="root">\n'
        b'<payload numberOfFiles="5" installKBytes="1"/>\n'
        b'</pkg-info>\n')
    open('rose.pkg','wb').write(xar([
        ('Payload', payload_cpio([('./usr',b'',0o40755),('./usr/local',b'',0o40755),('./usr/local/bin',b'',0o40755),('./usr/local/bin/rose',b'#!/bin/sh\necho rose\n',0o100755),('./usr/local/share/rose/README',b'Rose pure pkg\n',0o100644)]), '0100644', True),
        ('PackageInfo', pkg_info, '0100644', False),
    ]))
    print('pkg', os.path.getsize('rose.pkg'))

import struct, base64, zlib, sys

def be32(v): return struct.pack('>I', v & 0xFFFFFFFF)
def be64(v): return struct.pack('>Q', v & 0xFFFFFFFFFFFFFFFF)

SECTOR = 512

def pad_sector(b):
    r = len(b) % SECTOR
    return b + b'\0' * (SECTOR - r) if r else b

def crc32(b): return zlib.crc32(b) & 0xFFFFFFFF

def mish(first_sector, sector_count, runs, checksum_crc=0):
    """runs: list of (type, sectorStart, sectorCount, compOffset, compLength)"""
    out = bytearray()
    out += b'mish'
    out += be32(1)                       # version
    out += be64(first_sector)            # first sector of this blkx
    out += be64(sector_count)            # sector count
    out += be64(0)                       # dataStart (added to every chunk offset)
    out += be32(0x208)                   # decompress buffer requested (sectors)
    out += be32(0)                       # blocksDescriptor (usually 0)
    out += be32(0) * 6                   # 6 reserved u32
    # checksum: type, size(bits), data[32]
    out += be32(2) + be32(32) + be32(checksum_crc) + be32(0) * 31
    out += be32(len(runs))               # block run count
    for (t, ss, sc, off, ln) in runs:
        out += be32(t) + be32(0)         # type, comment
        out += be64(ss) + be64(sc)
        out += be64(off) + be64(ln)
    return bytes(out)

def koly(data_fork_len, xml_off, xml_len, num_sectors, master_crc=0, uuid=b'\0'*16):
    k = bytearray(512)
    k[0:4]   = b'koly'
    k[4:8]   = be32(4)
    k[8:12]  = be32(512)
    k[12:16] = be32(1)            # flags: kUDIFFlagsFlattened
    k[16:24] = be64(0)            # runningDataForkOffset
    k[24:32] = be64(0)            # dataForkOffset
    k[32:40] = be64(data_fork_len)
    k[40:48] = be64(0)            # rsrcForkOffset
    k[48:56] = be64(0)            # rsrcForkLength
    k[56:60] = be32(0)            # segment number (0 or 1)
    k[60:64] = be32(0)            # segment count (0 or 1)
    k[64:80] = uuid
    k[80:84]  = be32(0)           # data fork checksum type (0 = none)
    k[84:88]  = be32(0)
    # data checksum 128 bytes already zero
    k[216:224] = be64(xml_off)
    k[224:232] = be64(xml_len)
    # reserved 120 zero
    k[352:356] = be32(2)          # master checksum type CRC32
    k[356:360] = be32(32)
    k[360:364] = be32(master_crc)
    k[488:492] = be32(1)          # image variant
    k[492:500] = be64(num_sectors)
    return bytes(k)

def wrap_b64(b, indent=5):
    s = base64.b64encode(b).decode()
    lines = [s[i:i+52] for i in range(0, len(s), 52)]
    pad = '\t' * indent
    return ('\n'.join(pad + l for l in lines))

def make_dmg(disk, volume_name="Rose"):
    disk = pad_sector(disk)
    nsec = len(disk) // SECTOR
    # single RAW run covering the whole disk
    runs = [(0x00000001, 0, nsec, 0, len(disk)),
            (0xFFFFFFFF, nsec, 0, 0, 0)]
    m = mish(0, nsec, runs)
    mb64 = wrap_b64(m, 5)
    xml = (
        '<?xml version="1.0" encoding="UTF-8"?>\n'
        '<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" '
        '"http://www.apple.com/DTDs/PropertyList-1.0.dtd">\n'
        '<plist version="1.0">\n<dict>\n'
        '\t<key>resource-fork</key>\n\t<dict>\n'
        '\t\t<key>blkx</key>\n\t\t<array>\n\t\t\t<dict>\n'
        '\t\t\t\t<key>Attributes</key>\n\t\t\t\t<string>0x0050</string>\n'
        f'\t\t\t\t<key>CFName</key>\n\t\t\t\t<string>{volume_name} (Apple_HFS : 1)</string>\n'
        f'\t\t\t\t<key>Data</key>\n\t\t\t\t<data>\n{mb64}\n\t\t\t\t</data>\n'
        '\t\t\t\t<key>ID</key>\n\t\t\t\t<string>1</string>\n'
        f'\t\t\t\t<key>Name</key>\n\t\t\t\t<string>{volume_name} (Apple_HFS : 1)</string>\n'
        '\t\t\t</dict>\n\t\t</array>\n\t</dict>\n</dict>\n</plist>\n'
    ).encode()
    kk = koly(len(disk), len(disk), len(xml), nsec, master_crc=crc32(m))
    return disk + xml + kk

if __name__ == "__main__":
    data = open(sys.argv[1],'rb').read()
    open(sys.argv[2],'wb').write(make_dmg(data))

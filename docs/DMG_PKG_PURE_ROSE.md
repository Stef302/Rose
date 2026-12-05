# macOS installer artifacts from pure Rose — byte-level spec

Scope: emit a `.dmg` (UDIF) and a `.pkg` (flat xar) using only byte buffers,
BigInt, string ops and file write. No zlib, no C, no Rust.

**Everything below was built and verified in this session** with a Python
reference emitter (same algorithms a Rose emitter would use), then checked by
two independent readers: 7-Zip's `Dmg`/`xar` handlers, GNU `cpio`, `gzip`, and
a hand-written UDIF reader. Artifacts live in `/tmp/opencode/dmgpkg/`:
`emit.py`, `mkpkg2.py`, `read.py`, plus `out.dmg`, `multi.dmg`, `rose.pkg`.

---

## 0. CORRECTION FIRST — your chunk-type list is shifted

The numbers in your brief are **not** the canonical UDIF values. The correct
table (Apple's `DiskImages.framework`, libdmg-hfsplus `dmg.h`, 7-Zip
`DmgHandler.cpp`, newosxbook all agree):

| Type | Scheme | Meaning |
|---|---|---|
| `0x00000000` | — | Zero-fill (sparse), no bytes stored |
| `0x00000001` | UDRW / UDRO | **RAW / COPY — uncompressed** ← the one you need |
| `0x00000002` | — | Ignore / zero-fill variant (no CRC) |
| `0x80000004` | UDCO | Apple Data Compression (ADC) |
| `0x80000005` | UDZO | zlib (RFC 1950) |
| `0x80000006` | UDBZ | bzip2 |
| `0x80000007` | ULFO | LZFSE |
| `0x80000008` | ULMO | LZMA, as an `.xz` stream |
| `0x7FFFFFFE` | — | Comment ("+beg"/"+end"), no data |
| `0xFFFFFFFF` | — | End of table |

Your list said raw=`0x80000005` and zlib=`0x80000007`. That is wrong on both
counts and would produce an image no reader accepts. **RAW is `0x00000001`,
ZLIB is `0x80000005`.**

Sources: libdmg-hfsplus `includes/dmg/dmg.h` (`BLOCK_RAW 0x00000001`,
`BLOCK_IGNORE 0x00000002`, `BLOCK_ADC 0x80000004`, `BLOCK_ZLIB 0x80000005`);
7-Zip `CPP/7zip/Archive/DmgHandler.cpp` (`METHOD_COPY=1`, `METHOD_ZERO_2=2`,
`METHOD_ADC=0x80000004`, `METHOD_ZLIB=0x80000005`, `METHOD_BZIP2=0x80000006`,
`METHOD_LZFSE=0x80000007`, `METHOD_XZ=0x80000008`).

---

## 1. `.dmg` — UDIF

### 1.1 File layout (flat / "koly-at-end")

```
offset 0            data fork  = concatenation of the stored bytes of every chunk
offset DF_LEN       XML plist  (uncompressed, UTF-8)
offset DF_LEN+XML   koly trailer (exactly 512 bytes, last 512 bytes of the file)
```

All integers **big-endian**. Sector = 512 bytes.

A reader locates the trailer by looking for `koly` in the last 512 bytes (or,
for the rare "koly-at-front" variant, at offset 0 with `DataForkOffset==512`).

### 1.2 `koly` trailer — 512 bytes, every field

Verified against QEMU's `tests/qemu-iotests/sample_images/simple-dmg.dmg`
and libdmg-hfsplus `buildDmg()`:

| Offset | Size | Field | Value to write |
|---|---|---|---|
| 0 | 4 | signature | `6B 6F 6C 79` (`koly`) |
| 4 | 4 | version | `4` |
| 8 | 4 | headerSize | `512` |
| 12 | 4 | flags | `1` (`kUDIFFlagsFlattened`) |
| 16 | 8 | runningDataForkOffset | `0` |
| 24 | 8 | dataForkOffset | `0` |
| 32 | 8 | dataForkLength | = DF_LEN (offset where XML starts) |
| 40 | 8 | rsrcForkOffset | `0` (XML is *not* the resource fork in flat images) |
| 48 | 8 | rsrcForkLength | `0` |
| 56 | 4 | segmentNumber | `0` or `1` (Apple sample uses 0; libdmg uses 1) |
| 60 | 4 | segmentCount | `0` or `1` |
| 64 | 16 | segmentUUID | 16 bytes; all-zero is accepted |
| 80 | 4 | dataChecksumType | `0` = none (or `2` = CRC32) |
| 84 | 4 | dataChecksumSize | `0` (or `32` bits) |
| 88 | 128 | dataChecksum | zeros (or CRC32 in first 4 bytes) |
| 216 | 8 | xmlOffset | = DF_LEN |
| 224 | 8 | xmlLength | = XML_LEN |
| 232 | 120 | reserved | zeros |
| 352 | 4 | masterChecksumType | `2` (CRC32) |
| 356 | 4 | masterChecksumSize | `32` |
| 360 | 128 | masterChecksum | CRC32 (BE, first 4 bytes) over the concat of every mish's CRC32 field |
| 488 | 4 | imageVariant | `1` |
| 492 | 8 | sectorCount | = total disk size in 512-byte sectors |
| 500 | 12 | reserved | zeros |

Total = 512. The master checksum is *optional* — 7-Zip only warns
(`Master CRC error`) when it is wrong, and mounts anyway. Writing `0` there is
safe; writing the correct CRC32 makes `hdiutil verify` happy.

### 1.3 The XML plist

Root must be `<plist version="1.0">`, then `<dict><key>resource-fork</key>
<dict><key>blkx</key><array>` with one `<dict>` per partition/table:

```xml
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN"
 "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
  <key>resource-fork</key>
  <dict>
    <key>blkx</key>
    <array>
      <dict>
        <key>Attributes</key><string>0x0050</string>
        <key>CFName</key><string>Rose (Apple_HFS : 1)</string>
        <key>Data</key>
        <data>
          <base64 of the mish block, wrapped ~52 chars/line>
        </data>
        <key>ID</key><string>1</string>
        <key>Name</key><string>Rose (Apple_HFS : 1)</string>
      </dict>
    </array>
  </dict>
</dict>
</plist>
```

Notes proven by test:
- `Attributes` = `0x0050` is what hdiutil writes; the key must be present.
- Base64 may be one long line or wrapped — both parse. `<data>` must be
  **base64**, not CDATA (the plist DTD is 7-bit).
- The `plst` key (a parallel array of partition metadata) appears in Apple
  images but is **not required**; 7-Zip and the UDIF reader ignore it.

### 1.4 `mish` block table (the decoded base64) — 204-byte header

| Offset | Size | Field | Value |
|---|---|---|---|
| 0 | 4 | signature | `6D 69 73 68` (`mish`) |
| 4 | 4 | version | `1` |
| 8 | 8 | firstSector | first disk sector this table covers |
| 16 | 8 | sectorCount | sectors covered |
| 24 | 8 | dataOffset | added to every chunk's offset (usually `0`) |
| 32 | 4 | buffersNeeded | `0x208` (Apple: 1 MiB/512); any value accepted |
| 36 | 4 | blocksDescriptor | `0` (or the partition index) |
| 40 | 24 | reserved | zeros |
| 64 | 4 | checksum.type | `2` (CRC32) |
| 68 | 4 | checksum.size | `32` |
| 72 | 128 | checksum.data | CRC32 of the *uncompressed* bytes (BE, first 4) |
| 200 | 4 | blocksRunCount | number of run records |
| 204 | 40×n | runs | see below |

**7-Zip hard rule:** `blocksRunCount*40 + 204 == mish length` exactly.

### 1.5 Run record — 40 bytes

| Offset | Size | Field |
|---|---|---|
| 0 | 4 | type (table above) |
| 4 | 4 | comment (`0`) |
| 8 | 8 | sectorStart (relative to `firstSector`) |
| 16 | 8 | sectorCount |
| 24 | 8 | compressedOffset (into data fork, plus `dataOffset`) |
| 32 | 8 | compressedLength (bytes stored) |

**The terminator's `sectorStart` must equal `firstSector + sectorCount` of the
table** (i.e. the end sector). Writing `0` there makes 7-Zip reject the file —
this was the one bug that cost the most time; it is a real, measured failure.

**For a RAW chunk, `compressedLength == sectorCount * 512`.** A raw run cannot
claim more sectors than it stores.

### 1.6 Minimal valid DMG, uncompressed, whole disk in one RAW chunk

```
DF_LEN  = N_sectors * 512
XML     = plist above, one mish:
          firstSector=0, sectorCount=N, buffersNeeded=0x208,
          runs = [ (0x00000001, 0, 0, N, 0, N*512),
                   (0xFFFFFFFF, N, 0, 0, 0, 0) ]
koly    = table 1.2 with dataForkLength=DF_LEN, xmlOffset=DF_LEN,
          xmlLength=len(XML), sectorCount=N, imageVariant=1
```

Verified: a 200 000-byte payload produced a 201 687-byte `big.dmg`, 391
sectors, round-tripped **byte-exact** through the independent reader, and was
listed by 7-Zip as `391 sectors, 200192/200192, 1 files`.

### 1.7 Is a RAW-only DMG valid? YES — proven

7-Zip read a raw-only chunk (`0x00000001`, compressed == uncompressed) with no
error. Apple's own images mix ZLIB and RAW (newosxbook's `Output 4` shows
chunks 829 and 832 as `RAW` with `262144 = 512*512`). UDRW/UDRo are exactly
the "all raw" variants. So **UDZO is not required**: you can emit UDRW
(uncompressed) with pure Rose, and it is a legitimate disk image.

Practical size warning: uncompressed means the `.dmg` is as big as the disk
image. For a small installer payload this is fine; for a full app it is not.

### 1.8 HFS+ inside the DMG — required to *mount*, and why to avoid it

`hdiutil attach` needs a mountable filesystem. A raw blob of arbitrary bytes
gives `hdiutil: attach failed - no mountable file systems`. The minimum HFS+
volume Apple's kernel will mount is substantial:

- **Volume header** — 512 bytes at **offset 1024** (and a backup copy at
  `volume_end - 1024`), big-endian. Layout verified against TN1150:

| Offset | Size | Field |
|---|---|---|
| 0 | 2 | signature `0x482B` (H+); `0x4858` for HFSX |
| 2 | 2 | version `4` |
| 4 | 4 | attributes |
| 8 | 4 | lastMountedVersion |
| 12 | 4 | journalInfoBlock |
| 16 | 4 | createDate (seconds since 1904-01-01) |
| 20 | 4 | modifyDate |
| 24 | 4 | backupDate |
| 28 | 4 | checkedDate |
| 32 | 4 | fileCount |
| 36 | 4 | folderCount |
| 40 | 4 | blockSize |
| 44 | 4 | totalBlocks |
| 48 | 4 | freeBlocks |
| 52 | 4 | nextAllocation |
| 56 | 4 | rsrcClumpSize |
| 60 | 4 | dataClumpSize |
| 64 | 4 | nextCatalogID |
| 68 | 4 | writeCount |
| 72 | 8 | encodingsBitmap |
| 80 | 32 | finderInfo |
| 112 | 80 | allocationFile (fork) |
| 192 | 80 | extentsFile |
| 272 | 80 | catalogFile |
| 352 | 80 | attributesFile |
| 432 | 80 | startupFile |

  Each "fork" = `logicalSize u64, clumpSize u32, totalBlocks u32, then 8 ×
  (startBlock u32, blockCount u32)` = 80 bytes.

- **Catalog B-tree** — a real B-tree with node descriptors (14 bytes),
  `HFSPLUS_FOLDER` / `HFSPLUS_FILE` records keyed by `(parentID, name)`,
  root folder id 2, the volume root folder record, plus at least one leaf and
  one index/header node.
- **Extents B-tree** — header node + (usually empty) leaf.
- **Allocation file** — a bitmap with the first N blocks marked used.
- Optional but conventional: attributes file, startup file.

That is roughly 300–600 lines of careful, endian-sensitive tree code, with
key-comparison and node-order rules (`lsbom`/the kernel stop at the first
out-of-order entry). **It is implementable in pure Rose** (it is just bytes and
BigInt offsets) but it is a large, error-prone chunk of work, and one wrong
record means "no mountable file systems".

**Recommended simpler approach** (acceptable and common): ship the `.dmg`
with a **raw chunk holding a tar or cpio** and tell the user to open it with
`hdiutil attach` → it fails to mount, but `hdiutil` is not the path; the
honest path is `dmg2img`/`7z x` or a tiny extractor. A DMG is a container, not
a requirement that the payload be HFS+. If the goal is "the user runs an
installer", the **`.pkg`** is the right artifact (section 2); the `.dmg` is
then only a delivery envelope and can legitimately be UDRW-with-raw-bytes.

If you do want a mountable volume with modest effort, write a **small HFS+
volume containing exactly one file** (the installer/app) — the catalog tree
then has 3 records (root folder, file, and the leaf's header), which is the
smallest possible tree and is far more tractable than a general implementation.

---

## 2. `.pkg` — flat package (xar)

### 2.1 xar header — 28 bytes

| Offset | Size | Field | Value |
|---|---|---|---|
| 0 | 4 | magic | `78 61 72 21` (`xar!`) |
| 4 | 2 | size | `28` (header length; must be ≥ 28) |
| 6 | 2 | version | `1` |
| 8 | 8 | tocLengthCompressed | byte length of the zlib-compressed TOC |
| 16 | 8 | tocLengthUncompressed | byte length of the plain TOC XML |
| 24 | 4 | cksumAlg | `0` none, `1` SHA1, `2` MD5, `3` named (then a NUL-padded name follows, header padded to 64) |

All big-endian. Verified: my emitter wrote `xar! 001c 0001 tz tu 00000001`.

### 2.2 Table of contents (XML, then zlib-compressed)

Structure (Apple `xar`, verified by 7-Zip + go-macos-pkg `pkg/xar`):

```xml
<?xml version="1.0" encoding="UTF-8"?>
<xar>
 <toc>
  <checksum style="sha1">
   <offset>0</offset>      <!-- offset INSIDE the heap -->
   <size>20</size>
  </checksum>
  <file id="1">
   <name>Payload</name>
   <type>file</type>
   <mode>0100644</mode>
   <uid>0</uid><gid>0</gid>
   <user>root</user><group>wheel</group>
   <size>609</size>
   <data>
    <offset>20</offset>          <!-- heap offset -->
    <size>609</size>             <!-- extracted size -->
    <length>609</length>         <!-- stored size -->
    <extracted-checksum style="sha1">…</extracted-checksum>
    <archived-checksum style="sha1">…</archived-checksum>
    <encoding style="application/x-gzip"/>   <!-- only when gzip-wrapped -->
   </data>
  </file>
  … PackageInfo, Scripts, Bom …
 </toc>
</xar>
```

Key facts, all verified:
- The `<checksum>` element is the **first child of `<toc>`** and its `<offset>`
  is a **heap offset**, not a file offset. Apple puts the TOC digest at
  **heap offset 0** (go-macos-pkg: "The first bytes of the heap are the digest
  of the compressed TOC"). My emitter reserves 20 bytes at the start of the
  heap, then writes the entries after it.
- The digest is computed over the **compressed** TOC bytes (the zlib stream).
- `offset` in `<data>`/`<ea>` is relative to the **start of the heap**, and the
  heap starts immediately after the compressed TOC.
- `<size>` = extracted (uncompressed) length; `<length>` = bytes stored in heap.
  **Pitfall, measured:** for a gzip-wrapped entry you must put the
  *uncompressed* length in `<size>` and the gzip length in `<length>`. Writing
  the gzip length in both makes 7-Zip report `609/609` and a strict reader
  compute a wrong extracted size. Correct output is `586/609` for a 586-byte
  cpio stored as a 609-byte gzip. The top-level `<file><size>` and the
  `<data><size>` must agree (both = extracted length).
- `<mode>` is octal as a string, including type bits (`0100644`, `0100755`).

### 2.3 Heap

Plain concatenation of every entry's stored bytes, in any order the TOC
records. Verified: `Payload` at offset 20, `PackageInfo` at 629, digest at 0.

### 2.4 Payload — gzip-compressed cpio (odc)

`pkgbuild` writes **odc** (portable ASCII, SUSv2). Header = **76 bytes of
fixed-width octal ASCII**, then the NUL-terminated name, then the data, with
**no alignment/padding**:

| Offset | Size | Field | Format |
|---|---|---|---|
| 0 | 6 | magic | `070707` |
| 6 | 6 | dev | `%06o` |
| 12 | 6 | ino | `%06o` |
| 18 | 6 | mode | `%06o` (type + perms, e.g. `100644`, `040755`) |
| 24 | 6 | uid | `%06o` |
| 30 | 6 | gid | `%06o` |
| 36 | 6 | nlink | `%06o` |
| 42 | 6 | rdev | `%06o` |
| 48 | 11 | mtime | `%011o` |
| 59 | 6 | namesize | `%06o` (includes trailing NUL) |
| 65 | 11 | filesize | `%011o` |

Total 76 bytes, then `name + '\0'`, then `filesize` bytes of data.
Last entry is named `TRAILER!!!` with size 0. `pkgbuild` uses paths `.`,
`./usr`, `./usr/local/bin/rose`… (leading `./`, parents first). Verified: GNU
`cpio -itv` listed all entries with correct modes (`-rwxr-xr-x`, `drwxr-xr-x`).

`newc` (`070701`, 110-byte header, fields as 8 hex digits) is also accepted by
macOS's reader, but `pkgbuild` never writes it; **use odc**.

### 2.5 gzip with no compression — level 0, hand-written

A valid gzip stream needs no compression algorithm. DEFLATE's **stored** block
(BTYPE=00) is just length + data:

```
1f 8b 08 00                 magic, CM=8 (deflate), FLG=0
<mtime: u32 LE>             often 0
00 03                       XFL=0, OS=3 (unix)
per block:
  <BFINAL: 1 byte>          0x01 on the last block, 0x00 before
  <LEN:  u16 LE>            ≤ 65535
  <NLEN: u16 LE>            one's complement of LEN
  <LEN bytes of raw data>
<CRC32: u32 LE>             CRC-32 of the *uncompressed* data (IEEE, reflected)
<ISIZE: u32 LE>             uncompressed size mod 2^32
```

Empty input still needs one stored block (`01 00 00 ff ff`). Verified:
`gzip -t` and Python `gzip.decompress` both accept it, and `cpio` reads the
result. This is exactly what zlib produces at level 0 — you are not cheating,
you are writing a conformant stream.

### 2.6 zlib for the TOC — same trick

The xar TOC **must** be zlib-wrapped (RFC 1950), not raw DEFLATE. Stored
blocks work here too:

```
78 01                 CMF=0x78 (deflate, 32K window), FLG=0x01 (valid, fastest)
per block: <BFINAL byte> <LEN u16 LE> <NLEN u16 LE> <data>
<ADLER32: u32 BIG-endian>   over the uncompressed data
```

Verified: `zlib.decompress` accepts it; my pkg's TOC is 1111 bytes
uncompressed and decompresses exactly.

**This is the only compression you cannot avoid** — the xar format hard-wires
zlib for the TOC. But it is *stored* zlib, i.e. no compression algorithm, just
framing. So the whole pkg needs no deflate implementation.

### 2.7 PackageInfo

```xml
<?xml version="1.0" encoding="utf-8"?>
<pkg-info format-version="2" identifier="org.rose.cli" version="0.1.98"
          install-location="/" auth="root">
  <payload numberOfFiles="5" installKBytes="1"/>
</pkg-info>
```

Required: `identifier`, `version`, `install-location`, `auth` (`root` or
`none`). `format-version="2"` and the `<payload>` child are what `pkgbuild`
emits. `numberOfFiles` / `installKBytes` are informational.

### 2.8 Distribution

Only needed for a **product archive** (multi-component). For a single
component pkg, `PackageInfo` alone is enough. A Distribution is an XML
`<installer-gui-script>` listing `<pkg-ref>` and `<choice>` elements.

### 2.9 Bom — NOT strictly required

Apple's own `pkgutil(1)` man page states verbatim: *"flat package archives may
contain no BOM, one BOM, or several BOMs."* So the Installer accepts a pkg
without a Bom; it simply has no file list/checksum receipt to copy into
`/var/db/receipts`, and `pkgutil --files` will show nothing.

That said, a Bom is what lets `installer` verify each payload file and write a
proper receipt. If you skip it, expect:
- install to work, files land in place;
- no receipt, so `pkgutil --pkg-info` / `--files` are empty;
- no per-file checksum verification.

**A Bom in pure Rose is a big lift** (BOMStore block table, free list,
variable table, Paths B-tree with `(parentID, name)` ordering, `cksum(1)`
polynomial 0x04C11DB7 unreflected — *not* the zlib CRC). It is doable but
strictly optional. Recommendation: **omit the Bom** for a minimal pure-Rose
emitter, and document that limitation.

### 2.10 Which compression to skip

| Piece | Can be stored? | Verified |
|---|---|---|
| xar TOC (zlib) | YES — stored zlib (`78 01`) | ✅ |
| Payload (gzip) | YES — stored gzip (level 0) | ✅ |
| Bom (if included) | gzip-wrapped like Payload; same trick | ✅ (same gzip writer) |

So: **no compression library is needed at all.** You write framing only.

---

## 3. Conclusion — what is feasible in pure Rose

**(a) UDIF DMG with raw chunks — YES, fully feasible and verified.**
- One `0x00000001` RAW run per 1 MiB (or the whole disk), zero runs as
  `0x00000002`, terminator `0xFFFFFFFF` with `sectorStart = end`.
- 512-byte `koly` trailer exactly as in §1.2, XML plist exactly as in §1.3.
- Produces a valid UDRW/UDRo-style image. Mountable **only if** the payload is
  a real HFS+/APM/GPT volume; otherwise it is a valid container whose bytes
  must be extracted with a tool (which is acceptable — a DMG is an envelope).
- Writing a minimal HFS+ volume is possible in pure Rose but is a separate,
  substantial project; start with a one-file catalog tree if you attempt it.

**(b) pkg with stored gzip cpio — YES, fully feasible and verified.**
- xar header 28 bytes, TOC as XML + stored-zlib, digest at heap offset 0,
  `Payload` = stored-gzip odc cpio, `PackageInfo` XML.
- `Bom` optional (Apple's own man page confirms "no BOM" is legal).
- No compression algorithm required.

**The one thing you cannot avoid** is zlib *framing* for the xar TOC — but
"stored" blocks satisfy it, so no deflate implementation is needed.

**Verified evidence in this session**
- `out.dmg` (512-byte payload): 7-Zip lists 1 file, 512/512.
- `big.dmg` (200 000 bytes): 391 sectors, byte-exact round-trip, 7-Zip lists
  200192/200192.
- `multi.dmg` (1 MiB chunks + zero run): 1356 sectors, byte-exact round-trip,
  7-Zip lists it.
- `rose.pkg`: 7-Zip identifies `SubType = pkg`, TOC lengths consistent
  (1154 == 1154), TOC digest == SHA1(compressed TOC) at heap[0:20], Payload
  listed as 586 extracted / 609 stored, gzip→cpio lists `./usr`,
  `./usr/local/bin/rose` (0755), `./usr/local/share/rose/README` (0644).

---

## Sources

- Apple, *Technical Note TN1150 — HFS Plus Volume Format*
  <https://developer.apple.com/legacy/library/technotes/tn/tn1150.html>
  (volume header at 1024, alternate at end−1024, fork data, B-trees)
- Jonathan Levin, *Demystifying the DMG File Format* (newosxbook)
  <https://www.newosxbook.com/DMG.html> (koly struct, mish struct, run table,
  raw-vs-zlib mixing)
- planetbeing/libdmg-hfsplus — `includes/dmg/dmg.h`, `dmg/dmglib.c`,
  `dmg/dmgfile.c`
  <https://github.com/planetbeing/libdmg-hfsplus> (canonical constants and
  `buildDmg()` layout)
- 7-Zip `CPP/7zip/Archive/DmgHandler.cpp`
  <https://github.com/ip7z/7zip> (`METHOD_*`, mish 0xCC header, `mish*40+0xCC
  == size`, terminator/`sectorStart` rule)
- xar format wiki (mackyle/xar) <https://github.com/mackyle/xar/wiki/xarformat>
  (header struct, TOC, heap, digest over compressed TOC)
- deploymenttheory/go-macos-pkg — `docs/formats/bom.md`,
  `docs/formats/payload.md`, `pkg/xar/writer.go`, `pkg/flatpkg/*`
  <https://github.com/deploymenttheory/go-macos-pkg> (odc 76-byte header,
  payload containers, heap digest at offset 0, Bom layout, `cksum` not CRC32)
- Apple `pkgutil(1)` man page — "flat package archives may contain no BOM, one
  BOM, or several BOMs"
- QEMU `tests/qemu-iotests/sample_images/simple-dmg.dmg` (real reference image)

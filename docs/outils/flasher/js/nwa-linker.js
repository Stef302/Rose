/* Rose Flasheur - édition de liens d'apps externes NumWorks (.nwa).
 *
 * Ré-implémentation du flux « nwlink install-nwa » documenté dans
 * docs/outils/flasher/README.md : chaque .nwa est un ELF ARM relogeable lié
 * avec le runtime EADK et un script de link décrivant la mémoire de la
 * calculatrice, puis converti en binaire plat par objcopy.
 *
 * Le travail de binutils est fait par les wasm officiels (ld.wasm /
 * objcopy.wasm, GPL v2, voir toolchain/LICENCES.md) exécutés par
 * wasm-toolchain.js ; tout le reste est du JavaScript pur.
 */
(function (root) {
  'use strict';

  const AppSectorSize = 65536; // 64 Kio : secteur d'app externe NumWorks

  /* Noms minifiés des imports Emscripten, relevés dans les binaires wasm.
   * ld : 35 imports a..I  |  objcopy : 32 imports a..F */
  const LD_IMPORTS = {
    a: 'abort_msg', G: 'chmod', F: 'fdopen', H: 'access', e: 'fcntl', z: 'fstat',
    v: 'getcwd', m: 'ioctl', x: 'lstat', w: 'statFlags', h: 'open', t: 'pipe',
    s: 'readlink', q: 'rmdir', y: 'stat', g: 'unlinkat', C: 'noop', E: 'abort',
    D: 'abort', l: 'clock', B: 'isatty', b: 'abort', k: 'clock', A: 'memcpy',
    f: 'resize_heap', n: 'environ_get', r: 'environ_sizes_get', d: 'exit',
    c: 'close', u: 'fdstat', o: 'pwritev', j: 'readv', p: 'llseek', i: 'writev',
    I: 'exit',
  };
  const OBJCOPY_IMPORTS = {
    b: 'abort_msg', k: 'chmod', D: 'fdopen', E: 'access', B: 'fchmod', d: 'fcntl',
    z: 'fstat', v: 'getcwd', l: 'ioctl', x: 'lstat', u: 'mkdir', w: 'statFlags',
    i: 'open', t: 'readlink', s: 'rmdir', y: 'stat', r: 'unlinkat', q: 'utime',
    j: 'clock', C: 'isatty', a: 'abort', A: 'memcpy', e: 'resize_heap',
    m: 'environ_get', o: 'environ_sizes_get', f: 'exit', c: 'close', p: 'fdstat',
    h: 'readv', n: 'llseek', g: 'writev', F: 'exit',
  };
  const LD_EXPORTS = { memory: 'J', ctors: 'K', main: 'M', stackAlloc: 'O' };
  const OBJCOPY_EXPORTS = { memory: 'G', ctors: 'H', main: 'I', stackAlloc: 'L' };

  function hex(v) { return '0x' + (v >>> 0).toString(16); }

  /* Script de link RÉELLEMENT utilisé par nwlink (mêmes sections, même ordre,
   * mêmes ASSERT) - réécrit depuis le gabarit observé. */
  function linkerScript(layout) {
    const { flashStart, flashLength, ramStart, ramLength, trampolineStart } = layout;
    return `MEMORY {
  FLASH (rx) : ORIGIN = ${hex(flashStart)}, LENGTH = ${hex(flashLength)}
  RAM (rwx) : ORIGIN = ${hex(ramStart)}, LENGTH = ${hex(ramLength)}
}

ENTRY(_start);

_userland_trampoline_address = ${hex(trampolineStart)};

SECTIONS {
  .eadk_app_info ORIGIN(FLASH) : {
    LONG(0xDEC0BEBA);
    KEEP(*(.rodata.eadk_api_level))
    LONG(ADDR(.rodata.eadk_app_name) - ORIGIN(FLASH));
    LONG(SIZEOF(.rodata.eadk_app_icon));
    LONG(ADDR(.rodata.eadk_app_icon) - ORIGIN(FLASH));
    LONG(_start - ORIGIN(FLASH));
    LONG(_eadk_app_end - ORIGIN(FLASH));
    LONG(0xDEC0BEBA);
  } >FLASH

  .rodata.eadk_app_name : {
    KEEP(*(.rodata.eadk_app_name))
  } >FLASH

  .rodata.eadk_app_icon : {
    KEEP(*(.rodata.eadk_app_icon))
  } >FLASH

  .text : {
    . = ALIGN(4);
    *(.text)
    *(.text.*)
  } >FLASH

  .rodata : {
    *(.rodata)
    *(.rodata.*)
    _eadk_app_end = .;
  } >FLASH

  .data : {
    . = ALIGN(4);
    _data_section_start_flash = LOADADDR(.data);
    _data_section_start_ram = .;
    *(.data)
    *(.data.*)
    _data_section_end_ram = .;
  } >RAM AT >FLASH

  .bss : {
    . = ALIGN(4);
    _bss_section_start_ram = .;
    *(.bss)
    *(.bss.*)
    _bss_section_end_ram = .;
  } >RAM

  .heap : {
    _heap_start = .;
    . = (ORIGIN(RAM) + LENGTH(RAM));
    _heap_end = .;
  } >RAM
}

ASSERT(SIZEOF(.eadk_app_info) == 32, "Missing api level. Please define a .rodata.eadk_api_level section.");
ASSERT(SIZEOF(.rodata.eadk_app_name) > 0, "Missing app name. Please define a .rodata.eadk_app_name section.");
ASSERT(SIZEOF(.rodata.eadk_app_icon) > 0, "Missing app icon. Please define a .rodata.eadk_app_icon section.");
`;
  }

  /* Convertit un fichier de données externes en objet ELF (section
   * .rodata.eadk_external_data) via objcopy.wasm, comme nwlink. */
  async function externalDataObject(objcopy, data) {
    objcopy.fs.writeFile('input.dat', data);
    objcopy.run(['objcopy',
      '--input-target', 'binary',
      '--output-target', 'elf32-littlearm',
      '--rename-section', '.data=.rodata.eadk_external_data,alloc,load,readonly,data,contents',
      '--redefine-sym', '_binary_input_dat_start=_eadk_external_data_start',
      '--redefine-sym', '_binary_input_dat_size=_eadk_external_data_size',
      '--strip-symbol', '_binary_input_dat_end',
      'input.dat', 'output.dat',
    ]);
    return objcopy.fs.readFile('output.dat');
  }

  /* Lie UNE app .nwa pour un layout mémoire donné et renvoie le binaire plat. */
  async function linkApp(ctx, nwaBytes, layout, options) {
    options = options || {};
    const { createWasmToolchain } = root.RoseFlasher;
    const ld = await createWasmToolchain({
      wasmBinary: ctx.ldWasm, exports: LD_EXPORTS, importNames: LD_IMPORTS,
    });
    ld.fs.writeFile('linker.ld', new TextEncoder().encode(linkerScript(layout)));
    ld.fs.writeFile('app.nwa', nwaBytes);
    ld.fs.writeFile('eadk.o', ctx.eadkObject);
    const args = ['ld', '--script', 'linker.ld', '--gc-sections',
      '--allow-multiple-definition', 'eadk.o', 'app.nwa'];
    if (options.externalData) {
      const objcopy = await createWasmToolchain({
        wasmBinary: ctx.objcopyWasm, exports: OBJCOPY_EXPORTS, importNames: OBJCOPY_IMPORTS,
      });
      const extra = await externalDataObject(objcopy, options.externalData);
      ld.fs.writeFile('extra-data.o', extra);
      args.push('extra-data.o');
    }
    args.push('--output', 'output.elf');
    ld.run(args);
    const elf = ld.fs.readFile('output.elf');

    const objcopy = await createWasmToolchain({
      wasmBinary: ctx.objcopyWasm, exports: OBJCOPY_EXPORTS, importNames: OBJCOPY_IMPORTS,
    });
    objcopy.fs.writeFile('input.dat', elf);
    objcopy.run(['objcopy', '--output-target', 'binary', 'input.dat', 'output.dat']);
    return objcopy.fs.readFile('output.dat');
  }

  /* Image complète de la zone « apps externes » : apps liées à la suite,
   * chacune alignée sur 64 Kio et remplie de 0xFF, puis un secteur vide de
   * plus (marqueur de fin) - comportement identique à nwlink. */
  async function buildExternalAppsImage(ctx, apps, layout, onProgress) {
    let image = new Uint8Array(0);
    let cursor = layout.flashStart;
    const end = layout.flashStart + layout.flashLength;
    for (let i = 0; i < apps.length; i++) {
      const app = apps[i];
      if (cursor >= end) throw new Error('La zone des apps externes est pleine.');
      const bin = await linkApp(ctx, app.data, {
        flashStart: cursor,
        flashLength: end - cursor,
        ramStart: layout.ramStart,
        ramLength: layout.ramLength,
        trampolineStart: layout.trampolineStart,
      }, { externalData: app.externalData });
      image = concat(image, bin);
      cursor += bin.length;
      const rem = bin.length % AppSectorSize;
      if (rem > 0) {
        const pad = new Uint8Array(AppSectorSize - rem).fill(0xFF);
        image = concat(image, pad);
        cursor += pad.length;
      }
      if (onProgress) onProgress((i + 1) / apps.length);
    }
    if (cursor < end) image = concat(image, new Uint8Array(AppSectorSize).fill(0xFF));
    return image;
  }

  function concat(a, b) {
    const r = new Uint8Array(a.length + b.length);
    r.set(a, 0); r.set(b, a.length);
    return r;
  }

  /* ---------- lecture ELF (nom + icône d'une app .nwa) ---------- */

  function elfSections(data) {
    const dv = new DataView(data.buffer, data.byteOffset, data.byteLength);
    if (dv.getUint32(0, false) !== 0x7F454C46) throw new Error('Ce fichier n\'est pas un ELF.');
    const shoff = dv.getUint32(32, true);
    const shentsize = dv.getUint16(46, true);
    const shnum = dv.getUint16(48, true);
    const shstrndx = dv.getUint16(50, true);
    const strSh = shoff + shstrndx * shentsize;
    const strOff = dv.getUint32(strSh + 16, true);
    const strSize = dv.getUint32(strSh + 20, true);
    const strtab = data.subarray(strOff, strOff + strSize);
    const sections = [];
    for (let i = 0; i < shnum; i++) {
      const sh = shoff + i * shentsize;
      const nameOff = dv.getUint32(sh, true);
      let end = nameOff;
      while (strtab[end]) end++;
      const name = new TextDecoder().decode(strtab.subarray(nameOff, end));
      sections.push({
        name,
        type: dv.getUint32(sh + 4, true),
        link: dv.getUint32(sh + 24, true),
        offset: dv.getUint32(sh + 16, true),
        size: dv.getUint32(sh + 20, true),
        entsize: dv.getUint32(sh + 36, true),
      });
    }
    return sections;
  }

  function sectionData(data, sections, name) {
    const s = sections.find((x) => x.name === name);
    if (!s) return null;
    return data.subarray(s.offset, s.offset + s.size);
  }

  /* Nom de l'app (section .rodata.eadk_app_name, chaîne UTF-8 terminée par NUL). */
  function appName(data) {
    const sections = elfSections(data);
    const s = sectionData(data, sections, '.rodata.eadk_app_name');
    if (!s) return null;
    let end = 0; while (end < s.length && s[end]) end++;
    return new TextDecoder().decode(s.subarray(0, end));
  }

  /* Icône NWI (LZ4 bloc + RGB565) -> { width, height, rgba }. */
  function appIcon(data) {
    const sections = elfSections(data);
    const s = sectionData(data, sections, '.rodata.eadk_app_icon');
    if (!s) return null;
    const raw = lz4Decompress(s, 55 * 56 * 2);
    const rgba = new Uint8ClampedArray(55 * 56 * 4);
    for (let i = 0; i < 55 * 56; i++) {
      const v = raw[2 * i] | (raw[2 * i + 1] << 8);
      const r = (v >> 11) & 31, g = (v >> 5) & 63, b = v & 31;
      rgba[4 * i] = Math.round((r * 255) / 31);
      rgba[4 * i + 1] = Math.round((g * 255) / 63);
      rgba[4 * i + 2] = Math.round((b * 255) / 31);
      rgba[4 * i + 3] = 255;
    }
    return { width: 55, height: 56, rgba };
  }

  /* Décompression LZ4 bloc (format utilisé par NWI). */
  function lz4Decompress(src, expectedSize) {
    const dst = new Uint8Array(expectedSize);
    let s = 0, d = 0;
    while (s < src.length) {
      const token = src[s++];
      let lit = token >> 4;
      if (lit === 15) { let b; do { b = src[s++]; lit += b; } while (b === 255); }
      for (let i = 0; i < lit; i++) dst[d++] = src[s++];
      if (s >= src.length) break;
      const offset = src[s++] | (src[s++] << 8);
      let len = token & 15;
      if (len === 15) { let b; do { b = src[s++]; len += b; } while (b === 255); }
      len += 4;
      for (let i = 0; i < len; i++) { dst[d] = dst[d - offset]; d++; }
    }
    return dst.subarray(0, d);
  }

  /* Vrai si le .nwa référence eadk_external_data / eadk_external_data_size
   * (donc s'il lira les données externes une fois installé). */
  function appUsesExternalData(data) {
    const sections = elfSections(data);
    const symtab = sections.find((s) => s.name === '.symtab');
    if (!symtab || symtab.link >= sections.length) return false;
    const strSec = sections[symtab.link];
    const strtab = data.subarray(strSec.offset, strSec.offset + strSec.size);
    const dv = new DataView(data.buffer, data.byteOffset, data.byteLength);
    const entree = symtab.entsize || 16;
    for (let off = symtab.offset; off + entree <= symtab.offset + symtab.size; off += entree) {
      const nomOff = dv.getUint32(off, true);
      if (!nomOff) continue;
      let end = nomOff;
      while (strtab[end]) end++;
      const nom = new TextDecoder().decode(strtab.subarray(nomOff, end));
      if (nom === 'eadk_external_data' || nom === 'eadk_external_data_size') return true;
    }
    return false;
  }

  /* Vrai si les données apparaissent telles quelles dans le binaire lié
   * (preuve que la section .rodata.eadk_external_data n'a pas été éliminée). */
  function contientDonnees(binaire, donnees) {
    if (!donnees || !donnees.length) return false;
    const n = donnees.length;
    let i = 0;
    while (i + n <= binaire.length) {
      i = binaire.indexOf(donnees[0], i);
      if (i < 0 || i + n > binaire.length) return false;
      let j = 1;
      while (j < n && binaire[i + j] === donnees[j]) j++;
      if (j === n) return true;
      i++;
    }
    return false;
  }

  root.RoseFlasher = root.RoseFlasher || {};
  root.RoseFlasher.AppSectorSize = AppSectorSize;
  root.RoseFlasher.linkerScript = linkerScript;
  root.RoseFlasher.linkApp = linkApp;
  root.RoseFlasher.buildExternalAppsImage = buildExternalAppsImage;
  root.RoseFlasher.elfSections = elfSections;
  root.RoseFlasher.appName = appName;
  root.RoseFlasher.appIcon = appIcon;
  root.RoseFlasher.appUsesExternalData = appUsesExternalData;
  root.RoseFlasher.contientDonnees = contientDonnees;
  root.RoseFlasher.lz4Decompress = lz4Decompress;
})(typeof globalThis !== 'undefined' ? globalThis : this);

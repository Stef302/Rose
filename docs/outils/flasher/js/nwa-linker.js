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

  /* Charge externe minimale et valide (lot ROSEPK01 v1, 0 script) : fournie
   * automatiquement quand l'app référence eadk_external_data mais que
   * l'utilisateur n'a joint aucun script, pour que la liaison réussisse
   * (sinon « Missing external data »). */
  let _donneesMinimales = null;
  function donneesExternesMinimales() {
    if (!_donneesMinimales) _donneesMinimales = packRoseScripts([]);
    return _donneesMinimales;
  }

  /* Lie UNE app .nwa pour un layout mémoire donné et renvoie le binaire plat. */
  async function linkApp(ctx, nwaBytes, layout, options) {
    options = options || {};
    let externalData = options.externalData;
    if ((!externalData || !externalData.length) && appUsesExternalData(nwaBytes)) {
      externalData = donneesExternesMinimales();
    }
    const { createWasmToolchain } = root.RoseFlasher;
    const ld = await createWasmToolchain({
      wasmBinary: ctx.ldWasm, exports: LD_EXPORTS, importNames: LD_IMPORTS,
    });
    ld.fs.writeFile('linker.ld', new TextEncoder().encode(linkerScript(layout)));
    ld.fs.writeFile('app.nwa', nwaBytes);
    ld.fs.writeFile('eadk.o', ctx.eadkObject);
    const args = ['ld', '--script', 'linker.ld', '--gc-sections',
      '--allow-multiple-definition', 'eadk.o', 'app.nwa'];
    if (externalData) {
      const objcopy = await createWasmToolchain({
        wasmBinary: ctx.objcopyWasm, exports: OBJCOPY_EXPORTS, importNames: OBJCOPY_IMPORTS,
      });
      const extra = await externalDataObject(objcopy, externalData);
      ld.fs.writeFile('extra-data.o', extra);
      args.push('extra-data.o');
    }
    args.push('--output', 'output.elf');
    try {
      ld.run(args);
    } catch (e) {
      const m = String(e && e.message);
      if (m.includes('cannot move location counter backwards')) {
        // Le .bss/.data de l'app dépasse la fin de la RAM réservée.
        throw new Error('l\'app ne tient pas dans la RAM réservée aux apps externes (' +
          hex(layout.ramStart) + ' → ' + hex(layout.ramStart + layout.ramLength) + ', ' +
          layout.ramLength + ' octets) : réduis ses variables globales ou choisis une autre app');
      }
      throw e;
    }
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
  async function buildExternalAppsImage(ctx, apps, layout, onProgress, onApp) {
    let image = new Uint8Array(0);
    let cursor = layout.flashStart;
    const end = layout.flashStart + layout.flashLength;
    for (let i = 0; i < apps.length; i++) {
      const app = apps[i];
      const nom = app.nom || ('app ' + (i + 1));
      if (cursor >= end) throw new Error('La zone des apps externes est pleine avant ' + nom + '.');
      let bin;
      try {
        bin = await linkApp(ctx, app.data, {
          flashStart: cursor,
          flashLength: end - cursor,
          ramStart: layout.ramStart,
          ramLength: layout.ramLength,
          trampolineStart: layout.trampolineStart,
        }, { externalData: app.externalData });
      } catch (e) {
        throw new Error(nom + ' : ' + (e && e.message ? e.message : e));
      }
      const adresse = cursor;
      image = concat(image, bin);
      cursor += bin.length;
      const rem = bin.length % AppSectorSize;
      if (rem > 0) {
        const pad = new Uint8Array(AppSectorSize - rem).fill(0xFF);
        image = concat(image, pad);
        cursor += pad.length;
      }
      if (onApp) onApp({ index: i, nom, adresse, taille: bin.length, tailleArrondie: cursor - adresse });
      if (onProgress) onProgress((i + 1) / apps.length);
    }
    if (cursor < end) image = concat(image, new Uint8Array(AppSectorSize).fill(0xFF));
    return image;
  }

  /* Lit la liste des apps installées à partir d'un lecteur de flash
   * `lire(adresse, taille) -> Uint8Array`. Format de l'en-tête d'app
   * (script de link, 8 × uint32) :
   *   0 magie 0xDEC0BEBA | 4 niveau API | 8 offset nom | 12 taille icône
   *   16 offset icône | 20 offset entrée | 24 taille app | 28 magie
   */
  const APP_INFO_MAGIC = new Uint8Array([0xBA, 0xBE, 0xC0, 0xDE]);

  async function listerAppsInstallees(lire, debut, fin) {
    const apps = [];
    let cursor = debut;
    while (cursor + 32 <= fin && apps.length < 64) {
      let entete;
      try { entete = await lire(cursor, 32); } catch (e) { break; }
      if (!entete || entete.length < 32) break;
      if (!startsWithBytes(entete, APP_INFO_MAGIC) || !endsWithBytes(entete, APP_INFO_MAGIC)) break;
      const dv = new DataView(entete.buffer, entete.byteOffset, entete.byteLength);
      const nomOff = dv.getUint32(8, true);
      const appSize = dv.getUint32(24, true);
      if (!appSize || appSize > fin - cursor) break;
      let nom = '';
      try {
        const brut = await lire(cursor + nomOff, 64);
        let end = 0;
        while (end < brut.length && brut[end]) end++;
        nom = new TextDecoder().decode(brut.subarray(0, end));
      } catch (e) { /* nom optionnel */ }
      apps.push({ adresse: cursor, nom, taille: appSize });
      cursor += Math.max(AppSectorSize, Math.ceil(appSize / AppSectorSize) * AppSectorSize);
    }
    return apps;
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

  /* ---------- lot multi-scripts .rose ----------
   *
   * Format « ROSE » (petit-boutiste), fait pour être parsé en C sur la
   * calculatrice :
   *   0    8   magie "ROSEPK01"
   *   8    2   version (1)
   *   10   2   nombre de scripts
   *   12   4   longueur totale du lot (magie de fin comprise)
   *   puis, par script :
   *        2   longueur du nom
   *        2   longueur de la source
   *        n   nom UTF-8 (sans NUL)
   *        s   source .rose UTF-8
   *   fin  8   magie "ROSEPK01"
   */
  const ROSE_PACK_MAGIC = 'ROSEPK01';
  const ROSE_PACK_VERSION = 1;

  function packRoseScripts(scripts) {
    const enc = new TextEncoder();
    const entrees = scripts.map((s) => ({ nom: enc.encode(s.nom), source: enc.encode(s.source) }));
    let total = 16 + 8;
    for (const e of entrees) total += 4 + e.nom.length + e.source.length;
    const out = new Uint8Array(total);
    const dv = new DataView(out.buffer);
    out.set(enc.encode(ROSE_PACK_MAGIC), 0);
    dv.setUint16(8, ROSE_PACK_VERSION, true);
    dv.setUint16(10, entrees.length, true);
    dv.setUint32(12, total, true);
    let p = 16;
    for (const e of entrees) {
      dv.setUint16(p, e.nom.length, true); p += 2;
      dv.setUint16(p, e.source.length, true); p += 2;
      out.set(e.nom, p); p += e.nom.length;
      out.set(e.source, p); p += e.source.length;
    }
    out.set(enc.encode(ROSE_PACK_MAGIC), p);
    return out;
  }

  /* Renvoie [{ nom, source }] ou null si ce n'est pas un lot ROSE valide. */
  function unpackRoseScripts(bytes) {
    const dec = new TextDecoder();
    const magie = new TextEncoder().encode(ROSE_PACK_MAGIC);
    if (!bytes || bytes.length < 24 || !startsWithBytes(bytes, magie) || !endsWithBytes(bytes, magie)) return null;
    const dv = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
    if (dv.getUint16(8, true) !== ROSE_PACK_VERSION) return null;
    if (dv.getUint32(12, true) !== bytes.length) return null;
    const count = dv.getUint16(10, true);
    const out = [];
    let p = 16;
    const fin = bytes.length - 8;
    for (let i = 0; i < count; i++) {
      if (p + 4 > fin) return null;
      const nomLen = dv.getUint16(p, true); p += 2;
      const srcLen = dv.getUint16(p, true); p += 2;
      if (p + nomLen + srcLen > fin) return null;
      out.push({
        nom: dec.decode(bytes.subarray(p, p + nomLen)),
        source: dec.decode(bytes.subarray(p + nomLen, p + nomLen + srcLen)),
      });
      p += nomLen + srcLen;
    }
    if (p !== bytes.length - 8) return null;
    return out;
  }

  function startsWithBytes(data, m) {
    if (data.length < m.length) return false;
    for (let i = 0; i < m.length; i++) if (data[i] !== m[i]) return false;
    return true;
  }
  function endsWithBytes(data, m) {
    return data.length >= m.length && startsWithBytes(data.subarray(data.length - m.length), m);
  }

  root.RoseFlasher = root.RoseFlasher || {};
  root.RoseFlasher.AppSectorSize = AppSectorSize;
  root.RoseFlasher.linkerScript = linkerScript;
  root.RoseFlasher.linkApp = linkApp;
  root.RoseFlasher.buildExternalAppsImage = buildExternalAppsImage;
  root.RoseFlasher.listerAppsInstallees = listerAppsInstallees;
  root.RoseFlasher.elfSections = elfSections;
  root.RoseFlasher.appName = appName;
  root.RoseFlasher.appIcon = appIcon;
  root.RoseFlasher.appUsesExternalData = appUsesExternalData;
  root.RoseFlasher.ROSE_PACK_MAGIC = ROSE_PACK_MAGIC;
  root.RoseFlasher.packRoseScripts = packRoseScripts;
  root.RoseFlasher.donneesExternesMinimales = donneesExternesMinimales;
  root.RoseFlasher.unpackRoseScripts = unpackRoseScripts;
  root.RoseFlasher.contientDonnees = contientDonnees;
  root.RoseFlasher.lz4Decompress = lz4Decompress;
})(typeof globalThis !== 'undefined' ? globalThis : this);

/* Rose Flasheur - mini-runtime Emscripten pour les binaires wasm de binutils.
 *
 * Pur JavaScript, sans dépendance : ce fichier fournit juste assez de libc
 * (système de fichiers en mémoire, lectures/écritures, stat) pour exécuter
 * ld.wasm et objcopy.wasm dans un navigateur comme dans Node.
 *
 * Aucun code de nwlink n'est inclus ici : les noms d'imports et le ABI sont
 * ceux d'Emscripten, le protocole a été ré-implémenté à partir du comportement
 * observé (voir docs/outils/flasher/README.md).
 */
(function (root) {
  'use strict';

  function utf8Encode(str) { return new TextEncoder().encode(str); }

  class ExitStatus extends Error {
    constructor(code) {
      super('Programme terminé avec exit(' + code + ')');
      this.code = code;
      this.name = 'ExitStatus';
    }
  }

  class MemoryFS {
    constructor() {
      this.files = new Map();   // chemin -> { data: Uint8Array, mode, mtime }
      this.dirs = new Set(['/']);
      this.fds = new Map();     // fd -> { path, pos, flags }
      this.nextFd = 3;
      this.stdout = [];
      this.stderr = [];
    }
    normalize(p) {
      const parts = [];
      for (const c of String(p).split('/')) {
        if (!c || c === '.') continue;
        if (c === '..') parts.pop();
        else parts.push(c);
      }
      return '/' + parts.join('/');
    }
    dirname(p) {
      p = this.normalize(p);
      const i = p.lastIndexOf('/');
      return i <= 0 ? '/' : p.slice(0, i);
    }
    writeFile(path, data) {
      path = this.normalize(path);
      const bytes = data instanceof Uint8Array ? data : new Uint8Array(data);
      this.files.set(path, { data: bytes, mode: 0o100644, mtime: Date.now() });
      if (!this.dirs.has(this.dirname(path))) this.mkdir(this.dirname(path));
    }
    readFile(path) {
      path = this.normalize(path);
      const f = this.files.get(path);
      if (!f) throw new Error('ENOENT: ' + path);
      return f.data;
    }
    mkdir(p) {
      p = this.normalize(p);
      if (this.dirs.has(p)) return 0;
      this.dirs.add(p);
      this.mkdir(this.dirname(p));
      return 0;
    }
    open(path, flags, mode) {
      path = this.normalize(path);
      const O_CREAT = 64, O_TRUNC = 512, O_APPEND = 1024;
      let f = this.files.get(path);
      if (!f) {
        if (!(flags & O_CREAT)) return -2; // ENOENT
        f = { data: new Uint8Array(0), mode: mode || 0o100644, mtime: Date.now() };
        this.files.set(path, f);
      }
      if (flags & O_TRUNC) f.data = new Uint8Array(0);
      const fd = this.nextFd++;
      this.fds.set(fd, { path, pos: (flags & O_APPEND) ? f.data.length : 0, flags });
      return fd;
    }
    close(fd) { this.fds.delete(fd); return 0; }
    stat(path) {
      path = this.normalize(path);
      if (this.dirs.has(path)) return { mode: 0o040755, size: 0, ino: 1, nlink: 2 };
      const f = this.files.get(path);
      if (!f) return null;
      return { mode: f.mode, size: f.data.length, ino: 2, nlink: 1 };
    }
    stdoutText() { return new TextDecoder().decode(concat(this.stdout)); }
    stderrText() { return new TextDecoder().decode(concat(this.stderr)); }
  }

  function concat(chunks) {
    let n = 0;
    for (const c of chunks) n += c.length;
    const out = new Uint8Array(n);
    let o = 0;
    for (const c of chunks) { out.set(c, o); o += c.length; }
    return out;
  }

  /* Crée un runtime pour un wasm donné.
   * opts.wasmBinary      : ArrayBuffer/Uint8Array du wasm
   * opts.fs              : MemoryFS partagé ou nouveau
   * opts.exports        : { memory, ctors, main, stackAlloc } noms d'exports
   * opts.importNames    : { lettreMinifiée: nomSémantique }
   */
  async function createWasmToolchain(opts) {
    const fs = opts.fs || new MemoryFS();
    const sem = opts.importNames;
    let instance = null;
    let buffer = null;
    let heapU8 = null, heap32 = null;

    function refresh() {
      if (!instance) return;
      const mem = instance.exports[opts.exports.memory];
      if (mem.buffer !== buffer) {
        buffer = mem.buffer;
        heapU8 = new Uint8Array(buffer);
        heap32 = new Int32Array(buffer);
      }
    }
    function u8() { refresh(); return heapU8; }
    function i32() { refresh(); return heap32; }
    function readStr(ptr) {
      const h = u8(); let end = ptr;
      while (h[end]) end++;
      return new TextDecoder().decode(h.subarray(ptr, end));
    }
    function writeStr(ptr, str) {
      const h = u8(); const bytes = utf8Encode(str);
      h.set(bytes, ptr); h[ptr + bytes.length] = 0;
    }
    function iovecs(ptr, count) {
      const h = i32(); const out = [];
      for (let i = 0; i < count; i++) {
        out.push({ buf: h[(ptr >> 2) + 2 * i], len: h[(ptr >> 2) + 2 * i + 1] });
      }
      return out;
    }
    function writeStat(statPtr, st) {
      const h = i32(); const off = statPtr >> 2;
      for (let i = 0; i < 22; i++) h[off + i] = 0;
      h[off + 0] = 1;                        // st_dev
      h[off + 2] = st.ino;                   // st_ino
      h[off + 3] = st.mode;                  // st_mode
      h[off + 4] = st.nlink || 1;            // st_nlink
      h[off + 5] = 1000;                     // st_uid
      h[off + 6] = 1000;                     // st_gid
      h[off + 10] = st.size >>> 0;           // st_size bas
      h[off + 11] = 0;                       // st_size haut
      h[off + 12] = 4096;                    // st_blksize
      h[off + 13] = Math.ceil(st.size / 512); // st_blocks
      const t = (Date.now() / 1000) | 0;
      h[off + 14] = t; h[off + 16] = t; h[off + 18] = t;
      h[off + 20] = st.ino;
      return 0;
    }
    function fdOf(fd) { return fs.fds.get(fd); }
    function readFd(fd, target, length) {
      const h = u8();
      if (fd === 0) return 0; // entrée standard vide
      const f = fdOf(fd);
      if (!f) return -9;
      const file = fs.files.get(f.path);
      const avail = Math.max(0, file.data.length - f.pos);
      const n = Math.min(length, avail);
      h.set(file.data.subarray(f.pos, f.pos + n), target);
      f.pos += n;
      return n;
    }
    function writeFd(fd, src, length) {
      const h = u8();
      const chunk = h.slice(src, src + length);
      if (fd === 1) { fs.stdout.push(chunk); return length; }
      if (fd === 2) { fs.stderr.push(chunk); return length; }
      const f = fdOf(fd);
      if (!f) return -9;
      const file = fs.files.get(f.path);
      const end = f.pos + length;
      if (end > file.data.length) {
        const nd = new Uint8Array(end); nd.set(file.data); file.data = nd;
      }
      file.data.set(chunk, f.pos);
      f.pos = end;
      return length;
    }

    const impl = {
      noop() {},
      abort_msg(ptr) { throw new Error('wasm abort: ' + readStr(ptr)); },
      abort() { throw new Error('wasm abort'); },
      exit(code) { throw new ExitStatus(code); },
      chmod() { return 0; },
      fchmod() { return 0; },
      fdopen(fd) { return fd; },
      access() { return 0; },
      fcntl(fd, cmd) {
        if (cmd === 3) { // F_GETFL
          const f = fdOf(fd);
          return f ? f.flags : 0;
        }
        return 0;
      },
      ioctl() { return 0; },
      getcwd(buf, size) {
        const cwd = '/';
        if (size < cwd.length + 1) return -68;
        writeStr(buf, cwd);
        return cwd.length + 1;
      },
      open(dirfd, pathPtr, flags, varargs) {
        return fs.open(readStr(pathPtr), flags, 0o100644);
      },
      close(fd) { return fs.close(fd); },
      readv(fd, iov, iovcnt, resultPtr) {
        const vecs = iovecs(iov, iovcnt); let total = 0;
        for (const v of vecs) {
          const n = readFd(fd, v.buf, v.len);
          if (n < 0) return n;
          total += n;
          if (n < v.len) break;
        }
        if (resultPtr) i32()[resultPtr >> 2] = total;
        return 0;
      },
      writev(fd, iov, iovcnt, resultPtr) {
        const vecs = iovecs(iov, iovcnt); let total = 0;
        for (const v of vecs) {
          const n = writeFd(fd, v.buf, v.len);
          if (n < 0) return n;
          total += n;
        }
        if (resultPtr) i32()[resultPtr >> 2] = total;
        return 0;
      },
      llseek(fd, offLo, offHi, whence, outPtr) {
        const f = fdOf(fd); if (!f) return -9;
        const file = fs.files.get(f.path);
        const off = offLo + offHi * 4294967296;
        let pos = whence === 0 ? off : whence === 1 ? f.pos + off : file.data.length + off;
        if (pos < 0) return -22;
        f.pos = pos;
        const h = i32(); h[outPtr >> 2] = pos >>> 0; h[(outPtr + 4) >> 2] = Math.floor(pos / 4294967296) >>> 0;
        return 0;
      },
      fstat(fd, statPtr) {
        if (fd <= 2) return writeStat(statPtr, { mode: 0o020666, size: 0, ino: fd, nlink: 1 });
        const f = fdOf(fd); if (!f) return -9;
        const st = fs.stat(f.path); if (!st) return -2;
        return writeStat(statPtr, st);
      },
      stat(pathPtr, statPtr) {
        const st = fs.stat(readStr(pathPtr)); if (!st) return -2;
        return writeStat(statPtr, st);
      },
      lstat(pathPtr, statPtr) { return impl.stat(pathPtr, statPtr); },
      statFlags(dirfd, pathPtr, flags, statPtr) { return impl.stat(pathPtr, statPtr); },
      mkdir(dirfd, pathPtr, mode) { fs.mkdir(readStr(pathPtr)); return 0; },
      rmdir() { return 0; },
      unlinkat(dirfd, pathPtr) { fs.files.delete(fs.normalize(readStr(pathPtr))); return 0; },
      readlink() { return -22; },
      utime() { return 0; },
      fdstat(fd, statPtr) {
        u8()[statPtr] = fd <= 2 ? 2 : 4;
        return 0;
      },
      clock() { return Date.now(); },
      isatty() { return true; },
      memcpy(dest, src, n) { u8().copyWithin(dest, src, src + n); },
      resize_heap(requested) {
        const mem = instance.exports[opts.exports.memory];
        const delta = (requested - mem.buffer.byteLength + 65535) >>> 16;
        try { mem.grow(delta); refresh(); return 1; } catch (e) { return 0; }
      },
      environ_get() { return 0; },
      environ_sizes_get(countPtr, sizePtr) {
        const h = i32(); h[countPtr >> 2] = 0; h[sizePtr >> 2] = 0; return 0;
      },
      pipe(fdPtr) {
        const h = i32(); h[fdPtr >> 2] = fs.nextFd++; h[(fdPtr >> 2) + 1] = fs.nextFd++;
        return 0;
      },
      preadv(fd, iov, iovcnt, offLo, offHi, resultPtr) {
        const f = fdOf(fd); if (!f) return -9;
        const file = fs.files.get(f.path);
        const saved = f.pos;
        f.pos = offLo + offHi * 4294967296;
        const vecs = iovecs(iov, iovcnt); let total = 0;
        for (const v of vecs) {
          const n = readFd(fd, v.buf, v.len);
          if (n < 0) { f.pos = saved; return n; }
          total += n;
          if (n < v.len) break;
        }
        f.pos = saved;
        if (resultPtr) i32()[resultPtr >> 2] = total;
        return 0;
      },
      pwritev(fd, iov, iovcnt, offLo, offHi, resultPtr) {
        const f = fdOf(fd); if (!f) return -9;
        const saved = f.pos;
        f.pos = offLo + offHi * 4294967296;
        const vecs = iovecs(iov, iovcnt); let total = 0;
        for (const v of vecs) {
          const n = writeFd(fd, v.buf, v.len);
          if (n < 0) { f.pos = saved; return n; }
          total += n;
        }
        f.pos = saved;
        if (resultPtr) i32()[resultPtr >> 2] = total;
        return 0;
      },
    };

    const module = await WebAssembly.compile(opts.wasmBinary);
    const importObject = { a: {} };
    for (const imp of WebAssembly.Module.imports(module)) {
      const name = sem[imp.name];
      if (!name || !impl[name]) throw new Error('Import wasm non géré : ' + imp.name);
      importObject[imp.module][imp.name] = impl[name].bind(impl);
    }
    instance = await WebAssembly.instantiate(module, importObject);
    refresh();
    const ex = instance.exports;
    if (opts.exports.ctors) ex[opts.exports.ctors]();

    return {
      fs,
      exports: ex,
      /* Exécute main(argv) et renvoie le système de fichiers. */
      run(argv) {
        const stackAlloc = ex[opts.exports.stackAlloc];
        const main = ex[opts.exports.main];
        const argc = argv.length;
        const argvPtr = stackAlloc((argc + 1) * 4);
        const h = i32();
        for (let i = 0; i < argc; i++) {
          const bytes = utf8Encode(argv[i]);
          const p = stackAlloc(bytes.length + 1);
          writeStr(p, argv[i]);
          h[(argvPtr >> 2) + i] = p;
        }
        h[(argvPtr >> 2) + argc] = 0;
        try {
          main(argc, argvPtr, 0);
        } catch (e) {
          if (!(e instanceof ExitStatus)) throw e;
          if (e.code) {
            throw new Error('L\'outil a échoué (exit ' + e.code + ') : ' + fs.stderrText());
          }
        }
        return fs;
      },
    };
  }

  root.RoseFlasher = root.RoseFlasher || {};
  root.RoseFlasher.createWasmToolchain = createWasmToolchain;
  root.RoseFlasher.MemoryFS = MemoryFS;
  root.RoseFlasher.ExitStatus = ExitStatus;
})(typeof globalThis !== 'undefined' ? globalThis : this);

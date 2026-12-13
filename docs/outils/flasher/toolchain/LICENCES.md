# Licences du flasheur

Ce dossier redistribue trois fichiers binaires :

## `toolchain/ld.wasm` et `toolchain/objcopy.wasm`

Binutils 2.38 compilé en WebAssembly (Emscripten 3.1.9), **GNU GPL version 2**.
Fichiers non modifiés issus du paquet npm `nwlink@1.0.0` (NumWorks).

Le code source complet correspondant est binutils 2.38, téléchargeable sur
<https://ftp.gnu.org/gnu/binutils/binutils-2.38.tar.xz>. La recette de
compilation est publiée dans le README de `nwlink` :

```sh
SFLAGS="-Os -flto -sENVIRONMENT=web,node -sALLOW_MEMORY_GROWTH -sMODULARIZE \
        -sEXPORTED_RUNTIME_METHODS=['FS'] -sNODEJS_CATCH_EXIT=0 -sNODEJS_CATCH_REJECTION=0"
emconfigure ../configure --host=wasm32 --target=arm-none-eabi --disable-libstdcxx \
  --enable-compressed-debug-sections=none --disable-nls --disable-largefile \
  CFLAGS="$SFLAGS" CXXFLAGS="$SFLAGS"
emmake make
```

Copie de la licence GPL v2 : <https://www.gnu.org/licenses/old-licenses/gpl-2.0.html>.
Ces wasm sont des agrégats distincts : le reste du flasheur n'est pas soumis à
la GPL.

## `toolchain/eadk.o`

Runtime EADK pour applications externes NumWorks (SDK EADK, sources dans
`epsilon/epsilon/eadk/`), **licence BSD 3-Clause** :

```
Copyright (c) 2022 NumWorks. All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:

1. Redistributions of source code must retain the above copyright notice,
   this list of conditions and the following disclaimer.
2. Redistributions in binary form must reproduce the above copyright notice,
   this list of conditions and the following disclaimer in the documentation
   and/or other materials provided with the distribution.
3. The name of NumWorks nor the names of its contributors may be used to
   endorse or promote products derived from this software without specific
   prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE
LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
POSSIBILITY OF SUCH DAMAGE.
```

## Code du flasheur

Les fichiers `index.html`, `flasher.css`, `js/*.js` sont sous licence MIT
(voir `LICENSE` à la racine du dépôt Rose), comme le reste du projet Rose.

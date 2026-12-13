#!/usr/bin/env node
/* Tests hors appareil du flasheur Rose (docs/outils/flasher).
 *
 * Aucune calculatrice n'est nécessaire : on teste les trames DFU, les
 * analyseurs d'en-têtes, la lecture ELF/NWI et surtout la PARITÉ du lieur
 * wasm contre les sorties de référence de `nwlink nwa-bin` (empreintes
 * SHA-256 figées ci-dessous, layouts différents).
 *
 * Usage : node scripts/tester_flasher.js
 */
'use strict';
const fs = require('fs');
const path = require('path');
const crypto = require('crypto');

const RACINE = path.join(__dirname, '..');
const DOSSIER = path.join(RACINE, 'docs', 'outils', 'flasher');

require(path.join(DOSSIER, 'js', 'wasm-toolchain.js'));
require(path.join(DOSSIER, 'js', 'nwa-linker.js'));
require(path.join(DOSSIER, 'js', 'dfu.js'));
const F = globalThis.RoseFlasher;

let echecs = 0;
function ok(nom, condition, detail) {
  if (condition) { console.log('  ✓ ' + nom); }
  else { echecs++; console.log('  ✗ ' + nom + (detail ? '  (' + detail + ')' : '')); }
}
function egal(nom, a, b) { ok(nom, JSON.stringify(a) === JSON.stringify(b), JSON.stringify(a) + ' ≠ ' + JSON.stringify(b)); }
function sha(data) { return crypto.createHash('sha256').update(data).digest('hex'); }
function concat(a, b) { const r = new Uint8Array(a.length + b.length); r.set(a, 0); r.set(b, a.length); return r; }
function pad64k(data) {
  const rem = data.length % 65536;
  return rem ? concat(data, new Uint8Array(65536 - rem).fill(0xFF)) : data;
}

const ctx = {
  ldWasm: fs.readFileSync(path.join(DOSSIER, 'toolchain', 'ld.wasm')),
  objcopyWasm: fs.readFileSync(path.join(DOSSIER, 'toolchain', 'objcopy.wasm')),
  eadkObject: fs.readFileSync(path.join(DOSSIER, 'toolchain', 'eadk.o')),
};
const MINI = fs.readFileSync(path.join(RACINE, 'docs', 'telechargements', 'Mini-Rose.nwa'));
const STUDIO = fs.readFileSync(path.join(RACINE, 'docs', 'telechargements', 'Rose-Studio.nwa'));

const LAYOUT_DEFAUT = { flashStart: 0x90000000, flashLength: 0x800000, ramStart: 0x20000000, ramLength: 0x40000, trampolineStart: 0x90010030 };
const LAYOUT_N0120 = { flashStart: 0x903F0000, flashLength: 0x400000, ramStart: 0x24000000, ramLength: 0x50000, trampolineStart: 0x90400000 };

(async () => {
  console.log('── trames DFU ──');
  egal('setAddress 0x0800ABCD', Array.from(new Uint8Array(F.setAddressFrame(0x0800ABCD))), [0x21, 0xCD, 0xAB, 0x00, 0x08]);
  egal('erase 0x90001234', Array.from(new Uint8Array(F.eraseFrame(0x90001234))), [0x41, 0x34, 0x12, 0x00, 0x90]);

  console.log('── carte mémoire (DfuSe) ──');
  const layoutStr = 'Internal Flash/0x08000000/4*16Kg,1*64Kg/0x24000000/2*16Ka,4*64Ka';
  const mem = F.parseMemoryLayout(layoutStr);
  egal('4 groupes (2 flash + 2 RAM)', mem.length, 4);
  egal('flash interne', [mem[0].address, mem[0].size, mem[0].pageSize, mem[0].nbPage], [0x08000000, 4 * 16 * 1024, 16 * 1024, 4]);
  egal('flash 64K', [mem[1].address, mem[1].nbPage, mem[1].pageSize], [0x08010000, 1, 65536]);
  egal('RAM N0120', [mem[2].address, mem[2].nbPage, mem[2].pageSize, mem[2].type], [0x24000000, 2, 16 * 1024, 'a']);

  console.log('── slot info / en-tête userland ──');
  const slot = new Uint8Array(16);
  slot.set(F.magic('BADD0BEE'), 0);
  new DataView(slot.buffer).setUint32(4, 0x08020000, true);
  new DataView(slot.buffer).setUint32(8, 0x08030000, true);
  slot.set(F.magic('BADD0BEE'), 12);
  egal('slot info', F.parseSlotInfo(slot), { kernelHeaderAddress: 0x08020000, userlandHeaderAddress: 0x08030000 });
  ok('slot info corrompue refusée', F.parseSlotInfo(slot.subarray(0, 15)) === null);

  const userland = new Uint8Array(48);
  const dv = new DataView(userland.buffer);
  userland.set(F.magic('FEEDC0DE'), 0);
  userland.set(new TextEncoder().encode('1.2.3\0\0\0'), 4);
  dv.setUint32(12, 0x24010000, true); // storageAddress
  dv.setUint32(16, 0x1000, true);     // storageSize
  dv.setUint32(20, 0x90000000, true); // externalAppsFlashStart
  dv.setUint32(24, 0x90800000, true); // externalAppsFlashEnd
  dv.setUint32(28, 0x24020000, true); // externalAppsRamStart
  dv.setUint32(32, 0x24040000, true); // externalAppsRamEnd
  dv.setUint32(36, 0x08050000, true); // deviceNameFlashStart
  dv.setUint32(40, 0x08050100, true); // deviceNameFlashEnd
  userland.set(F.magic('FEEDC0DE'), 44);
  const info = {};
  const p = F.parseUserlandHeader(userland, info);
  egal('offset de fin = 44', p, 44);
  egal('région apps flash', [info.externalAppsFlashStart, info.externalAppsFlashEnd], [0x90000000, 0x90800000]);
  egal('région apps RAM', [info.externalAppsRamStart, info.externalAppsRamEnd], [0x24020000, 0x24040000]);
  egal('trampoline = base + 44 + 4 + 8', 0x08030000 + p + 4 + 8, 0x08030038);

  console.log('── nom et icône de l\'app (.nwa) ──');
  egal('nom Mini Rose', F.appName(MINI), 'Mini Rose');
  const icone = F.appIcon(MINI);
  egal('icône 55x56 RGBA', [icone.width, icone.height, icone.rgba.length], [55, 56, 55 * 56 * 4]);

  console.log('── données externes (.rose embarqué) ──');
  ok('Mini Rose ne lit pas eadk_external_data', F.appUsesExternalData(MINI) === false);
  // Mini Rose modifiée en mémoire : le symbole _userland_trampoline_address de
  // sa table des chaînes devient eadk_external_data (même longueur de champ,
  // complété par des NUL) -> l'app se comporte comme une app qui lit les
  // données externes, sans toucher au fichier du dépôt.
  const patchee = Uint8Array.from(MINI);
  {
    const motif = Buffer.from('_userland_trampoline_address');
    const pos = Buffer.from(patchee).indexOf(motif);
    patchee.fill(0, pos, pos + motif.length);
    patchee.set(Buffer.from('eadk_external_data'), pos);
  }
  ok('détection après renommage du symbole', F.appUsesExternalData(patchee) === true);
  let echecSansDonnees = '';
  try { await F.linkApp(ctx, patchee, LAYOUT_DEFAUT); }
  catch (e) { echecSansDonnees = String(e.message); }
  ok('lien sans données refusé (comme nwlink)', echecSansDonnees.includes('_eadk_external_data'));
  const marque = new TextEncoder().encode('MON-SCRIPT-ROSE-42');
  const avecScript = await F.linkApp(ctx, patchee, LAYOUT_DEFAUT, { externalData: marque });
  ok('script présent dans le binaire lié', F.contientDonnees(avecScript, marque));
  ok('détection négative d\'une autre charge', F.contientDonnees(avecScript, new TextEncoder().encode('AUTRE-CHOSE')) === false);

  console.log('── parité du lieur avec nwlink nwa-bin ──');
  const refDefaut = await F.linkApp(ctx, MINI, LAYOUT_DEFAUT);
  const refN0120 = await F.linkApp(ctx, MINI, LAYOUT_N0120);
  egal('taille layout par défaut', refDefaut.length, 2556);
  egal('SHA-256 layout par défaut', sha(refDefaut), 'e5567c6c1f71dd4602cb40518be25ed1a93409ae2587778ac86e2bd6bd80759a');
  egal('SHA-256 layout N0120', sha(refN0120), 'f04b91fcd79fe0a0bc9ab3ae59f299be16aa5ed4b0af586aae869c6fc15c809f');
  const avecDonnees = await F.linkApp(ctx, MINI, LAYOUT_DEFAUT, { externalData: new TextEncoder().encode('ROSE-DONNEES') });
  egal('même sortie avec données externes inutilisées (gc-sections)', sha(avecDonnees), sha(refDefaut));

  console.log('── image de la zone apps externes ──');
  const image1 = await F.buildExternalAppsImage(ctx, [{ data: MINI }], LAYOUT_DEFAUT);
  egal('1 app : 64 Kio arrondi + 1 secteur de fin', image1.length, 2 * 65536);
  ok('secteur de fin = 0xFF', image1.subarray(65536).every((b) => b === 0xFF));
  ok('l\'image commence par le binaire lié', Array.from(image1.subarray(0, 2556)).join() === Array.from(refDefaut).join());

  const image2 = await F.buildExternalAppsImage(ctx, [{ data: MINI }, { data: STUDIO }], LAYOUT_DEFAUT);
  const studioLie = await F.linkApp(ctx, STUDIO, { ...LAYOUT_DEFAUT, flashStart: 0x90000000 + 65536, flashLength: LAYOUT_DEFAUT.flashLength - 65536 });
  const attendu2 = pad64k(concat(pad64k(refDefaut), studioLie));
  const attendu2fin = concat(attendu2, new Uint8Array(65536).fill(0xFF));
  egal('2 apps : longueur', image2.length, attendu2fin.length);
  egal('2 apps : SHA-256', sha(image2), sha(attendu2fin));
  ok('2 apps : 2e app au 2e secteur', sha(image2.subarray(65536, 65536 + studioLie.length)) === sha(studioLie));

  console.log('── pages à effacer ──');
  const memFlash = [
    { address: 0x90000000, lastAddress: 0x9000FFFF, pageSize: 0x10000, nbPage: 1 },
    { address: 0x90010000, lastAddress: 0x90013FFF, pageSize: 0x4000, nbPage: 1 },
    { address: 0x90014000, lastAddress: 0x90017FFF, pageSize: 0x4000, nbPage: 1 },
  ];
  egal('1 page pour 2556 octets', F.pagesToErase(memFlash, 0x90000000, 2556), [0x90000000]);
  egal('2 pages pour 70 000 octets (64 K + 4 464)', F.pagesToErase(memFlash, 0x90000000, 70000), [0x90000000, 0x90010000]);
  egal('depuis le 2e secteur', F.pagesToErase(memFlash, 0x90010000, 100), [0x90010000]);

  console.log('── lot multi-scripts (ROSEPK01) ──');
  {
    const lot = F.packRoseScripts([
      { nom: 'a.rose', source: '>> 1+1\n' },
      { nom: 'b.rose', source: '>> 2+2\n' },
    ]);
    const dv = new DataView(lot.buffer);
    egal('magie de début', new TextDecoder().decode(lot.subarray(0, 8)), 'ROSEPK01');
    egal('magie de fin', new TextDecoder().decode(lot.subarray(lot.length - 8)), 'ROSEPK01');
    egal('version + nombre', [dv.getUint16(8, true), dv.getUint16(10, true)], [1, 2]);
    egal('longueur totale en tête', dv.getUint32(12, true), lot.length);
    egal('aller-retour', F.unpackRoseScripts(lot), [
      { nom: 'a.rose', source: '>> 1+1\n' },
      { nom: 'b.rose', source: '>> 2+2\n' },
    ]);
    egal('noms et sources UTF-8', F.unpackRoseScripts(F.packRoseScripts([{ nom: 'é.rose', source: 'é = 1' }])), [{ nom: 'é.rose', source: 'é = 1' }]);
    ok('un script brut n\'est pas un lot', F.unpackRoseScripts(new TextEncoder().encode('>> 1+1')) === null);
    ok('lot tronqué rejeté', F.unpackRoseScripts(lot.subarray(0, lot.length - 1)) === null);
    ok('magie abîmée rejetée', F.unpackRoseScripts((() => { const c = Uint8Array.from(lot); c[0] = 0; return c; })()) === null);
  }

  console.log('── WebUSB : erreurs et interfaces ──');
  {
    const sec = F.usbErrorInfo({ name: 'SecurityError', message: 'blocked' });
    egal('nom d\'erreur conservé', sec.name, 'SecurityError');
    ok('SecurityError -> conseil HTTPS/iframe', sec.hint.includes('HTTPS'));
    ok('NetworkError -> conseil débrancher/fermer', F.usbErrorInfo({ name: 'NetworkError', message: 'x' }).hint.includes('Débranche'));
    ok('formaterErreurUsb garde nom + message', F.formaterErreurUsb({ name: 'NetworkError', message: 'transfer error' }).startsWith('NetworkError : transfer error'));
    ok('erreur simple garde son message', F.formaterErreurUsb(new Error('boom')).includes('boom'));

    const configs = [{
      configurationValue: 1,
      interfaces: [
        { interfaceNumber: 0, alternates: [{ alternateSetting: 0, interfaceClass: 8, interfaceSubclass: 6, interfaceProtocol: 0x50 }] },
        { interfaceNumber: 1, alternates: [
          { alternateSetting: 0, interfaceClass: 0xFE, interfaceSubclass: 1, interfaceProtocol: 1 },
          { alternateSetting: 1, interfaceClass: 0xFE, interfaceSubclass: 1, interfaceProtocol: 2 },
        ] },
        { interfaceNumber: 2, alternates: [{ alternateSetting: 0, interfaceClass: 0xFE, interfaceSubclass: 1, interfaceProtocol: 2 }] },
      ],
    }];
    const cands = F.listerCandidatsDfu(configs);
    egal('3 candidats DFU (pas le stockage)', cands.length, 3);
    ok('protocole 2 essayé en premier', cands[0].interfaceProtocol === 2);
    ok('aucun candidat classe stockage', cands.every((c) => c.interfaceClass === 0xFE));

    ok('flash interne détectée', F.contientFlashInterne(F.parseMemoryLayout('Internal Flash/0x08000000/4*16Kg/0x24000000/4*64Ka')));
    ok('RAM seule refusée', !F.contientFlashInterne(F.parseMemoryLayout('RAM/0x24000000/4*64Ka')));

    const desc = new Uint8Array([
      9, 2, 9, 0, 0, 0, 0, 0, 0,
      9, 4, 0, 0, 0, 0xFE, 1, 2, 0,
      9, 0x21, 0x0B, 0x40, 0x00, 0x00, 0x08, 0x1A, 0x01,
    ]);
    const fd = F.parseDfuFunctionalDescriptor(desc, 0, 0);
    egal('descripteur DFU : wTransferSize', fd && fd.wTransferSize, 2048);
    egal('descripteur DFU : bcdDFUVersion', fd && fd.bcdDFUVersion, 0x011A);
    ok('descripteur DFU : mauvais alt = absent', F.parseDfuFunctionalDescriptor(desc, 0, 1) === null);
  }

  console.log('── détection de modèle ──');
  egal('N0120 par bcdDevice', F.detectModel('NumWorks Calculator', 288, mem, ''), F.MODELS.N0120);
  egal('N0110 par bcdDevice', F.detectModel('NumWorks Calculator', 272, mem, ''), F.MODELS.N0110);
  egal('bootloader -> layout', F.detectModel('STM32  BOOTLOADER', 0, [{ lastAddress: 0x900FFFFF }], ''), F.MODELS.N0110);

  console.log('');
  if (echecs) { console.log('ÉCHECS : ' + echecs); process.exit(1); }
  console.log('Tous les tests du flasheur passent.');
})().catch((e) => { console.error('ERREUR :', e); process.exit(1); });

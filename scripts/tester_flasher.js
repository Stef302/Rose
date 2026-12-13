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
require(path.join(DOSSIER, 'js', 'catalogue.js'));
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
const STUDIO = fs.readFileSync(path.join(DOSSIER, 'apps', 'rose-studio.nwa'));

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
  slot.set(F.magic('BADBEEEF'), 0);
  new DataView(slot.buffer).setUint32(4, 0x08020000, true);
  new DataView(slot.buffer).setUint32(8, 0x08030000, true);
  slot.set(F.magic('BADBEEEF'), 12);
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

  console.log('── en-têtes réels du firmware 26.4.2 (N0120, extraits du .dfu) ──');
  {
    const slotReel = new Uint8Array(16);
    slotReel.set(F.magic('BADBEEEF'), 0);
    new DataView(slotReel.buffer).setUint32(4, 0x90000008, true);
    new DataView(slotReel.buffer).setUint32(8, 0x90020000, true);
    slotReel.set(F.magic('BADBEEEF'), 12);
    egal('slot info 26.4.2', F.parseSlotInfo(slotReel), { kernelHeaderAddress: 0x90000008, userlandHeaderAddress: 0x90020000 });

    const KERNEL_26_4_2 = new Uint8Array([
      0xf0, 0x0d, 0xc0, 0xde, 0x32, 0x36, 0x2e, 0x34, 0x2e, 0x32, 0x00, 0x00,
      0x65, 0x34, 0x38, 0x36, 0x39, 0x65, 0x63, 0x00, 0xf0, 0x0d, 0xc0, 0xde,
    ]);
    const USERLAND_26_4_2 = new Uint8Array([
      0xfe, 0xed, 0xc0, 0xde, 0x32, 0x36, 0x2e, 0x34, 0x2e, 0x32, 0x00, 0x00,
      0x7c, 0x65, 0x00, 0x24, 0x00, 0xa8, 0x00, 0x00, 0x00, 0x00, 0x18, 0x90,
      0x00, 0x00, 0x3f, 0x90, 0xa4, 0x18, 0x01, 0x24, 0x00, 0x70, 0x03, 0x24,
      0x00, 0x00, 0x3f, 0x90, 0x00, 0x04, 0x3f, 0x90, 0xfe, 0xed, 0xc0, 0xde,
    ]);
    // Carte mémoire exacte du journal utilisateur : QSPI puis slot B.
    const layoutN0120 = F.parseMemoryLayout('External Flash/0x90030000/61*64Kg,64*64Kg');
    const dfu = new F.DfuDevice({});
    dfu.interfaceNumber = 0;
    dfu.alternateSetting = 0;
    dfu.upload = async (adresse, taille) => {
      if (adresse === 0x24000000) return slotReel;
      if (adresse === 0x90000008) return KERNEL_26_4_2;
      if (adresse === 0x90020000) return USERLAND_26_4_2;
      return new Uint8Array(taille).fill(0xFF);
    };
    const fw = await dfu.uploadHeader(layoutN0120, F.MODELS.N0120);
    egal('version lue', fw.version, '26.4.2');
    egal('zone apps flash', [fw.externalAppsFlashStart, fw.externalAppsFlashEnd], [0x90180000, 0x903F0000]);
    egal('zone apps RAM', [fw.externalAppsRamStart, fw.externalAppsRamEnd], [0x240118a4, 0x24037000]);
    egal('trampoline = en-tête + 56', fw.trampolineAddress, 0x90020038);
    ok('zone apps couverte par le segment QSPI', F.zoneAppsCouverte(layoutN0120, fw));
    ok('1er segment = slot actif (apps 0x90180000 < 0x90400000)', fw.externalAppsFlashStart < 0x90400000);
  }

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
  // Sans script joint : le lieur fournit tout seul un lot ROSEPK01 vide.
  const sansScript = await F.linkApp(ctx, patchee, LAYOUT_DEFAUT);
  ok('lien sans script OK (section minimale automatique)', sansScript.length > 0);
  ok('section minimale ROSEPK01 présente dans le binaire', F.contientDonnees(sansScript, F.donneesExternesMinimales()));
  egal('lot minimal = 0 script', F.unpackRoseScripts(F.donneesExternesMinimales()), []);
  egal('taille du lot minimal', F.donneesExternesMinimales().length, 24);
  const marque = new TextEncoder().encode('MON-SCRIPT-ROSE-42');
  const avecScript = await F.linkApp(ctx, patchee, LAYOUT_DEFAUT, { externalData: marque });
  ok('script présent dans le binaire lié', F.contientDonnees(avecScript, marque));
  ok('détection négative d\'une autre charge', F.contientDonnees(avecScript, new TextEncoder().encode('AUTRE-CHOSE')) === false);

  // Rose Studio (définitive) lit eadk_external_data : sans script, le lieur
  // fournit le lot vide automatiquement ; avec script, il est bien embarqué.
  ok('Rose Studio lit eadk_external_data', F.appUsesExternalData(STUDIO) === true);
  const studioSansScript = await F.linkApp(ctx, STUDIO, LAYOUT_DEFAUT);
  ok('Rose Studio sans script : liaison OK', studioSansScript.length > 0);
  ok('Rose Studio sans script : lot minimal embarqué', F.contientDonnees(studioSansScript, F.donneesExternesMinimales()));
  const studioAvecScript = await F.linkApp(ctx, STUDIO, LAYOUT_DEFAUT, { externalData: marque });
  ok('Rose Studio avec script : script présent', F.contientDonnees(studioAvecScript, marque));

  const miniRose = '>> 1+1\n2\n';
  egal('Mini_Rose.rose fait 9 octets', new TextEncoder().encode(miniRose).length, 9);
  egal('lot d\'un script : aller-retour', F.unpackRoseScripts(F.packRoseScripts([{ nom: 'Mini_Rose.rose', source: miniRose }])), [{ nom: 'Mini_Rose.rose', source: miniRose }]);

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

  console.log('── sélection de l\'interface : flash interne + QSPI ──');
  {
    const fenN0120 = F.fenetresFlash(F.MODELS.N0120);
    egal('N0120 : 2 fenêtres (interne + externe)', fenN0120.length, 2);
    const qspi = F.parseMemoryLayout('External Flash/0x90000000/63*64Kg,1*64Kg');
    const ram = F.parseMemoryLayout('RAM/0x24000000/8*64Ka');
    ok('QSPI recouvre la flash', F.scoreLayoutFlash(qspi, fenN0120) > 0);
    egal('RAM ne recouvre pas la flash', F.scoreLayoutFlash(ram, fenN0120), 0);
    ok('flash interne recouvre aussi', F.scoreLayoutFlash(F.parseMemoryLayout('Internal Flash/0x08000000/8*64Kg'), fenN0120) > 0);
    ok('zone apps 0x90000000→0x903f0000 couverte', F.zoneAppsCouverte(qspi, { externalAppsFlashStart: 0x90000000, externalAppsFlashEnd: 0x903F0000 }));
    ok('zone apps 0x90400000→0x90800000 non couverte', !F.zoneAppsCouverte(qspi, { externalAppsFlashStart: 0x90400000, externalAppsFlashEnd: 0x90800000 }));
    egal('N0120 par produit/bcdDevice', F.modeleDepuisProduit('NumWorks Calculator', 288), F.MODELS.N0120);
    egal('inconnu -> null', F.modeleDepuisProduit('NumWorks Calculator', 999), null);
    ok('description des segments', F.decrireLayout(qspi).includes('0x90000000') && F.decrireLayout(qspi).includes('0x903f0000'));

    // Appareil WebUSB simulé : une interface 0, plusieurs alternates, chacun
    // avec sa chaîne de carte mémoire. Reproduit la N0120 de l'utilisateur :
    // la flash interne 0x08000000 n'apparaît PAS dans la carte mémoire.
    function fauxAppareil(layoutsParAlt) {
      const alternates = Object.keys(layoutsParAlt).map((alt) => ({
        alternateSetting: Number(alt), interfaceClass: 0xFE, interfaceSubclass: 1,
        interfaceProtocol: 2, iInterface: 4 + Number(alt),
      }));
      const itf = { interfaceNumber: 0, alternates, alternate: alternates[0], claimed: false };
      const config = { configurationValue: 1, interfaces: [itf] };
      const altCourant = () => (itf.alternate ? itf.alternate.alternateSetting : 0);
      const descConfig = (() => {
        const out = [9, 2, 0, 0, 1, 1, 0, 0x80, 50];
        for (const alt of alternates) {
          out.push(9, 4, 0, alt.alternateSetting, 0, 0xFE, 1, 2, alt.iInterface);
          out.push(9, 0x21, 0x0B, 0x40, 0x00, 0x00, 0x08, 0x1A, 0x01);
        }
        out[2] = out.length & 0xFF; out[3] = out.length >> 8;
        return out;
      })();
      const descAppareil = [18, 1, 0x00, 0x02, 0, 0, 0, 64, 0x83, 0x04, 0x91, 0xA2, 0x20, 0x01, 0, 0, 0, 1];
      const chaine = (str) => {
        const u = new Uint8Array(2 + 2 * str.length);
        u[0] = u.length; u[1] = 3;
        for (let i = 0; i < str.length; i++) { u[2 + 2 * i] = str.charCodeAt(i) & 0xFF; u[3 + 2 * i] = str.charCodeAt(i) >> 8; }
        return u;
      };
      const device = {
        opened: false, productName: 'NumWorks Calculator', vendorId: 0x0483, productId: 0xA291,
        serialNumber: '0123456789ABCDEF', configurations: [config], configuration: config,
        async open() { this.opened = true; },
        async selectConfiguration() { this.configuration = config; },
        async claimInterface() { itf.claimed = true; },
        async selectAlternateInterface(n, alt) { itf.alternate = alternates.find((a) => a.alternateSetting === alt); },
        async controlTransferIn(setup, length) {
          let data = [];
          if (setup.request === 6 && setup.value === 0x0100) data = descAppareil;
          else if (setup.request === 6 && setup.value === 0x0200) data = descConfig;
          else if (setup.request === 6 && (setup.value >> 8) === 3) {
            const idx = setup.value & 0xFF;
            const str = layoutsParAlt[idx - 4] !== undefined ? layoutsParAlt[idx - 4] : '';
            data = Array.from(chaine(str));
          } else if (setup.request === 8) data = [1];
          else if (setup.request === 10) data = [altCourant()];
          else data = [];
          const u = Uint8Array.from(data.slice(0, length));
          return { status: 'ok', data: new DataView(u.buffer, 0, u.length) };
        },
      };
      return device;
    }

    // Scénario 1 : alt 0 = QSPI (2 segments), alt 1 = RAM (1 segment) -
    // exactement le journal de la N0120 de l'utilisateur.
    {
      const dev = fauxAppareil({ 0: 'External Flash/0x90000000/63*64Kg,1*64Kg', 1: 'RAM/0x24000000/8*64Ka' });
      const dfu = new F.DfuDevice(dev);
      dfu.uploadHeader = async (layout) => ({
        version: '26.4.2', externalAppsFlashStart: 0x90000000, externalAppsFlashEnd: 0x903F0000,
      });
      await dfu.open();
      egal('N0120 sans flash interne : interface retenue', [dfu.interfaceNumber, dfu.alternateSetting], [0, 0]);
      egal('premier segment = QSPI', dfu.memoryLayout[0].address, 0x90000000);
      ok('journal des segments présent', dfu.diagnostic.some((m) => m.includes('0x90000000') && m.includes('recouvrement flash')));
    }
    // Scénario 2 : la QSPI est sur l'alternate 1 - doit être choisie quand même.
    {
      const dev = fauxAppareil({ 0: 'RAM/0x24000000/8*64Ka', 1: 'External Flash/0x90000000/63*64Kg,1*64Kg' });
      const dfu = new F.DfuDevice(dev);
      dfu.uploadHeader = async () => ({ version: '26.4.2', externalAppsFlashStart: 0x90000000, externalAppsFlashEnd: 0x903F0000 });
      await dfu.open();
      egal('QSPI en alt 1 : alternate retenu', [dfu.interfaceNumber, dfu.alternateSetting], [0, 1]);
    }
    // Scénario 3 : aucun segment de flash - échec explicite.
    {
      const dev = fauxAppareil({ 0: 'RAM/0x24000000/8*64Ka', 1: 'Option RAM/0x24010000/1*64Ka' });
      const dfu = new F.DfuDevice(dev);
      let msg = '';
      try { await dfu.open(); } catch (e) { msg = e.message; }
      ok('aucune interface de flash -> erreur claire', msg.includes('Aucune interface DFU'));
    }
  }

  console.log('── multi-apps et apps installées ──');
  {
    const placements = [];
    const image = await F.buildExternalAppsImage(ctx,
      [{ data: MINI, nom: 'Mini Rose' }, { data: STUDIO, nom: 'Rose Studio' }],
      LAYOUT_DEFAUT, null, (pl) => placements.push(pl));
    egal('2 placements rapportés', placements.length, 2);
    egal('1re app à la base', [placements[0].nom, placements[0].adresse], ['Mini Rose', 0x90000000]);
    egal('2e app après arrondi 64 K', [placements[1].nom, placements[1].adresse], ['Rose Studio', 0x90000000 + 65536]);
    ok('tailles arrondies au secteur', placements.every((p) => p.tailleArrondie % 65536 === 0));

    const lireImage = async (adresse, taille) => image.subarray(adresse - 0x90000000, adresse - 0x90000000 + taille);
    const lues = await F.listerAppsInstallees(lireImage, 0x90000000, 0x90000000 + LAYOUT_DEFAUT.flashLength);
    egal('apps relues dans l\'ordre', lues.map((a) => a.nom), ['Mini Rose', 'Rose Studio']);
    // La taille relue est celle de l'en-tête d'app (.eadk_app_end), pas la
    // longueur arrondie du binaire : on la compare aux en-têtes des binaires liés.
    const studioLie = await F.linkApp(ctx, STUDIO, { ...LAYOUT_DEFAUT, flashStart: 0x90000000 + 65536, flashLength: LAYOUT_DEFAUT.flashLength - 65536 });
    const tailleInfo = (b) => new DataView(b.buffer, b.byteOffset, b.byteLength).getUint32(24, true);
    egal('tailles relues = taille d\'en-tête', lues.map((a) => a.taille), [tailleInfo(await F.linkApp(ctx, MINI, LAYOUT_DEFAUT)), tailleInfo(studioLie)]);
    egal('adresses relues', lues.map((a) => a.adresse), [placements[0].adresse, placements[1].adresse]);

    const vide = await F.listerAppsInstallees(
      async (adresse, taille) => new Uint8Array(taille).fill(0xFF), 0x90000000, 0x90000000 + 0x100000);
    egal('région vide -> aucune app', vide, []);

    const faux = new Uint8Array(32).fill(0);
    faux.set([0xBA, 0xBE, 0xC0, 0xDE], 0);
    faux.set([0xBA, 0xBE, 0xC0, 0xDE], 28);
    new DataView(faux.buffer).setUint32(24, 0xFFFFFFF0, true);
    const borne = await F.listerAppsInstallees(async (a, t) => (a === 0x90000000 ? faux : new Uint8Array(t)), 0x90000000, 0x90000000 + 0x100000);
    egal('taille aberrante ignorée', borne, []);
  }

  console.log('── liaisons indépendantes : même base RAM, pas d\'accumulation ──');
  {
    const layoutN0120 = {
      flashStart: 0x90180000, flashLength: 0x270000,
      ramStart: 0x240118a4, ramLength: 0x2575c, trampolineStart: 0x90020038,
    };
    const sorties = [];
    for (let i = 0; i < 4; i++) sorties.push(await F.linkApp(ctx, STUDIO, layoutN0120));
    egal('4 liaisons successives réussies', sorties.length, 4);
    ok('4 binaires identiques (même base RAM pour chacune)',
      sorties.every((b) => sha(b) === sha(sorties[0])));

    const placements4 = [];
    const image4 = await F.buildExternalAppsImage(ctx,
      Array.from({ length: 4 }, (_, i) => ({ data: STUDIO, nom: 'Rose Studio ' + (i + 1) })),
      layoutN0120, null, (pl) => placements4.push(pl));
    egal('4 apps placées dans l\'ordre', placements4.map((p) => p.nom),
      ['Rose Studio 1', 'Rose Studio 2', 'Rose Studio 3', 'Rose Studio 4']);
    egal('image = 4 apps alignées + secteur de fin', image4.length,
      4 * placements4[0].tailleArrondie + 65536);

    // L'app dépasse la RAM : message clair au lieu de l'erreur brute de ld.
    let message = '';
    try { await F.linkApp(ctx, STUDIO, { ...layoutN0120, ramLength: 4096 }); }
    catch (e) { message = e.message; }
    ok('dépassement de RAM expliqué', message.includes('RAM réservée aux apps externes'));
    ok('message plus lisible que ld', !message.includes('cannot move location counter'));
  }

  console.log('── catalogue ──');
  {
    const cat = F.CATALOGUE || [];
    ok('au moins une app', cat.length >= 1);
    const versionSite = fs.readFileSync(path.join(RACINE, 'docs', 'telechargements', 'VERSION'), 'utf8').trim();
    for (const entree of cat) {
      const fichier = path.join(DOSSIER, entree.fichier);
      ok(entree.id + ' : fichier présent', fs.existsSync(fichier));
      if (!fs.existsSync(fichier)) continue;
      const bytes = fs.readFileSync(fichier);
      egal(entree.id + ' : nom du .nwa = catalogue', F.appName(bytes), entree.nom);
      egal(entree.id + ' : SHA-256', crypto.createHash('sha256').update(bytes).digest('hex'), entree.sha256);
      egal(entree.id + ' : taille', entree.taille, bytes.length);
      egal(entree.id + ' : version = VERSION du site', entree.versionRose, versionSite);
    }
    const studio = cat.find((e) => e.id === 'rose-studio');
    ok('Rose Studio = app complète', studio && /APP/i.test(studio.surtitre));
    ok('Rose Studio sert la version définitive', studio && studio.fichier === 'apps/rose-studio.nwa');
    egal('Rose Studio : SHA-256 définitif', studio && studio.sha256, '046fc6e62f4952e801b256c936634ae14e963394d5d6f2938a17e31828ebc4b3');
    ok('plus aucune variante exposée', F.VARIANTES === undefined);

    const sourceCatalogue = fs.readFileSync(path.join(DOSSIER, 'js', 'catalogue.js'), 'utf8');
    ok('bloc catalogue balisé pour le script', sourceCatalogue.includes('// CATALOGUE:DEBUT') && sourceCatalogue.includes('// CATALOGUE:FIN'));
    const scriptSync = path.join(RACINE, 'scripts', 'sync_catalogue_flasher.sh');
    ok('script de synchronisation présent', fs.existsSync(scriptSync));
    ok('script de synchronisation exécutable', fs.existsSync(scriptSync) && (fs.statSync(scriptSync).mode & 0o111) !== 0);
  }

  console.log('── fiche produit : captures et carrousel ──');
  {
    const caps = F.CAPTURES || [];
    ok('au moins 4 captures', caps.length >= 4);
    for (const c of caps) {
      const chemin = path.join(DOSSIER, c.fichier);
      ok(c.fichier + ' : fichier présent', fs.existsSync(chemin));
      if (!fs.existsSync(chemin)) continue;
      const b = fs.readFileSync(chemin);
      const estPng = b.subarray(0, 8).equals(Buffer.from([0x89, 0x50, 0x4e, 0x47, 0x0d, 0x0a, 0x1a, 0x0a]));
      ok(c.fichier + ' : PNG', estPng);
      if (estPng) egal(c.fichier + ' : 320×240', [b.readUInt32BE(16), b.readUInt32BE(20)], [320, 240]);
      ok(c.fichier + ' : titre et alt', !!c.titre && !!c.alt);
    }
    egal('titres uniques', new Set(caps.map((c) => c.titre)).size, caps.length);

    const html = fs.readFileSync(path.join(DOSSIER, 'index.html'), 'utf8');
    for (const id of ['fiche-app', 'carrousel', 'carrousel-image', 'carrousel-prec', 'carrousel-suiv', 'carrousel-indicateurs', 'visionneuse', 'btn-fiche-installer']) {
      ok('index.html contient #' + id, html.includes('id="' + id + '"'));
    }
    const js = fs.readFileSync(path.join(DOSSIER, 'js', 'flasher.js'), 'utf8');
    ok('flasher.js branche le carrousel', js.includes('function initCarrousel') && js.includes('initCarrousel()'));
  }

  console.log('── fiche produit : captures et carrousel ──');
  {
    const caps = F.CAPTURES || [];
    ok('au moins 4 captures', caps.length >= 4);
    for (const c of caps) {
      const chemin = path.join(DOSSIER, c.fichier);
      ok(c.fichier + ' : fichier présent', fs.existsSync(chemin));
      if (!fs.existsSync(chemin)) continue;
      const b = fs.readFileSync(chemin);
      const estPng = b.subarray(0, 8).equals(Buffer.from([0x89, 0x50, 0x4e, 0x47, 0x0d, 0x0a, 0x1a, 0x0a]));
      ok(c.fichier + ' : PNG', estPng);
      if (estPng) egal(c.fichier + ' : 320×240', [b.readUInt32BE(16), b.readUInt32BE(20)], [320, 240]);
      ok(c.fichier + ' : titre et alt', !!c.titre && !!c.alt);
    }
    egal('titres uniques', new Set(caps.map((c) => c.titre)).size, caps.length);

    const html = fs.readFileSync(path.join(DOSSIER, 'index.html'), 'utf8');
    for (const id of ['fiche-app', 'carrousel', 'carrousel-image', 'carrousel-prec', 'carrousel-suiv', 'carrousel-indicateurs', 'visionneuse', 'btn-fiche-installer']) {
      ok('index.html contient #' + id, html.includes('id="' + id + '"'));
    }
    const js = fs.readFileSync(path.join(DOSSIER, 'js', 'flasher.js'), 'utf8');
    ok('flasher.js branche le carrousel', js.includes('function initCarrousel') && js.includes('initCarrousel()'));
  }

  console.log('── dump hexadécimal ──');
  {
    const d = F.hexdump(0x90030000, new Uint8Array([0xfe, 0xed, 0xc0, 0xde, 0x41, 0x42]));
    egal('une ligne pour 6 octets', d.length, 1);
    ok('adresse en tête', d[0].startsWith('0x90030000  fe ed c0 de 41 42'));
    ok('ascii en fin de ligne', d[0].endsWith('..AB'));
    egal('deux lignes pour 17 octets', F.hexdump(0, new Uint8Array(17)).length, 2);
  }

  console.log('── détection de modèle ──');
  egal('N0120 par bcdDevice', F.detectModel('NumWorks Calculator', 288, mem, ''), F.MODELS.N0120);
  egal('N0110 par bcdDevice', F.detectModel('NumWorks Calculator', 272, mem, ''), F.MODELS.N0110);
  egal('bootloader -> layout', F.detectModel('STM32  BOOTLOADER', 0, [{ lastAddress: 0x900FFFFF }], ''), F.MODELS.N0110);

  console.log('');
  if (echecs) { console.log('ÉCHECS : ' + echecs); process.exit(1); }
  console.log('Tous les tests du flasheur passent.');
})().catch((e) => { console.error('ERREUR :', e); process.exit(1); });

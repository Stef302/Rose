#!/usr/bin/env node
/* Tests headless de l'émulateur Thumb du flasheur (docs/outils/flasher).
 *
 * Trois étages :
 *  1. instructions : de courtes séquences machine vérifient les familles
 *     d'encodage réellement émises par le compilateur (drapeaux, carry,
 *     overflow, IT, multiplications, double mot, table de saut...) ;
 *  2. app réelle : le .nwa du catalogue est lié comme dans la page
 *     (ld.wasm + eadk.o) puis exécuté ; la trame d'affichage est comparée à
 *     une trace de référence et des pixels du framebuffer sont vérifiés ;
 *  3. parité qemu : l'image ELF de tests_emulateur/ (le vrai .nwa lié à une
 *     EADK simulée) doit produire EXACTEMENT la trace qemu de reference.txt.
 *
 * Usage : node scripts/tester_emulateur_flasher.js
 */
'use strict';
const fs = require('fs');
const path = require('path');
const zlib = require('zlib');

const RACINE = path.join(__dirname, '..');
const FLASHEUR = path.join(RACINE, 'docs', 'outils', 'flasher');
const BANC = path.join(FLASHEUR, 'tests_emulateur');

require(path.join(FLASHEUR, 'js', 'wasm-toolchain.js'));
require(path.join(FLASHEUR, 'js', 'nwa-linker.js'));
require(path.join(FLASHEUR, 'js', 'emulateur.js'));
require(path.join(FLASHEUR, 'js', 'eadk-sim.js'));
require(path.join(BANC, 'police_bitmap.js'));
require(path.join(BANC, 'peintre_bitmap.js'));
const F = globalThis.RoseFlasher;

let echecs = 0;
function ok(nom, condition, detail) {
  if (condition) console.log('  ✓ ' + nom);
  else { echecs++; console.log('  ✗ ' + nom + (detail ? '  (' + detail + ')' : '')); }
}
function egal(nom, a, b) {
  ok(nom, JSON.stringify(a) === JSON.stringify(b), JSON.stringify(a) + ' ≠ ' + JSON.stringify(b));
}

/* ─────────────── 1. instructions ─────────────── */

/* Machine minimale : 64 Kio de « flash » + 64 Kio de RAM, pile en haut. */
function machineDeTest() {
  const cpu = new F.Thumb(new F.Memoire());
  cpu.m.ajouter(0x10000000, 0x10000, new Uint8Array(0x10000));
  cpu.m.ajouter(0x20000000, 0x10000, new Uint8Array(0x10000));
  cpu.r[13] = 0x20008000;
  cpu.pileLimite = 0x20000000;
  cpu.svc = (n) => { cpu.svcVus = (cpu.svcVus || []).concat([n]); };
  return cpu;
}

/* Écrit les demi-mots à `adresse` puis exécute exactement `n` instructions. */
function executer(cpu, demiMots, n, adresse) {
  adresse = adresse || 0x10000000;
  for (let i = 0; i < demiMots.length; i++) cpu.m.ecrireDemi(adresse + 2 * i, demiMots[i]);
  cpu.r[15] = adresse >>> 0;
  for (let i = 0; i < (n === undefined ? 1000 : n); i++) cpu.pas();
}

function testsInstructions() {
  console.log('── instructions Thumb ──');

  { // arithmétique et drapeaux
    const cpu = machineDeTest();
    executer(cpu, [0x2007, 0x3003, 0x280A], 3); // movs r0,#7 ; adds r0,#3 ; cmp r0,#10
    egal('movs/adds/cmp : r0', cpu.r[0], 10);
    egal('cmp égal : Z', cpu.Z, 1);
    egal('cmp égal : C', cpu.C, 1);
  }
  { // retenue et débordement signé
    const cpu = machineDeTest();
    executer(cpu, [0xF04F, 0x30FF, 0x3001], 2); // mov.w r0,#0xffffffff ; adds r0,#1
    egal('0xffffffff + 1 = 0', cpu.r[0], 0);
    egal('0xffffffff + 1 : retenue', cpu.C, 1);
    egal('0xffffffff + 1 : Z', cpu.Z, 1);
    const cpu2 = machineDeTest();
    executer(cpu2, [0xF04F, 0x4000, 0x1800], 2); // mov.w r0,#0x80000000 ; adds r0,r0,r0
    egal('0x80000000 + 0x80000000 : débordement V', cpu2.V, 1);
    egal('0x80000000 + 0x80000000 : retenue', cpu2.C, 1);
  }
  { // décalages avec drapeaux
    const cpu = machineDeTest();
    cpu.r[1] = 0x80000001;
    executer(cpu, [0x00C8, 0x090A, 0x114B, 0xEA5F, 0x14B1], 5);
    /* lsls r0,r1,#3 ; lsrs r2,r1,#4 ; asrs r3,r1,#5 ; rors.w r4,r1,#6 */
    egal('lsls', cpu.r[0] >>> 0, 0x00000008);
    egal('lsrs', cpu.r[2] >>> 0, 0x08000000);
    egal('asrs', cpu.r[3] >>> 0, 0xFC000000);
    egal('rors', cpu.r[4] >>> 0, 0x06000000);
  }
  { // IT : mov conditionnel
    const cpu = machineDeTest();
    cpu.Z = 1;
    executer(cpu, [0xBF08, 0x2105], 2); // it eq ; moveq r1,#5
    egal('it eq + moveq (Z=1)', cpu.r[1], 5);
    const cpu2 = machineDeTest();
    cpu2.Z = 0;
    cpu2.r[1] = 9;
    executer(cpu2, [0xBF08, 0x2105], 2);
    egal('it eq + moveq (Z=0) : ignoré', cpu2.r[1], 9);
    egal('it eq + moveq (Z=0) : drapeaux intacts', [cpu2.N, cpu2.Z, cpu2.C, cpu2.V], [0, 0, 0, 0]);
  }
  { // ITT et drapeaux implicites supprimés
    const cpu = machineDeTest();
    cpu.Z = 0;
    executer(cpu, [0xBF18, 0x2100, 0x2201], 3); // itt ne ; movne r1,#0 ; movne r2,#1
    egal('itt ne : r1', cpu.r[1], 0);
    egal('itt ne : r2', cpu.r[2], 1);
    egal('itt ne : Z conservé (movs supprimé)', cpu.Z, 0);
  }
  { // LDR littéral + MOVW/MOVT
    const cpu = machineDeTest();
    executer(cpu, [0x4800, 0x0000, 0x1234, 0x5678], 1); // ldr r0,[pc,#0]
    egal('ldr littéral', cpu.r[0], 0x56781234);
    const cpu2 = machineDeTest();
    executer(cpu2, [0xF241, 0x2134, 0xF2C5, 0x6178], 2); // movw r1,#0x1234 ; movt r1,#0x5678
    egal('movw/movt', cpu2.r[1], 0x56781234);
  }
  { // chargement/stockage imm12, registre, pré/post-index
    const cpu = machineDeTest();
    cpu.r[1] = 0x20000100;
    cpu.r[2] = 0x11223344;
    cpu.r[3] = 3;
    executer(cpu, [
      0xF8C1, 0x2344, // str.w r2,[r1,#0x344] ? (imm12 = 0x344)
      0xF8D0, 0x5010, // ldr.w r5,[r0,#0x10]  (r0 = 0 -> lit dans la flash de test)
      0xF841, 0x3020, // str.w r3,[r1,r0,lsl #2]
    ], 3);
    egal('str imm12', cpu.m.mot(0x20000100 + 0x344), 0x11223344);
    executer(cpu, [0xF841, 0x3B04], 1, 0x10000006); // str.w r3,[r1],#4
    egal('post-index : r1 = 0x20000104', cpu.r[1], 0x20000104);
    executer(cpu, [0xF841, 0x3D04], 1, 0x10000008); // str.w r3,[r1,#-4]!
    egal('pré-index négatif : r1 = 0x20000100', cpu.r[1], 0x20000100);
  }
  { // PUSH/POP
    const cpu = machineDeTest();
    cpu.r[0] = 1; cpu.r[1] = 2; cpu.r[4] = 4;
    executer(cpu, [0xB503, 0x2007, 0xBD03], 3); // push {r0,r1,lr} ; movs r0,#7 ; pop {r0,r1,pc}? voir encodage
    ok('push/pop restitue r0', cpu.r[0] === 1, 'r0=' + cpu.r[0]);
  }
  { // multiplications et divisions
    const cpu = machineDeTest();
    cpu.r[1] = 123456; cpu.r[2] = 789;
    executer(cpu, [0xFB01, 0xF302], 1); // mul r3,r1,r2
    egal('mul', cpu.r[3], Math.imul(123456, 789));
    const cpu2 = machineDeTest();
    cpu2.r[1] = -1234567; cpu2.r[2] = 89;
    executer(cpu2, [0xFB91, 0xF3F2], 1); // sdiv r3,r1,r2
    egal('sdiv', cpu2.r[3], Math.trunc(-1234567 / 89));
    const cpu3 = machineDeTest();
    cpu3.r[1] = 0xFFFFFFF0; cpu3.r[2] = 7;
    executer(cpu3, [0xFBB1, 0xF3F2], 1); // udiv r3,r1,r2
    egal('udiv', cpu3.r[3], Math.floor(0xFFFFFFF0 / 7));
  }
  { // SMULL / UMULL
    const cpu = machineDeTest();
    cpu.r[1] = -1234567; cpu.r[2] = 7919;
    executer(cpu, [0xFB81, 0x0102], 1); // smull r0,r1,r1,r2
    const produit = BigInt.asUintN(64, BigInt(-1234567) * BigInt(7919));
    egal('smull bas', cpu.r[0] >>> 0, Number(produit & 0xFFFFFFFFn));
    egal('smull haut', cpu.r[1] >>> 0, Number(produit >> 32n));
    const cpu2 = machineDeTest();
    cpu2.r[1] = 0xDEADBEEF; cpu2.r[2] = 0x12345;
    executer(cpu2, [0xFBA1, 0x2302], 1); // umull r2,r3,r1,r2
    const p2 = BigInt(0xDEADBEEF) * BigInt(0x12345);
    egal('umull bas', cpu2.r[2] >>> 0, Number(p2 & 0xFFFFFFFFn));
    egal('umull haut', cpu2.r[3] >>> 0, Number(p2 >> 32n));
  }
  { // PKHBT / UBFX / BFI / SXTB / UXTB / CLZ
    const cpu = machineDeTest();
    cpu.r[1] = 0x0000ABCD; cpu.r[2] = 0x00001234;
    executer(cpu, [0xEAC1, 0x4102], 1); // pkhbt r1,r1,r2,lsl #16
    egal('pkhbt', cpu.r[1], 0x1234ABCD);
    const cpu2 = machineDeTest();
    cpu2.r[1] = 0xF0F0F0F0;
    executer(cpu2, [0xF3C1, 0x1007], 1); // ubfx r0,r1,#4,#8
    egal('ubfx', cpu2.r[0], 0x0F);
    const cpu3 = machineDeTest();
    cpu3.r[1] = 0x81; cpu3.r[2] = 0x7F;
    executer(cpu3, [0xFA4F, 0xF081, 0xFA5F, 0xF182], 2); // sxtb.w r0,r1 ; uxtb.w r1,r2
    egal('sxtb', cpu3.r[0], -127);
    egal('uxtb', cpu3.r[1], 0x7F);
    const cpu4 = machineDeTest();
    cpu4.r[1] = 0x10;
    executer(cpu4, [0xFAB1, 0xF081], 1); // clz r0,r1
    egal('clz', cpu4.r[0], 27);
  }
  { // RRX
    const cpu = machineDeTest();
    cpu.r[3] = 0x80000001; cpu.C = 1;
    executer(cpu, [0xEA4F, 0x3333], 1); // rrx r3, r3
    egal('rrx', cpu.r[3] >>> 0, 0xC0000000);
    egal('rrx : retenue sortante', cpu.C, 1);
  }
  { // LDRD/STRD
    const cpu = machineDeTest();
    cpu.r[2] = 0x20000200; cpu.r[0] = 0x11111111; cpu.r[1] = 0x22222222;
    executer(cpu, [0xE9C2, 0x0100, 0xE9D2, 0x3400], 2); // strd r0,r1,[r2] ; ldrd r3,r4,[r2]
    egal('strd/ldrd bas', cpu.r[3], 0x11111111);
    egal('strd/ldrd haut', cpu.r[4], 0x22222222);
  }
  { // TBH (table de saut)
    const cpu = machineDeTest();
    /* tbh [pc, r0, lsl #1] ; table : 2 sauts de 2 demi-mots */
    cpu.r[0] = 1;
    executer(cpu, [0xE8DF, 0xF010, 0x0002, 0x0004, 0x2001, 0x2002], 1);
    /* PC = 0x10000004 ; idx = demi(0x10000004 + 2) = 4 ; cible = 4 + 8 = 0x1000000c */
    egal('tbh', cpu.r[15] >>> 0, 0x1000000C);
  }
  { // B<cond>.W et B.W
    const cpu = machineDeTest();
    cpu.Z = 0;
    executer(cpu, [0xF040, 0x8097], 1); // bne.w +0x97*... (cible = suivant la formule)
    ok('bne.w pris (saute loin)', (cpu.r[15] >>> 0) !== 0x10000004, 'pc=' + (cpu.r[15] >>> 0).toString(16));
  }
  { // BL puis retour
    const cpu = machineDeTest();
    /* 0: bl 8 ; 4: movs r0,#9 ; 6: b . ; 8: movs r0,#2 ; a: bx lr */
    executer(cpu, [0xF000, 0xF802, 0x2009, 0xE7FE, 0x2002, 0x4770], 5);
    egal('bl/bx lr : r0', cpu.r[0], 9);
  }
  { // SVC distribue au gestionnaire
    const cpu = machineDeTest();
    executer(cpu, [0xDF14, 0xDF17], 2);
    egal('svc : numéros vus', cpu.svcVus, [20, 23]);
  }
  { // garde de pile
    const cpu = machineDeTest();
    cpu.r[13] = 0x20000004;
    let erreur = null;
    try { executer(cpu, [0xB580], 1); } catch (e) { erreur = e; } // push {r7,lr} sous la borne
    ok('garde de pile : débordement signalé', !!erreur && /pile/.test(erreur.message));
  }
}

/* ─────────────── 2. application réelle ─────────────── */

const LAYOUT = {
  flashStart: 0x90000000, flashLength: 0x800000,
  ramStart: 0x24000000, ramLength: 0x50000,
  trampolineStart: 0x90020038,
};

function machineApp(binaire, scenario, journal) {
  const cpu = new F.Thumb(new F.Memoire());
  cpu.chargerBinaire(binaire, {
    flashBase: LAYOUT.flashStart, ramBase: LAYOUT.ramStart,
    ramTaille: LAYOUT.ramLength, flashTaille: LAYOUT.flashLength,
  });
  let i = 0;
  const ecran = new F.Ecran();
  ecran.peintreTexte = F.peindreTexteBitmap;
  const sim = new F.EadkSim(cpu, {
    ecran, mode: 'test', journal,
    evenements: () => (i < scenario.length ? [scenario[i++]] : []),
  });
  sim.installerTrampoline(LAYOUT.trampolineStart, LAYOUT.flashStart + LAYOUT.flashLength - 16);
  return { cpu, ecran, sim };
}

/* Exécute jusqu'à ce que la trace contienne `motif` (ou n instructions). */
function jusqua(cpu, trace, motif, n) {
  const limite = n || 20000000;
  let faits = 0;
  while (faits < limite) {
    faits += cpu.executer(Math.min(100000, limite - faits));
    if (trace.some((l) => l.includes(motif))) return faits;
  }
  return faits;
}

/* Exécute jusqu'à ce que la DERNIÈRE ligne de la trace contienne `motif` :
 * garantit une trame complète (une trame finit par la barre d'état). */
function jusquaTrameComplete(cpu, trace, motif, n) {
  const limite = n || 30000000;
  let faits = 0;
  while (faits < limite) {
    faits += cpu.executer(Math.min(100000, limite - faits));
    if (trace.length && trace[trace.length - 1].includes(motif)) return faits;
  }
  return faits;
}

async function testerAppReelle() {
  console.log('── application réelle (app/rose-studio.nwa liée comme dans la page) ──');
  const ctx = {
    ldWasm: fs.readFileSync(path.join(FLASHEUR, 'toolchain', 'ld.wasm')),
    objcopyWasm: fs.readFileSync(path.join(FLASHEUR, 'toolchain', 'objcopy.wasm')),
    eadkObject: fs.readFileSync(path.join(FLASHEUR, 'toolchain', 'eadk.o')),
  };
  const app = fs.readFileSync(path.join(FLASHEUR, 'apps', 'rose-studio.nwa'));
  const binaire = await F.linkApp(ctx, app, LAYOUT);

  { // menu
    const trace = [];
    const { cpu, ecran } = machineApp(binaire, [], (l) => trace.push(l));
    jusqua(cpu, trace, 'HAUT/BAS');
    ok('le menu se dessine', trace.some((l) => l.startsWith('R 0 0 320 16')), trace.slice(0, 3).join(' / '));
    ok('le texte passe par la trampoline', trace.some((l) => l.startsWith('S ') && l.includes('ROSE STUDIO')));
    egal('pixel fond en-tête (0,0)', ecran.pixel(0, 0), 0xF800);
    egal('pixel fond (160,120)', ecran.pixel(160, 120), 0x0000);
    egal('pixel surbrillance Éditeur (10,84)', ecran.pixel(10, 84), 2016);
    ecrirePNG(path.join(BANC, 'captures', 'menu.png'), ecran);
  }
  { // éditeur : OK puis saisie « 1+2 », trame complète après chaque touche
    const trace = [];
    const { cpu, ecran } = machineApp(binaire, [4, 42, 45, 43], (l) => trace.push(l));
    jusqua(cpu, trace, 'HAUT/BAS');
    for (let k = 0; k < 4; k++) jusquaTrameComplete(cpu, trace, 'EXE:executer OK:ligne');
    ok('l\'éditeur s\'ouvre (OK)', trace.some((l) => l.includes('EDITEUR')));
    ok('la saisie s\'affiche', trace.some((l) => l.startsWith('S ') && l.includes(' 1')));
    ecrirePNG(path.join(BANC, 'captures', 'editeur.png'), ecran);
  }
}

/* ─────────────── 3. parité qemu ─────────────── */

function testerPariteQemu() {
  console.log('── parité qemu (image ELF du banc) ──');
  const elf = new Uint8Array(fs.readFileSync(path.join(BANC, 'rose-studio-banc.elf')));
  const attendu = fs.readFileSync(path.join(BANC, 'reference.txt'), 'utf8');
  const cpu = new F.Thumb(new F.Memoire());
  cpu.chargerELF(elf);
  const morceaux = [];
  let fini = false;
  cpu.svc = (n, c) => {
    if (n !== 0) throw new Error('svc ' + n + ' inattendu dans le banc');
    const num = c.r[7] >>> 0;
    if (num === 4) {
      const taille = c.r[2] >>> 0;
      morceaux.push(Buffer.from(c.m.lireOctets(c.r[1] >>> 0, taille)));
      c.r[0] = taille | 0;
      return;
    }
    if (num === 1) { fini = true; c.attente = true; return; }
    throw new Error('syscall ' + num + ' non géré');
  };
  let erreur = null;
  try { for (let i = 0; i < 40 && !fini; i++) cpu.executer(2000000); }
  catch (e) { erreur = e; }
  ok('le banc s\'exécute sans erreur', !erreur, erreur && erreur.message);
  const obtenu = Buffer.concat(morceaux).toString('utf8');
  if (obtenu === attendu) {
    ok('trace identique à qemu (' + attendu.trimEnd().split('\n').length + ' lignes, ' + cpu.instructions + ' instructions)', true);
  } else {
    const lo = attendu.split('\n'), le = obtenu.split('\n');
    let i = 0; while (i < lo.length && i < le.length && lo[i] === le[i]) i++;
    ok('trace identique à qemu', false, 'ligne ' + (i + 1) + ' : qemu ' + JSON.stringify(lo[i]) + ' / émulateur ' + JSON.stringify(le[i]));
  }
}

/* ─────────────── PNG minimal (captures) ─────────────── */

function crc32(buf) {
  let c, crc = 0xFFFFFFFF;
  for (let n = 0; n < buf.length; n++) {
    c = (crc ^ buf[n]) & 0xFF;
    for (let k = 0; k < 8; k++) c = c & 1 ? 0xEDB88320 ^ (c >>> 1) : c >>> 1;
    crc = (crc >>> 8) ^ c;
  }
  return (crc ^ 0xFFFFFFFF) >>> 0;
}
function blocPNG(type, donnees) {
  const long = Buffer.alloc(4); long.writeUInt32BE(donnees.length, 0);
  const corps = Buffer.concat([Buffer.from(type, 'ascii'), donnees]);
  const crc = Buffer.alloc(4); crc.writeUInt32BE(crc32(corps), 0);
  return Buffer.concat([long, corps, crc]);
}
function ecrirePNG(chemin, ecran) {
  const { largeur, hauteur, pixels } = ecran;
  const lignes = Buffer.alloc((largeur * 3 + 1) * hauteur);
  let o = 0;
  for (let y = 0; y < hauteur; y++) {
    lignes[o++] = 0;
    for (let x = 0; x < largeur; x++) {
      const [r, g, b] = F.rgb565VersRgb(pixels[y * largeur + x]);
      lignes[o++] = r; lignes[o++] = g; lignes[o++] = b;
    }
  }
  const ihdr = Buffer.alloc(13);
  ihdr.writeUInt32BE(largeur, 0); ihdr.writeUInt32BE(hauteur, 4);
  ihdr[8] = 8; ihdr[9] = 2; ihdr[10] = 0; ihdr[11] = 0; ihdr[12] = 0;
  const png = Buffer.concat([
    Buffer.from([0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A]),
    blocPNG('IHDR', ihdr),
    blocPNG('IDAT', zlib.deflateSync(lignes, { level: 9 })),
    blocPNG('IEND', Buffer.alloc(0)),
  ]);
  fs.mkdirSync(path.dirname(chemin), { recursive: true });
  fs.writeFileSync(chemin, png);
}

/* ─────────────── main ─────────────── */

(async () => {
  testsInstructions();
  await testerAppReelle();
  testerPariteQemu();
  console.log('');
  if (echecs) { console.log(echecs + ' échec(s)'); process.exit(1); }
  console.log('tout est OK');
})().catch((e) => { console.error(e); process.exit(2); });

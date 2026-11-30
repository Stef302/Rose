// Test du pont JS réel (assets/rose/rose-wasm.js) avec le module WASM
// RÉELLEMENT embarqué dans l'APK (assets/rose/rose.wasm, 0.1.97).
// Usage : cd android && node test-pont-selfhost.js
// Le glue est chargé tel quel (pas de moteur factice) et les 7 cas canoniques
// sont joués via l'API publique documentée, y compris la reprise après erreur.
const fs = require('fs');
const vm = require('vm');
const path = require('path');

const base = path.join(__dirname, 'app', 'src', 'main', 'assets', 'rose');
const glue = fs.readFileSync(path.join(base, 'rose-wasm.js'), 'utf8');
const octets = fs.readFileSync(path.join(base, 'rose.wasm'));

const sandbox = {
  WebAssembly, Promise, TextEncoder, TextDecoder, atob,
  Error, String, Uint8Array, DataView, console
};
sandbox.globalThis = sandbox;
vm.createContext(sandbox);
vm.runInContext(glue, sandbox, { filename: 'rose-wasm.js' });
const Rose = sandbox.Rose;
Rose.configure({ bytes: new Uint8Array(octets) });

const cas = [
  ['c1', 'x = 5\n>> 3x - 7x', '3\n'],
  ['c2', 'x = 17\n>> (x + 5) - 5', '17\n'],
  ['c3', 'fn pgcd(a: entier, b: entier) -> entier {\n si (b == 0) { retour a }\n retour pgcd(b, a % b)\n}\n>> pgcd(48, 18)', '6\n'],
  ['c4', '>> 40!', '815915283247897734345611269596115894272000000000\n'],
  ['c5', 'fn fib(n: entier) -> entier {\n si (n < 2) { retour n }\n retour fib(n - 1) + fib(n - 2)\n}\n>> fib(10)', '55\n'],
  ['c6', '>> x', null],
  ['c7', '>> 1+1', '2\n']
];

(async () => {
  await Rose.ready();
  // La section data du module porte sa version avec un préfixe u32 LE.
  const ptr = Rose.instance.exports.rose_version();
  const mem = Rose.instance.exports.memory.buffer;
  const n = new DataView(mem, ptr, 4).getUint32(0, true);
  const version = new TextDecoder().decode(new Uint8Array(mem, ptr + 4, n));
  console.log('VERSION -> ' + version);
  if (version !== '0.1.97') {
    console.error('VERSION INATTENDUE : attendu 0.1.97');
    process.exitCode = 1;
  }
  let ok = 0;
  for (const [id, src, attendu] of cas) {
    let rendu;
    try { rendu = await Rose.execute(src); }
    catch (e) { rendu = 'EXCEPTION: ' + e; }
    const conforme = attendu === null ? /Rose : erreur/.test(rendu) : rendu === attendu;
    if (conforme) ok++;
    console.log(id + ' ' + (conforme ? 'OK' : 'ECHEC') + ' -> ' + JSON.stringify(rendu));
  }
  console.log('RESULTAT ' + ok + '/' + cas.length + ' cas conformes');
  process.exitCode = (ok === cas.length && version === '0.1.97') ? 0 : 1;
})().catch(e => { console.error(e); process.exitCode = 2; });

// Test reproductible du pont JS réellement embarqué dans l'APK.
// Lance les DEUX scripts assets/rose/ sans moteur factice, avec Node >= 20.
// Usage : cd android && node test-pont.js
const fs = require('fs');
const vm = require('vm');
const path = require('path');
const base = path.join(__dirname, 'app/src/main/assets/rose/');
const glue = fs.readFileSync(path.join(base, 'rose-wasm.js'), 'utf8');
const html = fs.readFileSync(path.join(base, 'index.html'), 'utf8');
const inline = html.match(/<script>([\s\S]*?)<\/script>/)[1];

const resultats = [];
const sandbox = {
  WebAssembly, Promise, TextEncoder, TextDecoder, atob, Error, String, Uint8Array, DataView,
  console,
  AndroidBridge: {
    onResultat(id, texte, erreur) {
      resultats.push({ id, texte, erreur });
      console.log('RESULTAT ' + id + ' -> ' + JSON.stringify(erreur ? 'ERREUR: ' + erreur : texte));
    },
    onPret(v) { console.log('PRET -> ' + v); },
    onErreur(e) { console.log('ERREUR INIT -> ' + e); }
  }
};
sandbox.globalThis = sandbox;
sandbox.window = sandbox;
vm.createContext(sandbox);
vm.runInContext(glue, sandbox, { filename: 'rose-wasm.js' });
vm.runInContext(inline, sandbox, { filename: 'index.html' });

const octets = fs.readFileSync(path.join(base, 'rose.wasm'));

(async () => {
  const version = await sandbox.roseInitialiser(octets.toString('base64'));
  console.log('VERSION WASM -> ' + version);
  const cas = [
    ['c1', 'x = 5\n>> 3x - 7x', '3\n'],
    ['c2', 'x = 17\n>> (x + 5) - 5', '17\n'],
    ['c3', 'fn pgcd(a: entier, b: entier) -> entier {\n si (b == 0) { retour a }\n retour pgcd(b, a % b)\n}\n>> pgcd(48, 18)', '6\n'],
    ['c4', '>> 40!', '815915283247897734345611269596115894272000000000\n'],
    ['c5', 'fn fib(n: entier) -> entier {\n si (n < 2) { retour n }\n retour fib(n - 1) + fib(n - 2)\n}\n>> fib(10)', '55\n'],
    ['c6', '>> x', null],
    ['c7', '>> 1+1', '2\n']
  ];
  for (const [id, src] of cas) sandbox.roseExecuter(id, src, 'execute');
  for (let i = 0; i < 8; i++) await new Promise(r => setImmediate(r));
  if (resultats.length !== cas.length) {
    console.error('ATTENDU ' + cas.length + ' resultats, RECU ' + resultats.length);
    process.exit(2);
  }
  for (let i = 0; i < cas.length; i++) {
    const attendu = cas[i][2];
    const r = resultats[i];
    const ok = attendu === null ? /Rose : erreur/.test(r.texte) : r.texte === attendu;
    if (!ok) { console.error('MISMATCH ' + cas[i][0] + ' -> ' + JSON.stringify(r)); process.exit(3); }
  }
  console.log('PONT JS VALIDE : ' + resultats.length + '/' + cas.length + ' cas, reprise après erreur incluse.');
})().catch(e => { console.error(e); process.exit(1); });

// Test de BOUT EN BOUT des scripts réellement embarqués dans l'APK :
// index.html -> rose-wasm.js -> app.js, puis injection du WASM en base64 par
// morceaux de 64 Kio exactement comme MainActivity, puis 7 cas canoniques
// exécutés à travers le pont (pont.roseExecuter) et relus dans l'état Rose.
// Usage : cd android && node test-pont.js
const fs = require('fs');
const vm = require('vm');
const path = require('path');
const base = path.join(__dirname, 'app', 'src', 'main', 'assets', 'rose');
const glue = fs.readFileSync(path.join(base, 'rose-wasm.js'), 'utf8');
const app = fs.readFileSync(path.join(base, 'app.js'), 'utf8');
const html = fs.readFileSync(path.join(base, 'index.html'), 'utf8');
const octets = fs.readFileSync(path.join(base, 'rose.wasm'));

class El {
  constructor(tag) {
    this.tag = tag; this.children = []; this.attrs = {}; this.listeners = {};
    this._text = ''; this.value = ''; this.className = '';
  }
  get textContent() { return this._text; }
  set textContent(v) { this._text = String(v); this.children = []; }
  setAttribute(k, v) { this.attrs[k] = String(v); }
  addEventListener(k, f) { this.listeners[k] = f; }
  appendChild(e) { this.children.push(e); return e; }
  removeChild(e) { this.children = this.children.filter(x => x !== e); return e; }
}
const racine = new El('div');
const body = new El('body');
const stock = new Map();
const sandbox = {
  WebAssembly, Promise, TextEncoder, TextDecoder, atob,
  Error, String, Uint8Array, DataView, BigInt, Number, Math, Object, Array, JSON, console,
  performance: { now: () => Date.now() },
  document: {
    body, activeElement: null,
    getElementById: id => (id === 'racine' ? racine : null),
    createElement: t => new El(t),
    createTextNode: t => { const e = new El('#text'); e._text = String(t); return e; }
  },
  localStorage: {
    getItem: k => (stock.has(k) ? stock.get(k) : null),
    setItem: (k, v) => stock.set(k, String(v))
  }
};
sandbox.window = sandbox;
sandbox.globalThis = sandbox;
vm.createContext(sandbox);
vm.runInContext(glue, sandbox, { filename: 'rose-wasm.js' });
vm.runInContext(app, sandbox, { filename: 'app.js' });
const pont = sandbox.pont;

const cas = [
  ['c1', 'x = 5\n>> 3x - 7x', '3\n'],
  ['c2', 'x = 17\n>> (x + 5) - 5', '17\n'],
  ['c3', 'fn pgcd(a: entier, b: entier) -> entier {\n si (b == 0) { retour a }\n retour pgcd(b, a % b)\n}\n>> pgcd(48, 18)', '6\n'],
  ['c4', '>> 40!', '815915283247897734345611269596115894272000000000\n'],
  ['c5', 'fn fib(n: entier) -> entier {\n si (n < 2) { retour n }\n retour fib(n - 1) + fib(n - 2)\n}\n>> fib(10)', '55\n'],
  ['c6', '>> x', null],
  ['c7', '>> 1+1', '2\n']
];

function etat() { return pont.etat(); }
function lire(k) { return sandbox.rGet(etat(), k); }
function derniereSortie() {
  const morceaux = String(lire('sortie')).split('——— ');
  const last = morceaux[morceaux.length - 1];
  return last.slice(last.indexOf('\n') + 1).trimEnd() + '\n';
}
const attendre = () => new Promise(r => setTimeout(r, 15));

(async () => {
  console.log('--- test de bout en bout (index.html + app.js + WASM réels) ---');
  const scripts = [...html.matchAll(/<script[^>]*src="([^"]+)"/g)].map(m => m[1]);
  if (scripts.join(',') !== 'rose-wasm.js,app.js') {
    throw new Error('scripts inattendus dans index.html : ' + scripts.join(','));
  }
  // Rendu initial AVANT l'injection WASM : c'est ce que voit l'utilisateur.
  if (racine.children.length === 0) throw new Error('écran initial vide');

  const base64 = octets.toString('base64');
  const morceaux = [];
  for (let i = 0; i < base64.length; i += 65536) morceaux.push(base64.slice(i, i + 65536));
  sandbox.window.roseOctets = morceaux;
  await pont.roseInitialiser(morceaux.join(''));
  console.log('VERSION WASM -> ' + sandbox.Rose.version());
  if (!pont.pret()) throw new Error('moteur non initialisé');
  if (!/prêt/.test(String(lire('statut')))) throw new Error('statut bloqué : ' + lire('statut'));
  if (!String(lire('versions')).includes('CLI Rose 0.1.98')) {
    throw new Error('version CLI absente de l’écran À propos');
  }

  let ok = 0;
  for (const [id, src, attendu] of cas) {
    pont.agir('btn_console_effacer', '');
    pont.roseExecuter(src, 'execute');
    await attendre();
    const rendu = derniereSortie();
    const conforme = attendu === null ? /Rose : erreur/.test(rendu) : rendu === attendu;
    if (conforme) ok++;
    console.log(id + ' ' + (conforme ? 'OK' : 'ECHEC') + ' -> ' + JSON.stringify(rendu));
  }
  console.log('PONT COMPLET VALIDE : ' + ok + '/' + cas.length + ' cas, reprise après erreur incluse.');
  process.exitCode = (ok === cas.length && sandbox.Rose.version() === '0.1.98') ? 0 : 1;
})().catch(e => { console.error(e); process.exitCode = 2; });

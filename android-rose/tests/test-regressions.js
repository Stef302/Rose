// Régressions de l'écran blank / navigation cassée observées sur l'app Android.
// Vérifie les corrections dans les fichiers RÉELLEMENT embarqués, sans stub
// d'application : DOM minimal, vrai app.js, vrai index.html.
// Usage : node android-rose/tests/test-regressions.js
const fs = require('fs');
const vm = require('vm');
const path = require('path');

const racineProjet = path.join(__dirname, '..', '..');
const cheminApp = path.join(racineProjet, 'android', 'app', 'src', 'main', 'assets', 'rose', 'app.js');
const cheminHtml = path.join(racineProjet, 'android', 'app', 'src', 'main', 'assets', 'rose', 'index.html');
const cheminGen = path.join(__dirname, '..', 'app_gen.js');
const cheminPont = path.join(__dirname, '..', 'pont.js');
const app = fs.readFileSync(cheminApp, 'utf8');
const html = fs.readFileSync(cheminHtml, 'utf8');

let reussites = 0;
function ok(nom, condition, detail) {
  if (condition) { reussites++; console.log('  OK  ' + nom); }
  else { console.error('  ECHEC ' + nom + (detail ? ' :: ' + detail : '')); process.exitCode = 3; }
}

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
  console, Promise, Date, Error, String, Number, Object, Array, JSON, BigInt,
  WebAssembly: { instantiate: () => Promise.reject(new Error('wasm invalide (test)')) },
  atob: s => Buffer.from(s, 'base64').toString('binary'),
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
vm.runInContext(app, sandbox, { filename: 'app.js' });
const pont = sandbox.pont;

console.log('--- régressions écran blank / navigation ---');

// 1. Les cinq boutons de navigation ont des positions distinctes.
const positions = [];
for (let i = 0; i < 5; i++) {
  const m = html.match(new RegExp('button\\[data-widget="nav:' + i + '"\\]\\s*\\{[^}]*left:\\s*([0-9]+%)'));
  positions.push(m ? m[1] : null);
}
ok('1 cinq positions de nav distinctes',
  positions.every(Boolean) && new Set(positions).size === 5,
  JSON.stringify(positions));

// 2. Le pont s'expose sans supposer `globalThis` (WebView ancienne).
ok('2 pont exposé via un global protégé',
  app.includes('var hote = (typeof globalThis !== \'undefined\')') &&
  app.includes('hote.pont = {') && !app.includes('globalThis.pont ='),
  'cherche var hote / hote.pont et absence de globalThis.pont');

// 3. La coque Java peut signaler une erreur d'asset au lieu d'un écran muet.
pont.erreurInitialisation('asset rose.wasm illisible (test)');
ok('3 erreur d’initialisation visible dans l’état et le DOM',
  String(sandbox.rGet(pont.etat(), 'statut')).includes('asset rose.wasm illisible') &&
  racine.children.some(e => String(e._text).includes('asset rose.wasm illisible')),
  String(sandbox.rGet(pont.etat(), 'statut')));

// 4. Échec d'instanciation WASM : l'erreur est affichée, pas avalée.
const avant = racine.children.length;
function finir() {
  ok('4 échec WASM signalé dans le statut',
    String(sandbox.rGet(pont.etat(), 'statut')).includes('initialisation WASM') &&
    racine.children.length >= avant,
    String(sandbox.rGet(pont.etat(), 'statut')));

  // 5. La chaîne de build est synchrone : app.js = app_gen.js + pont.js.
  const assemblage = fs.readFileSync(cheminGen, 'utf8') + '\n' + fs.readFileSync(cheminPont, 'utf8');
  ok('5 app.js = app_gen.js + pont.js', assemblage === app,
    'taille attendue ' + assemblage.length + ', obtenue ' + app.length);

  console.log('RESULTAT : ' + reussites + '/5 régressions validées.');
  if (reussites !== 5) process.exitCode = 3;
}
Promise.resolve(pont.roseInitialiser(Buffer.from([0, 1, 2, 3]).toString('base64')))
  .then(finir, finir);

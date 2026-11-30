// Test du pont réel : exécute app.js (Rose transpilé + pont hôte) sous Node,
// avec un moteur Rose WASM SIMULÉ par l'API publique documentée (Rose.execute
// etc.) et un DOM minimal. AUCUNE logique applicative n'est dupliquée ici.
// Usage : node android-rose/tests/test-pont.js
const fs = require('fs');
const vm = require('vm');
const path = require('path');

const app = path.join(__dirname, '..', '..', 'android', 'app', 'src', 'main', 'assets', 'rose', 'app.js');
const code = fs.readFileSync(app, 'utf8');

// ── Doublures d'hôte (uniquement des services, pas des règles métier) ──────

class El {
  constructor(tag) {
    this.tag = tag; this.children = []; this.attrs = {}; this.listeners = {};
    this.textContent = ''; this.value = ''; this.className = '';
  }
  setAttribute(k, v) { this.attrs[k] = v; }
  addEventListener(k, f) { this.listeners[k] = f; }
  appendChild(e) { this.children.push(e); return e; }
  removeChild(e) { this.children = this.children.filter(x => x !== e); return e; }
}
const racine = new El('div');
const body = new El('body');
const stock = new Map();
const sandbox = {
  console,
  document: {
    body,
    activeElement: null,
    getElementById: id => (id === 'racine' ? racine : null),
    createElement: t => new El(t),
    createTextNode: t => { const e = new El('#text'); e.textContent = t; return e; }
  },
  localStorage: {
    getItem: k => (stock.has(k) ? stock.get(k) : null),
    setItem: (k, v) => stock.set(k, String(v))
  },
  performance: { now: () => Date.now() },
  atob: s => Buffer.from(s, 'base64').toString('binary'),
  WebAssembly: { instantiate: () => Promise.resolve({ instance: {} }) },
  Rose: {
    configure() {},
    version() { return 'Rose 0.1.7 (test WASM)'; },
    execute(src) {
      if (/3x - 7x|3\*x - 7\*x/.test(src)) return Promise.resolve('3\n');
      if (/pgcd\(48, 18\)/.test(src)) return Promise.resolve('6\n');
      if (/40!/.test(src)) return Promise.resolve('815915283247897734345611269596115894272000000000\n');
      if (/fib\(10\)/.test(src)) return Promise.resolve('55\n');
      if (/2\^100/.test(src)) return Promise.resolve('1267650600228229401496703205376\n');
      return Promise.resolve('2\n');
    },
    analyse(src) { return Promise.resolve('analyse:' + src.length + '\n'); },
    latex(src) { return Promise.resolve('latex:' + src.length + '\n'); }
  }
};
sandbox.window = sandbox;
sandbox.globalThis = sandbox;
vm.createContext(sandbox);
vm.runInContext(code, sandbox, { filename: 'app.js' });

const pont = sandbox.pont;
const etat = () => pont.etat();
const get = k => sandbox.rGet(etat(), k);
const vue = () => pont.vue();
const widgets = () => sandbox.rKeys(vue()).map(k => k);
const textes = () => sandbox.rKeys(vue()).map(k => sandbox.rGet(sandbox.rGet(vue(), k), 'texte'));

let passes = 0;
function ok(nom, condition, detail) {
  if (condition) { passes++; console.log('  OK  ' + nom); }
  else { console.error('  ECHEC ' + nom + (detail ? ' :: ' + detail : '')); process.exitCode = 3; }
}
const attendre = () => new Promise(r => setTimeout(r, 0));

(async () => {
  console.log('--- tests du pont Rose -> JS ---');

  // initialisation du moteur via le chemin Android (base64, comme MainActivity)
  await pont.roseInitialiser(Buffer.from('faux-wasm').toString('base64'));
  ok('0 moteur initialisé et statut prêt',
    pont.pret() && /prêt/.test(String(get('statut'))),
    'pret=' + pont.pret() + ' statut=' + String(get('statut')));

  // 1. Boot / écran Éditeur
  ok('1 écran initial = éditeur', Number(get('ecran')) === 0);
  ok('2 widgets de l\'éditeur présents',
    ['ed:code', 'ed:btn_exec', 'ed:apercu', 'nav:4'].every(k => widgets().includes(k)),
    widgets().join('|'));

  // 2. Navigation vers les exemples
  pont.agir('nav:2', '');
  ok('3 navigation écran Exemples', Number(get('ecran')) === 2);
  ok('4 cinq cartes exemples',
    widgets().filter(k => k.startsWith('ex:') && k.endsWith(':titre')).length === 5);

  // 3. Exécution directe d'un exemple
  const intention = pont.agir('ex:2:exec', '');
  ok('5 intention executer PGCD',
    sandbox.rGet(intention, 'type') === 'executer' &&
    sandbox.rGet(intention, 'mode') === 'execute' &&
    String(sandbox.rGet(intention, 'code')).includes('pgcd(48, 18)'));
  await attendre();
  ok('6 résultat dans la console',
    Number(get('ecran')) === 1 && String(get('sortie')).includes('6\n'),
    JSON.stringify(String(get('sortie'))).slice(0, 120));

  // 4. Coloration calculée en Rose
  const col = pont.colorer('fn f() { # note\n>> 42');
  ok('7 coloration Rose (mot-clé, commentaire, nombre, >>)',
    col.includes('§Mfn') && col.includes('§C#') && col.includes('§N4') && col.includes('§A>'),
    JSON.stringify(col));

  // 5. Fichiers : sauvegarde puis liste puis ouverture
  pont.agir('nav:0', '');
  pont.agir('saisie:nomfichier', 'pgcd');
  pont.agir('saisie:code', '>> 40!');
  pont.agir('btn_sauver', '');
  const sauvegarde = JSON.parse(stock.get('rose-android-rose.v1') || '{}');
  ok('8 sauvegarde localStorage', sauvegarde.pgcd === '>> 40!', JSON.stringify(sauvegarde));
  pont.agir('nav:3', '');
  ok('9 fichier listé dans la vue Rose', widgets().includes('fi:f:pgcd'), widgets().join('|'));
  pont.agir('saisie:code', '>> 1+1');
  pont.agir('fichier:pgcd', '');
  ok('10 ouverture restaure le code', get('code') === '>> 40!' && Number(get('ecran')) === 0);

  // 6. Thème
  const avant = get('theme');
  pont.agir('nav:4', '');
  pont.agir('btn_theme', '');
  // La barre d'onglets étant masquée par défaut, body.className contient aussi
  // `sans-nav` : on vérifie la présence du thème, pas l'égalité exacte.
  ok('11 bascule du thème', get('theme') !== avant
     && String(body.className).split(/\s+/).indexOf(get('theme')) >= 0);

  // 7. Bouton de test moteur
  const test = pont.agir('btn_test', '');
  ok('12 intention test >> 2^100', String(sandbox.rGet(test, 'code')) === '>> 2^100');

  // 8. Effacement console + éditeur
  pont.agir('btn_console_effacer', '');
  ok('13 console effacée', get('sortie') === '');
  pont.agir('nav:0', '');
  pont.agir('btn_effacer', '');
  ok('14 éditeur vidé', get('code') === '');

  // 9. Version du moteur affichée dans l'écran À propos
  pont.agir('nav:4', '');
  ok('15 version du moteur affichée',
    String(get('versions')).includes('Rose 0.1.7 (test WASM)') &&
    String(get('versions')).includes('CLI Rose 0.1.97') &&
    textes().some(t => String(t).includes('Rose 0.1.7 (test WASM)')));

  console.log('RESULTAT : ' + passes + '/16 cas validés.');
  if (passes !== 16) process.exitCode = 3;
})().catch(e => { console.error(e); process.exit(1); });

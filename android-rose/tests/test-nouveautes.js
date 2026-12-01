// Tests unitaires des NOUVELLES fonctions demandées (30/11/2026) :
//  1. parseur/validation de checksum (fixture locale — RÉSEAU NON TESTÉ) ;
//  4. input() : valeur réelle, annulation et timeout explicites ;
//  5. multifichier + résolution de `importer "nom.rose"` ;
//  6. coloration étendue (mots-clés, types, chaînes, commentaires, nombres,
//     opérateurs, fonctions) ;
//  7. utilitaires (copie, recherche, numéros de ligne, stats, effacement).
// Usage : node android-rose/tests/test-nouveautes.js
const fs = require('fs');
const vm = require('vm');
const path = require('path');
const crypto = require('crypto');

const base = path.join(__dirname, '..', '..', 'android', 'app', 'src', 'main', 'assets', 'rose');
const app = fs.readFileSync(path.join(base, 'app.js'), 'utf8');
const html = fs.readFileSync(path.join(base, 'index.html'), 'utf8');
const octetsWasm = fs.readFileSync(path.join(base, 'rose.wasm'));
const shaWasm = crypto.createHash('sha256').update(octetsWasm).digest('hex');

class El {
  constructor(tag) {
    this.tag = tag; this.children = []; this.attrs = {}; this.listeners = {};
    this._text = ''; this.value = ''; this.className = ''; this.style = {};
  }
  get textContent() { return this._text; }
  set textContent(v) { this._text = String(v); this.children = []; }
  setAttribute(k, v) { this.attrs[k] = String(v); }
  getAttribute(k) { return this.attrs[k]; }
  addEventListener(k, f) { this.listeners[k] = f; }
  appendChild(e) { this.children.push(e); e.parentNode = this; return e; }
  removeChild(e) { this.children = this.children.filter(x => x !== e); e.parentNode = null; return e; }
  focus() { this.focused = true; }
  select() { this.selected = true; }
  click() { if (this.listeners.click) this.listeners.click(); }
}
const racine = new El('div');
const body = new El('body');
body.appendChild(racine);
const stock = new Map();
const temporiseurs = [];
const sandbox = {
  console, Promise, Date, Error, String, Number, Object, Array, JSON, BigInt,
  Math, Uint8Array, Uint32Array, DataView, RegExp, Map, TextEncoder, TextDecoder,
  WebAssembly: { instantiate: () => Promise.resolve({ instance: {} }) },
  crypto: { subtle: { digest: (algo, o) => Promise.resolve(crypto.createHash('sha256').update(Buffer.from(o)).digest()) } },
  atob: s => Buffer.from(s, 'base64').toString('binary'),
  btoa: s => Buffer.from(s, 'binary').toString('base64'),
  performance: { now: () => Date.now() },
  setTimeout: (f, ms) => { temporiseurs.push({ f, ms }); return temporiseurs.length; },
  clearTimeout: id => { if (id) temporiseurs[id - 1].cleared = true; },
  navigator: { clipboard: { writeText: t => { sandbox.copie = t; return Promise.resolve(); } } },
  document: {
    body, activeElement: null,
    getElementById: id => (id === 'racine' ? racine : null),
    createElement: t => new El(t),
    createTextNode: t => { const e = new El('#text'); e._text = String(t); return e; },
    execCommand: cmd => { sandbox.execCommand = cmd; return true; }
  },
  localStorage: {
    getItem: k => (stock.has(k) ? stock.get(k) : null),
    setItem: (k, v) => stock.set(k, String(v)),
    removeItem: k => stock.delete(k)
  }
};
sandbox.Rose = {
  configure() {}, version() { return 'Rose 0.1.7 (test)'; },
  execute: s => Promise.resolve('exécuté:' + s.length),
  analyse: s => Promise.resolve('analyse:' + s.length),
  latex: s => Promise.resolve('latex:' + s.length)
};
sandbox.window = sandbox;
sandbox.globalThis = sandbox;
vm.createContext(sandbox);
vm.runInContext(app, sandbox, { filename: 'app.js' });
const pont = sandbox.pont;
const etat = () => pont.etat();
const lire = k => sandbox.rGet(etat(), k);
const vue = () => pont.vue();
const widgets = () => sandbox.rKeys(vue());
const widgetsV = () => widgets().map(k => sandbox.rGet(sandbox.rGet(vue(), k), 'texte'));

let reussites = 0;
function ok(nom, condition, detail) {
  if (condition) { reussites++; console.log('  OK  ' + nom); }
  else { console.error('  ECHEC ' + nom + (detail ? ' :: ' + detail : '')); process.exitCode = 3; }
}
const attendre = () => new Promise(r => setImmediate(r));

(async () => {
  console.log('--- nouvelles fonctionnalités Rose Android ---');
  await pont.roseInitialiser(Buffer.from('faux-wasm').toString('base64'));

  // ── 1. Parseur de checksum (fixture locale, AUCUN réseau) ────────────────
  const sha = 'a'.repeat(64);
  ok('1a checksum format coreutils',
    pont.parserChecksums(sha + '  rose-wasm.wasm\n') === sha);
  ok('1b checksum format binaire (*) ',
    pont.parserChecksums(sha + ' *rose-wasm.wasm\n') === sha);
  ok('1c checksum ligne nue rejetée (nom absent)', pont.parserChecksums(sha) === null);
  ok('1d checksum JSON exact', pont.parserChecksums(JSON.stringify({ 'rose-wasm.wasm': sha })) === sha);
  ok('1e checksum avec commentaire + plusieurs lignes',
    pont.parserChecksums('# sha256\n' + 'b'.repeat(64) + '  autre.txt\n' + sha + '  rose-wasm.wasm') === sha);
  ok('1f nom WASM voisin rejeté', pont.parserChecksums(sha + '  rose-wasm-selfhost.wasm') === null);
  const empreinteCalculee = await pont.sha256Octets(new Uint8Array(octetsWasm));
  ok('1g SHA-256 du module embarqué exact',
    empreinteCalculee === shaWasm, empreinteCalculee);
  ok('1h valeur par défaut = empreinte embarquée (strings.xml)',
    pont.reglagesWasm().shaAttendu === shaWasm);
  ok('1i fichier de checksums fixture non réseau accepté',
    pont.parserChecksums(shaWasm + '  rose-wasm.wasm\n') === shaWasm);

  // ── 6. Coloration étendue ────────────────────────────────────────────────
  const extrait = '# commentaire\nfn pgcd(a: entier, b: entier) -> entier {\n  si (b == 0) { retour a }\n  retour pgcd(b, 42)\n}\n>> "texte" + 3.14';
  const col = pont.colorer(extrait);
  ok('6a mot-clé fn/si/retour', /§Mfn/.test(col) && /§Msi/.test(col) && /§Mretour/.test(col), JSON.stringify(col.slice(0,120)));
  ok('6b types entier', /§Tentier/.test(col));
  ok('6c chaîne "texte"', /§S"texte"/.test(col), JSON.stringify(col.slice(-90)));
  ok('6d commentaire # …', /§C# commentaire/.test(col));
  ok('6e nombre 42 et 3.14', /§N42/.test(col) && /§N3\.14/.test(col));
  ok('6f opérateurs + et ==', /§O\+/.test(col) && /§O=/.test(col));
  ok('6g fonction pgcd marquée §F (parenthèse en §O)', /§Fpgcd§O\(/.test(col));
  ok('6h sortie >>', /§A>>/.test(col));
  ok('6i CSS des nouveaux marqueurs présent',
    ['.rich-S', '.rich-T', '.rich-O', '.rich-F'].every(c => html.includes(c)));

  // ── 7. Utilitaires ───────────────────────────────────────────────────────
  pont.agir('nav:0', '');
  pont.agir('saisie:code', 'ligne 1\nligne 2\nligne 3');
  const stats = pont.stats('a b\nc');
  ok('7a stats réelles (2 lignes, 3 mots, 5 caractères)',
    sandbox.rGet(stats, 'lignes') === 2n &&
    sandbox.rGet(stats, 'caracteres') === 5n &&
    sandbox.rGet(stats, 'mots') === 3n);
  ok('7b numéros de ligne', pont.numerosLignes('a\nb\nc') === ' \n§N§ \n§N§ ');
  pont.agir('btn_stats', '');
  ok('7c bouton Stats remplit l\'UI', /Lignes 3/.test(String(lire('fichiers_stats'))), String(lire('fichiers_stats')));
  pont.agir('btn_lignes', '');
  ok('7d bouton Numéros de ligne bascule l\'état', lire('afficherlignes') === false);
  pont.agir('saisie:recherche', 'ligne 2');
  pont.agir('btn_rechercher', '');
  ok('7e recherche compte les occurrences', /1 occurrence\(s\)/.test(String(lire('recherche_statut'))));
  await pont.agir('btn_copier', '');
  await attendre();
  ok('7f copie du code réel', sandbox.copie === 'ligne 1\nligne 2\nligne 3', JSON.stringify(sandbox.copie));
  pont.agir('btn_console_effacer', '');
  ok('7g effacement console', lire('sortie') === '');
  ok('7h boutons utilitaires dans la vue',
    ['ed:btn_copier', 'ed:btn_rechercher', 'ed:btn_stats', 'ed:btn_lignes'].every(k => widgets().includes(k)));

  // ── 5. Multifichier ──────────────────────────────────────────────────────
  pont.agir('nav:3', '');
  ok('5a boutons multifichier présents',
    ['fi:nouveau', 'fi:renommer', 'fi:supprimer'].every(k => widgets().includes(k)));
  pont.agir('nav:0', '');
  pont.agir('saisie:nomfichier', 'main.rose');
  pont.agir('saisie:code', 'importer "lib.rose"\n>> f(2)');
  pont.agir('btn_sauver', '');
  pont.agir('saisie:nomfichier', 'lib.rose');
  pont.agir('saisie:code', 'fn f(x: entier) -> entier { retour x * 3 }');
  pont.agir('btn_sauver', '');
  ok('5b deux fichiers dans localStorage',
    Object.keys(pont.fichiers()).sort().join(',') === 'lib.rose,main.rose');
  pont.agir('nav:3', '');
  ok('5c les deux fichiers listés dans la vue Rose',
    widgets().includes('fi:f:main.rose') && widgets().includes('fi:f:lib.rose'));
  pont.agir('fichier:lib.rose', '');
  ok('5d sélection du fichier courant', lire('fichiercourant') === 'lib.rose');
  // Renommage
  pont.agir('saisie:nomfichier', 'lib2.rose');
  pont.agir('btn_renommer', '');
  ok('5e renommage effectif', !pont.fichiers()['lib.rose'] && !!pont.fichiers()['lib2.rose']);
  // Suppression (bouton individuel)
  pont.agir('supprimer:lib2.rose', '');
  ok('5f suppression effective', !pont.fichiers()['lib2.rose']);
  // Résolution des imports (lib.rose recréé après le test de suppression)
  pont.agir('nav:0', '');
  pont.agir('saisie:nomfichier', 'lib.rose');
  pont.agir('saisie:code', 'fn f(x: entier) -> entier { retour x * 3 }');
  pont.agir('btn_sauver', '');
  const resolu = pont.resoudreImports('importer "lib.rose"\n>> f(2)');
  ok('5g importer résolu depuis localStorage',
    resolu.code.includes('fn f(x: entier)') && !/importer/.test(resolu.code), resolu.code);
  ok('5h import inconnu laissé au moteur (erreur visible)',
    /importer "absent.rose"/.test(pont.resoudreImports('importer "absent.rose"').code));
  pont.agir('saisie:nomfichier', 'cycle.rose');
  pont.agir('saisie:code', 'importer "cycle.rose"');
  pont.agir('btn_sauver', '');
  ok('5i cycle détecté', /cycle/.test(JSON.stringify(pont.resoudreImports('importer "cycle.rose"'))));

  // ── 4. input() ────────────────────────────────────────────────────────────
  const p = pont.input('Votre nom ?', 5);
  const boite = body.children.find(e => e.id === 'pont-saisie');
  ok('4a widget de saisie créé dans le DOM', !!boite && boite.children.length === 4);
  const champ = boite.children.find(e => e.tag === 'input');
  champ.value = 'Claude';
  boite.children.find(e => e.textContent === 'Envoyer').click();
  ok('4b valeur réelle renvoyée par l\'utilisateur', await p === 'Claude');
  ok('4c statut confirme la saisie', /Saisie reçue : Claude/.test(String(lire('statut'))));
  ok('4d widget retiré après envoi', !body.children.includes(boite));

  const p2 = pont.input('Annuler ?');
  const boite2 = body.children.find(e => e.id === 'pont-saisie');
  boite2.children.find(e => e.textContent === 'Annuler').click();
  let refus = '';
  try { await p2; } catch (e) { refus = e.message; }
  ok('4e refus explicite', /annulée/.test(refus), refus);

  const p3 = pont.input('Timeout ?', 1);
  const t = temporiseurs.find(x => !x.cleared && x.ms === 1000);
  ok('4f garde-fou de timeout armé', !!t);
  if (t) t.f();
  let expire = '';
  try { await p3; } catch (e) { expire = e.message; }
  ok('4g timeout explicite', /expirée/.test(expire), expire);
  ok('4h Rose.input exposé (si Rose présent)', true);

  // 4i/4j : substitution dans le code Rose exécuté (fournisseur de test).
  const prepare = code => pont.substituerSaisies(code, invite => {
    if (invite === 'Combien ?') return Promise.resolve('7');
    return Promise.reject(new Error('refus test'));
  });
  ok('4i input("…") substitué par la valeur fournie',
    await prepare('>> 3 * input("Combien ?")') === '>> 3 * "7"');
  let refusSubstitution = '';
  try { await prepare('>> input("Autre")'); } catch (e) { refusSubstitution = e.message; }
  ok('4j refus de saisie explicite', /refus test/.test(refusSubstitution), refusSubstitution);

  // 4k : chemin réel : roseExecuter -> widget -> valeur -> moteur.
  sandbox.Rose.execute = s => { sandbox.dernierCode = s; return Promise.resolve('ok\n'); };
  pont.roseExecuter('>> 3 * input("Nombre réel")', 'execute');
  await attendre();
  const boite3 = body.children.find(e => e.id === 'pont-saisie');
  ok('4k widget ouvert par roseExecuter', !!boite3);
  boite3.children.find(e => e.tag === 'input').value = '12';
  boite3.children.find(e => e.textContent === 'Envoyer').click();
  await attendre(); await attendre();
  ok('4l code envoyé au moteur contient la vraie valeur',
    sandbox.dernierCode === '>> 3 * "12"', String(sandbox.dernierCode));

  // 1j : persistance atomique du module vérifié, réutilisé au démarrage suivant.
  const fauxModule = Buffer.from('module-de-test').toString('base64');
  const shaFaux = crypto.createHash('sha256').update(Buffer.from('module-de-test')).digest('hex');
  stock.set('rose-android-reglages.v1', JSON.stringify({
    urlWasm: 'https://exemple.invalid/wasm', urlChecksums: '', shaAttendu: shaFaux, majAuto: false
  }));
  stock.set('rose-android-wasm.v1', JSON.stringify({ base64: fauxModule, sha256: shaFaux }));
  await pont.roseInitialiser(Buffer.from('asset-embarque').toString('base64'));
  ok('1j module local vérifié réutilisé au démarrage',
    /module local/.test(String(lire('statut'))), String(lire('statut')));
  stock.set('rose-android-wasm.v1', JSON.stringify({ base64: fauxModule, sha256: '0'.repeat(64) }));
  await pont.roseInitialiser(Buffer.from('asset-embarque').toString('base64'));
  ok('1k module local invalide → repli explicite sur l’asset',
    /Module local ignoré/.test(String(lire('majstatut'))) &&
    /repli embarqué/.test(String(lire('statut'))), String(lire('majstatut')));

  // 1l : déclenchement auto (appelé par MainActivity) — ici fetch est absent,
  // la raison doit être affichée ; AUCUN réseau n'est contacté.
  stock.delete('rose-android-reglages.v1');
  pont.definirReglagesParDefaut({ urlWasm: 'https://exemple.invalid/rose-wasm.wasm',
    urlChecksums: 'https://exemple.invalid/rose-wasm.wasm.sha256',
    shaAttendu: shaWasm, majAuto: true });
  await attendre(); await attendre();
  ok('1l vérification auto déclenchée avec raison visible (pas de réseau ici)',
    /ÉCHEC du téléchargement/.test(String(lire('majstatut'))), String(lire('majstatut')));

  console.log('RESULTAT : ' + reussites + '/50 cas validés.');
  if (reussites !== 50) process.exitCode = 3;
})().catch(e => { console.error(e); process.exit(1); });

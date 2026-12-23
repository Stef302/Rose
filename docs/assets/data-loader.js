// rose-stats/data-loader.js — Charge les données JSON avec fallback
// Préparé pour le branchement futur au dépôt global (Stef302/Rose)

const DATA_FALLBACK = {
  version: "0.1.98",
  github: {
    stars: 1,
    forks: 0,
    openIssues: 2,
    commits: 1750,
    releases: 108,
    stableReleases: 17,
    created: "2026-10-28T19:00:40Z",
    activity: [
      {w:"04/10", c:0},{w:"11/10", c:0},{w:"18/10", c:50},{w:"25/10", c:17},
      {w:"01/11", c:108},{w:"08/11", c:162},{w:"15/11", c:582},{w:"22/11", c:243},
      {w:"29/11", c:142},{w:"06/12", c:232},{w:"13/12", c:204},{w:"20/12", c:2}
    ],
    languages: [
      {n:"HTML", b:2158621},{n:"Rust", b:1037738},{n:"Python", b:781655},
      {n:"C++", b:696699},{n:"Shell", b:523042},{n:"C", b:418266},
      {n:"JavaScript", b:329211},{n:"Assembly", b:31179},{n:"Swift", b:19635},
      {n:"PowerShell", b:15821},{n:"Java", b:13126},{n:"Lean", b:2454},
      {n:"Zig", b:1647},{n:"Makefile", b:1616},{n:"Cuda", b:514}
    ]
  },
  local: {
    roseFiles: 1068,
    roseLines: 554575,
    testsSelfhost: 144,
    briques: 139,
    briquesTests: 0,
    compilateur: {}
  },
  actions: {
    runs: [],
    lastSync: null
  },
  bench: [
    {d:"chaine",    rose:0.003, rust:0.032, c:0.048, py:2.927},
    {d:"factorial", rose:0.084, rust:0.406, c:2.855, py:1.220},
    {d:"fib_iter",  rose:0.003, rust:2.059, c:2.088, py:74.924},
    {d:"fib_rec",   rose:0.006, rust:12.546,c:8.928, py:590.606},
    {d:"gcd",       rose:0.003, rust:0.003, c:0.007, py:0.002},
    {d:"int_loop",  rose:0.321, rust:0.259, c:0.258, py:47.660},
    {d:"io",        rose:3.279, rust:5.161, c:4.829, py:5.197},
    {d:"liste",     rose:0.141, rust:0.179, c:0.146, py:9.274},
    {d:"premiers",  rose:0.084, rust:1.034, c:0.946, py:18.032},
    {d:"puissance", rose:0.005, rust:0.010, c:0.268, py:0.020},
    {d:"rationnel", rose:0.064, rust:0.564, c:3.934, py:0.144},
    {d:"startup",   rose:0,     rust:0,     c:0,     py:0},
    {d:"table",     rose:0.051, rust:0.048, c:1.185, py:0.473}
  ],
  global: [
    {l:"Rose interprète", s:"interprète exact", v:17.5, cls:"interp"},
    {l:"Rose AOT (g++)", s:"transpilé C++ → g++", v:0.61, cls:"rose"},
    {l:"Rose AOT (LLVM)", s:"clang --llvm", v:0.55, cls:"rose"},
    {l:"C++ écrit main", s:"référence", v:0.6, cls:"cpp"}
  ]
};

// État global des données
let DATA = { ...DATA_FALLBACK };
let DATA_SOURCES = { github: 'fallback', local: 'fallback', actions: 'fallback' };

/**
 * Charge un fichier JSON avec fallback
 * @param {string} path - Chemin du fichier JSON (ex: 'assets/data/github.json')
 * @param {object} fallback - Données de fallback si le fetch échoue
 * @returns {Promise<object>} - Les données chargées ou le fallback
 */
async function fetchJSON(path, fallback) {
  try {
    const res = await fetch(path, { cache: 'no-cache' });
    if (!res.ok) throw new Error(`HTTP ${res.status}`);
    const data = await res.json();
    console.log(`[data-loader] ✓ ${path} chargé`);
    return data;
  } catch (err) {
    console.warn(`[data-loader] ✗ ${path} échoué (${err.message}), fallback utilisé`);
    return fallback;
  }
}

/**
 * Charge toutes les données (github, local, actions)
 * Préparé pour le branchement futur au dépôt global
 */
async function loadData() {
  console.log('[data-loader] Chargement des données...');
  
  // Charge les 3 sources en parallèle
  const [github, local, actions] = await Promise.all([
    fetchJSON('assets/data/github.json', DATA_FALLBACK.github),
    fetchJSON('assets/data/local.json', DATA_FALLBACK.local),
    fetchJSON('assets/data/actions.json', DATA_FALLBACK.actions)
  ]);
  
  // Met à jour l'état global
  DATA.github = github;
  DATA.local = local;
  DATA.actions = actions;
  
  // Met à jour les sources (pour affichage debug)
  DATA_SOURCES.github = github === DATA_FALLBACK.github ? 'fallback' : 'json';
  DATA_SOURCES.local = local === DATA_FALLBACK.local ? 'fallback' : 'json';
  DATA_SOURCES.actions = actions === DATA_FALLBACK.actions ? 'fallback' : 'json';
  
  console.log('[data-loader] Données chargées:', DATA_SOURCES);
  
  // Déclenche le re-render si les données ont changé
  if (typeof window.onDataLoaded === 'function') {
    window.onDataLoaded();
  }
  
  return DATA;
}

/**
 * Polling temps réel pour GitHub (toutes les 60s)
 * Recharge github.json (runs, releases, contributeurs, activité) et
 * actions.json, puis redemande le rendu des sections dynamiques.
 */
function startPolling() {
  console.log('[data-loader] Démarrage du polling (60s)...');
  setInterval(async () => {
    // Recharge github.json (source des compilations, releases, contributeurs)
    const github = await fetchJSON('assets/data/github.json', DATA.github);
    if (github !== DATA.github) {
      DATA.github = github;
      DATA_SOURCES.github = 'json';
      console.log('[data-loader] github.json mis à jour');
      if (typeof window.onGithubUpdated === 'function') {
        window.onGithubUpdated();
      }
    }
    // Recharge actions.json (runs GitHub Actions)
    const actions = await fetchJSON('assets/data/actions.json', DATA.actions);
    if (actions !== DATA.actions) {
      DATA.actions = actions;
      DATA_SOURCES.actions = 'json';
      console.log('[data-loader] Actions mises à jour');
      if (typeof window.onActionsUpdated === 'function') {
        window.onActionsUpdated();
      }
    }
  }, 60000);
}

// Export pour utilisation dans index.html
if (typeof window !== 'undefined') {
  window.DATA_FALLBACK = DATA_FALLBACK;
  window.DATA = DATA;
  window.DATA_SOURCES = DATA_SOURCES;
  window.fetchJSON = fetchJSON;
  window.loadData = loadData;
  window.startPolling = startPolling;
}
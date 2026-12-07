// Service worker de l'app Rose : cache d'abord pour la coquille, réseau sinon.
// Une nouvelle version du moteur change les octets de rose.wasm -> nouveau cache.
const CACHE = 'rose-app-v2';
const FICHIERS = [
  './',
  'index.html',
  'manifest.webmanifest',
  'rose-wasm.js',
  'rose.wasm',
  'icone-192.png',
  'icone-512.png'
];

self.addEventListener('install', (ev) => {
  ev.waitUntil(caches.open(CACHE).then((c) => c.addAll(FICHIERS)).then(() => self.skipWaiting()));
});

self.addEventListener('activate', (ev) => {
  ev.waitUntil(
    caches.keys()
      .then((noms) => Promise.all(noms.filter((n) => n !== CACHE).map((n) => caches.delete(n))))
      .then(() => self.clients.claim())
  );
});

self.addEventListener('fetch', (ev) => {
  if (ev.request.method !== 'GET') { return; }
  ev.respondWith(
    caches.match(ev.request).then((hit) => hit || fetch(ev.request).then((rep) => {
      const copie = rep.clone();
      caches.open(CACHE).then((c) => c.put(ev.request, copie)).catch(() => {});
      return rep;
    }).catch(() => caches.match('index.html')))
  );
});

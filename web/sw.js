// Caches the app shell so the home-screen app starts offline. Game data is NOT cached here:
// it lives in IndexedDB, written by launcher.js. build.sh replaces __BUILD_ID__ on every build
// so a new version replaces the old cache.
var CACHE = 's1f-__BUILD_ID__';
var FILES = ['./', 'index.html', 'launcher.js', 's1fs2a.js', 's1fs2a.wasm', 'manifest.json',
             'icon-180.png', 'icon-192.png', 'icon-512.png'];

self.addEventListener('install', function (e) {
  e.waitUntil(caches.open(CACHE).then(function (c) { return c.addAll(FILES); }).then(function () { return self.skipWaiting(); }));
});

self.addEventListener('activate', function (e) {
  e.waitUntil(caches.keys().then(function (keys) {
    return Promise.all(keys.filter(function (k) { return k.indexOf('s1f-') === 0 && k !== CACHE; })
                           .map(function (k) { return caches.delete(k); }));
  }).then(function () { return self.clients.claim(); }));
});

self.addEventListener('fetch', function (e) {
  if (e.request.method !== 'GET') return;
  e.respondWith(caches.match(e.request).then(function (hit) { return hit || fetch(e.request); }));
});

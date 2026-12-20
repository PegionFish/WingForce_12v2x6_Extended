// WingForce WebUI service worker: network-first app shell with cache fallback; /api/*, non-GET and cross-origin traffic bypass the cache.
'use strict';
const CACHE_NAME = 'wingforce-shell-v2';
const SHELL_ASSETS = ['/', '/style.css', '/app.js', '/manifest.webmanifest', '/icon.svg',
  '/theme-variants.css', '/theme-boot.js', '/theme-runtime.js', '/theme-presets.js', '/theme-editor.js'];
self.addEventListener('install', (event) => {
event.waitUntil(
caches.open(CACHE_NAME)
.then((cache) => cache.addAll(SHELL_ASSETS))
.then(() => self.skipWaiting())
);
});
self.addEventListener('activate', (event) => {
event.waitUntil(
caches.keys()
.then((keys) => Promise.all(keys.filter((key) => key !== CACHE_NAME).map((key) => caches.delete(key))))
.then(() => self.clients.claim())
);
});
function remember(req, res) {
if (!res || !res.ok) return;
const path = new URL(req.url).pathname;
if (SHELL_ASSETS.indexOf(path) < 0) return;
const copy = res.clone();
caches.open(CACHE_NAME).then((cache) => cache.put(req, copy)).catch(() => {});
}
self.addEventListener('fetch', (event) => {
const req = event.request;
if (req.method !== 'GET') return;
const url = new URL(req.url);
if (url.origin !== self.location.origin) return;
if (url.pathname.startsWith('/api/')) return;
if (req.mode === 'navigate') {
event.respondWith(
fetch(req).then((res) => {
if (res && res.ok) {
const copy = res.clone();
caches.open(CACHE_NAME).then((cache) => cache.put('/', copy)).catch(() => {});
}
return res;
}).catch(() => caches.match('/').then((cached) => cached || caches.match(req, { ignoreSearch: true })).then((cached) => cached || Response.error()))
);
return;
}
event.respondWith(
fetch(req).then((res) => {
remember(req, res);
return res;
}).catch(() => caches.match(req, { ignoreSearch: true }).then((cached) => cached || Response.error()))
);
});

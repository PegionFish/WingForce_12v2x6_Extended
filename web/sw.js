// WingForce WebUI service worker: versioned cache-first app shell; /api/* and WebSocket traffic bypass the cache.
'use strict';
const CACHE_NAME = 'wingforce-shell-v1';
const SHELL_ASSETS = ['/', '/style.css', '/app.js', '/manifest.webmanifest', '/icon.svg'];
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
self.addEventListener('fetch', (event) => {
const req = event.request;
if (req.method !== 'GET') return; 
const url = new URL(req.url);
if (url.origin !== self.location.origin) return;
if (url.pathname.startsWith('/api/')) return;
if (req.mode === 'navigate') {
event.respondWith(
caches.match('/').then((cached) => {
if (cached) return cached;
return fetch(req).catch(() => caches.match('/'));
})
);
return;
}
event.respondWith(
caches.match(req, { ignoreSearch: true }).then((cached) => {
if (cached) return cached;
return fetch(req).then((res) => {
if (res && res.ok && SHELL_ASSETS.indexOf(url.pathname) >= 0) {
const copy = res.clone();
caches.open(CACHE_NAME).then((cache) => cache.put(req, copy)).catch(() => {});
}
return res;
});
})
);
});

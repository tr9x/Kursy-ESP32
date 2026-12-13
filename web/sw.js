const nameOfCache='zw-es-rc10-6-v1';
const shell=['/view','/admin','/manifest.webmanifest','/icon-192.png','/icon-512.png'];
self.addEventListener('install',event=>event.waitUntil(caches.open(nameOfCache).then(c=>c.addAll(shell))));
self.addEventListener('activate',event=>event.waitUntil((async()=>{
 for(const key of await caches.keys())if(key.startsWith('zw-es-')&&key!==nameOfCache)await caches.delete(key);
 await self.clients.claim();
})()));
self.addEventListener('fetch',event=>{
 const req=event.request,u=new URL(req.url);
 if(req.method!=='GET'||u.origin!==location.origin||!shell.includes(u.pathname))return;
 event.respondWith((async()=>{
   try{const r=await fetch(req);if(r.ok){const c=await caches.open(nameOfCache);await c.put(u.pathname,r.clone())}return r}
   catch{ return (await caches.match(u.pathname))||Response.error() }
 })());
});

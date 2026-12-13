'use strict';
const $=id=>document.getElementById(id),enc=new TextEncoder();
const states=['Nie przyjechał','Na magazynie','Wysłano','Anulowano'];
const actions={start:'Rozpoczęcie',add:'Dodano kurs',import:'Import RC4',arrive:'Przyjechał',send:'Wysłano',ask:'Prośba o towar',ack:'Przyjęto prośbę',got:'Odebrano towar',undo:'Cofnięcie',edit:'Edycja',cancel:'Anulowano',restore:'Przywrócono',close:'Potwierdzono u kierownika recepcji',found:'PANIC • znaleziono worki',bulk:'PANIC • dostawa z masówki',seen:'Potwierdzono alarm',revoke:'Odwołano alarm',msg:'Wiadomość',read:'Potwierdzono wiadomość',audit:'Administracja'};
const roleNames={O:'Podgląd',M:'Magazyn',L:'Listówka'};
const localTime=()=>Math.floor(Date.now()/1000)-new Date().getTimezoneOffset()*60;
const iso=t=>t?new Date(t*1000).toISOString().slice(0,19).replace('T',' '):'';
const hm=t=>t?iso(t).slice(11,16):'—';
function crc(s){
 let c=-1;for(let x of enc.encode(s)){c^=x;for(let j=0;j<8;j++)c=(c>>>1)^((c&1)?0xedb88320:0)}return (~c)>>>0;
}
function record(a){const s=a.join('\t');return s+'\t'+crc(s)+'\n'}
function parseLog(raw){
 const rows=[],events=[],messages=[];
 let title='',receipt=false,closed=false,alarm=0,started=0;
 const b={rows,events,messages};
 if(raw&&!raw.endsWith('\n'))throw Error('Niepełna historia');
 for(const line of raw.split('\n').slice(0,-1)){
   const fields=line.split('\t');
   if(fields.length!==9||crc(line.slice(0,line.lastIndexOf('\t')))!==+fields[8])throw Error('Błąd CRC historii');
   let [seq,t,who,op,id,name,note]=fields;seq=+seq;t=+t;id=+id;
   if(seq!==events.length+1||!Object.hasOwn(actions,op))throw Error('Błąd kolejności historii');
   let c=rows.find(x=>x.id===id);
   if(['msg','read','start','audit','close'].includes(op))c=null;
   let before=c?describe(c):'',old=c?.name||'';
   if(op==='start'){title=name;receipt=note==='1';started=t}
   if(op==='close')closed=true;
   if(op==='msg')messages.push({seq,t,who,note});
   if(op==='read'){const m=messages.find(x=>x.seq===id);if(m)m.read=t}
   if(['add','import','found','bulk'].includes(op)){
     c={name,id,s:0,q:0,arrived:0,sent:0,asked:0,got:0,plan:0,prio:0,memo:'',extra:false};rows.push(c);
     if(op==='found'||op==='bulk'){c.extra=true;c.s=1;c.arrived=t;alarm=id;closed=false}
     if(op==='import'){let [s,q,a,g,r,p]=note.split(',').map(Number);Object.assign(c,{s,q,arrived:a,sent:g,asked:r,extra:!!p});if(p)alarm=id}
   }
   if(c){
     c.ver=seq;
     if(op==='add'||op==='edit'){
       const [plan,prio,...memo]=note.split('|');const tol=memo[0]?.match(/^@([0-9]{1,3})$/)?+memo.shift().slice(1):null;
       Object.assign(c,{name,plan:+plan||0,prio:+prio||0,tol,memo:memo.join('|')});
     }
     if(op==='arrive'){c.s=1;c.arrived=t}
     if(op==='ask'){c.q=1;c.asked=t}
     if(op==='ack'){c.q=2;c.ack=t}
     if(op==='send'){c.s=2;c.sent=t;c.q=0}
     if(op==='got')c.got=t;
     if(op==='undo'){c.s--;c.q=0;c.sent=c.asked=c.ack=0;if(!c.s)c.arrived=0}
     if(op==='cancel'||op==='revoke'){c.s=3;c.q=0;c.reason=note}
     if(op==='restore'){c.s=c.extra?1:0;c.arrived=c.extra?t:0;c.asked=c.ack=0;c.reason=''}
     if(op==='seen'||op==='revoke'){alarm=0;c.seen=t}
   }
   events.push({seq,t,who,op,id:c?id:'',name,note,before,after:c?describe(c):'',old});
 }
 const done=rows.some(c=>c.s===2)&&!alarm&&rows.every(c=>c.s===3||(c.s===2&&(!receipt||c.got)));
 return Object.assign(b,{title,receipt,closed,alarm,started,done,seq:events.length});
}
function describe(c){return c.got?'Odebrano':c.q===1?'Prośba':c.q===2?'Przyjęto prośbę':states[c.s]}
function read(k,d){try{return JSON.parse(localStorage.getItem('zw5-'+k))??d}catch{return d}}
function put(k,v){try{localStorage.setItem('zw5-'+k,JSON.stringify(v));return true}catch{return false}}
const uid=()=>Array.from(crypto.getRandomValues(new Uint32Array(4)),v=>v.toString(16).padStart(8,'0')).join('');
let auth=read('device',''),role='O',shift='',raw='',board=parseLog(''),boot='',now=0,peer=[],online=false,busy=false,polling=false,filter=-1,mode=auth?1:read('mode',0),locked=false,first=true,healthy=false,issue='',latency=0;
const isM=()=>role==='M',isL=()=>role==='L';
let prefs={oled:false,delay:5,severe:15,stock:20,ask:2,ack:5,alarm:30,lost:15,refresh:2,drift:false,brightness:100,...read('prefs',{})};
let connections=read('connections',[]);
function connection(msg){connections.push(iso(localTime())+' • '+msg);connections=connections.slice(-100);put('connections',connections)}
function ensure(ok,why){if(!ok)throw Error(why)}
async function api(cmd,args={},timeout=8500){
 const ctl=new AbortController(),timer=setTimeout(()=>ctl.abort(),timeout);
 try{
   const res=await fetch('/api',{method:'POST',cache:'no-store',headers:{'X-Kursy':'5','X-Session':auth},body:new URLSearchParams({cmd,...args}),signal:ctl.signal});
   const txt=await res.text();
   if(!res.ok){const e=Error(txt||'Błąd serwera');e.status=res.status;throw e}
   return txt;
 }finally{clearTimeout(timer)}
}
function cache(){put('cache',{shift,raw,stamp:localTime()})}
async function sync(){
 if(polling||busy||document.hidden)return;
 polling=true;
 const was=online;
 try{
   const start=performance.now(),key=auth;
   const h=(await api('beat',{sound:sounding()?1:0},5000)).split('\t');
   ensure(h.length>=12&&roleNames[h[0]],'Nieprawidłowa odpowiedź ESP32');
   if(key!==auth||busy)return;
   latency=Math.round(performance.now()-start);
   const changed=boot!==h[1]||shift!==h[2]||+h[3]!==board.seq||!was||role!==h[0];
   if(boot&&boot!==h[1])connection('Restart ESP32');
   let r=raw,b=board;
   if(changed){
     const prev=(boot===h[1]&&shift===h[2]&&board.seq<=+h[3])?raw:'';
     r=h[2]&&h[9]==='1'?prev+await api('log',{shift:h[2],offset:enc.encode(prev).length},20000):'';
     b=parseLog(r);
     ensure(h[9]!=='1'||b.seq>=+h[3],'Niepełny odczyt. Ponawiam.');
     if(key!==auth||busy)return;
   }
   if(role!=='O'&&h[0]==='O'&&auth){close();tell('Sesja zakończona. Zaloguj się lub sparuj ponownie.')}
   if(shift!==h[2]){filter=-1;if(watchId&&modal.open)close()}
   // Listówka starts compact. Keep manual changes through polling and reconnections.
   if(role!==h[0]||first){
     mode=h[0]==='L'?1:read('mode',0);
     filter=-1;
   }
   role=h[0];boot=h[1];shift=h[2];now=+h[4];peer=[+h[5],+h[6],+h[7],+h[8]];healthy=h[9]==='1';issue=h[10];
   board=b;raw=r;online=true;
   if(!was)connection('Połączono z ESP32');
   if(changed){if(healthy)cache();render()}
   health();reminders();
   if(first){first=false;if(location.pathname==='/admin'&&!isM())login()}
 }catch(e){
   if(was)connection('Utrata synchronizacji');
   online=false;health();if(was)render();
 }finally{polling=false}
}
async function perform(fn){
 if(busy)return;
 busy=true;
 try{
   await fn();close();
 }catch(e){fail(e.status?e.message:e.name==='AbortError'||e instanceof TypeError?'Brak potwierdzenia. Sprawdź stan po synchronizacji.':e.message)}
 finally{busy=false;while(polling)await new Promise(resolve=>setTimeout(resolve,20));await sync()}
}
function change(op,c=null,note='',name=''){
 const ver=c?.ver??board.seq,id=c?.id??0;
 return perform(async()=>{
   ensure(online&&healthy&&now,'Sprawdź połączenie, pamięć i zegar');
   const args={op,ver,id,note,name,shift,boot,key:uid()};
   try{await api('change',args)}
   catch(e){if(e.status)throw e;await api('change',args)}
 });
}

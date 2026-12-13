#pragma once
const char PAGE[] PROGMEM=R"ZW5(<!doctype html><html lang="pl"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover"><meta name="theme-color" content="#0c1219"><title>Zwózka • Kursy RC10.6</title>
<link rel="manifest" href="/manifest.webmanifest">
<link rel="icon" sizes="192x192" href="/icon-192.png">
<link rel="apple-touch-icon" href="/icon-192.png">
<meta name="mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-title" content="Zwózka">
<style>small,.muted,label{color:var(--muted);font-size:13px}small{display:block}p{line-height:1.5}
.brand{font-size:10px;letter-spacing:2px;font-weight:800;color:var(--accent)}
.row{display:flex;gap:7px;align-items:center;flex-wrap:wrap}.between{justify-content:space-between}
button,select,input,textarea{font:inherit;border:1px solid var(--edge);background:#17232f;color:inherit;border-radius:11px;padding:10px;min-width:0;max-width:100%;min-height:43px}
button{font-weight:650;font-size:14px;cursor:pointer;touch-action:manipulation}
button:active{transform:scale(.97)}button:disabled{opacity:.52;cursor:default}button:focus-visible{outline:3px solid white}
input,textarea,select{font-size:16px;background:#0a1017;color:white}input,textarea{width:100%}label{display:grid;gap:5px}
textarea{resize:vertical;min-height:124px;font:14px monospace}
.primary{background:#ffd170;color:#231805;border-color:#ffdb90}
.warn{background:#49202b;border-color:#8c3742;color:#ffdce0}
.green{background:#113b30;color:#97f6c3;border-color:#206348}
[hidden]{display:none!important}
#alerts{display:grid;gap:6px}#alerts>div,.box{padding:12px;border-radius:12px;background:var(--sheet);border:1px solid var(--edge)}
#alerts>div{margin-bottom:6px;overflow-wrap:anywhere;border-left:4px solid var(--accent)}
#alerts .green{border-color:#26805f;background:#0b3025}
#alerts .warn{border-color:#ce5062;background:#421825}
.pending{box-shadow:inset 0 0 0 3px white,inset 0 0 0 5px #703502}
.late{outline:2px solid #ff8b30;outline-offset:-2px}
dialog{border-radius:18px;padding:16px;width:min(94vw,520px);max-height:92dvh;border:1px solid #3a5063;background:#101a24;color:inherit}
dialog::backdrop{background:#010407df}#body,form,.stack{display:grid;gap:11px;min-width:0}#body{margin-top:14px}
#body>*{min-width:0;overflow-wrap:anywhere}#body .row button{flex:auto}
#notice{position:fixed;bottom:14px;left:5%;width:90%;border-radius:12px;padding:13px;background:#f6dea4;color:#181002;z-index:10;font-weight:600}
.fit #tiles{flex:1;min-height:0;gap:4px;grid-template-columns:repeat(var(--cols,2),minmax(0,1fr));grid-template-rows:repeat(var(--rows,1),minmax(0,1fr))}
.fit #alerts{max-height:21dvh;overflow:auto}.fit #alerts>div{padding:5px;font-size:12px}

*{box-sizing:border-box}html{background:#080b10;color-scheme:dark;font:14px Arial,sans-serif;color:#f6f7fa;--gold:#ffcf54;--muted:#a0aaba;--edge:#2b323e;--accent:var(--gold);--sheet:#191f29}
body{margin:auto;max-width:1080px;height:100vh;height:100dvh;background:#0e1117;display:flex;flex-direction:column;overflow:hidden}body.oled{background:#000;--sheet:#080808}
h1,h2,h3,p{margin:0;overflow-wrap:anywhere}button{transition:transform .14s;background:#232a36}svg{width:21px;height:21px;flex:none;vertical-align:middle;stroke:currentColor;fill:none;stroke-width:1.85;stroke-linecap:round;stroke-linejoin:round}
header,#brand,.buttons,.toggle,nav,#bar,#stats,.line,.cap{display:flex;align-items:center}header,#stats,.cap{justify-content:space-between}
header{height:64px;flex:none;border-bottom:1px solid #222831;padding:0 16px;background:#10141a}#brand{font-size:21px;letter-spacing:-.7px;font-weight:750;gap:8px}#brand svg{width:35px;height:35px;color:var(--gold)}
.buttons{gap:8px}.buttons button,#close,#more{display:grid;place-items:center;background:#1a1f28;border:1px solid #2a303b;border-radius:13px;width:41px;height:41px;min-height:0;padding:0}#switch,#more{color:var(--gold)}
#link{display:flex;gap:6px;color:#67dfb2;font-size:12px;width:auto;background:none;border:0;padding:0 4px}#link svg{width:18px}#link.bad,.bad,#audioBtn.bad{color:#ff9da6}.slow,#audioBtn.slow{color:var(--gold)}
main{flex:1;min-height:0;display:flex;flex-direction:column;padding:0 16px 14px;overflow:auto;scrollbar-width:none}main>*{flex:none}.head{padding:18px 0 15px}
#date,.cap{font-weight:650;font-size:11px;letter-spacing:1.2px;text-transform:uppercase;color:var(--muted)}
h1{font-size:31px;letter-spacing:-1.1px;margin-top:3px}#health{font-size:12px;margin:-6px 0 10px;color:#8fdbbe}#health.bad{color:#ff9da6}#health.slow{color:var(--gold)}
.toggle{padding:4px;background:#080b10;border:1px solid #262c35;border-radius:14px;gap:3px}.toggle button{width:42px;height:34px;min-height:0;border:0;padding:0;border-radius:10px;color:#8892a4;background:none}.toggle .on{background:#303641;box-shadow:0 1px 5px #0005;color:var(--gold)}.toggle svg{width:19px}#more{display:none}
#progress{background:linear-gradient(112deg,#1d222c,#171c24);border:1px solid #2b323e;border-radius:18px;padding:14px 16px 9px}#progress .row{font-weight:600;letter-spacing:-.2px;font-size:15px}#total{font-size:13px;color:#c5ccda}
#bar{gap:4px;margin:12px 0 6px}#bar i{height:7px;border-radius:3px;background:var(--c)}#stats{flex-wrap:wrap}#stats button{display:flex;align-items:center;gap:5px;color:#c5ccd7;font-size:12px;border:0;background:none;min-height:32px;padding:0}#stats b{color:var(--c);font-size:16px}#stats .active{text-decoration:underline}
#caption{padding:12px 0 8px;font-size:18px;letter-spacing:-.45px}#filter{font-size:13px;display:flex;align-items:center;color:#cad2df;gap:6px;padding:4px 0;background:none;border:0;min-height:32px}#filter svg{width:16px}
#tiles{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));grid-auto-rows:minmax(97px,1fr);flex:1;gap:10px}#tiles:empty{display:none}
@media(min-width:570px){body:not(.fit) #tiles{grid-template-columns:repeat(auto-fill,minmax(208px,1fr))}}
#tiles:not(:empty){align-content:start}body:not(.fit) #tiles{flex:0 0 auto;grid-auto-rows:minmax(clamp(94px,11.5dvh,117px),auto)}
.s3{--c:#c0ccdb;--rgb:170,180,200;--flat:#afbac8}
.s0{--c:#ff7883;--rgb:255,84,101;--flat:#fb707b}.s1{--c:#ffce59;--rgb:255,191,56;--flat:#ffcb54}.s2{--c:#5ce1ae;--rgb:40,219,153;--flat:#55dbaa}
.card{border-radius:16px;border:1px solid rgba(var(--rgb),.31);background:linear-gradient(115deg,rgba(var(--rgb),.15),rgba(var(--rgb),.055)),#10151b;position:relative;overflow:hidden;text-align:left;display:flex;flex-direction:column;justify-content:center;align-items:stretch;padding:10px 13px 10px 16px;gap:6px;min-width:0}.card:before{content:'';position:absolute;left:0;top:17%;height:66%;width:4px;background:var(--c);border-radius:0 4px 4px 0}.cap{font-size:10px;letter-spacing:1.1px;color:#bbc1cc}.cap time{font-size:12px;letter-spacing:0;font-variant-numeric:tabular-nums;font-weight:500}.name{display:block;font-size:clamp(16px,4.6vw,20px);letter-spacing:-.55px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}.line{gap:6px;font-size:13px;font-weight:600;color:var(--c)}.line svg{width:16px;height:16px;stroke-width:2.1}

.card{width:100%;height:100%;min-height:0;font-weight:400}.cap{display:flex}.line{flex-wrap:wrap}.name{white-space:normal;overflow-wrap:anywhere;line-height:1.1}.mini{background:var(--flat);color:#10161b;font-weight:700;border-radius:11px}
nav{flex:none;padding:9px 5px max(10px,env(safe-area-inset-bottom));background:#13171f;border-top:1px solid #282d37;justify-content:space-around}nav button{font-size:11px;font-weight:550;display:grid;place-items:center;gap:6px;width:24%;height:52px;color:var(--muted);position:relative;background:none;border:0;padding:0}nav button:first-child{color:var(--gold)}nav svg{width:23px;height:23px}nav button:first-child:before{content:'';width:38px;height:3px;background:var(--gold);position:absolute;top:-10px;border-radius:0 0 4px 4px}
#tools:not(:empty){margin-top:10px}#tools button{flex:auto;min-height:48px;display:flex;align-items:center;justify-content:center;gap:9px;font-size:15px;border-radius:14px}.primary{background:var(--gold);color:#16140c;border-color:transparent}#empty:empty,#err:empty{display:none}#empty{padding:25px 10px;color:var(--muted);text-align:center}
dialog{background:#171c25;border-color:#343b49;padding:20px;overscroll-behavior:contain}dialog::backdrop{background:#02050aba;backdrop-filter:blur(3px)}
#modal{width:min(100%,540px);margin:auto auto 0;border-radius:24px 24px 0 0;padding:12px 20px max(22px,env(safe-area-inset-bottom))}#modal[open]{animation:up .24s ease-out}#modal:before{content:'';display:block;width:40px;height:4px;border-radius:5px;background:#454b57;margin:0 auto 17px}#title{font-size:23px;flex:1;letter-spacing:-.5px}#body button{min-height:46px;border-radius:13px}#body p{color:#c6cedb}#err{color:#ff9da6;margin-top:10px}
.tile{display:grid;gap:6px;background:rgba(var(--rgb),.09);border-radius:14px;padding:14px}.tile h3{color:var(--c);font-size:17px}.tile h3 svg{margin-right:8px}.tile p{font-size:14px}#body .send{background:#59e2ad;color:#10271f}
#urgent,#finish{text-align:center;border-radius:24px;padding:30px 20px 20px;border:1px solid #9c6037;background:radial-gradient(ellipse at 50% 0%,#4a2d1f,transparent 72%),#1c191b;--signal:#ffb05c}
#urgent b,#finish b{color:var(--signal);font-size:12px;letter-spacing:1px}dialog:not(#modal) h2{font-size:29px;margin:11px 0}dialog:not(#modal) p{font-size:17px;margin:10px 0}dialog:not(#modal) button{width:100%;background:var(--signal);min-height:52px;color:#151711;font-size:16px;margin-top:10px}
.mark{width:75px;height:75px;border-radius:50%;display:grid;place-items:center;background:var(--signal);color:#271605;margin:4px auto 26px}.mark svg{width:38px;height:38px}#finish{background:linear-gradient(#17392f,#121e20);border-color:#30735f;--signal:#5ce1ae}
#urgent[open] .mark,.asking svg{animation:pulse 2s infinite;border-radius:50%}.flash{animation:lit .7s ease-out}
@keyframes lit{from{box-shadow:inset 0 0 0 2px var(--c),0 0 15px rgba(var(--rgb),.3)}}@keyframes up{from{transform:translateY(25px);opacity:0}}@keyframes fade{from{opacity:0}}@keyframes pulse{50%{box-shadow:0 0 0 13px #ffae5218,0 0 0 25px #ffae5209}}
.fit nav,.fit #caption,.fit #progress,.fit #date,.monitor #tools,.monitor #switch,.monitor #more,.monitor #audioBtn,.locked #full,.locked #link{display:none}
.fit #more{display:grid}.fit main{padding:0 9px max(8px,env(safe-area-inset-bottom));overflow:hidden}.fit .head{padding:8px 0}.fit h1{font-size:23px}.fit header{height:55px}.fit #health{margin:0 0 6px;font-size:11px}
.fit #tiles{gap:5px}.fit #tiles .mini{min-height:0}.fit #tools button{min-height:38px;padding:7px}.fit #tools:not(:empty){margin-top:7px}.fit #tools{flex-wrap:nowrap}.fit .toggle button{width:37px}.fit .toggle #more{height:34px}
.locked #view{width:auto;padding:0 9px}.locked #tiles{pointer-events:none}
#offline{flex:none}#alerts button{min-height:34px;padding:6px 9px}#alerts>div{font-size:13px;padding:8px 10px}
#alerts .asking{background:#332919;color:#ffdd85}#tools:empty{display:none}
@media(max-height:865px){header{height:55px}.head{padding:11px 0}#progress{padding:11px 12px 6px}#bar{margin:9px 0 4px}#caption{padding:6px 0}#tiles{gap:8px}.card{gap:4px;padding:7px 10px 7px 14px}nav{padding:5px 4px max(6px,env(safe-area-inset-bottom))}nav button:first-child:before{top:-6px}}
@media(max-height:790px){h1{font-size:25px}.head{padding:7px 0}#health{margin:0 0 6px;font-size:11px}body:not(.fit) #tiles{grid-auto-rows:minmax(83px,auto)}.card{gap:3px}.name{font-size:17px}#tools button{min-height:42px;padding:7px}}
@media(max-width:365px){main{padding:0 9px 9px}.head{gap:2px}.toggle button{width:35px}#date{font-size:9px}#stats button{font-size:11px}.buttons{gap:6px}#link{font-size:0;gap:0}header{padding:0 10px}.name{font-size:16px}#progress{padding:9px 10px 4px}.line{font-size:12px}.cap{font-size:9px}#brand{font-size:18px}.fit #tools button{font-size:12px}.fit #health{font-size:10px}}
@media(max-height:605px){.fit header{height:45px}.fit .head{padding:3px 0}.fit #health{margin:0 0 3px}.fit #tiles{gap:3px}.fit #tools button{font-size:12px;min-height:32px;padding:4px}.fit #alerts>div{font-size:11px;margin:0}.fit #alerts{max-height:17dvh}.fit #tools:not(:empty){margin-top:3px}}
@media(max-height:440px){.fit header{position:absolute;background:transparent;z-index:1;right:4px;border:0;padding:0}.fit #brand,.fit #date,.fit #link{display:none}.fit .head{justify-content:start;gap:15px}.fit h1{font-size:17px}.fit #health{font-size:10px}.fit #alerts{max-height:15dvh}}
@media(prefers-reduced-motion:reduce){*{animation:none!important;transition:none!important}}
#tools:not(:empty){margin:0;padding:4px 16px 10px;flex:none}.fit #tools:not(:empty){padding:0 9px max(7px,env(safe-area-inset-bottom));margin:0}
@media(min-height:866px){body:not(.fit) #tiles{grid-auto-rows:minmax(10.85dvh,auto)}}
@media(min-height:791px) and (max-height:865px){body:not(.fit) #tiles{grid-auto-rows:minmax(10.65dvh,auto)}}
@media(max-height:790px){body:not(.fit) #tiles{grid-auto-rows:minmax(79px,auto)}}
@media(max-width:365px){#tools:not(:empty){padding:0 9px 7px}}
#tools button{min-width:0}.fit #tools button{flex:1;padding:4px}.fit #tools .primary:only-child{flex:auto}
@media(max-height:440px){.fit #tools:not(:empty){padding-bottom:2px}}
#alerts .asking svg{width:18px;height:18px}#stats{gap:4px}#stats button{flex-wrap:wrap}
#notice{pointer-events:none;bottom:80px}.fit #notice{bottom:65px}

#tiles article{min-width:0}#tiles .card.flash .line svg{animation:stamp .36s ease-out}@keyframes stamp{from{transform:scale(.7)}60%{transform:scale(1.2)}to{transform:scale(1)}}
@media(prefers-reduced-motion:reduce){*{animation:none!important;transition:none!important}}
/* Listówka na małym ekranie. Wysokość uwzględnia obszar udostępniony przez WebView. */
.pocket header{position:static;height:52px;padding:0 8px;gap:4px;background:#10141a}
.pocket #brand,.pocket #date,.pocket #caption,.pocket #progress .row>b{display:none}
.pocket .head{padding:0;gap:3px;flex:1;flex-wrap:nowrap}
.pocket h1{font-size:clamp(16px,5.3vw,21px);margin:0;letter-spacing:-.7px}
.pocket .buttons{gap:3px}
.pocket:not(.locked) #link,.pocket .buttons button{width:39px;height:40px;padding:0;justify-content:center;gap:0;font-size:0}
.pocket:not(.locked) #link{display:flex;width:33px}
.pocket .toggle{border-radius:13px;gap:2px;padding:2px}
.pocket:not(.locked) .toggle button,.pocket #more{width:38px;height:37px;min-height:0}
.pocket main{padding:0 8px 6px}
.pocket #health{margin:0;line-height:1.2;padding:6px 0;font-size:11px;text-align:center}
.pocket #progress{padding:2px 11px 1px;border-radius:14px;margin-bottom:7px}
.pocket #progress .row{flex-direction:row-reverse}
.pocket #filter{min-height:30px;font-size:12px}
.pocket #bar{margin:1px 0}.pocket #bar i{height:5px}
.pocket #stats button{font-size:12px;min-height:30px}
.pocket #stats b{font-size:15px}
.pocket:not(.fit) #tiles{gap:6px;grid-auto-rows:minmax(73px,auto)}
.pocket .card{padding:6px 8px 6px 12px;gap:3px;border-radius:13px}
.pocket .cap{font-size:10px}.pocket .name{font-size:17px}
.pocket .line{font-size:12px}.pocket .line svg{width:15px;height:15px}
.pocket #tools:not(:empty){padding:0 8px max(6px,env(safe-area-inset-bottom))}
.pocket #tools .primary{min-height:47px;font-size:16px}
.pocket nav{padding:2px 3px max(3px,env(safe-area-inset-bottom))}
.pocket nav button{height:48px;gap:2px}.pocket nav button:first-child:before{top:-3px}
.pocket.fit #tiles{gap:4px}.pocket .mini{border-radius:9px;letter-spacing:-.25px}
.pocket .mini span{line-height:1.1}
.pocket dialog::backdrop{backdrop-filter:none;background:#02050ace}
.pocket #alerts>div{padding:5px 8px;font-size:12px}
@media(max-width:345px){
 .pocket header{padding:0 5px;gap:1px}.pocket .buttons{gap:1px}
 .pocket:not(.locked) .toggle button,.pocket #more{width:34px}
 .pocket:not(.locked) #link{width:29px}
 .pocket #stats button,.pocket #health{font-size:10.5px}
 .pocket .name{font-size:16px}
}
@media(max-height:619px){
 .pocket header{height:46px}.pocket #health{padding:4px 0}
 .pocket:not(.fit) #tiles{grid-auto-rows:minmax(65px,auto);gap:4px}
 .pocket .card{gap:1px;padding:4px 7px 4px 11px}
 .pocket #progress{margin-bottom:4px}.pocket #stats button{min-height:26px}
 .pocket #tools .primary{min-height:43px}
}
@media(max-height:440px){
 .pocket header{height:44px}.pocket #health{padding:3px}
 .pocket .head{justify-content:space-between}
 .pocket #tools .primary{min-height:36px}.pocket #tools:not(:empty){padding-bottom:3px}
 .pocket.fit #tiles{gap:3px}
}
@media(min-height:580px){
 .pocket:not(.fit) #tiles.eight{flex:1 0 auto;align-content:stretch;max-height:430px}
}
</style></head>
<body>
<header>
 <div id="brand">Zwózka</div>
 <div class="buttons"><button id="link"></button><button id="audioBtn"></button><button id="switch"></button></div>
</header>
<div id="offline" hidden></div>
<main>
 <div class="row between head">
  <div><div id="date"></div><h1 id="role">Podgląd</h1></div>
  <div class="toggle"><button id="full"></button><button id="view"></button><button id="more"></button></div>
 </div>
 <div id="health"></div>
 <div id="alerts" aria-live="polite"></div>
 <section id="progress"><div class="row between"><b>Postęp zwózki</b><span id="total"></span></div><div id="bar"></div><div id="stats"></div></section>
 <div id="caption" class="row between"><b id="courseTitle">Kursy</b><button id="filter"></button></div>
 <div id="tiles"></div><div id="empty"></div>
</main>
<div class="row" id="tools"></div>
<nav><button id="home"></button><button id="chat"></button><button id="reports"></button><button id="gear"></button></nav>
<dialog id="modal"><div class="row between"><h2 id="title"></h2><button id="close" aria-label="Zamknij"></button></div><div id="body"></div><p id="err" role="alert"></p></dialog>
<dialog id="urgent" role="alertdialog"><div class="mark"></div><b>MAGAZYN · PILNE</b><h2>Dodatkowy towar</h2><p id="reason"></p><p id="urgentStatus"></p><button id="seen" class="primary">Potwierdzam odbiór alarmu</button></dialog>
<dialog id="finish"><div class="mark"></div><b>WSZYSTKIE KURSY OBSŁUŻONE</b><h2>Zwózka zakończona</h2><p>Potwierdź zakończenie zwózki u kierownika recepcji.</p><button id="understood">Rozumiem</button></dialog>
<div id="notice" hidden role="status"></div>
<script>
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

const icons={
 logo:'<rect x="4" y="4.5" width="19" height="15" rx="4" fill="currentColor" stroke="none"/><path d="M5 6l8.4 6.5L22 6M2 12h5M1 16h6" stroke="#10141a" stroke-width="1.7"/><path d="M1 10h5M1 14h4M2 18h4" stroke-width="1.35"/>',
 wifi:'<path d="M2 8q10-9 20 0M5.5 12q6.5-6 13 0M9 16q3-3 6 0"/><circle cx="12" cy="19" r="1" fill="currentColor"/>',
 audio:'<path d="M3 9h4l5-4v14l-5-4H3zM16 9q3 3 0 6M19 6q6 6 0 12"/>',mute:'<path d="M3 9h4l5-4v14l-5-4H3zM16 10l5 5m0-5-5 5"/>',
 swap:'<path d="M3 8h17l-4-4M21 16H4l4 4"/>',admin:'<circle cx="12" cy="8" r="4"/><path d="M4 21q0-7 8-7t8 7"/>',
 grid:[3,13].flatMap(x=>[3,13].map(y=>'<rect x="'+x+'" y="'+y+'" width="8" height="8" rx="2"/>')).join(''),
 mini:[3,10,17].flatMap(x=>[3,10,17].map(y=>'<rect x="'+x+'" y="'+y+'" width="4" height="4" rx=".7" fill="currentColor" stroke-width=".8"/>')).join(''),
 clock:'<circle cx="12" cy="12" r="9"/><path d="M12 7v5l3 2"/>',box:'<path d="M3 7l9-5 9 5v10l-9 5-9-5zM3 7l9 5 9-5M12 12v10M8 5l9 5"/>',
 check:'<circle cx="12" cy="12" r="9"/><path d="m8 12 3 3 5-6"/>',
 filter:'<path d="M3 7h8m5 0h5M3 17h3m5 0h10"/><circle cx="13.5" cy="7" r="2.5"/><circle cx="8.5" cy="17" r="2.5"/>',
 chat:'<path d="M5 18l-2 3V7q0-4 4-4h10q4 0 4 4v7q0 4-4 4zM8 9h8m-8 4h5"/>',
 report:'<path d="M5 4q0-2 2-2h8l5 5v13q0 2-2 2H7q-2 0-2-2zM14 3v5h5M9 17v-2m3 2v-6m3 6v-4"/>',
 more:'<path stroke-width="4" d="M5 12h.01M12 12h.01M19 12h.01"/>',cross:'<path d="M6 6l12 12M18 6 6 18"/>',arrow:'<path d="M4 12h16m-7-7 7 7-7 7"/>',warn:'<path d="M10 4q2-3 4 0l8 14q1 3-2 3H4q-3 0-2-3zM12 9v4m0 4h.01"/>',bell:'<path d="M4 17q2-3 2-8a6 6 0 0112 0q0 5 2 8zM10 21h4"/>'
}
function icon(key){
 const node=document.createElementNS('http://www.w3.org/2000/svg','svg');
 node.setAttribute('viewBox','0 0 24 24');node.setAttribute('aria-hidden','true');
 node.innerHTML=icons[key];return node;
}
function iconButton(id,key,label,show=false){
 const b=$(id);b.replaceChildren(icon(key));b.title=label;b.setAttribute('aria-label',label);
 if(show)b.append(label);
}

const body=$('body'),modal=$('modal');
let noticeTimer,ctx,sound=true,alarmTimer=0,unlockTimer,watchId=0,watchVer=0,previousWarning='',lastPeer='';
function el(p,tag,text='',cls=''){const n=document.createElement(tag);n.className=cls;n.textContent=text;p.append(n);return n}
function btn(p,text,fn,cls=''){const b=el(p,'button',text,cls);b.type='button';b.onclick=()=>{if(!busy)fn()};return b}
function field(p,title,value='',type='text'){
 const lb=el(p,'label',title),n=el(lb,type==='area'?'textarea':'input');if(type!=='area')n.type=type;
 n.value=value;return n;
}
function select(p,title,options,value){
 const l=el(p,'label',title),n=el(l,'select');for(const [v,k] of options)el(n,'option',k).value=v;
 n.value=value;return n;
}
function tell(s){$('notice').textContent=s;$('notice').hidden=false;clearTimeout(noticeTimer);noticeTimer=setTimeout(()=>$('notice').hidden=true,5500)}
function fail(s){if(modal.open)$('err').textContent=s;else tell(s)}
function openBox(title,id=0){watchId=id;watchVer=board.rows.find(c=>c.id===id)?.ver;$('title').textContent=title;$('err').textContent='';body.replaceChildren();if(!modal.open)modal.showModal();modal.scrollTop=0}
function close(){modal.close();watchId=0}
$('close').onclick=close;
modal.onclose=()=>{if(!modal.open){body.replaceChildren();watchId=0}};
function confirmBox(title,message,yes,fn){
 openBox(title);el(body,'p',message);btn(body,yes,fn,'primary');btn(body,'Anuluj',close)
}
function login(){
 openBox('Logowanie do magazynu');
 const f=el(body,'form'),user=field(f,'Login','magazyn'),pw=field(f,'Hasło','','password');
 user.autocomplete='username';pw.autocomplete='current-password';
 const submit=el(f,'button','Zaloguj','primary');submit.type='submit';
 btn(f,'Anuluj',close);
 f.onsubmit=e=>{e.preventDefault();perform(async()=>{
   const token=await api('login',{user:user.value,password:pw.value,time:localTime()},20000);
   if(!f.isConnected||!modal.open)return;
   auth=token;history.replaceState(null,'','/admin');filter=-1;
 })};
}
$('switch').onclick=()=>isM()?perform(async()=>{await api('logout');auth=read('device','');history.replaceState(null,'','/view');filter=-1}):login();
function pair(){
 openBox('Połącz Listówkę');el(body,'p','Na telefonie magazynu wybierz Więcej → Parowanie. Kod jest ważny 2 minuty.');
 const n=field(body,'Kod jednorazowy');n.inputMode='numeric';n.maxLength=6;
 btn(body,'Połącz',()=>perform(async()=>{auth=await api('pair',{code:n.value.trim()});if(!put('device',auth))tell('Telefon nie zapamiętał parowania.')}),'primary')
}
function sounding(){return sound&&ctx?.state==='running'}
function beep(){
 if(!sounding())return;
 const o=ctx.createOscillator(),g=ctx.createGain();g.gain.value=.11;o.frequency.value=880;o.connect(g).connect(ctx.destination);o.start();o.stop(ctx.currentTime+.32);
 navigator.vibrate?.(250)
}
function refreshSound(){
 const b=$('audioBtn');if(!b)return;
 iconButton('audioBtn',sounding()?'audio':'mute',sounding()?'Wycisz dźwięk':'Włącz dźwięk');
 b.className=sounding()?'':sound?'slow':'bad';
 b.title=sounding()?'Wycisz do ponownego otwarcia':sound?'Dotknij ekranu, aby przeglądarka odblokowała audio':'Włącz powiadomienia';
}
function startSound(){
 if(!sound)return;
 try{
   if(!ctx||ctx.state==='closed'){
     const Audio=window.AudioContext||window.webkitAudioContext;
     if(!Audio)return;
     ctx=new Audio();
     ctx.onstatechange=refreshSound;
   }
   if(ctx.state!=='running')ctx.resume().then(refreshSound).catch(refreshSound);
   refreshSound();
 }catch{refreshSound()}
}
function unlockSound(e){
 if(!sound||sounding()||e.target.closest?.('#audioBtn,#soundTest'))return;
 startSound();
}
function audioToggle(){
 if(sounding()){sound=false;refreshSound();return}
 sound=true;startSound();
 if(!ctx)return fail('Dźwięk jest niedostępny w tej przeglądarce.');
 ctx.resume().then(()=>{refreshSound();beep()}).catch(()=>fail('Przeglądarka zablokowała dźwięk.'));
}
function health(){
 iconButton('link','wifi',online?'ESP32':'Offline',true);$('link').className=online?'':'bad';
 const l=isM()?2:0,a=peer[l],who=isM()?'Listówka':'Magazyn';
 const msg=a<0?'brak kontaktu':(a>=prefs.lost?'offline · ':a>5?'opóźnienie · ':'online · ')+a+' s temu',bad=a<0||a>=prefs.lost;
 $('health').className=!online||bad?'bad':a>5?'slow':'';
 $('health').textContent=online?who+' • '+msg+' · '+(peer[l+1]&&!bad?'dźwięk wł.':'dźwięk ? / wył.')+' · '+(now?hm(now):'brak czasu'):'Brak łączności z ESP32';
 if(online&&lastPeer!==who+bad){connection(who+(bad?' niedostępny':' aktywny'));lastPeer=who+bad}
 const warn=!online?'Offline • ostatni widok, dane mogą być nieaktualne':issue||(!now?'Magazyn musi zsynchronizować zegar w menu Więcej':Math.abs(now-localTime())>60?'Zegary różnią się o ponad minutę':'');
 $('offline').hidden=!warn;$('offline').textContent=warn;
 document.body.classList.toggle('disconnected',!online);
 $('seen').disabled=busy||!online||!now;
 $('urgentStatus').textContent=online?'Skontaktuj się z magazynem.':'Brak sieci. Potwierdź po połączeniu.';
}
function lockScreen(){
 locked=true;close();render();
 const b=$('view');b.onpointerdown=()=>{unlockTimer=setTimeout(()=>{locked=false;b.onpointerdown=null;b.onpointerup=null;render();tell('Odblokowano')},1300)};
 b.onpointerup=b.onpointercancel=b.onpointerleave=()=>clearTimeout(unlockTimer)
}
function views(){
 if(locked)return;
 openBox('Widok tablicy');
 ['Pełny','Uproszczony','Monitor','Harmonogram','Statystyki'].forEach((n,i)=>btn(body,n,()=>{
   if(i===4)return summary(board);
   close();switchView(i)
 },mode===i?'green':''));
 btn(body,'Zablokuj dotyk',lockScreen);
}
$('view').onclick=views;
$('gear').onclick=()=>menu();
function panic(){
 openBox('Dodatkowy towar');
 el(body,'p','Wybór źródła tworzy dodatkowy żółty kurs i wysyła alarm do Listówki.');
 btn(body,'Znaleziono worki listowe',()=>change('found'),'warn');
 btn(body,'Dostawa z masówki',()=>change('bulk'),'warn')
}
function messages(){
 openBox('Komunikaty');
 const opts=isM()?['Już wysyłam','Za 5 minut','Za 10 minut','Brak materiału','Oczekuję na kurs','Przygotowuję materiał','Przewidywane opóźnienie','Proszę o kontakt']:['Potrzebujemy towaru','Mamy jeszcze materiał','Towar odebrany','Brakuje części materiału','Proszę o kontakt','Wstrzymajcie dostawy'];
 const list=el(body,'div','','row');for(const n of opts)btn(list,n,()=>change('msg',null,n));
 for(const m of [...board.messages].reverse())el(body,'p',hm(m.t)+' · '+roleNames[m.who]+' • '+m.note+(m.read?' ✓ '+hm(m.read):''),'box')
}
function banner(text,cls=''){
 const box=el($('alerts'),'div','','row between '+cls);el(box,'b',text);return box;
}
function alerts(){
 $('alerts').replaceChildren();
 const a=board.rows.find(c=>c.id===board.alarm);
 if(a&&isL()&&online){
   $('finish').close();
   $('reason').textContent=a.name+' • dodatkowa dostawa oczekuje na wysłanie.';
   if(!$('urgent').open){close();$('urgent').showModal();beep()}
 }else if($('urgent').open)$('urgent').close();
 if(a&&isM()){
   const b=banner('Alarm • czekam na potwierdzenie Listówki','warn');
   if(!locked)btn(b,'Odwołaj',()=>confirmBox('Odwołać alarm?',a.name,'Odwołaj alarm',()=>change('revoke',a)))
 }
 if(board.done){
   const b=banner(board.closed?'✓ Zwózka zamknięta • potwierdzono u kierownika recepcji':'✓ Zwózka dobiegła końca. Potwierdź u kierownika recepcji.','green');
   if(isM()&&!board.closed&&!locked)btn(b,'Potwierdzono u kierownika',()=>confirmBox('Zamknięcie zwózki','Czy zakończenie zostało już potwierdzone u kierownika recepcji?','Tak, zamknij zwózkę',()=>change('close')),'green')
 }
 if(isM()&&!a&&board.rows.some(c=>c.extra&&c.s===1&&c.seen))banner('Listówka potwierdziła alarm • wyślij dodatkowy towar');
 const m=board.messages.at(-1);
 if(m&&!board.closed){
   const b=banner(roleNames[m.who]+' · '+hm(m.t)+' • '+m.note+(m.read?' ✓ '+hm(m.read):''));
   if(m.who!==role&&!m.read&&role!=='O'&&!locked)btn(b,'Odczytano',()=>change('read',{id:m.seq}))
   if(isM()&&!locked&&m.who==='L'&&m.note==='Potrzebujemy towaru'){if(!m.read){b.classList.add('asking');b.prepend(icon('bell'))}btn(b,'Odpowiedz',messages,'primary')}
 }
 const req=board.rows.filter(c=>c.q===1);
 if(req.length&&isM()){
   const b=banner('Prośby o towar • '+req.length+' · '+req[0].name,'asking');b.prepend(icon('bell'));
   if(!locked)btn(b,'Otwórz',()=>detail(req[0]),'primary')
 }
 el($('alerts'),'div','','warn').id='reminder';$('reminder').hidden=true;
}
$('urgent').oncancel=e=>e.preventDefault();
$('seen').onclick=()=>change('seen',board.rows.find(c=>c.id===board.alarm));
function overdue(c){return !c.s&&c.plan&&now&&(c.tol??prefs.delay)&&now>=c.plan+(c.tol??prefs.delay)*60}
function reminders(){
 let list=[];
 if(!online||!now||board.closed||!$('reminder'))return;
 for(const c of board.rows){
   if(overdue(c))list.push((prefs.severe&&now>=c.plan+prefs.severe*60?'Pilne • ':'')+c.name+' spóźnia się '+Math.floor((now-c.plan)/60)+' min');
   if(c.s===1&&prefs.stock&&c.arrived&&now-c.arrived>=prefs.stock*60)list.push('Długo na magazynie • '+c.name);
   if(c.q===1&&prefs.ask&&now-c.asked>=prefs.ask*60)list.push('Prośba oczekuje • '+c.name);
   if(c.q===2&&prefs.ack&&now-(c.ack||c.asked)>=prefs.ack*60)list.push('Oczekuje na wysyłkę • '+c.name);
   if(c.id===board.alarm&&prefs.alarm&&now-c.arrived>=prefs.alarm)list.unshift('Alarm bez potwierdzenia. Skontaktuj się z Listówką.');
 }
 const r=$('reminder');r.hidden=!list.length;
 r.textContent=(list[0]||'')+(list.length>1?' • +'+(list.length-1):'');
 r.onclick=()=>{if(!locked){openBox('Przypomnienia');for(const x of list)el(body,'p',x,'box')}};
 if(isM()&&list.length&&previousWarning!==list[0])beep();previousWarning=list[0]||'';
 document.querySelectorAll('[data-course]').forEach(n=>n.classList.toggle('late',!!overdue(board.rows.find(c=>c.id===+n.dataset.course))))
}
function controls(p,c){
 if(role==='O'||board.closed||!online||locked||board.alarm===c.id)return;
 const act=(label,op,cl='')=>btn(p,label,()=>change(op,c),cl);
 if(isM()){
   if(c.q===1)act('Przyjmuję prośbę','ack','primary');
   if(c.s===0)act('Przyjechał','arrive','primary');
   if(c.s===1)act('Wysłano na Listówkę','send','send');
   if((c.s===1&&!c.extra||c.s===2)&&!c.got)btn(p,c.s===1?'↶ Cofnij przyjazd':'↶ Cofnij wysyłkę',()=>confirmBox('Cofnąć operację?',c.name+' • aktywna prośba zostanie wycofana.','Cofnij',()=>change('undo',c)));
 }else{
   if(c.s===1&&!c.q)act('Poproś o towar','ask','primary');
   if(board.receipt&&c.s===2&&!c.got)act('Odebrano','got');
 }
}
function detail(c){
 if(locked)return;
 openBox(c.name,c.id);
 const d=el(body,'div','','tile s'+c.s);el(d,'h3',describe(c)).prepend(icon(signs[c.s]));
 for(const [n,t] of [['Plan',c.plan],['Przyjazd',c.arrived],['Prośba',c.asked],['Przyjęcie',c.ack],['Wysłano',c.sent],['Odebrano',c.got]])if(t)el(d,'p',n+' · '+iso(t));
 if(c.tol!=null)el(d,'small','Tolerancja • '+c.tol+' min');
 if(c.memo||c.reason)el(d,'p',c.reason||c.memo);
 controls(body,c);
 if(isM()&&!board.closed&&c.id!==board.alarm){
   btn(body,'Edytuj kurs',()=>edit(c));
   if(c.s<2)btn(body,'Anuluj kurs',()=>{
     openBox('Przyczyna anulowania',c.id);
     for(const reason of ['Kurs odwołany','Kurs nie przyjedzie','Brak materiału listowego','Przekazano inną drogą','Dodano omyłkowo'])btn(body,reason,()=>change('cancel',c,reason));
   },'warn');
   if(c.s===3)btn(body,'Przywróć kurs',()=>change('restore',c))
 }
}
function edit(c){
 openBox(c?'Edycja kursu':'Nowy kurs',c?.id);
 const name=field(body,'Nazwa kursu',c?.name||''),plan=field(body,'Planowany przyjazd',iso(c?.plan).slice(0,16).replace(' ','T'),'datetime-local'),prio=select(body,'Priorytet',[[0,'Zwykły'],[1,'Pilny']],c?.prio||0),memo=field(body,'Uwagi',c?.memo||'');
 const tolerance=field(body,'Tolerancja w min • puste = ustawienie telefonu',c?.tol??'','number');tolerance.min=0;tolerance.max=180;
 btn(body,'Zapisz',()=>{
   if(!tolerance.reportValidity())return;
   if(!name.value.trim())return fail('Podaj nazwę');
   const t=plan.value?Date.parse(plan.value+'Z')/1000:0;
   change(c?'edit':'add',c,[t,prio.value,...(tolerance.value?['@'+tolerance.value]:[]),memo.value].join('|'),name.value.trim())
 },'primary')
}
function grid(w,h,n,gap=5){
 let best=-1,cols=1,rows=n;
 for(let c=1;c<=n;c++){
   const r=Math.ceil(n/c),x=(w-gap*(c-1))/c,y=(h-gap*(r-1))/r;
   const score=Math.min(x/1.58,y)*Math.sqrt(n/(c*r));
   if(score>best){best=score;cols=c;rows=r}
 }
 return {cols,rows};
}
function fit(){
 const box=$('tiles'),n=box.children.length;
 if(!(mode===1||mode===2)||!n)return;
 const pocket=document.body.classList.contains('pocket');
 const gap=pocket?parseFloat(getComputedStyle(box).columnGap):5;
 const {cols,rows}=grid(box.clientWidth,box.clientHeight,n,gap);
 box.style.setProperty('--cols',cols);box.style.setProperty('--rows',rows);
 const cell=box.firstElementChild;
 const width=cell.clientWidth-(pocket?9:5),height=cell.clientHeight-(pocket?7:5);
 const ctx=fit.ctx??=document.createElement('canvas').getContext('2d');
 for(const b of box.children){
   const span=b.firstElementChild;
   let size=pocket?Math.max(10,Math.floor(Math.min(28,height/1.18,width/5.5))):Math.max(10,Math.min(26,Math.floor(height/1.15),Math.floor(width/7)));
   for(;size>10;size--){
     ctx.font='700 '+size+'px Arial';
     const text=span.textContent;
     if(ctx.measureText(text).width<=width)break;
     if(pocket&&height>=size*2.2&&text.split(/[ -]/).length>=2){
       const cut=Array.from(text.matchAll(/[ -]/g),m=>m.index+1);
       if(cut.some(i=>ctx.measureText(text.slice(0,i).trim()).width<=width&&ctx.measureText(text.slice(i)).width<=width))break;
     }
     if(height>=size*2.2&&text.split(' ').length===2&&text.split(' ').every(word=>ctx.measureText(word).width<=width))break;
   }
   b.style.fontSize=size+'px';
   span.style.webkitLineClamp=Math.max(1,Math.floor((height+1)/(size*1.1)));
 }
}
function render(){
 if(watchId&&modal.open&&(!online||!board.rows.some(c=>c.id===watchId&&c.ver===watchVer)||board.closed)){close();tell('Dane się zmieniły. Sprawdź kurs.')}
 applyLayout();
 const compact=mode===1||mode===2;
 document.body.classList.toggle('fit',compact);document.body.classList.toggle('monitor',mode===2||locked);
 document.body.classList.toggle('oled',prefs.oled);$('tiles').style.filter='brightness('+prefs.brightness+'%)';
 navigation(compact);tools();alerts();health();progress();drawCards(compact);
 reminders();fit();completion()
}
new ResizeObserver(fit).observe($('tiles'));window.addEventListener('resize',fit);

const signs=['clock','box','check','cross'], shortState=['Oczekuje','W magazynie','Wysłano','Anulowano'];
const courseLabel=c=>c.got||c.q?describe(c):shortState[c.s];
$('brand').prepend(icon('logo'));
$('urgent').querySelector('.mark').append(icon('warn'));
$('finish').querySelector('.mark').append(icon('check'));
$('understood').onclick=()=>$('finish').close();
$('audioBtn').onclick=audioToggle;
$('link').onclick=()=>{
 if(locked)return;
 openBox('Łączność • RC10.6');
 el(body,'p',online?'ESP32 · '+latency+' ms':'ESP32 · offline');
 el(body,'p',$('health').textContent);
 el(body,'p',sounding()?'Dźwięk tego telefonu włączony':'Dźwięk tego telefonu nieaktywny');
 for(const line of connections.slice(-10).reverse())el(body,'small',line)
};
$('full').onclick=()=>switchView(0);
$('more').onclick=menu;
$('home').onclick=()=>switchView(0);
$('chat').onclick=()=>role==='O'?pair():!shift||board.closed?activityLog():messages();
$('reports').onclick=()=>isM()?(shift?reports(board,shift,raw):archives()):activityLog();
$('filter').onclick=()=>{
 openBox('Filtruj kursy');
 ['Wszystkie',...shortState].forEach((label,i)=>btn(body,label,()=>{filter=i-1;close();render()},filter===i-1?'green':''))
};
function switchView(i){
 if(locked)return;
 mode=i;filter=-1;if(!isL())put('mode',mode);render();document.querySelector('main').scrollTop=0
}
function activityLog(){
 openBox('Historia zwózki');
 if(!board.events.length)return el(body,'p','Brak zdarzeń do wyświetlenia.');
 let offset=board.events.length;
 function more(){
   const min=Math.max(0,offset-40);
   while(offset>min){
     const e=board.events[--offset];
     const row=el(body,'div','','box');
     el(row,'small',iso(e.t)+' · '+(roleNames[e.who]||e.who));
     el(row,'b',[actions[e.op]||e.op,e.name,e.op==='msg'?e.note:''].filter(Boolean).join(' · '))
   }
   if(offset){const next=btn(body,'Starsze zdarzenia',()=>{next.remove();more()})}
 }
 more()
}
function navigation(compact){
 document.body.classList.toggle('locked',locked);
 $('date').textContent=new Date((now||localTime())*1000).toLocaleDateString('pl-PL',{weekday:'long',day:'numeric',month:'short',year:'numeric',timeZone:'UTC'});
 $('role').textContent=roleNames[role];
 iconButton('switch',isM()?'swap':'admin',isM()?'Listówka':'Admin');
 iconButton('full','grid','Pełny widok');
 iconButton('more','more','Więcej');
 iconButton('close','cross','Zamknij');
 iconButton('home','grid','Tablica',true);
 iconButton('chat','chat','Wiadomości',true);
 iconButton('reports',isM()?'report':'clock',isM()?'Raporty':'Historia',true);
 iconButton('gear','more','Więcej',true);
 $('full').classList.toggle('on',!compact);
 $('view').classList.toggle('on',compact);
 if(locked){$('view').textContent='Przytrzymaj 🔒';$('view').setAttribute('aria-label','Przytrzymaj, aby odblokować');$('view').onclick=null}
 else{iconButton('view','mini',compact?'Widoki i blokada':'Uproszczony');$('view').onclick=compact?views:()=>switchView(1)}
 refreshSound()
}
function progress(){
 const totals=states.map((_,j)=>board.rows.filter(c=>c.s===j).length);
 $('stats').replaceChildren();$('bar').replaceChildren();
 $('progress').hidden=!board.rows.length;
 $('total').textContent=totals[2]+' z '+(board.rows.length-totals[3])+' wysłano';
 for(const j of [2,1,0,3]){
   if(!totals[j]&&j===3)continue;
   if(totals[j]&&j!==3)el($('bar'),'i','','s'+j).style.flex=totals[j];
   const b=btn($('stats'),'',()=>{filter=filter===j?-1:j;render()},'s'+j+(filter===j?' active':''));
   el(b,'b',totals[j]);b.append(['Brak','Magazyn','Wysłano','Anul.'][j])
 }
 $('courseTitle').textContent=mode===3?'Harmonogram':'Kursy';
 $('courseTitle').title=board.title;
 iconButton('filter','filter',filter<0?'Wszystkie':shortState[filter],true)
}
function tools(){
 const t=$('tools');t.replaceChildren();
 if(locked||mode===2)return;
 if(role==='O')btn(t,'Połącz Listówkę',pair,'primary');
 if(isL()&&shift&&!board.closed&&!board.alarm&&!board.done){
   const b=btn(t,'Poproś o towar',()=>confirmBox('Prośba o towar','Magazyn otrzyma prośbę o kolejną partię towaru.','Poproś o towar',()=>change('msg',null,'Potrzebujemy towaru')),'primary');
   b.prepend(icon('bell'))
 }
 if(isM()){
   if(board.done)btn(t,'⚠ PANIC',panic,'warn');
   if(shift&&board.closed)btn(t,'Wszystkie na czerwono',dailyReset,'primary');
   if(!shift||board.closed)btn(t,'Nowa zmiana',()=>startForm(),'primary')
 }
}
let announced='',lastShift='',previousStates=new Map();
function completion(){
 if(!board.done||board.closed||!online||board.alarm||role==='O'){
   $('finish').close();if(!board.done)announced='';return
 }
 if(announced!==shift&&!locked&&!modal.open&&!$('urgent').open&&shift){
   announced=shift;$('finish').showModal()
 }
}
function drawCards(compact){
 const list=$('tiles');list.replaceChildren();
 const rows=board.rows.filter(c=>compact||filter<0||c.s===filter);
 list.classList.toggle('eight',rows.length===7||rows.length===8);
 if(mode===3)rows.sort((a,b)=>(a.plan||Infinity)-(b.plan||Infinity));
 for(const c of rows){
   const cls='s'+c.s+(c.q===1?' pending':'');
   let b;
   if(compact){
     b=btn(list,'',()=>detail(c),'mini '+cls);
     el(b,'span',c.name+(c.got?' ✓':'')+(c.prio?' !':''))
   }else{
     const card=el(list,'article');
     b=btn(card,'',()=>detail(c),'card '+cls);
     const cap=el(b,'span',(c.prio?'! ':'')+'Kurs '+String(board.rows.indexOf(c)+1).padStart(2,'0'),'cap');
     el(cap,'time',c.plan?hm(c.plan):'');
     el(b,'b',c.name,'name');
     const line=el(b,'span',courseLabel(c),'line');line.prepend(icon(c.q?'bell':signs[c.s]));
     if(mode===3)el(b,'small',[c.arrived?'Przyjazd '+hm(c.arrived):'',c.sent?'Wysłano '+hm(c.sent):'',c.reason||c.memo].filter(Boolean).join(' · '))
   }
   b.dataset.course=c.id;b.setAttribute('aria-label',c.name+' · '+describe(c));
   if(lastShift===shift&&previousStates.has(c.id)&&previousStates.get(c.id)!==c.s)b.classList.add('flash')
 }
 lastShift=shift;previousStates=new Map(board.rows.map(c=>[c.id,c.s]));
 $('empty').textContent=rows.length?'':!shift?'Brak aktywnej zwózki. '+(isM()?'Wybierz „Nowa zmiana”.':'Magazyn rozpoczyna zmianę.'):'Brak kursów w tym widoku.'
}

// Keep one set of controls and listeners when resizing or switching roles.
const narrowScreen=matchMedia('(max-width: 380px) and (max-height: 800px), (max-width: 430px) and (max-height: 740px), (orientation: landscape) and (max-height: 390px)');
function applyLayout(){
 const small=isL()&&(prefs.listLayout==='small'||(prefs.listLayout!=='normal'&&narrowScreen.matches));
 if(small===document.body.classList.contains('pocket'))return;
 document.body.classList.toggle('pocket',small);
 const head=document.querySelector('.head');
 if(small){
   document.querySelector('header').prepend(head);
   document.querySelector('#progress .row').append($('filter'))
 }else{
   document.querySelector('main').prepend(head);
   $('caption').append($('filter'))
 }
}
narrowScreen.addEventListener('change',()=>{applyLayout();fit()});

function save(name,txt,type='text/plain;charset=utf-8'){
 if(window.Android?.save){
   const reader=new FileReader();
   reader.onload=()=>Android.save(name,reader.result.split(',')[1]);
   reader.onerror=()=>fail('Błąd odczytu pliku');
   reader.readAsDataURL(new Blob([txt],{type}));return
 }
 const a=el(document.body,'a');a.href=URL.createObjectURL(new Blob([txt],{type}));a.download=name;a.click();a.remove();setTimeout(()=>URL.revokeObjectURL(a.href),60000)
}
function csv(rows){
 const quote=x=>{let v=String(x??'');if(/^[\s]*[=+@-]/.test(v))v="'"+v;return '"'+v.replaceAll('"','""')+'"'};
 return '\uFEFF'+rows.map(r=>r.map(quote).join(';')).join('\r\n')+'\r\n'
}
function metrics(b){
 const sent=b.rows.filter(c=>c.s===2);
 const avg=xs=>xs.length?Math.round(xs.reduce((s,x)=>s+x,0)/xs.length)+' s':'—';
 let times=[],a={};for(const e of b.events){if(e.op==='ask')a[e.id]=e.t;if(e.op==='ack'&&a[e.id])times.push(e.t-a[e.id])}
 const stays=sent.filter(c=>c.arrived&&c.sent>=c.arrived).map(c=>c.sent-c.arrived);
 const finish=b.closed?b.events.filter(e=>e.op==='close').at(-1).t:0;
 const transport=sent.filter(c=>c.got&&c.sent&&c.got>=c.sent).map(c=>c.got-c.sent);
 return [['Rozpoczęcie',iso(b.started)],['Czas do zamknięcia',finish?Math.floor((finish-b.started)/60)+' min':'—'],['Średni transport do odbioru',avg(transport)],['Zamknięcie',b.closed?iso(b.events.filter(e=>e.op==='close').at(-1).t):'Otwarte'],
 ['Kursy',b.rows.length],['Wysłane',sent.length],['Odebrane',b.rows.filter(c=>c.got).length],['Anulowane',b.rows.filter(c=>c.s===3).length],['Po terminie',b.rows.filter(c=>c.arrived>c.plan&&c.plan).length],['Dodatkowe',b.rows.filter(c=>c.extra).length],['Prośby',b.events.filter(e=>e.op==='ask').length],['Alarmy',b.events.filter(e=>['found','bulk'].includes(e.op)).length],['Średnia reakcja na przyjęte prośby',avg(times)],['Średni pobyt na magazynie',avg(stays)],['Najdłuższy pobyt',stays.length?Math.max(...stays)+' s':'—']];
}
function summary(b){
 openBox('Statystyki • '+b.title);
 for(const [n,v] of metrics(b)){const r=el(body,'div','','row between');el(r,'span',n);el(r,'b',v)}
}
function tables(b,id){
 return [[['Zwózka',b.title,'ZW-'+id],...metrics(b)],
 [['ID','Kurs','Plan','Przyjazd','Wysłano','Odebrano','Stan','Uwagi','Opóźnienie (min)','Transport (s)'],...b.rows.map(c=>[c.id,c.name,iso(c.plan),iso(c.arrived),iso(c.sent),iso(c.got),describe(c),c.reason||c.memo,c.arrived&&c.plan?Math.max(0,Math.floor((c.arrived-c.plan)/60)):'',c.got&&c.sent?c.got-c.sent:''])],
 [['Lp.','Data lokalna','Stanowisko','ID','Kurs','Czynność','Przed','Po','Szczegóły'],...b.events.map(e=>[e.seq,iso(e.t),roleNames[e.who],e.id,e.name,actions[e.op],e.before,e.after,e.op==='edit'?e.old+' → '+e.name+' '+e.note:e.note])]]
}
function reportHTML(t){
 const esc=v=>String(v).replaceAll('&','&amp;').replaceAll('<','&lt;').replaceAll('>','&gt;');
 return '<!doctype html><html lang="pl"><meta charset="utf-8"><title>Raport zwózki</title><style>body{font:14px system-ui;color:#152839;margin:3%}table{border-collapse:collapse;width:100%;margin-bottom:22px}td,th{border:1px solid #b6c6d3;text-align:left;padding:5px;overflow-wrap:anywhere}th{background:#dae7ee}tr{break-inside:avoid}@page{size:A4 landscape;margin:12mm}@media print{body{font-size:10px}}</style><h1>Raport zwózki</h1>'+t.map((rows,i)=>'<h2>'+['Podsumowanie','Kursy','Historia operacji'][i]+'</h2><table>'+rows.map((r,j)=>{const tag=j?'td':'th';return '<tr>'+r.map(v=>'<'+tag+'>'+esc(v)+'</'+tag+'>').join('')+'</tr>'}).join('')+'</table>').join('')+'</html>'
}
// ZIP, metoda STORE. Dane powstają lokalnie na telefonie.
function zipFiles(files){
 const pieces=[],central=[];let offset=0,count=0;
 const w=n=>[n&255,(n>>>8)&255],d=n=>[...w(n),...w(n>>>16)],u=xs=>Uint8Array.from(xs);
 for(const [name,txt] of Object.entries(files)){
  const b=enc.encode(txt),n=enc.encode(name),common=[...w(20),...w(0),...w(0),...w(0),...w(33),...d(crc(txt)),...d(b.length),...d(b.length),...w(n.length),...w(0)];
  const h=u([...d(0x04034b50),...common,...n]);pieces.push(h,b);
  central.push(u([...d(0x02014b50),...w(20),...common,...w(0),...w(0),...w(0),...d(0),...d(offset),...n]));offset+=h.length+b.length;count++;
 }
 return new Blob([...pieces,...central,u([...d(0x06054b50),...w(0),...w(0),...w(count),...w(count),...d(central.reduce((s,b)=>s+b.length,0)),...d(offset),...w(0)])])
}
function reports(b,id,text){
 openBox('Raport • ZW-'+id);
 el(body,'p',b.title+' · '+b.seq+' zdarzeń · '+(b.closed?'zamknięta':id===shift?'otwarta':'bez potwierdzenia zamknięcia'));
 const t=tables(b,id),base=iso(b.started).slice(0,10)+'_Zwozka_'+iso(b.started).slice(11).replaceAll(':','-')+'_'+id;
 el(body,'small','Data rozpoczęcia • '+iso(b.started));
 const data={'raport.csv':csv(t.flatMap(x=>[...x,[]])),'raport.html':reportHTML(t).replace('<title>Raport zwózki</title>','<title>'+base+'</title>'),'kopia.json':JSON.stringify({version:5,id,raw:text})};
 btn(body,'Pobierz CSV',()=>save(base+'.csv',data['raport.csv'],'text/csv;charset=utf-8'),'primary');
 btn(body,'Pobierz HTML',()=>save(base+'.html',data['raport.html'],'text/html;charset=utf-8'));
 btn(body,'Drukuj / zapisz jako PDF',()=>{
   if(window.Android?.printReport)return Android.printReport(base,data['raport.html']);
   const w=window.open('','_blank');if(!w)return fail('Zezwól na okno wydruku lub otwórz pobrany HTML.');
   w.document.write(data['raport.html']);w.document.close();w.focus();w.print()
 });
 btn(body,'Kopia JSON',()=>save(base+'.json',data['kopia.json'],'application/json'));
 btn(body,'Pobierz ZIP • CSV, HTML, JSON',()=>save(base+'.zip',zipFiles(Object.fromEntries(Object.entries(data).map(([k,v])=>[base+'.'+k.split('.').pop(),v]))),'application/zip'));
 btn(body,'Statystyki',()=>summary(b));
}
async function archives(skip=0){
 if(typeof skip!=='number')skip=0;
 openBox('Archiwum zwózek');
 try{
   const text=await api('archive',{skip});
   if($('title').textContent!=='Archiwum zwózek')return;
   const items=text.trim().split('\n').filter(Boolean).map(s=>s.split('\t')).sort((a,b)=>+b[2]-a[2]);
   if(skip)btn(body,'Poprzednie',()=>archives(skip-40));
   if(items.length===40)btn(body,'Następne',()=>archives(skip+40));
   if(!items.length)el(body,'p','Archiwum jest puste.');
   for(const [id,size,t,name] of items){
     const r=el(body,'div','','box stack');el(r,'b',name);el(r,'small',iso(+t)+' • '+id+' • '+size+' B');
     btn(r,'Otwórz raport',async()=>{try{const data=await api('log',{shift:id},30000);reports(parseLog(data),id,data)}catch(e){fail(e.message)}});
     if(id!==shift)btn(r,'Usuń po wykonaniu kopii',()=>{
       openBox('Usuwanie archiwum');
       const n=field(body,'Sprawdź kopię, następnie wpisz '+id);
       btn(body,'Usuń trwale',()=>perform(()=>api('remove',{id,confirm:n.value.trim()})),'warn')
     })
   }
 }catch(e){fail(e.message)}
}
function picker(p,label,accept,fn){
 const n=field(p,label,'','file');n.accept=accept;
 n.onchange=async()=>{try{if(n.files[0]){ensure(n.files[0].size<2000000,'Plik jest za duży');await fn(await n.files[0].text())}}catch(e){fail(e.message)}};
}
function backup(){
 openBox('Kopie i przenoszenie');
 btn(body,'Zapisz szablony i preferencje',()=>save('Ustawienia.json',JSON.stringify({version:5,templates:read('templates',[]),prefs}),'application/json'));
 picker(body,'Wczytaj szablony i preferencje','.json',text=>{
   const v=JSON.parse(text);ensure(v.version===5&&Array.isArray(v.templates)&&v.templates.every(t=>typeof t.name==='string'&&typeof t.text==='string')&&v.prefs,'Nieznany plik');
   confirmBox('Zastąpić ustawienia telefonu?','Bieżące szablony zostaną zastąpione.','Przywróć',()=>{
     put('templates',v.templates);put('prefs',v.prefs);location.reload()
   })
 });
 picker(body,'Otwórz kopię raportu JSON','.json',text=>{
   const v=JSON.parse(text);ensure(v.version===5&&/^[a-f0-9]{8}$/.test(v.id)&&typeof v.raw==='string','Nieznana kopia');
   const b=parseLog(v.raw);
   openBox('Odzyskana kopia');btn(body,'Otwórz raport',()=>reports(b,v.id,v.raw));
   btn(body,'Przywróć do archiwum ESP32',()=>perform(async()=>{
     const size=enc.encode(v.raw).length;
     const token=await api('uploadStart',{size});
     let offset=0,chunk='';
     const flush=async()=>{await api('uploadChunk',{token,offset,chunk});offset+=enc.encode(chunk).length;chunk='';$('err').textContent='Odzyskiwanie '+Math.round(offset*100/size)+'%'};
     for(const ch of v.raw){chunk+=ch;if(chunk.length>=840)await flush()}
     if(chunk)await flush();await api('uploadEnd',{token},30000);tell('Przywrócono oddzielną kopię w archiwum.')
   }));
   btn(body,'Odtwórz plan jako szablon',()=>startForm(planOf(b)));
 });
}
function planOf(b){return b.rows.filter(c=>!c.extra).map(c=>[c.name,c.plan?hm(c.plan):'',c.prio,(c.tol!=null?'@'+c.tol+'|':'')+c.memo].map(v=>String(v).replaceAll(';',',')).join(';')).join('\n')}
function planRows(text){
 const rows=text.replace(/^\uFEFF/,'').split(/\r?\n/).filter(x=>x.trim()).map((line,i)=>{
   const [name,time='',pr='0',...memo]=line.split(';').map(s=>s.trim());
   ensure(name&&enc.encode(name).length<=100&&!line.includes('\t')&&(!time||/^([01]\d|2[0-3]):[0-5]\d$/.test(time))&&['','0','1'].includes(pr),'Sprawdź wiersz '+(i+1));
   ensure(enc.encode(memo.join(';')).length<=180,'Zbyt długa uwaga');
   return {name,time,pr:+pr,memo:memo.join(';')}
 });
 ensure(rows.length<=50&&new Set(rows.map(c=>c.name)).size===rows.length,'Do 50 różnych nazw');return rows
}
function startForm(source){
 openBox('Nowa zwózka • szablony');
 const templates=read('templates',[]),day=new Date().getDay();
 const pick=select(body,'Plan na tym telefonie',[['-1','Bieżąca lista'],...templates.map((t,i)=>[i,t.name])],templates.findIndex(t=>t.day===day));
 const name=field(body,'Nazwa zmiany',iso(localTime()).slice(0,10)+' • Zwózka');
 const dayPick=select(body,'Domyślny dzień tygodnia',[[-1,'Bez przypisania'],...['Niedziela','Poniedziałek','Wtorek','Środa','Czwartek','Piątek','Sobota'].map((n,i)=>[i,n])],-1);
 const plan=field(body,'Kolejność według wierszy • kurs;HH:MM;priorytet 0/1;uwaga','','area');
 plan.placeholder='Gliwice;18:30;1;Pilny\nBytom;19:00;0;\nZabrze';
 const load=()=>{const t=templates[+pick.value];plan.value=t?.text??planOf(board);dayPick.value=t?.day??-1;if(t)name.value=t.name};pick.onchange=load;load();if(source!==undefined)plan.value=source;
 const r=el(body,'div','','row');
 function move(delta){
   const index=plan.value.slice(0,plan.selectionStart).split('\n').length-1;
   const lines=plan.value.split('\n'),next=index+delta;
   if(next<0||next>=lines.length)return;
   [lines[index],lines[next]]=[lines[next],lines[index]];plan.value=lines.join('\n');
   const pos=lines.slice(0,next).reduce((n,l)=>n+l.length+1,0);plan.focus();plan.setSelectionRange(pos,pos+lines[next].length)
 }
 btn(r,'↑ Kurs',()=>move(-1));btn(r,'↓ Kurs',()=>move(1));
 btn(r,'Usuń szablon',()=>{if(+pick.value<0)return fail('Wybierz szablon');const i=+pick.value;confirmBox('Usunąć szablon?',templates[i].name,'Usuń',()=>{put('templates',templates.filter((_,j)=>i!==j));startForm()})});
 btn(r,'Zapisz na telefonie',()=>{try{
   planRows(plan.value);const n=name.value.trim();ensure(n,'Podaj nazwę');
   let list=templates.filter(t=>t.name!==n);if(+dayPick.value>=0)list.forEach(t=>{if(t.day===+dayPick.value)t.day=-1});
   list.push({name:n,text:plan.value,day:+dayPick.value});ensure(put('templates',list),'Brak pamięci telefonu');tell('Zapisano na telefonie');startForm(plan.value);body.querySelector('select').value=list.length-1;body.querySelector('select').onchange()
 }catch(e){fail(e.message)}});
 btn(r,'CSV planu',()=>{try{planRows(plan.value);save('Plan.csv','\uFEFF'+plan.value.replace(/^[=+@-]/gm,m=>"'"+m),'text/csv')}catch(e){fail(e.message)}});
 picker(body,'Import CSV planu bez nagłówka','.csv,.txt',s=>{planRows(s);plan.value=s});
 const receipt=select(body,'Wymagaj odbioru na Listówce',[[0,'Nie'],[1,'Tak']],+board.receipt);
 btn(body,'Ustaw jako domyślny na ESP32',()=>{try{chooseStandard({receipt:+receipt.value,rows:planRows(plan.value)})}catch(e){fail(e.message)}});
 btn(body,'Wczytaj domyślny z ESP32',async()=>{try{
   const p=await standardGet();ensure(p,'Nie zapisano jeszcze szablonu domyślnego.');
   ensure(!p.rows.some(c=>c.name.includes(';')),'Nazwy zawierają średnik. Użyj przycisku Wszystkie na czerwono.');
   plan.value=p.rows.map(c=>[c.name,c.time,c.pr,c.memo].join(';')).join('\n');receipt.value=p.receipt;pick.value=-1;dayPick.value=-1;
 }catch(e){fail(e.message)}});
 el(body,'small','Pierwszy niepusty plan przy starcie zostanie zapisany na ESP32, jeśli nie ma jeszcze domyślnego.');
 el(body,'small','Godziny wcześniejsze o ponad 8 godzin od startu przechodzą na kolejny dzień. Edytuj datę kursu, jeśli potrzeba.');
 if(board.closed||!shift)btn(body,'Rozpocznij zwózkę',()=>perform(async()=>{
   ensure(now&&online,'Zsynchronizuj zegar');
   const rows=planRows(plan.value),text=dailyText(rows,now);
   ensure(name.value.trim()&&enc.encode(name.value.trim()).length<=100,'Podaj nazwę zmiany do 100 bajtów.');
   if(rows.length&&!(await standardGet()))await standardPut({receipt:+receipt.value,rows});
   await api('start',{shift,boot,ver:board.seq,name:name.value.trim(),plan:text,receipt:receipt.value},25000)
 }),'primary');
 if(!shift)btn(body,'Przenieś bieżące stany RC4',()=>confirmBox('Import RC4','Historia RC4 pozostanie w starej pamięci. Zaimportować nazwy, stany, czasy i alarm?','Importuj',()=>perform(()=>api('start',{shift:'',boot,ver:board.seq,name:'Import RC4',legacy:1},25000))));
}

function currentStandard(){
 return {receipt:+board.receipt,rows:board.rows.filter(c=>!c.extra).map(c=>({
   name:c.name,time:c.plan?hm(c.plan):'',pr:c.prio||0,memo:(c.tol!=null?'@'+c.tol+'|':'')+(c.memo||'')
 }))};
}
function checkedPlan(p){
 ensure(p&&[0,1].includes(p.receipt)&&Array.isArray(p.rows)&&p.rows.length&&p.rows.length<=50,'Szablon wymaga od 1 do 50 zwykłych kursów.');
 for(const c of p.rows){
  ensure(typeof c.name==='string'&&c.name.trim()&&enc.encode(c.name).length<=100&&typeof c.memo==='string'&&enc.encode(c.memo).length<=200&&!/[\x00-\x1f\x7f]/.test(c.name+c.memo)&&[0,1].includes(c.pr)&&typeof c.time==='string'&&(!c.time||/^([01]\d|2[0-3]):[0-5]\d$/.test(c.time)),'Sprawdź nazwy, godziny i uwagi szablonu.');
 }
 ensure(new Set(p.rows.map(c=>c.name)).size===p.rows.length,'Nazwy kursów muszą być różne.');
 return p;
}
function dailyText(rows,time){
 return rows.map(c=>{
  let t=c.time?Date.parse(iso(time).slice(0,10)+'T'+c.time+':00Z')/1000:0;
  if(t&&t<time-28800)t+=86400;
  return c.name+'\t'+[t,c.pr,c.memo].join('|')
 }).join('\n')
}
async function standardGet(){
 const text=await api('standard');return text?checkedPlan(JSON.parse(text)):null
}
async function standardPut(p){
 const data=JSON.stringify(checkedPlan(p));ensure(enc.encode(data).length<=20000,'Szablon jest za duży.');
 await api('saveStandard',{data},20000)
}
function chooseStandard(p){
 try{checkedPlan(p)}catch(e){return fail(e.message)}
 confirmBox('Ustawić szablon domyślny?',p.rows.length+' kursów. Plan na ESP32 zastąpi poprzedni. Bieżące kolory pozostaną bez zmian.','Zapisz na ESP32',()=>perform(async()=>{await standardPut(p);tell('Zapisano domyślny szablon na ESP32.')}))
}
async function dailyReset(){
 openBox('Nowa zwózka • czerwone kafelki');
 const snapshot={shift,boot,ver:board.seq};
 const key=el(body,'p','Odczytuję domyślny plan…');
 try{
   const saved=await standardGet();
   if(!key.isConnected||!modal.open)return;
   key.remove();
   const cur=currentStandard();
   if(!saved&&!cur.rows.length){el(body,'p','Brak zwykłych kursów. Utwórz plan i zapisz go jako domyślny.');btn(body,'Utwórz szablon',()=>startForm());return}
   const opts=[];
   if(saved)opts.push(['default','Domyślny z ESP32']);
   if(cur.rows.length)opts.push(['current','Bieżące kursy bez PANIC']);
   const source=select(body,'Źródło planu',opts,opts[0][0]);
   const preview=el(body,'p','','box');
   const show=()=>{
     const p=source.value==='default'?saved:cur;
     preview.textContent=p.rows.length+' kursów • odbiór '+(p.receipt?'wymagany':'opcjonalny')+' • '+p.rows.map(c=>c.name).join(', ');
   };source.onchange=show;show();
   if(!saved)el(body,'p','Ta lista zostanie zapisana na ESP32 jako domyślna.');
   el(body,'p','Nowy raport zacznie się od zera. Stary zostanie w archiwum. Wszystkie kursy, również wcześniej anulowane, zaczną na czerwono.');
   const name=field(body,'Nazwa zmiany',iso(now||localTime()).slice(0,10)+' • Zwózka');
   const force=!!shift&&!board.closed;
   const code=force?field(body,'Zmiana jest otwarta. Aby ją przerwać bez potwierdzenia u kierownika, wpisz RESET'):null;
   const go=btn(body,'Rozpocznij na czerwono',()=>perform(async()=>{
     ensure(!force||code.value.trim()==='RESET','Wpisz RESET, aby przerwać otwartą zmianę.');
     ensure(online&&now&&healthy,'Sprawdź łączność, pamięć i zegar.');
     ensure(!board.alarm,'Najpierw obsłuż alarm PANIC.');
     ensure(snapshot.shift===shift&&snapshot.ver===board.seq&&snapshot.boot===boot,'Dane zmieniły się. Otwórz okno ponownie.');
     ensure(name.value.trim()&&enc.encode(name.value.trim()).length<=100,'Podaj nazwę do 100 bajtów.');
     const p=checkedPlan(source.value==='default'?saved:cur);
     if(!saved)await standardPut(p);
     await api('start',{...snapshot,reset:force?'RESET':'',receipt:p.receipt,name:name.value.trim(),plan:dailyText(p.rows,now)},25000);
     filter=-1;tell('Rozpoczęto nową zwózkę. Wszystkie kursy są czerwone.')
   }),'primary');
   if(board.alarm){go.disabled=true;el(body,'p','Najpierw obsłuż alarm PANIC.','bad')}
 }catch(e){fail(e.message)}
}

let installOffer=null;
const standalone=()=>matchMedia('(display-mode: standalone)').matches||navigator.standalone===true;
window.addEventListener('beforeinstallprompt',event=>{
 event.preventDefault();installOffer=event;
 if(modal.open&&$('title').textContent==='Instalacja na telefonie')installBox();
});
window.addEventListener('appinstalled',()=>{installOffer=null;close();tell('Zainstalowano aplikację Zwózka.')});
function installBox(){
 openBox('Instalacja na telefonie');
 if(location.protocol==='file:'){el(body,'p','To demo. Otwórz panel ESP32 na telefonie albo uruchom lokalny wariant PWA z paczki.');return}
 if(standalone()){el(body,'p','Zwózka działa w osobnym oknie aplikacji.');return}
 if(installOffer)btn(body,'Zainstaluj aplikację',async()=>{
   const prompt=installOffer;installOffer=null;
   try{await prompt.prompt();const result=await prompt.userChoice;if(result.outcome==='accepted')close();else installBox()}
   catch{installBox()}
 },'primary');
 if(!isSecureContext){
   el(body,'h3','Skrót na ekranie głównym');
   el(body,'p','W Chrome otwórz menu ⋮ i wybierz dodanie do ekranu głównego lub utworzenie skrótu. Nazwij go Zwózka.');
   el(body,'h3','Pełna instalacja PWA na Androidzie');
   el(body,'p','Bezpośredni adres HTTP ESP32 nie spełnia wymogów instalacji. Uruchom Kursy-PWA.py na telefonie zgodnie z instrukcją, potem otwórz http://127.0.0.1:8765/view w Chrome.');
 }else{
   el(body,'p','Android • otwórz menu ⋮ przeglądarki Chrome, wybierz instalację lub dodanie do ekranu głównego, następnie „Zainstaluj”.');
   el(body,'p','Jeśli opcja jest niedostępna, wróć po chwili do tego menu lub sprawdź, czy Zwózka jest już zainstalowana.');
 }
 el(body,'p','iPhone • w Safari wybierz Udostępnij → Do ekranu początkowego. Dostępne opcje zależą od wersji systemu.');
 el(body,'small','Aktualne stany i powiadomienia wymagają połączenia z ESP32 i widocznej strony. W wariancie lokalnym pozostaw uruchomiony także program na telefonie.');
}
if(isSecureContext&&location.protocol!=='file:'&&'serviceWorker' in navigator)
 navigator.serviceWorker.register('/sw.js',{scope:'/',updateViaCache:'none'}).catch(()=>tell('Nie udało się przygotować trybu offline.'));

function menu(){
 openBox('Opcje • '+roleNames[role]);
 el(body,'small','Zwózka RC10.6 · '+(board.title||'Brak aktywnej zwózki')+(shift?' · ZW-'+shift:''));
 if(isM()&&shift&&!board.closed&&!board.alarm)btn(body,'+ Kurs',()=>edit(),'primary');
 if(isM()&&board.done)btn(body,'⚠ PANIC',panic,'warn');
 if(shift&&role!=='O'&&!board.closed)btn(body,'Wiadomości',messages);
 if(shift&&isM())btn(body,'Raport',()=>reports(board,shift,raw));
 if(shift)btn(body,'Historia zwózki',activityLog);
 btn(body,'Instalacja na telefonie',installBox,'primary');
 btn(body,'Widoki i blokada dotyku',views);
 btn(body,'Wyświetlanie i przypomnienia',preferences);
 btn(body,'Statystyki zmiany',()=>summary(board));
 if(isM()){
   btn(body,'Parowanie Listówki',pairing,'primary');
   btn(body,'Nowa zwózka • wszystkie na czerwono',dailyReset,'primary');
   if(board.rows.length)btn(body,'Ustaw bieżącą listę jako domyślną',()=>chooseStandard(currentStandard()));
   btn(body,'Harmonogramy i szablony',()=>startForm());
   btn(body,'Archiwum zwózek',archives);
   btn(body,'Kopie i przenoszenie',backup);
   btn(body,'Diagnostyka ESP32',diagnostics);
   if(shift&&!board.closed)btn(body,'Test łączności z Listówką',()=>change('msg',null,'TEST • proszę potwierdzić odbiór'));
   btn(body,'Synchronizuj zegar • '+iso(localTime()),()=>perform(()=>api('time',{time:localTime()})));
   btn(body,'Ustawienia ESP32',config);
 }else if(role==='O')btn(body,'Połącz Listówkę',pair);
 btn(body,'Test dźwięku i wibracji',async()=>{
   if(!sounding())await audioToggle();else beep();
   if(sounding())tell('Sprawdź głośność multimediów');
 }).id='soundTest';
 btn(body,'Zapisz log łączności',()=>save('Lacznosc.txt',connections.join('\n')));
 btn(body,'Usuń lokalny podgląd',()=>{put('cache',null);put('connections',[]);connections=[];tell('Wyczyszczono. Kolejne zmiany zapiszą nową kopię.')});
}
function preferences(){
 openBox('Opcje tego telefonu');
 const oled=select(body,'Czerń OLED',[[0,'Wyłączona'],[1,'Włączona']],+prefs.oled);
 const drift=select(body,'Drobne przesuwanie siatki',[[0,'Wyłączone'],[1,'Włączone']],+prefs.drift);
 const layout=select(body,'Układ Listówki', [['auto','Automatyczny'],['small','Mały ekran · Redmi 7A'],['normal','Standardowy']],prefs.listLayout||'auto');
 el(body,'small','Zmiana dotyczy tylko Listówki na tym telefonie. Obszar panelu '+innerWidth+' × '+innerHeight+' px.');
 const fields={};
 el(body,'small','Przypomnienia podano w minutach, chyba że opis mówi inaczej. Wartość 0 wyłącza przypomnienie.');
 for(const [k,label,min,max] of [['brightness','Jasność kafelków (%)',45,100],['refresh','Odświeżanie (sekundy)',1,5],['lost','Brak kontaktu (sekundy)',10,120],['delay','Opóźnienie kursu',0,180],['severe','Pilne opóźnienie',0,360],['stock','Pobyt na magazynie',0,720],['ask','Prośba bez odpowiedzi',0,90],['ack','Przyjęta prośba bez wysyłki',0,120],['alarm','Alarm bez odpowiedzi (sekundy)',0,600]]){
   const f=field(body,label,prefs[k],'number');f.min=min;f.max=max;f.required=true;fields[k]=f;
 }
 btn(body,'Zapisz',()=>{
   for(const f of Object.values(fields))if(!f.reportValidity())return;
   for(const k in fields)prefs[k]=+fields[k].value;
   prefs.listLayout=layout.value;applyLayout();prefs.oled=!!+oled.value;prefs.drift=!!+drift.value;put('prefs',prefs);close();render();
 },'primary')
}
function pairing(){
 openBox('Parowanie Listówki');
 el(body,'p','Na Listówce otwórz „Połącz Listówkę”. Wpisz kod z tego ekranu. Nowe parowanie zastąpi dotychczasowy telefon.');
 const out=el(body,'h2','','box');
 btn(body,'Pokaż kod na 2 minuty',async()=>{try{out.textContent=await api('code');setTimeout(()=>out.textContent='Kod wygasł',120000)}catch(e){fail(e.message)}},'primary');
 btn(body,'Odłącz Listówkę',()=>confirmBox('Unieważnić dostęp?','Do ponownego parowania wymagany będzie nowy kod.','Odłącz',()=>perform(()=>api('unpair'))),'warn')
}
async function diagnostics(){
 openBox('Diagnostyka ESP32');
 try{
   const d=(await api('diag')).split('\t');if(!modal.open||$('title').textContent!=='Diagnostyka ESP32')return;
   const info=[['Wydanie','2.0 RC10.6 • '+d[12]],['Czas pracy',Math.floor(d[10]/3600)+' h '+Math.floor(d[10]%3600/60)+' min'],['Czas serwera',iso(now)||'Brak'],['Uruchomienia',d[13]],['Kod resetu ESP-IDF',d[11]],['Radio','CH '+d[3]+' · '+(d[4]||'?')+' MHz'],['Urządzenia Wi-Fi',d[5]],['Sparowana Listówka',+d[14]?'Tak':'Nie'],['Wolna RAM / minimum',d[6]+' / '+d[7]+' B'],['LittleFS',d[8]+' / '+d[9]+' B'],['Wolne miejsce',(+d[9]-d[8])+' B'],['Ostatnia odpowiedź',latency+' ms'],['Identyfikator startu',boot],['Zdarzenia',board.seq],['Pamięć',issue||(healthy?'OK':'Sprawdź zapis')]];
   for(const [key,value] of info){const r=el(body,'div','','row between');el(r,'small',key);el(r,'b',value)}
   btn(body,'Pobierz diagnostykę',()=>save('Diagnostyka.txt',info.map(x=>x.join(' — ')).concat(connections).join('\n')));
   btn(body,'Odśwież',diagnostics);
   for(const [kind,label] of [['backup','Ostatnia migawka'],['active','Surowy dziennik']])btn(body,label,async()=>{
     try{const text=await api('rescue',{kind},30000);
       try{parseLog(text);save(kind+'.json',JSON.stringify({version:5,id:kind==='backup'?'00000000':shift,raw:text}),'application/json')}
       catch{save(kind+'.log',text);fail('Uszkodzony zapis. Pobrano surowy plik do analizy.')}
     }catch(e){fail(e.message)}
   });
   btn(body,'Restart ESP32',()=>confirmBox('Uruchomić ponownie?','Oba telefony stracą na chwilę połączenie. Po restarcie zaloguj się, aby ustawić zegar.','Restart',()=>perform(async()=>{await api('restart');auth='';tell('Restart ESP32')})),'warn')
 }catch(e){fail(e.message)}
}
async function config(){
 openBox('Ustawienia ESP32');
 try{
   const [u,ch,bw]= (await api('diag')).split('\t');
   if(!modal.open||$('title').textContent!=='Ustawienia ESP32')return;
   const user=field(body,'Login',u),channel=select(body,'Kanał Wi-Fi',Array.from({length:11},(_,i)=>[i+1,'CH '+(i+1)]),ch),width=select(body,'Szerokość',[[20,'20 MHz'],[40,'40 MHz']],bw);
   const password=field(body,'Aktualne hasło','','password'),newpass=field(body,'Nowe hasło • puste pozostawia aktualne','','password'),repeat=field(body,'Powtórz nowe hasło','','password');
   el(body,'p','Po zapisie oba telefony trzeba połączyć ponownie.');
   btn(body,'Zapisz i zrestartuj',()=>perform(async()=>{
     ensure(newpass.value===repeat.value,'Hasła różnią się');
     await api('config',{user:user.value,password:password.value,newpass:newpass.value,channel:channel.value,width:width.value},25000);
     auth='';tell('Ustawienia zapisane. Trwa restart.')
   }),'primary')
 }catch(e){fail(e.message)}
}
function init(){
 startSound();
 document.addEventListener('click',unlockSound,true);
 document.addEventListener('keydown',unlockSound,true);
 try{const cache=read('cache',null);if(cache?.raw){board=parseLog(cache.raw);raw=cache.raw;shift=cache.shift}}catch{}
 render();sync();
 const run=async()=>{await sync();setTimeout(run,Math.max(1,Math.min(5,Number(prefs.refresh)||2))*1000)};
 setTimeout(run,2000);
 setInterval(()=>{if(online&&!document.hidden&&((isL()&&(board.alarm||(!board.closed&&board.messages.at(-1)?.note.startsWith('TEST •')&&!board.messages.at(-1).read)))||(isM()&&board.rows.some(c=>c.q===1))||(role!=='O'&&board.messages.at(-1)?.note==='Potrzebujemy towaru'&&isM()&&!board.messages.at(-1).read&&!board.closed)))beep()},3000);
 setInterval(()=>{$('tiles').style.transform=prefs.drift?'translateY('+((Math.floor(Date.now()/60000)%3)-1)+'px)':''},60000);
 let wake;
 async function visible(){if(!document.hidden){sync();if(sound)startSound();try{if(!wake||wake.released)wake=await navigator.wakeLock?.request('screen')}catch{}}}
 document.addEventListener('visibilitychange',visible);document.addEventListener('click',visible,{once:true});
 window.addEventListener('online',sync);
}
init();

</script></body></html>
)ZW5";

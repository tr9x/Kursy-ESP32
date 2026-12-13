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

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

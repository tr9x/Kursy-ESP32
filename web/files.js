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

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

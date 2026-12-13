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

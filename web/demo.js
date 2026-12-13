// Local demonstration only. No requests to a board.
const demoData={};let demoId='de000001',demoMode='L',demoClock=localTime(),demoBusy=false;
auth='demo-list';mode=1;
function demoAppend(id,op,name='',note='',who=demoMode,t=localTime()){
 const b=parseLog(demoData[demoId]);const seq=b.seq+1;
 if(['found','bulk','add'].includes(op))id=seq;
 if(op==='found')name='Znalezione worki #'+id;
 if(op==='bulk')name='Masówka #'+id;
 if(!name)name=b.rows.find(c=>c.id===id)?.name||'';
 demoData[demoId]+=record([seq,t,who,op,id,name,note,'demo'+seq]);
}
demoData[demoId]='';
demoAppend(0,'start','Nocna • demonstracja','0','M',demoClock-3600);
['Katowice 01','Gliwice 12','Bytom 07','Ruda Śląska','Zabrze 04','Chorzów'].forEach((n,i)=>demoAppend(0,'add',n,[demoClock-2700+i*730,0,''].join('|'),'M',demoClock-3500+i));
for(const id of [2,3,4,5])demoAppend(id,'arrive','','','M',demoClock-2400+(id-2)*730);
for(const id of [2,3])demoAppend(id,'send','','','M',demoClock-1000+(id-2)*730);
const demoInfo=el(document.body,'span','DEMO · BEZ ESP32','brand');
const demoBar=el(document.body,'div','','row');
demoBar.style.cssText='padding:4px 8px;background:#172531;justify-content:center;flex:none';
document.body.prepend(demoBar);demoBar.append(demoInfo);
function demoSwitch(r){close();demoMode=r;auth='demo-'+r;filter=-1;sync()}
for(const r of ['M','L','O'])btn(demoBar,roleNames[r],()=>demoSwitch(r)).style.cssText='padding:4px;font-size:12px;min-height:27px';
$('switch').onclick=()=>demoSwitch(isM()?'L':'M');
history.replaceState=()=>{};
const demoConfig=()=>{openBox('Ustawienia • symulacja');el(body,'p','Konfiguracja sieci i haseł jest dostępna na płytce. Demo nie wymaga wpisywania haseł.')};
config=demoConfig;
async function api(cmd,args={}){
 const b=parseLog(demoData[demoId]);
 if(cmd==='standard')return read('demoStandard','');
 if(cmd==='saveStandard'){put('demoStandard',args.data);return 'OK'}
 if(cmd==='beat')return [demoMode,'demo',demoId,b.seq,localTime(),1,1,1,1,1,'',b.events.at(-1).t].join('\t');
 if(cmd==='log')return new TextDecoder().decode(enc.encode(demoData[args.shift]).slice(+args.offset||0));
 if(cmd==='login'||cmd==='pair'){demoMode=cmd==='login'?'M':'L';return 'demo-'+demoMode}
 if(cmd==='rescue')return demoData[demoId];
 if(cmd==='archive')return Object.entries(demoData).map(([id,s])=>[id,s.length,parseLog(s).started,parseLog(s).title].join('\t')).join('\n');
 if(cmd==='diag')return ['magazyn',1,20,1,20,2,176000,143000,10240,1441792,7200,1,'ESP32 DEMO',1,1].join('\t');
 if(cmd==='code')return '123456';
 if(cmd==='start'){
   if(args.legacy)throw Error('Import RC4 wymaga płytki');
   demoId=uid().slice(0,8);demoData[demoId]='';demoAppend(0,'start',args.name,args.receipt);
   if(args.plan)for(const l of args.plan.split('\n')){const [n,note]=l.split('\t');demoAppend(0,'add',n,note)}
 }else if(cmd==='change'){
   const c=b.rows.find(x=>x.id===args.id);
   if(b.alarm&&b.alarm===args.id&&!['seen','revoke'].includes(args.op))throw Error('Najpierw potwierdź alarm');
   demoAppend(args.id,args.op,args.name,args.note);
 }else if(cmd==='remove')delete demoData[args.id];
 else if(['restart','config','unpair','uploadStart'].includes(cmd))throw Error('Opcja dostępna na ESP32. Nie wpisuj prawdziwych haseł w demo.');
 return 'OK';
}

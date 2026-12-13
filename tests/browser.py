"""Offline UI integration test with real C++ reducer and a simulated HTTP adapter."""
from pathlib import Path
import io,base64,os,subprocess,zipfile,tempfile,time
from playwright.sync_api import sync_playwright
from urllib.parse import parse_qsl
root=Path(__file__).resolve().parents[1]
html=(root/'Kursy/Panel.h').read_text().split('R"ZW5(')[1].split(')ZW5";')[0]
apk=os.getenv('TEST_APK')
if apk:
 with zipfile.ZipFile(apk) as bundle:html=bundle.read('assets/index.html').decode()
 assert html==(root/'Android/assets/index.html').read_text()
tmp=tempfile.TemporaryDirectory()
binpath=tmp.name+'/engine'
subprocess.run(['g++','-std=c++17',str(root/'tests/engine.cpp'),'-o',binpath],check=True)
subprocess.run([binpath],check=True)
proc=subprocess.Popen([binpath,'pipe'],stdin=subprocess.PIPE,stdout=subprocess.PIPE,text=True)
log=[]
offline=False
standard=""
def event(who,op,id=0,name='',note=''):
 proc.stdin.write('\t'.join(map(str,[int(time.time()),who,op,id,name,note]))+'\n');proc.stdin.flush()
 line=proc.stdout.readline()
 assert line and not line.startswith('!'),(line,who,op,id)
 log.append(line)
def serve(r):
 global standard
 if not r.request.url.endswith('/api'):return r.fulfill(content_type='text/html',body=html)
 if offline:return r.abort()
 d=dict(parse_qsl(r.request.post_data,keep_blank_values=True))
 role={'mag':'M','list':'L'}.get(r.request.headers.get('x-session'),'O')
 def send(x='OK',status=200):return r.fulfill(body=str(x),status=status,content_type='text/plain; charset=utf-8')
 cmd=d['cmd']
 if cmd=='beat':return send('\t'.join(map(str,[role,'boot','ab123456' if log else '',len(log),int(time.time()),1,1,1,1,1,'',0])))
 if cmd=='log':return send(''.join(log).encode()[int(d.get('offset',0)):].decode())
 if cmd=='login':return send('mag') if d['password']=='test' else send('Błędny login lub hasło',403)
 if cmd=='pair':return send('list') if d['code']=='123456' else send('Błędny kod',403)
 if cmd=='code':return send('123456')
 if cmd=='standard':return send(standard)
 if cmd=='saveStandard':standard=d['data'];return send()
 if cmd=='start':
  event('M','start',0,d['name'],d['receipt'])
  for row in d['plan'].splitlines():
   n,note=row.split('\t');event('M','add',0,n,note)
  return send()
 if cmd=='change':
  event(role,d['op'],d['id'],('Worki #'+str(len(log)+1)) if d['op'] in ('found','bulk') else d['name'],d['note']);return send()
 return send()
errors=[]
with sync_playwright() as p:
 b=p.chromium.launch(executable_path=os.getenv('CHROMIUM','/usr/bin/chromium'),args=['--no-sandbox','--disable-gpu'])
 def page():
  t=b.new_page(viewport={'width':360,'height':760})
  if apk:t.add_init_script('window.Android={save:(name,data)=>window.saved={name,data}}')
  t.set_default_timeout(3500);t.on('pageerror',lambda e:errors.append(str(e)));t.route('**/*',serve);t.goto('http://esp.test/view');t.wait_for_function('online');return t
 from actions import hit
 def update(t):
  t.wait_for_function('!busy&&!polling');t.evaluate('sync()');t.wait_for_function('!busy&&!polling')
 m=page();l=page()
 hit(m,'Admin');m.locator('input[type=password]').fill('zle');hit(m,'Zaloguj');m.locator('#err').get_by_text('Błędny login lub hasło').wait_for()
 hit(m,'Anuluj');assert m.locator('#role').inner_text()=='Podgląd'
 hit(m,'Admin');m.locator('input[type=password]').fill('test');hit(m,'Zaloguj')
 hit(m,'Nowa zmiana');m.locator('textarea').fill('Gliwice;12:30;1;Pilne\nBytom;13:30;0;');hit(m,'Rozpocznij zwózkę')
 m.locator('article').first.wait_for();assert 'Gliwice' in standard;m.locator('#gear').click();hit(m,'Parowanie Listówki');hit(m,'Pokaż kod na 2 minuty');m.get_by_text('123456',exact=True).wait_for();m.locator('#close').click()
 hit(l,'Połącz Listówkę');l.locator('#body input').fill('123456');hit(l,'Połącz');l.wait_for_function("role==='L'")
 assert l.evaluate('mode===1') and l.locator('.mini').count()==2
 l.locator('#full').click();update(l)
 assert l.evaluate('mode===0') and l.locator('.card').count()==2
 offline=True;update(l);offline=False;update(l)
 assert l.evaluate('online&&mode===0')
 l.evaluate("put('mode',0)")
 l.reload();l.wait_for_function("role==='L'&&online")
 assert l.evaluate('mode===1') and l.locator('.mini').count()==2
 assert m.evaluate('mode===0')
 print('PASS compact after pairing and reload, manual view survives reconnect, warehouse unchanged')
 hit(m,'Przyjechał');update(m);update(l);hit(l,'Poproś o towar');update(l);update(m)
 hit(m,'Przyjmuję prośbę');update(m);hit(m,'Wysłano');update(m);hit(m,'Przyjechał');update(m);hit(m,'Wysłano');update(m)
 hit(m,'⚠ PANIC');hit(m,'Dostawa z masówki');update(m);update(l)
 assert l.locator('#urgent').is_visible()
 hit(l,'Potwierdzam odbiór alarmu');update(l);update(m)
 assert not m.evaluate('board.done')
 hit(m,'Wysłano');update(m);hit(m,'Potwierdzono u kierownika');hit(m,'Tak, zamknij zwózkę');update(m)
 assert m.evaluate('board.closed')
 hit(m,'Raporty')
 if apk:
  hit(m,'Pobierz ZIP • CSV, HTML, JSON');m.wait_for_function('window.saved')
  assert m.evaluate('saved.name').endswith('.zip')
  download=io.BytesIO(base64.b64decode(m.evaluate('saved.data')))
 else:
  with m.expect_download() as dl:hit(m,'Pobierz ZIP • CSV, HTML, JSON')
  download=dl.value.path()
 with zipfile.ZipFile(download) as z:
  assert not z.testzip() and 'Potwierdzono alarm' in z.read(next(n for n in z.namelist() if n.endswith('.csv'))).decode() and len(z.namelist())==3
 m.locator('#close').click()
 offline=True;update(l);assert not l.evaluate('online');offline=False;update(l);assert l.evaluate('online')
 for t in [m,l]:
  t.evaluate("""()=>{mode=1;board.rows=Array.from({length:50},(_,i)=>({name:'Kurs '+i,s:i%3,id:i+1}));board.closed=false;board.done=false;render()}""")
  for w,h in [(320,540),(360,740),(412,880),(740,360)]:
   t.set_viewport_size({'width':w,'height':h});t.evaluate('fit()')
   assert t.evaluate("document.querySelectorAll('.mini').length===50&&Array.from(document.querySelectorAll('.mini')).every(x=>{const r=x.getBoundingClientRect();return r.bottom<=innerHeight+1&&r.right<=innerWidth+1&&r.height>0})"),(w,h)
 assert not errors,errors
 print('PASS • login, pairing, two pages, requests, alarm, late shipment, close, ZIP, offline and 8 layouts')
 b.close()
proc.terminate()

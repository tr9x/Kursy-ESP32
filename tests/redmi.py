"""Measure the bundled Android panel with local sample data. No phone or ESP32 required."""
from pathlib import Path
from playwright.sync_api import sync_playwright
import os,zipfile,time
root=Path(__file__).resolve().parents[1]
def compare(apk):
 with zipfile.ZipFile(apk) as bundle:html=bundle.read('assets/index.html').decode()
 with sync_playwright() as pw:
  b=pw.chromium.launch(executable_path=os.getenv('CHROMIUM','/usr/bin/chromium'),args=['--no-sandbox'])
  p=b.new_page(viewport=dict(width=360,height=648),device_scale_factor=2, timezone_id='UTC',is_mobile=True,has_touch=True)
  def serve(r):
   if r.request.method=='GET':return r.fulfill(content_type='text/html',body=html)
   return r.fulfill(body=f'L\tboot\t\t0\t{int(time.time())}\t1\t1\t1\t1\t1\t\t0',content_type='text/plain')
  p.set_default_timeout(3000);p.route('**/*',serve)
  p.goto('http://192.168.4.1/view')
  p.wait_for_function('online&&isL()')
  p.locator('#health').tap();p.wait_for_function('!polling')
  p.evaluate("""()=>{
  const names=['Gliwice','Katowice','Ruda Śląska','Bytom','Zabrze','Chorzów','Tychy','Sosnowiec','Będzin','Mysłowice','Dąbrowa Górnicza','Knurów','Mikołów','Piekary Śl.','Rybnik','Żory','Jaworzno','Bielsko-Biała','Orzesze','Tarnowskie Góry','Racibórz','Czeladź','Lędziny','Pszczyna'];
  window.rowsForTest=names.map((name,i)=>({name,id:i+2,s:[2,2,1,2,1,0,0,0][i%8],plan:now+(i-4)*480,ver:1}));
  sync=async()=>{};shift='example';board.rows=rowsForTest.slice(0,8);render();
  }""")
  for label,js in [('full','switchView(0)'),('compact','board.rows=rowsForTest;switchView(1)')]:
   p.evaluate(js);p.wait_for_timeout(350)
   stats=p.evaluate("""()=>{let m=document.querySelector('main'),t=document.querySelector('#tiles');return [m.scrollHeight-m.clientHeight,t.clientHeight,t.firstElementChild.clientHeight,getComputedStyle(t.firstElementChild).fontSize]}""")
   print(apk.name,label,stats)
   if os.getenv('SHOTS'):p.screenshot(path=str(Path(os.getenv('SHOTS'))/(apk.stem+'-'+label+'.png')))
   if 'RC10.6' in apk.name:
    assert stats[0]<=1 and stats[2]>=(80 if label=='full' else 56)
    if label=='compact':assert stats[3]=='18px'
  p.locator('#tools button').tap()
  assert p.locator('#modal').is_visible()
  p.locator('#close').tap()
  p.locator('.mini.s1').first.tap()
  assert p.locator('#modal').is_visible()
  b.close()
if os.getenv('OLD_APK'):compare(Path(os.environ['OLD_APK']))
compare(root/'Android/Zwozka-RC10.6.apk')

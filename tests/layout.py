from pathlib import Path
from playwright.sync_api import sync_playwright
import os
root=Path(__file__).resolve().parents[1]
with sync_playwright() as pw:
 b=pw.chromium.launch(executable_path=os.getenv('CHROMIUM','/usr/bin/chromium'),args=['--no-sandbox'])
 p=b.new_page(viewport={'width':412,'height':892},device_scale_factor=2)
 errors=[]
 p.on('pageerror',lambda e: errors.append(str(e)))
 p.goto((root/'Demo.html').as_uri())
 p.wait_for_function('online',timeout=4000)
 p.evaluate("""()=>{
 document.body.firstElementChild.remove();
 document.querySelector('#brand').replaceChildren(icon('logo'),'Zwózka');
 demoMode='M';role='M';mode=0;startSound();
 const names=['Gliwice','Katowice','Ruda Śląska','Bytom','Zabrze','Chorzów','Tychy','Sosnowiec','Będzin','Mysłowice','Dąbrowa Górnicza','Knurów','Mikołów','Piekary Śl.','Rybnik','Żory','Jaworzno','Bielsko-Biała','Orzesze','Tarnowskie Góry','Racibórz','Czeladź','Lędziny','Pszczyna'];
 window.testRows=names.map((name,i)=>({name,id:i+2,s:[2,2,1,2,1,0,0,0][i%8],plan:now+(i-4)*480,arrived:i<5?now-1500+i*300:0,ver:1}));
 board.rows=testRows.slice(0,8);render()
 }""")
 def shot(name):
  if os.getenv('SHOTS'):
   p.wait_for_timeout(800)
   p.screenshot(path=str(Path(os.getenv('SHOTS'))/(name+'.png')))
 shot('Magazyn')
 p.locator('.card.s1').first.click()
 shot('Kurs')
 p.locator('#close').click()
 p.evaluate("role=demoMode='L';render()")
 shot('Listowka')
 p.set_viewport_size(dict(width=360,height=648))
 p.wait_for_function("document.body.classList.contains('pocket')")
 p.evaluate('switchView(0)')
 assert p.evaluate("document.querySelector('main').scrollHeight<=document.querySelector('main').clientHeight+1")
 shot('Redmi-8')
 p.locator('#filter').click()
 p.get_by_role('button',name='Oczekuje',exact=True).click()
 assert p.locator('.card').count()==3
 p.locator('#filter').click()
 p.locator('#body button').first.click()
 assert p.locator('.card').count()==8
 for choice in ['normal','small','auto']:
  p.locator('#gear').click()
  p.get_by_text('Wyświetlanie i przypomnienia',exact=True).click()
  p.locator('#body select').nth(2).select_option(choice)
  p.locator('#body').get_by_role('button',name='Zapisz',exact=True).click()
  assert p.evaluate("read('prefs',{}).listLayout")==choice
  assert p.evaluate("document.body.classList.contains('pocket')")==(choice!='normal')
 p.evaluate('board.rows=testRows;switchView(1)')
 shot('Redmi-24')
 p.locator('#tools button').click()
 assert p.locator('#modal').is_visible()
 p.locator('#close').click()
 p.set_viewport_size(dict(width=412,height=892))
 p.wait_for_function("!document.body.classList.contains('pocket')")
 p.evaluate('board.rows=testRows;switchView(1)')
 shot('Kompakt')
 for w,h in [(320,540),(320,568),(360,600),(360,648),(360,672),(360,696),(360,720),(360,740),(393,852),(412,892),(648,360),(740,360)]:
  p.set_viewport_size(dict(width=w,height=h))
  p.wait_for_function("document.body.classList.contains('pocket')===narrowScreen.matches")
  p.evaluate('fit()')
  assert p.evaluate("document.querySelector('header').scrollWidth<=innerWidth && document.querySelector('#tiles').getBoundingClientRect().bottom<=document.querySelector('#tools').getBoundingClientRect().top+1"), (w,h)
  if w==360 and h==648:
   assert p.evaluate("Array.from(document.querySelectorAll('.mini span')).every(n=>n.scrollWidth<=n.clientWidth+1&&n.scrollHeight<=n.clientHeight+1)")
   assert p.evaluate("parseFloat(getComputedStyle(document.querySelector('.mini')).fontSize)>=18")
  info=p.evaluate("""()=>{const main=document.querySelector('main'),all=[...document.querySelectorAll('.mini')];return [main.scrollHeight-main.clientHeight,all.length,Math.max(...all.map(x=>x.getBoundingClientRect().bottom)),document.querySelector('#tools').getBoundingClientRect().bottom,document.body.scrollWidth]}""")
  assert info[0]<=1 and info[1]==24 and info[2]<=h and info[3]<=h and info[4]<=w, (w,h,info)
 p.set_viewport_size(dict(width=412,height=892))
 p.evaluate('board.rows=testRows.slice(0,8);board.rows.forEach(c=>c.s=2);board.done=true;switchView(0)')
 shot('Koniec')
 p.locator('#understood').click()
 p.evaluate("board.alarm=2;board.done=false;board.rows[0].s=1;board.rows[0].name='Znalezione worki';render()")
 shot('Alarm')
 assert p.locator('#urgent').is_visible()
 assert not errors,errors
 print('PASS 24 tiles, 12 viewports, small-screen preferences and filters, detail, end and alarm')
 b.close()

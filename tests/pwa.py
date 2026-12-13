from pathlib import Path
import runpy,os,threading,time
from http.server import BaseHTTPRequestHandler,ThreadingHTTPServer
from playwright.sync_api import sync_playwright
app=runpy.run_path(str(Path(__file__).resolve().parents[1]/'Kursy-PWA.py'))
class Board(BaseHTTPRequestHandler):
 def log_message(self,*a):pass
 def do_POST(self):
  assert self.path=='/api' and self.headers['X-Kursy']=='5'
  self.rfile.read(int(self.headers['Content-Length']))
  payload=f'L\tboot\t\t0\t{int(time.time())}\t1\t1\t1\t1\t1\t\t0'.encode()
  self.send_response(200);self.send_header('Content-Length',str(len(payload)));self.end_headers();self.wfile.write(payload)
s=ThreadingHTTPServer(('127.0.0.1',0),Board)
app['Handler'].do_POST.__globals__['DEVICE']='127.0.0.1:'+str(s.server_port)
proxy=ThreadingHTTPServer(('127.0.0.1',8765),app['Handler'])
for server in [s,proxy]:threading.Thread(target=server.serve_forever,daemon=True).start()
with sync_playwright() as p:
 b=p.chromium.launch(executable_path=os.getenv('CHROMIUM','/usr/bin/chromium'),args=['--no-sandbox','--disable-gpu','--autoplay-policy=document-user-activation-required'])
 t=b.new_page(viewport={'width':390,'height':810});t.set_default_timeout(6000)
 errors=[];t.on('pageerror',lambda e: errors.append(str(e)))
 t.goto('http://127.0.0.1:8765/view');t.wait_for_function("online&&role==='L'")
 assert t.evaluate("sound&&mode===1")
 t.locator("#full").click()
 t.locator('#gear').click();t.wait_for_function('sounding()')
 t.get_by_text('Instalacja na telefonie',exact=True).click();t.locator('#close').click()
 t.wait_for_function('!!navigator.serviceWorker.controller')
 client=t.context.new_cdp_session(t);client.send('Page.enable')
 manifest=client.send('Page.getAppManifest')
 assert not manifest['errors'],manifest
 report=client.send('Page.getInstallabilityErrors');print('Installability',report)
 assert not report['installabilityErrors'],report
 t.locator('#audioBtn').click();assert not t.evaluate('sound')
 t.locator('#gear').click();assert not t.evaluate('sounding()')
 t.locator('#close').click();t.locator('#audioBtn').click();t.wait_for_function('sounding()')
 t.evaluate("""()=>{const b={...board,started:Date.UTC(2026,11,12,23,50,12)/1000};reports(b,'a1b2c3d4','')}""")
 for label,ext in [('Pobierz CSV','csv'),('Pobierz HTML','html'),('Kopia JSON','json'),('Pobierz ZIP • CSV, HTML, JSON','zip')]:
  with t.expect_download() as dl:t.get_by_text(label,exact=True).click()
  assert dl.value.suggested_filename=='2026-12-12_Zwozka_23-50-12_a1b2c3d4.'+ext
 t.context.set_offline(True);t.reload();t.wait_for_function("!online&&!document.getElementById('offline').hidden")
 assert not errors,errors
 print('PASS PWA proxy, manifest, offline shell, Web Audio, date of shift for 4 downloads')
 b.close()
for srv in [s,proxy]:srv.shutdown();srv.server_close()

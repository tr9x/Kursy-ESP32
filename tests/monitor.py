#!/usr/bin/env python3
"""Read-only ESP32 heartbeat monitor. No account or station activity is simulated."""
import argparse,csv,datetime,time,urllib.request
p=argparse.ArgumentParser()
p.add_argument('--hours',choices=[1,24,72],type=int,default=24)
p.add_argument('--ip',default='192.168.4.1')
a=p.parse_args()
opener=urllib.request.build_opener(urllib.request.ProxyHandler({}))
req=urllib.request.Request('http://'+a.ip+'/api',data=b'cmd=beat',headers={'X-Kursy':'5'})
start=time.monotonic()
path='monitor-'+datetime.datetime.now().strftime('%Y%m%d-%H%M%S')+'.csv'
print(path,flush=True)
with open(path,'x',encoding='utf-8-sig',newline='') as f:
 out=csv.writer(f,delimiter=';')
 out.writerow(['Czas','Wynik','RTT ms','Start ESP','Zmiana','Wpisy','Magazyn s','Listówka s','Pamięć OK'])
 while time.monotonic()-start<a.hours*3600:
  t=time.monotonic();stamp=datetime.datetime.now().astimezone().isoformat(timespec='seconds')
  try:
   with opener.open(req,timeout=5) as result:h=result.read(4096).decode().split('\t')
   if len(h)<12 or h[0]!='O':raise ValueError('Niezgodny protokół')
   out.writerow([stamp,'OK',round((time.monotonic()-t)*1000),h[1],h[2],h[3],h[5],h[7],h[9]])
  except Exception as e:out.writerow([stamp,type(e).__name__])
  f.flush();time.sleep(max(0,10-(time.monotonic()-t)))

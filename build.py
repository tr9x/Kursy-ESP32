from pathlib import Path
import os
os.chdir(Path(__file__).parent)
w=Path('web')
scripts=[(w/(name+'.js')).read_text() for name in ('model','icons','ui','navigation','files','standard','install','admin')]
page=(w/'index.html').read_text().replace('/*STYLE*/','\n'.join((w/n).read_text() for n in ('base.css','theme.css'))).replace('/*CODE*/','\n'.join(scripts))
Path('Kursy/Panel.h').write_text('#pragma once\nconst char PAGE[] PROGMEM=R"ZW5('+page+')ZW5";\n')
if (w/'demo.js').exists():
 demo=page.replace('async function api(cmd,args={},timeout=8500){','async function httpApi(cmd,args={},timeout=8500){').replace('function init(){',(w/'demo.js').read_text()+'\nfunction init(){')
 Path('Demo.html').write_text('\n'.join(line for line in demo.splitlines() if not line.startswith('<link rel=')))
import base64,zlib,json
assets={path:(w/path).read_bytes() for path in ('icon-192.png','icon-512.png','manifest.webmanifest','sw.js')}
mime={'png':'image/png','webmanifest':'application/manifest+json','js':'application/javascript'}
h=['#pragma once']
routes=[]
for i,(path,data) in enumerate(assets.items()):
 name='asset'+str(i)
 h.append(f'const uint8_t {name}[] PROGMEM={{'+','.join(map(str,data))+'};')
 routes.append(' web.on("/'+path+'",HTTP_GET,[]{web.sendHeader("Cache-Control","no-cache");web.send_P(200,"'+mime[path.split('.')[-1]]+'",(const char*)'+name+',sizeof('+name+'));});')
Path('Kursy/Assets.h').write_text('\n'.join(h+['inline void installRoutes(){']+routes+['}'])+'\n')
bundle={'/view':['text/html; charset=utf-8',base64.b64encode(page.encode()).decode()]}
for path,data in assets.items():
 bundle['/'+path]=[mime[path.split('.')[-1]],base64.b64encode(data).decode()]
payload=base64.b64encode(zlib.compress(json.dumps(bundle).encode(),9)).decode()
Path('Kursy-PWA.py').write_text((w/'local.py.in').read_text().replace('__PAYLOAD__',payload))

android=Path('Android/assets')
android.mkdir(parents=True,exist_ok=True)
native=page.replace((w/'install.js').read_text(),'').replace(" btn(body,'Instalacja na telefonie',installBox,'primary');",'')
(android/'index.html').write_text('\n'.join(line for line in native.splitlines() if not line.startswith('<link rel=')))

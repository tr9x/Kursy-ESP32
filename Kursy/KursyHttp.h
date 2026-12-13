#pragma once
namespace app {
namespace a=access5;
namespace st=store;
WebServer web(80);
#include "Assets.h"
S boot,role;
uint32_t base=0,at=0,restartAt=0;
uint32_t uptime(){return esp_timer_get_time()/1000000ULL;}
uint32_t clockNow(){return base?base+(uptime()-at):0;}
struct Peer{
 uint32_t last=0;bool present=false,sound=false;
 int age(){return !present?-1:int((millis()-last)/1000);}
} peers[2];
S arg(const char* key){return web.arg(key).c_str();}
void reply(S msg="OK",int status=200){
 web.sendHeader("Cache-Control","no-store");
 web.send(status,"text/plain; charset=utf-8",msg.c_str());
}
void result(S err){if(err.empty())reply();else reply(err,409);}
bool syncClock(){
 uint32_t t=number(arg("time"));
 if(t<1700000000||t>4102444800U||t<st::board.last)return false;
 base=t;at=uptime();return true;
}
void beat(){
 if(role!="O"){
   auto& p=peers[role=="M"?0:1];p.present=true;p.last=millis();p.sound=arg("sound")=="1";
 }
 S r=role+"\t"+boot+"\t"+st::current+"\t"+num(st::board.seq)+"\t"+num(clockNow());
 for(auto& p:peers)r+="\t"+std::to_string(p.age())+"\t"+num(p.sound);
 reply(r+"\t"+num(st::healthy)+"\t"+st::issue+"\t"+num(st::board.last));
}
void logFile(){
 auto id=arg("shift");if(!st::mounted||!st::validId(id)||(id!=st::current&&role!="M"))return reply("Brak dostępu",403);
 auto f=LittleFS.open(st::path(id).c_str(),"r");if(!f)return reply("Brak pliku",404);
 web.sendHeader("Cache-Control","no-store");
 uint32_t offset=number(arg("offset"));
 if(offset>f.size()||!f.seek(offset))return reply("Błędny zakres",409);
 size_t left=f.size()-offset;if(!left)return reply("",204);
 web.setContentLength(left);web.send(200,"text/plain; charset=utf-8","");
 char b[1024];while(left){size_t n=f.read((uint8_t*)b,std::min(left,sizeof b));if(!n)break;web.sendContent(b,n);left-=n;delay(1);}
}
void audit(S note){
 if(st::healthy&&clockNow()&&st::board.seq&&!st::board.closed){
   Event e{st::board.seq+1,clockNow(),0,"M","audit","",note,a::randKey()};
   S err=st::commit(e);if(!err.empty())st::issue="Nie zapisano wpisu administracyjnego";
 }
}
void change(){
 auto& b=st::board;
 if(!clockNow())return reply("Magazyn musi ustawić zegar",409);
 if(arg("shift")!=st::current||arg("boot")!=boot)return reply("Odśwież zmianę",409);
 S op=arg("op"),key=arg("key");
 if(key.size()<12||key.size()>48||op=="audit"||op=="import"||op=="start")return reply("Błędna operacja",400);
 if(st::known(key))return reply();
 uint32_t id=number(arg("id"));
 auto c=b.find(id);
 bool global=op=="found"||op=="bulk"||op=="close"||op=="add"||op=="read"||op=="msg";
 if(!global&&(!c||c->ver!=number(arg("ver"))))return reply("Stan kursu się zmienił. Sprawdź go ponownie.",409);
 if(global&&op!="msg"&&op!="read"&&arg("ver")!=num(b.seq))return reply("Lista się zmieniła. Ponów po sprawdzeniu.",409);
 if(global&&op!="read"&&id!=0)return reply("Niepoprawny indeks",400);
 if(!global&&id==0)return reply("Brak kursu",400);
 Event e{b.seq+1,clockNow(),id,role,op,arg("name"),arg("note"),key};
 if(op=="found"||op=="bulk")e.name=S(op=="found"?"Znalezione worki #":"Masówka #")+num(e.seq);
 result(st::commit(e));
}
void create(){
 if(arg("boot")!=boot||arg("ver")!=num(st::board.seq)||!st::healthy||!clockNow()||arg("shift")!=st::current||!standardPlan::canStart(!st::current.empty(),st::board.closed,st::board.alarm!=0,arg("reset")=="RESET",!arg("plan").empty()))return reply("Sprawdź zapis, zegar i zamknięcie zwózki",409);
 if(LittleFS.totalBytes()<LittleFS.usedBytes()+32768)return reply("Zwolnij miejsce w archiwum",507);
 S name=arg("name"),plan=arg("plan");
 if(!clean(name)||name.empty()||plan.size()>18000)return reply("Niepoprawny plan",400);
 S file="/new.tmp",id=a::randKey(1);
 auto f=LittleFS.open(file.c_str(),"w");if(!f)return reply("Brak miejsca",507);
 Board b;Event first{1,clockNow(),0,"M","start",name,arg("receipt")=="1"?"1":"0",a::randKey()};
 if(!b.apply(first).empty()||!st::writeLine(f,first))return reply("Błąd rozpoczęcia",507);
 if(arg("legacy")=="1"&&st::current.empty()){
   auto err=legacy::convert(f,first.t,b);if(!err.empty())return result(err);
 }else if(!plan.empty())for(auto& line:split(plan,'\n')){
   auto ar=split(line);if(ar.size()!=2)return reply("Błędny format planu",400);
   Event add{b.seq+1,first.t,0,"M","add",ar[0],ar[1],a::randKey()};
   S err=b.apply(add);if(!err.empty())return result(err);
   if(!st::writeLine(f,add))return reply("Błąd planu",507);
 }
 f.close();result(st::install(id,file));
}
void diagnostics(){
 wifi_bandwidth_t bw;int width=esp_wifi_get_bandwidth(WIFI_IF_AP,&bw)==ESP_OK?(bw==WIFI_BW40?40:20):0;
 S r=S(a::cfg.user)+"\t"+num(a::cfg.ch)+"\t"+num(a::cfg.bw)+"\t"+num(WiFi.channel())+"\t"+num(width)+"\t"+num(WiFi.softAPgetStationNum())+"\t"+num(ESP.getFreeHeap())+"\t"+num(ESP.getMinFreeHeap())+"\t"+num(st::mounted?LittleFS.usedBytes():0)+"\t"+num(st::mounted?LittleFS.totalBytes():0)+"\t"+num(uptime())+"\t"+num(esp_reset_reason())+"\t"+ESP.getChipModel()+"\t"+num(a::nvs.getUInt("boots",0))+"\t"+num(!a::device.empty());
 reply(r);
}
void settings(){
 if(!a::verify(a::cfg.user,arg("password")))return reply("Sprawdź obecne hasło lub odczekaj minutę",403);
 auto c=a::cfg;auto user=arg("user"),pw=arg("newpass");
 unsigned ch=number(arg("channel"));auto bw=arg("width");
 if(ch<1||ch>11||(bw!="20"&&bw!="40")||!a::userOK(user))return reply("Sprawdź parametry",400);
 c.ch=ch;c.bw=number(bw);strcpy(c.user,user.c_str());
 if(!pw.empty()&&(pw.size()<12||!clean(pw,63)||!a::setSecret(c,pw)))return reply("Hasło 12–63 bajty",400);
 if(a::nvs.putBytes("cfg",&c,sizeof c)!=sizeof c)return reply("Błąd NVS",507);
 audit("Zapis ustawień radia lub konta");restartAt=millis()|1;reply("Restart");
}
void archive(){
 if(!st::mounted)return reply("Brak LittleFS",503);
 auto root=LittleFS.open("/");S list;unsigned skip=number(arg("skip")),found=0;
 for(auto f=root.openNextFile();f;f=root.openNextFile()){
   S p=f.name();if(p.size()==13&&p[0]=='z'&&p.substr(9)==".log"&&st::validId(p.substr(1,8))){
     if(found++<skip)continue;
     S row=f.readStringUntil('\n').c_str();Event e;
     list+=p.substr(1,8)+"\t"+num(f.size())+"\t"+(e.parse(row)?num(e.t)+"\t"+e.name:"0\tBłąd CRC")+"\n";
   }
   if(found>=skip+40)break;
 }
 reply(list);
}
void api(){
 web.sendHeader("Cache-Control","no-store");
 if(web.header("X-Kursy")!="5")return reply("Brak nagłówka",403);
 S key=web.header("X-Session").c_str();role=a::role(key);auto op=arg("cmd");
 if(op=="beat")return beat();
 if(op=="log")return logFile();
 if(op=="login"){
   if(!a::verify(arg("user"),arg("password")))return reply(a::limited()?"Odczekaj minutę":"Błędny login lub hasło",403);
   a::session=a::randKey();a::activity=a::loginAt=millis();
   if(!base)syncClock();
   return reply(a::session);
 }
 if(op=="pair"){
   if(a::limited())return reply("Odczekaj minutę",429);
   if(a::pin.empty()||millis()-a::issued>120000||a::pin!=arg("code")){a::fail();return reply("Błędny lub wygasły kod",403);}
   S d=a::randKey();if(!a::nvs.putString("device",d.c_str()))return reply("Błąd NVS",507);
   a::pin.clear();a::device=d;a::tries=0;peers[1]=Peer();audit("Sparowano Listówkę");return reply(d);
 }
 if(role=="O")return reply("Zaloguj się lub sparuj telefon",401);
 if(op=="change")return change();
 if(role!="M")return reply("Tylko magazyn",403);
 if(op=="logout"){a::session.clear();peers[0]=Peer();return reply();}
 if(op=="code"){a::issued=millis();a::pin=num(100000+esp_random()%900000);return reply(a::pin);}
 if(op=="unpair"){
   if(a::nvs.isKey("device")&&!a::nvs.remove("device"))return reply("Błąd NVS",507);
   a::device.clear();a::pin.clear();peers[1]=Peer();audit("Odłączono Listówkę");return reply();
 }
 if(op=="time"){if(!syncClock())return reply("Zegar starszy niż ostatni wpis. Sprawdź telefon.",409);audit("Synchronizacja zegara");return reply();}
 if(op=="standard"){
   if(!st::healthy)return reply("Pamięć niedostępna",503);
   S value;
   if(standardPlan::load(value))return reply(value);
   if(LittleFS.exists(standardPlan::mainFile)||LittleFS.exists(standardPlan::oldFile))return reply("Uszkodzony szablon. Zapisz ponownie.",409);
   return reply("");
 }
 if(op=="saveStandard")return result(standardPlan::save(arg("data")));
 if(op=="start")return create();
 if(op=="diag")return diagnostics();
 if(op=="rescue"&&st::mounted){
   S file=arg("kind")=="backup"?"/snapshot":st::path(st::current);
   if(arg("kind")!="backup"&&!st::validId(st::current))return reply("Brak zmiany",404);
   auto f=LittleFS.open(file.c_str(),"r");if(!f)return reply("Brak kopii",404);
   web.streamFile(f,"text/plain");return;
 }
 if(op=="config")return settings();
 if(op=="archive")return archive();
 if(op=="uploadStart"){
   auto id=restore5::start(key,number(arg("size")));
   if(id.empty())return reply("Brak miejsca lub nieprawidłowy rozmiar",507);
   return reply(id);
 }
 if(op=="uploadChunk")return result(restore5::push(key,arg("token"),number(arg("offset")),arg("chunk")));
 if(op=="uploadEnd")return result(restore5::finish(key,arg("token")));
 if(op=="remove"){
   auto id=arg("id");if(!st::healthy||!st::validId(id)||id==st::current||arg("confirm")!=id)return reply("Nie można usunąć",409);
   if(!LittleFS.remove(st::path(id).c_str()))return reply("Błąd usunięcia",409);
   audit("Usunięto archiwum "+id);return reply();
 }
 if(op=="restart"){audit("Restart z panelu");restartAt=millis()|1;return reply();}
 reply("Nieznana operacja",400);
}
void begin(){
 Serial.begin(115200);
 WiFi.mode(WIFI_AP);
 if(!a::begin()){Serial.println("Blad konfiguracji konta");return;}
 if(!a::radio()){Serial.println("Blad AP");return;}
 a::nvs.putUInt("boots",a::nvs.getUInt("boots",0)+1);
 boot=a::randKey(2);st::begin();Serial.println(WiFi.softAPIP());Serial.println(st::issue.c_str());
 static const char* keys[]={"X-Kursy","X-Session"};web.collectHeaders(keys,2);
 web.on("/",HTTP_GET,[]{web.sendHeader("Location","/view");web.send(302,"text/plain","");});
 auto page=[](){web.sendHeader("Cache-Control","no-store");web.send_P(200,"text/html; charset=utf-8",PAGE);};
 web.on("/admin",HTTP_GET,page);web.on("/view",HTTP_GET,page);
 installRoutes();
 web.on("/api",HTTP_POST,api);web.begin();
}
void tick(){
 if(!a::session.empty()&&(millis()-a::activity>=1800000UL||millis()-a::loginAt>=12UL*3600000))a::session.clear();
 if(!a::pin.empty()&&millis()-a::issued>120000)a::pin.clear();
 if(!restartAt)web.handleClient();
 else if((int32_t)(millis()-restartAt)>1200)ESP.restart();
 delay(1);
}
}

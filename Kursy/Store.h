#pragma once
#include <LittleFS.h>
#include <esp_partition.h>
#include "Engine.h"
using namespace zw;
namespace store {
Preferences meta;
Board board;
S current,issue;
bool mounted=false,healthy=false;
S recent[24];unsigned cursor=0;
bool known(const S& key){for(auto& k:recent)if(k==key)return true;return false;}
void remember(const S& key){recent[cursor++%24]=key;}
S path(const S& id){return "/z"+id+".log";}
bool validId(const S& id){return id.size()==8&&id.find_first_not_of("0123456789abcdef")==S::npos;}
bool blank(){
 auto p=esp_partition_find_first(ESP_PARTITION_TYPE_DATA,ESP_PARTITION_SUBTYPE_DATA_SPIFFS,"spiffs");
 if(!p)return false;
 uint8_t b[512];
 for(size_t k=0;k<p->size;k+=sizeof b){
   if(esp_partition_read(p,k,b,sizeof b)!=ESP_OK)return false;
   for(auto x:b)if(x!=255)return false;
   if(!(k%65536))delay(1);
 }
 return true;
}
bool copy(const S& from,const S& to,size_t n){
 auto src=LittleFS.open(from.c_str(),"r");if(!src||src.size()<n)return false;
 auto dst=LittleFS.open(to.c_str(),"w");if(!dst)return false;
 uint8_t b[512];
 while(n){size_t take=std::min(n,sizeof b);
   if(src.read(b,take)!=take||dst.write(b,take)!=take)return false;
   n-=take;delay(1);
 }
 dst.close();return true;
}
bool replay(const S& id,Board& out,size_t& valid,bool memo=false){
 auto f=LittleFS.open(path(id).c_str(),"r");valid=0;if(!f)return false;
 while(f.available()){
   S s;int c;
   while((c=f.read())>=0&&c!='\n'){if(s.size()>=510)return false;s+=char(c);}
   Event e;
   if(c!='\n'||!e.parse(s)||!out.apply(e).empty())return false;
   if(memo)remember(e.token);
   valid=f.position();if(!(out.seq%32))delay(1);
 }
 return out.seq>0&&valid==f.size();
}
bool load(){
 for(auto& k:recent)k.clear();
 board=Board();size_t valid=0;
 if(current.empty())return true;
 if(!validId(current))return false;
 if(replay(current,board,valid,true))return true;
 // Keep the damaged file. Only an incomplete last line is recovered automatically.
 auto f=LittleFS.open(path(current).c_str(),"r");
 if(!f||!valid||f.size()<=valid||f.size()-valid>510)return false;
 f.seek(valid);
 while(f.available())if(f.read()=='\n')return false;
 f.close();
 S file=path(current),bad=file+".bad",tmp=file+".repair";
 if(LittleFS.exists(bad.c_str())||!copy(file,tmp,valid)||!LittleFS.rename(file.c_str(),bad.c_str()))return false;
 if(!LittleFS.rename(tmp.c_str(),file.c_str())){LittleFS.rename(bad.c_str(),file.c_str());return false;}
 issue="Odzyskano zapis do ostatniego pełnego wpisu. Sprawdź kursy.";
 return true;
}
void begin(){
 if(!meta.begin("zw5",false)){issue="Błąd NVS";return;}
 current=meta.getString("active","").c_str();
 mounted=LittleFS.begin(false);
 if(!mounted&&current.empty()&&blank())mounted=LittleFS.begin(true);
 if(!mounted){issue="Brak LittleFS. Sprawdź partycję spiffs. Nie kasuj danych.";return;}
 healthy=load();
 if(!healthy)issue="Błąd CRC lub pliku. Zapis wstrzymany. Zabezpiecz archiwum.";
}
bool writeLine(File &f,const Event& e){
 S line=e.line();
 return f.write((const uint8_t*)line.data(),line.size())==line.size();
}
S commit(Event& e){
 if(!healthy||current.empty())return "Brak aktywnej zwózki lub błąd zapisu";
 if(known(e.token))return "";
 if(LittleFS.totalBytes()<LittleFS.usedBytes()+((e.op=="seen"||e.op=="revoke")?8192:12288))return "Mało miejsca. Zarchiwizuj i usuń stare zmiany.";
 Board next=board;
 S err=next.apply(e);if(!err.empty())return err;
 auto file=path(current);
 auto f=LittleFS.open(file.c_str(),"a");size_t before=f?f.size():0;
 bool ok=f&&writeLine(f,e);f.close();
 auto check=LittleFS.open(file.c_str(),"r");
 S expected=e.line();
 if(!ok||!check||check.size()!=before+expected.size()||!check.seek(before)||
    check.readStringUntil('\n')!=expected.substr(0,expected.size()-1).c_str()){
   healthy=false;issue="Nie potwierdzono zapisu. Sprawdź pamięć i uruchom ponownie.";return issue;
 }
 check.close();
 board=std::move(next);remember(e.token);
 if(board.seq%32==0&&LittleFS.totalBytes()>LittleFS.usedBytes()+before+32768){
   S tmp="/snapshot.tmp";
   if(copy(file,tmp,before+expected.size())){
     LittleFS.remove("/snapshot.prev");
     if(LittleFS.exists("/snapshot"))LittleFS.rename("/snapshot","/snapshot.prev");
     if(!LittleFS.rename(tmp.c_str(),"/snapshot"))issue="Błąd kopii zapasowej";
   }else issue="Brak miejsca na kopię";
 }
 return "";
}
S install(const S& id,const S& file){
 if(!healthy||!validId(id)||LittleFS.exists(path(id).c_str()))return "Nieprawidłowy identyfikator";
 if(!LittleFS.rename(file.c_str(),path(id).c_str()))return "Błąd zapisu nowej zmiany";
 Board b;size_t valid;
 if(!replay(id,b,valid)){LittleFS.remove(path(id).c_str());return "Błąd weryfikacji nowej zmiany";}
 if(!meta.putString("active",id.c_str()))return "Nie zapisano identyfikatora";
 current=id;healthy=load();return healthy?"":"Nie odczytano zmiany";
}
}

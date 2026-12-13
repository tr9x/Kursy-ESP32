#pragma once
// Restore into a separate archive. An interrupted upload cannot replace the active board.
namespace restore5 {
S handle,owner;
size_t uploaded=0,expected=0;
const char* tmp="/restore.part";
S start(S session,size_t total){
 if(!store::healthy||!total||total>1500000||LittleFS.usedBytes()+total+32768>LittleFS.totalBytes())return "";
 auto f=LittleFS.open(tmp,"w");if(!f)return "";
 f.close();handle=access5::randKey(2);owner=session;uploaded=0;expected=total;return handle;
}
S push(S session,S token,unsigned offset,S data){
 if(token.empty()||handle!=token||owner!=session||uploaded!=offset||data.empty()||data.size()>3600||uploaded+data.size()>expected)return "Błąd kolejności kopii";
 auto f=LittleFS.open(tmp,"a");
 if(!f||f.size()!=offset||f.write((const uint8_t*)data.data(),data.size())!=data.size())return "Błąd zapisu kopii";
 uploaded+=data.size();return "";
}
S finish(S session,S token){
 if(handle.empty()||handle!=token||owner!=session||expected!=uploaded)return "Niepełna kopia";
 handle.clear();
 auto f=LittleFS.open(tmp,"r");
 if(!f||f.size()!=expected)return "Brak pliku kopii";
 Board test;
 while(f.available()){
   S line;int c;
   while((c=f.read())>=0&&c!='\n'){if(line.size()>509)return "Zbyt długa linia";line+=char(c);}
   Event e;
   if(c!='\n'||!e.parse(line)||e.t<1577836800||e.t>4102444800U||!test.apply(e).empty()||e.line()!=line+"\n")return "Błąd CRC lub niespójna kopia";
   if(test.seq%32==0)delay(1);
 }
 f.close();
 S id=access5::randKey(1);auto file=store::path(id);
 if(!test.seq||LittleFS.exists(file.c_str())||!LittleFS.rename(tmp,file.c_str()))return "Nie udało się utworzyć archiwum";
 return "";
}
}

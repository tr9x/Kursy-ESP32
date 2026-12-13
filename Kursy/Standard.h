#pragma once
namespace standardPlan {
const char* mainFile="/standard.dat";
const char* oldFile="/standard.prev";
const char* tempFile="/standard.tmp";
bool readFile(const char* path,S& body){
 if(!LittleFS.exists(path))return false;
 auto f=LittleFS.open(path,"r");
 if(!f||f.size()>20016)return false;
 S check=f.readStringUntil('\n').c_str();
 S data;data.reserve(f.size());
 while(f.available()){int c=f.read();if(c<0)return false;data+=char(c);}
 if(data.empty()||check!=num(crc(data)))return false;
 body=std::move(data);return true;
}
bool load(S& body){return readFile(mainFile,body)||readFile(oldFile,body);}
S save(const S& data){
 if(!store::healthy||data.empty()||data.size()>20000||!clean(data,20000))return "Nieprawidłowy plan lub niedostępna pamięć";
 if(LittleFS.totalBytes()<LittleFS.usedBytes()+data.size()+16384)return "Za mało miejsca na szablon";
 {
  auto f=LittleFS.open(tempFile,"w");S head=num(crc(data))+"\n";
  if(!f||f.write((const uint8_t*)head.data(),head.size())!=head.size()||
     f.write((const uint8_t*)data.data(),data.size())!=data.size())return "Błąd zapisu szablonu";
 }
 S verify;
 if(!readFile(tempFile,verify)||verify!=data)return "Błąd weryfikacji szablonu";
 if(readFile(mainFile,verify)){
   if(LittleFS.exists(oldFile)&&!LittleFS.remove(oldFile))return "Błąd kopii szablonu";
   if(!LittleFS.rename(mainFile,oldFile))return "Błąd przenoszenia szablonu";
 }else if(LittleFS.exists(mainFile)&&!LittleFS.remove(mainFile))return "Błąd pliku szablonu";
 if(!LittleFS.rename(tempFile,mainFile))return "Nie zapisano szablonu. Zachowano poprzednią kopię.";
 return "";
}
bool canStart(bool existing,bool closed,bool pending,bool reset,bool nonempty){
 return !pending&&(!existing||closed||(reset&&nonempty));
}
}

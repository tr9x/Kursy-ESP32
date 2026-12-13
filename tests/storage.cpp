// In-memory adapter for the actual Store.h and Restore.h.
#include "../Kursy/Engine.h"
#include <map>
#include <cstring>
#include <cassert>
#include <iostream>
using namespace zw;
struct Preferences {
 S val;
 bool begin(const char*,bool){return true;}
 S getString(const char*,const char*){return val;}
 bool putString(const char*,const char*s){val=s;return true;}
};
void delay(int){}
struct File{
 S *s=nullptr;size_t i=0;
 operator bool() const{return s;}
 size_t size(){return s->size();}
 bool available(){return i<size();}
 size_t position(){return i;}
 int read(){return available()?(unsigned char)(*s)[i++]:-1;}
 size_t read(uint8_t* b,size_t n){if(n>size()-i)return 0;memcpy(b,s->data()+i,n);i+=n;return n;}
 size_t write(const uint8_t*b,size_t n){s->append((char*)b,n);i+=n;return n;}
 void close(){s=nullptr;}
 bool seek(size_t n){i=n;return i<=size();}
 S readStringUntil(char ch){auto p=s->find(ch,i);S val=s->substr(i,p-i);i=p==S::npos?s->size():p+1;return val;}
};
struct Mem {
 std::map<S,S> files;
 bool begin(bool){return true;}
 File open(const char* p,const char* mode){
   if(*mode=='r'&&!files.count(p))return {};
   if(*mode=='w')files[p].clear();
   return {&files[p],*mode=='a'?files[p].size():0};
 }
 bool exists(const char*p){return files.count(p);}
 bool remove(const char*p){return files.erase(p);}
 bool rename(const char*a,const char*b){if(!exists(a)||exists(b))return false;files[b]=files[a];return remove(a);}
 size_t totalBytes(){return 1441792;}
 size_t usedBytes(){size_t n=0;for(auto& it:files)n+=it.second.size();return n;}
}LittleFS;
#define ESP_PARTITION_TYPE_DATA 1
#define ESP_PARTITION_SUBTYPE_DATA_SPIFFS 2
#define ESP_OK 0
struct Part{size_t size;};
Part* esp_partition_find_first(int,int,const char*){return nullptr;}
int esp_partition_read(Part*,size_t,uint8_t*,size_t){return -1;}
namespace access5 {S randKey(int n){return n==1?"1234abcd":"abcdef1234567890";}}
#include "../Kursy/Store.h"
#include "../Kursy/Restore.h"
#include "../Kursy/Standard.h"
int main(){
 namespace s=store;
 s::begin();assert(s::healthy);
 S val;
 assert(!standardPlan::load(val));
 assert(standardPlan::save("A").empty());
 assert(standardPlan::save("B").empty());
 s::begin();assert(standardPlan::load(val)&&val=="B");
 LittleFS.files[standardPlan::mainFile].back()='X';
 assert(standardPlan::load(val)&&val=="A");
 assert(standardPlan::canStart(true,true,false,false,true));
 assert(!standardPlan::canStart(true,false,false,false,true));
 assert(standardPlan::canStart(true,false,false,true,true));
 assert(!standardPlan::canStart(true,false,true,true,true));
 std::cout<<"PASS standard, restart, CRC fallback, reset guards\n";
 auto f=LittleFS.open("/new.tmp","w");Event start{1,1800000000,0,"M","start","Noc","0","start"};
 assert(s::writeLine(f,start));f.close();assert(s::install("00000001","/new.tmp").empty());
 for(int i=0;i<50;i++){
   Event e{uint32_t(i+2),uint32_t(1800000001+i),0,"M","add","Kurs "+num(i),"0|0|",num(i)};
   assert(s::commit(e).empty());assert(s::commit(e).empty());assert(s::board.rows.size()==unsigned(i+1));
 }
 assert(LittleFS.exists("/snapshot"));
 auto p=s::path(s::current);S content=LittleFS.files[p];
 LittleFS.files[p]+="52\t18000";
 assert(s::load()&&s::board.seq==51&&LittleFS.files[p]==content&&LittleFS.exists((p+".bad").c_str()));
 LittleFS.files[p][2]^=1;assert(!s::load());LittleFS.files[p]=content;assert(s::load());
 auto token=restore5::start("key",content.size());assert(!token.empty());
 assert(!restore5::push("bad",token,0,content).empty());
 for(size_t i=0;i<content.size();i+=200)assert(restore5::push("key",token,i,content.substr(i,200)).empty());
 assert(restore5::finish("key",token).empty());assert(LittleFS.files["/z1234abcd.log"]==content&&s::current=="00000001");
 std::cout<<"PASS • append, dedup, snapshot, broken tail repair, CRC failure, archive import\n";
}

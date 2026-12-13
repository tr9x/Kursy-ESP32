#pragma once
#include <string>
#include <vector>
#include <algorithm>
#include <stdint.h>
#include <cstdlib>
#include <cstdio>

namespace zw {
using S=std::string;
using List=std::vector<S>;
inline S num(uint32_t n){return std::to_string(n);}
inline uint32_t number(const S& s){return strtoul(s.c_str(),nullptr,10);}
inline List split(const S& s,char sep='\t'){
 List a;size_t i=0;
 while(true){auto j=s.find(sep,i);a.push_back(s.substr(i,j-i));if(j==S::npos)break;i=j+1;}
 return a;
}
inline uint32_t crc(const S& s){
 uint32_t c=~0u;
 for(unsigned char ch:s){c^=ch;for(int j=0;j<8;j++)c=(c>>1)^((c&1)?0xedb88320u:0);}
 return ~c;
}
inline bool clean(const S& s,size_t limit=100){
 if(s.size()>limit)return false;
 for(unsigned char ch:s)if(ch<32||ch==127)return false;
 return true;
}
struct Event{
 uint32_t seq=0,t=0,id=0;
 S who,op,name,note,token;
 S line()const{
   S b=num(seq)+"\t"+num(t)+"\t"+who+"\t"+op+"\t"+num(id)+"\t"+name+"\t"+note+"\t"+token;
   return b+"\t"+num(crc(b))+"\n";
 }
 bool parse(const S& s){
   auto a=split(s);
   if(a.size()!=9||num(crc(s.substr(0,s.rfind('\t'))))!=a[8])return false;
   seq=number(a[0]);t=number(a[1]);who=a[2];op=a[3];id=number(a[4]);name=a[5];note=a[6];token=a[7];return true;
 }
};
struct Course{
 uint32_t id=0,ver=0;
 int state=0,req=0;
 bool got=false,extra=false;
 S name;
};
struct Board{
 std::vector<Course> rows;
 uint32_t seq=0,last=0,alarm=0,msg=0,acked=0;
 bool closed=false,receipt=false;
 S sender;
 Course* find(uint32_t id){for(auto& c:rows)if(c.id==id)return &c;return nullptr;}
 bool done()const{
   bool sent=false;
   for(auto& c:rows){if(c.state==3)continue;if(c.state!=2||(receipt&&!c.got))return false;sent=true;}
   return sent&&!alarm;
 }
 bool duplicate(const S& n,uint32_t except=0)const{
   for(auto& c:rows)if(c.name==n&&c.id!=except)return true;
   return false;
 }
 // Every accepted operation is replayable from the same data.
 S apply(Event& e){
   if(e.seq!=seq+1||e.t<last||!clean(e.note,220)||!clean(e.name)||!clean(e.token,48))return "Nieprawidłowe zdarzenie lub zegar";
   const S& op=e.op;
   const bool admin=e.who=="M";
   if(!admin&&(e.who!="L"||(op!="ask"&&op!="seen"&&op!="got"&&op!="msg"&&op!="read")))return "Brak uprawnień";
   bool panic=op=="found"||op=="bulk";
   if(closed&&!panic&&op!="audit")return "Zwózka zamknięta";
   if(op=="start"){
     if(seq||e.name.empty())return "Błędny początek";
     receipt=e.note=="1";
   }else if(!seq)return "Rozpocznij zmianę";
   else if(op=="add"||panic||op=="import"){
     if(panic&&!done())return "Najpierw zakończ zwózkę";
     if(e.name.empty()||duplicate(e.name)||rows.size()>=(panic||op=="import"?64:50))return "Nazwa zajęta lub limit kursów";
     e.id=e.seq;
     Course c;c.id=c.ver=e.id;c.name=e.name;
     if(panic){c.state=1;c.extra=true;alarm=c.id;closed=false;}
     if(op=="import"){
       auto a=split(e.note,',');if(a.size()!=6||number(a[0])>2||number(a[1])>2)return "Nieprawidłowy import";
       c.state=number(a[0]);c.req=number(a[1]);if(a[5]=="1"){alarm=c.id;c.extra=true;}
     }
     rows.push_back(c);
   }else if(op=="close"){
     if(!done())return "Pozostały otwarte kursy";
     closed=true;
   }else if(op=="msg"){
     if(e.note.empty())return "Pusty komunikat";
     msg=e.seq;sender=e.who;
   }else if(op=="read"){
     if(!msg||e.id!=msg||sender==e.who||acked==msg)return "Komunikat nieaktualny";
     acked=msg;
   }else if(op=="audit"){
     // Administrative marker, no credentials.
   }else{
     Course* c=find(e.id);if(!c)return "Nie znaleziono kursu";
     if(alarm==e.id&&op!="seen"&&op!="revoke")return "Najpierw potwierdź albo odwołaj alarm";
     if(op!="edit")e.name=c->name;
     if(op=="arrive"&&c->state==0)c->state=1;
     else if(op=="ask"&&c->state==1&&!c->req)c->req=1;
     else if(op=="ack"&&c->req==1)c->req=2;
     else if(op=="send"&&c->state==1){c->state=2;c->req=0;}
     else if(op=="got"&&receipt&&c->state==2&&!c->got)c->got=true;
     else if(op=="undo"&&c->state>0&&c->state<3&&!c->got){
       if(c->extra&&c->state==1)return "Anuluj dodatkową dostawę z przyczyną";
       c->state--;c->req=0;
     }else if(op=="cancel"&&c->state<2&&!e.note.empty()){c->state=3;c->req=0;}
     else if(op=="restore"&&c->state==3){c->state=c->extra?1:0;}
     else if(op=="edit"&&!e.name.empty()&&!duplicate(e.name,c->id)){c->name=e.name;}
     else if(op=="seen"&&alarm==c->id)alarm=0;
     else if(op=="revoke"&&alarm==c->id){alarm=0;c->state=3;}
     else return "Czynność niedostępna dla tego stanu";
     c->ver=e.seq;
   }
   seq=e.seq;last=e.t;return "";
 }
};
}

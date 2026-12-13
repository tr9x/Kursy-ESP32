#include "../Kursy/Engine.h"
#include <iostream>
#include <cassert>
using namespace zw;
int main(int argc,char**argv){
 Board b;S text,line;
 if(argc>1){
  while(std::getline(std::cin,line)){
    auto a=split(line);if(a.size()!=6)return 2;
    Event e{b.seq+1,number(a[0]),number(a[3]),a[1],a[2],a[4],a[5],"test-"+num(b.seq+1)};
    auto err=b.apply(e);if(err.empty())std::cout<<e.line();else std::cout<<"!"<<err<<"\n";std::cout.flush();
  }return 0;
 }
 auto act=[&](S who,S op,uint32_t id=0,S name="",S note="",bool pass=true){
   Event e{b.seq+1,b.last+1,id,who,op,name,note,num(b.seq+1)};auto result=b.apply(e);
   if(result.empty()!=pass)std::cerr<<op<<" "<<result<<"\n";assert(result.empty()==pass);if(pass)text+=e.line();
 };
 act("M","start",0,"Zwózka","1");
 for(int i=0;i<50;i++)act("M","add",0,"Kurs "+num(i));
 act("M","add",0,"Ponad limit","",false);
 act("L","send",2,"","",false);act("O","ask",2,"","",false);
 act("M","close",0,"","",false);
 act("M","cancel",2,"","Odwołany");act("M","restore",2);
 for(int id=2;id<52;id++){
   act("M","arrive",id);act("L","ask",id);act("M","ack",id);act("M","send",id);
   assert(!b.done());act("L","got",id);
 }
 assert(b.done());act("M","close");act("M","found",0,"Worki");assert(b.alarm&&!b.closed&&!b.done());
 int x=b.alarm;act("M","send",x,"","",false);act("L","seen",x);assert(!b.done());
 act("M","send",x);act("L","got",x);act("M","bulk",0,"Masówka");act("M","revoke",b.alarm);assert(b.done());
 act("L","msg",0,"","Towar");act("M","read",b.msg);act("M","close");
 Board replay;
 for(auto& l:split(text,'\n'))if(!l.empty()){
   Event e;assert(e.parse(l));assert(replay.apply(e).empty());l[0]^=1;assert(!e.parse(l));
 }
 assert(replay.seq==b.seq&&replay.closed&&replay.done());std::cout<<"PASS "<<b.seq<<" events, CRC, replay, roles, receipt, alarms\n";
}

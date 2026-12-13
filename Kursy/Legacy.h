#pragma once
// Read RC4 board without modifying it. Start a new, explicitly marked history.
namespace legacy {
S convert(File& out,uint32_t now,zw::Board& b){
 Preferences p;if(!p.begin("kursy2",true))return "Brak danych RC4";
 size_t n=p.getBytesLength("board");
 if(n<2||n>10000){p.end();return "Brak rekordu RC4";}
 std::vector<uint8_t> a(n);
 bool ok=p.getBytes("board",a.data(),n)==n;p.end();
 if(!ok||a[0]!=3||a[1]>50)return "Nieznany format RC4";
 size_t k=2;
 for(int i=0;i<a[1];i++){
   if(k>=n||!a[k]||a[k]>100||k+1+a[k]+14>n)return "Niepełna tablica RC4";
   int len=a[k++];S name((char*)&a[k],len);k+=len;
   int state=a[k++],req=a[k++];uint32_t t[3];memcpy(t,&a[k],12);k+=12;
   if(state>2||req>2)return "Błędny stan RC4";
   zw::Event e{b.seq+1,now,0,"M","import",name,num(state)+","+num(req)+","+num(t[0])+","+num(t[1])+","+num(t[2])+",0","rc4-"+num(i)};
   auto err=b.apply(e);if(!err.empty()||!store::writeLine(out,e))return "Nie udał się import kursu RC4";
 }
 if(k+2>n)return "Brak danych alarmu";
 if(a[k]==1||a[k]==2){
   zw::Event e{b.seq+1,now,0,"M","import","Dodatkowe RC4",S("1,0,")+num(now)+",0,0,1","rc4-alarm"};
   if(!b.apply(e).empty()||!store::writeLine(out,e))return "Błąd importu alarmu";
 }
 return "";
}
}

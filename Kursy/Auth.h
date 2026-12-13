#pragma once
#include <psa/crypto.h>
#include <esp_wifi.h>
#include <esp_timer.h>
namespace access5 {
struct Config {
 uint8_t version=5,ch=CHANNEL,bw=20;
 char user[33]={},salt[33]={},hash[65]={};
} cfg;
Preferences nvs;
S session,device,pin;
uint32_t activity=0,loginAt=0,issued=0,blocked=0,tries=0;
S randKey(int len=4){
 S out;char tmp[9];while(len--){snprintf(tmp,sizeof tmp,"%08lx",(unsigned long)esp_random());out+=tmp;}
 return out;
}
S digest(const S& password,const S& salt){
 S data=salt+password;
 uint8_t b[32];size_t length=0;
 for(int i=0;i<8192;i++){
   if(psa_hash_compute(PSA_ALG_SHA_256,(const uint8_t*)data.data(),data.size(),b,sizeof b,&length)!=PSA_SUCCESS||length!=32)return "";
   data.assign((const char*)b,sizeof b);data+=salt;
   if(!(i%256))delay(1);
 }
 S out;for(uint8_t v:b){out+="0123456789abcdef"[v>>4];out+="0123456789abcdef"[v&15];}return out;
}
bool userOK(S s){return !s.empty()&&s.size()<=32&&s.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-")==S::npos;}
bool setSecret(Config& c,const S& p){
 S salt=randKey(),d=digest(p,salt);if(d.empty())return false;
 strcpy(c.salt,salt.c_str());strcpy(c.hash,d.c_str());return true;
}
bool begin(){
 if(psa_crypto_init()!=PSA_SUCCESS||!nvs.begin("zw5auth",false))return false;
 if(RESET_SETTINGS){if(!nvs.clear())return false;}
 if(nvs.isKey("cfg")){
   if(nvs.getBytes("cfg",&cfg,sizeof cfg)!=sizeof cfg||cfg.version!=5||cfg.user[32]||cfg.hash[64]||cfg.salt[32]||!cfg.hash[0])return false;
 }else{
   struct Old {uint8_t v,ch,bw;char user[33],pass[64];} old{};
   Preferences legacy;
   S user=ADMIN_USER,pw=ADMIN_PASS;
   if(!RESET_SETTINGS&&legacy.begin("kursycfg",true)){
     if(legacy.getBytesLength("cfg")==sizeof old&&legacy.getBytes("cfg",&old,sizeof old)==sizeof old&&old.v==1&&!old.user[32]&&!old.pass[63]){
       user=old.user;pw=old.pass;cfg.ch=old.ch;cfg.bw=old.bw;
     }
     legacy.end();
   }
   if(!userOK(user)||pw.empty()||!setSecret(cfg,pw))return false;
   strcpy(cfg.user,user.c_str());
   if(nvs.putBytes("cfg",&cfg,sizeof cfg)!=sizeof cfg)return false;
 }
 device=nvs.getString("device","").c_str();return true;
}
bool limited(){return tries>=5&&millis()-blocked<60000;}
void fail(){if(++tries>=5)blocked=millis();}
bool verify(S user,S pw){
 if(limited())return false;
 if(pw.size()<=63&&user==cfg.user&&digest(pw,cfg.salt)==cfg.hash){tries=0;return true;}
 fail();return false;
}
S role(S key){
 if(!key.empty()&&key==session&&millis()-loginAt<12UL*3600000&&millis()-activity<1800000UL){activity=millis();return "M";}
 if(!key.empty()&&key==device)return "L";
 return "O";
}
bool radio(){
 WiFi.mode(WIFI_AP);
 if(!WiFi.softAP(SSID,WIFI_PASS,cfg.ch)&&!WiFi.softAP(SSID,WIFI_PASS,1))return false;
 if(esp_wifi_set_bandwidth(WIFI_IF_AP,cfg.bw==40?WIFI_BW40:WIFI_BW20)!=ESP_OK)esp_wifi_set_bandwidth(WIFI_IF_AP,WIFI_BW20);
 return true;
}
}

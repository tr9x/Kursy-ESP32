let installOffer=null;
const standalone=()=>matchMedia('(display-mode: standalone)').matches||navigator.standalone===true;
window.addEventListener('beforeinstallprompt',event=>{
 event.preventDefault();installOffer=event;
 if(modal.open&&$('title').textContent==='Instalacja na telefonie')installBox();
});
window.addEventListener('appinstalled',()=>{installOffer=null;close();tell('Zainstalowano aplikację Zwózka.')});
function installBox(){
 openBox('Instalacja na telefonie');
 if(location.protocol==='file:'){el(body,'p','To demo. Otwórz panel ESP32 na telefonie albo uruchom lokalny wariant PWA z paczki.');return}
 if(standalone()){el(body,'p','Zwózka działa w osobnym oknie aplikacji.');return}
 if(installOffer)btn(body,'Zainstaluj aplikację',async()=>{
   const prompt=installOffer;installOffer=null;
   try{await prompt.prompt();const result=await prompt.userChoice;if(result.outcome==='accepted')close();else installBox()}
   catch{installBox()}
 },'primary');
 if(!isSecureContext){
   el(body,'h3','Skrót na ekranie głównym');
   el(body,'p','W Chrome otwórz menu ⋮ i wybierz dodanie do ekranu głównego lub utworzenie skrótu. Nazwij go Zwózka.');
   el(body,'h3','Pełna instalacja PWA na Androidzie');
   el(body,'p','Bezpośredni adres HTTP ESP32 nie spełnia wymogów instalacji. Uruchom Kursy-PWA.py na telefonie zgodnie z instrukcją, potem otwórz http://127.0.0.1:8765/view w Chrome.');
 }else{
   el(body,'p','Android • otwórz menu ⋮ przeglądarki Chrome, wybierz instalację lub dodanie do ekranu głównego, następnie „Zainstaluj”.');
   el(body,'p','Jeśli opcja jest niedostępna, wróć po chwili do tego menu lub sprawdź, czy Zwózka jest już zainstalowana.');
 }
 el(body,'p','iPhone • w Safari wybierz Udostępnij → Do ekranu początkowego. Dostępne opcje zależą od wersji systemu.');
 el(body,'small','Aktualne stany i powiadomienia wymagają połączenia z ESP32 i widocznej strony. W wariancie lokalnym pozostaw uruchomiony także program na telefonie.');
}
if(isSecureContext&&location.protocol!=='file:'&&'serviceWorker' in navigator)
 navigator.serviceWorker.register('/sw.js',{scope:'/',updateViaCache:'none'}).catch(()=>tell('Nie udało się przygotować trybu offline.'));

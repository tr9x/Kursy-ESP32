# Weryfikacja RC10.6

Test tests/pwa.py przeszedł na Chromium 156 z symulowanym ESP32 i rzeczywistym Kursy-PWA.py. Sprawdzono cztery nazwy raportów dla historycznej zwózki, aktywację Web Audio po dotknięciu, wyciszenie, manifest, brak błędów instalowalności w CDP oraz ponowne otwarcie offline. Instalacja na telefonie, działanie Termuksa w tle i głośność wymagają próby na urządzeniach.

## Android i nowy wygląd

Zweryfikowano podpisy v2 i v3, identyczny certyfikat obu APK, identyfikator pakietu i zmianę numeru ze 105 na 106. SHA-256 certyfikatu wynosi 99a8a949a007b55b194c4e00402d47b65481dc7834535cbf92eaa4341cf671f6.

Test browser.py wykonano również z panelem wyjętym z podpisanego APK oraz symulacją mostu zapisu. Layout.py sprawdza widoczność 24 kafelków w trybie uproszczonym w 12 rozmiarach okna, w tym 360×648 i 648×360. Katalog Ekrany zawiera zrzuty z Chromium z przykładowymi danymi. Nie przetestowano instalatora, Android WebView, powiadomień ani zapisu na fizycznym telefonie.

## Listówka

Test browser.py sprawdza widok uproszczony po sparowaniu i ponownym otwarciu, zachowanie ręcznie wybranych szczegółów po wznowieniu połączenia i niezależność widoku magazynu.

W teście tests/redmi.py użyto zasobów panelu odczytanych z APK, symulacji HTTP i mobilnego Chromium z obsługą dotyku. Dla okna 360 × 648 px i skali 2, bez dodatkowych komunikatów, osiem przykładowych kursów wymagało 73 px przewinięcia w RC10.4 oraz 0 px w RC10.6. Przy 24 kursach wysokość pola zmieniła się z 52 do 58 px i czcionka pierwszego pola z 14 do 18 px. Ponadto sprawdzono dotknięcie prośby ogólnej i szczegółów kursu. Pomiary dotyczą symulacji, nie fizycznego Redmi. Do porównania można ustawić zmienną OLD_APK na ścieżkę do starego APK.

## Kompilacja

Arduino CLI 1.6.0, Espressif Arduino-ESP32 4.0.0, domyślne ustawienia profili. Kompilacja bez wgrywania na sprzęt.

| Profil | Program | Globalne RAM | Wynik |
|---|---:|---:|---|
| esp32:esp32:esp32 | 1 179 609 / 1 310 720 B | 51 552 / 327 680 B | PASS |
| esp32:esp32:esp32s3 | 1 145 268 / 1 310 720 B | 49 024 / 327 680 B | PASS |

Te wartości nie uwzględniają dynamicznego zużycia sterty podczas pracy. Inne ustawienia płytki mogą dać inny wynik. Po zmianie Config.h zbuduj własny obraz.

## Automatyczne testy na komputerze
 
- PASS • Szablon domyślny, ponowne załadowanie z symulowanej pamięci, cofnięcie do kopii po uszkodzeniu CRC, rozpoczęcie na czerwono z zachowaniem archiwum, ponowienie prośby, blokada resetu podczas alarmu oraz wymóg RESET przy otwartej zmianie.

- PASS • Test silnika C++ przetworzył 313 zdarzeń. Sprawdzono 50 kursów, role, prośby, odbiory, dwa źródła alarmu, ponowne otwarcie, reguły zamykania i odtwarzanie z weryfikacją CRC.
- PASS • Rzeczywisty kod Store.h i Restore.h z adapterem pamięci RAM. Dopisywanie, eliminacja ponowionego zapisu, kopia okresowa, odbudowa urwanej końcówki, odrzucenie uszkodzonego wpisu oraz import do oddzielnego pliku.
- PASS • Chromium 156 i Playwright. Dwie sesje korzystały z rzeczywistego panelu, symulowanego HTTP i silnika C++ na komputerze. Sprawdzono nieudane i poprawne logowanie w interfejsie, kod parowania, przekazywanie próśb, PANIC, zamknięcie, plik ZIP, utratę i powrót łączności. Po 50 kafelków dla obu ról na ekranach 320×540, 360×740, 412×880 i 740×360. Sprawdzono granice pól. Długa nazwa może zostać skrócona.
- PASS • Odrębny test Demo.html przechodzi od prośby przez alarm do nowej zmiany i ponownej prośby w uproszczonym widoku.
- Nie uruchamiano fizycznego radia, NVS, sterownika LittleFS, migracji starej płytki, uwierzytelniania urządzenia, głośników ani wibracji. Symulacja nie testuje pełnej implementacji HTTP z ESP32.

Odtworzenie na CachyOS po zainstalowaniu g++, Chromium, Python 3 i pakietu Python playwright:

```bash
CHROMIUM=/usr/bin/chromium bash tests/run.sh
arduino-cli compile -b esp32:esp32:esp32 Kursy
arduino-cli compile -b esp32:esp32:esp32s3 Kursy
```

## Próba odbiorcza na miejscu

1. Zabezpiecz stary raport oraz źródła. Przetestuj najpierw na wolnej płytce. Sprawdź dostępność LittleFS i poprawność czasu. Zweryfikuj hasło i unieważnienie starej sesji po ponownym logowaniu.
2. Porównaj kursy po imporcie, w tym oczekujące prośby. Dotknij obu paneli i użyj Testu łączności. Odczytaj komunikat z drugiego stanowiska. Wyłącz Wi-Fi na chwilę, poczekaj na komunikat o utracie kontaktu, sprawdź powrót i zachowanie z wygaszonym ekranem.
3. Wykonaj sprzeczne operacje na jednym kursie i niezależne na dwóch różnych kursach. Przećwicz ścieżkę z wymaganym odbiorem i bez. Sprawdź oba źródła alarmu oraz ich odwołanie. Zrestartuj urządzenie z aktywnym alarmem, zaloguj magazyn i sprawdź reakcję Listówki.
4. Pobierz i otwórz CSV, ZIP, HTML i PDF. Zaimportuj JSON jako oddzielną kopię. Sprawdź, że aktywna lista nie uległa zmianie. Nie usuwaj żadnego archiwum przed sprawdzeniem plików.
5. Sprawdź halę w normalnym ruchu. Przeprowadź próbę 24 h oraz 72 h z dodatkowymi kontrolami RAM, zegara i pamięci po starcie i po zakończeniu. Dodatkowy komputer podłączony do sieci ESP32 może wykonywać odczyt co 10 s przez polecenie poniżej. Wymaga Python 3 i nie wymaga hasła panelu.

```bash
python3 tests/monitor.py --hours 24
python3 tests/monitor.py --hours 72
```

Monitor nie symuluje operacji pracowników. Sprawdź w CSV błędy, zmianę identyfikatora startu, opóźnienia obu telefonów i stan pamięci. Zatrzymaj wdrożenie przy utracie potwierdzonego zdarzenia, błędzie CRC, samoczynnych restartach lub nieskutecznych alarmach. Próby sprzętowe i długotrwałe są nadal otwarte.

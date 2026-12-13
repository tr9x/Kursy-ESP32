# Zwózka 2.0 RC10.6 • Listówka na małym ekranie

## Redmi 7A

Zainstaluj Android/Zwozka-RC10.6.apk na telefonie Listówki jako aktualizację. Zachowaj aplikację i jej dane. Pakiet pl.z3r.zwozka ma wersję 106 i ten sam certyfikat co 105. Telefon administratora i firmware ESP32 RC10.2 lub RC10.4 mogą pozostać bez zmian. Jeśli zmieniasz także wygląd w przeglądarce na ESP32 RC10.4, podmień Panel.h i Assets.h we własnym szkicu i wgraj go bez kasowania flash lub LittleFS. Zachowaj własny Config.h i schemat partycji.

Układ działa po sparowaniu w roli Listówka. W ustawieniu Automatyczny sprawdza szerokość i wysokość dostępnego okna. Działa dla małych ekranów do 380 × 800 lub 430 × 740 pikseli CSS i w poziomie do wysokości 390 px. Obrót ekranu nie kasuje ustawień. Wybierz Więcej → Wyświetlanie i przypomnienia → Układ Listówki → Mały ekran · Redmi 7A i naciśnij Zapisz, jeśli skala systemu wymaga ręcznego wymuszenia. Opcja Standardowy przywraca poprzedni układ. W widoku uproszczonym Więcej otwiera się przez trzy kropki.

Pola 2 × 2 wybierają szczegóły. Pola 3 × 3 włączają widok uproszczony. Listówka otwiera widok uproszczony po sparowaniu i przy każdym nowym uruchomieniu panelu. Ręczna zmiana obowiązuje do końca sesji, również po utracie i odzyskaniu Wi-Fi. Powrót z tła do nadal działającej aplikacji zachowuje bieżący widok. Magazyn pamięta swój wybór niezależnie. Przy większej liczbie kursów, długich nazwach, komunikatach lub dużej czcionce szczegóły mogą wymagać przewijania. W uproszczonym układzie dotknij kafelka, aby odczytać pełną nazwę. Przy maksymalnej liczbie kursów napisy i pola są małe.

Po aktualizacji sprawdź nazwę stanowiska, sygnał, komunikację i prośbę o towar. Telefon powinien pozostać w sieci ESP32, z aplikacją na pierwszym planie. Przy pierwszym parowaniu użyj kodu z telefonu administratora.

## Obsługa tablicy

- Cztery pola przy nazwie stanowiska otwierają pełny widok. Dziewięć pól włącza siatkę samych nazw. W niej przycisk z trzema kropkami otwiera Więcej. Szczegóły kursu i dostępne czynności pojawiają się po dotknięciu kafelka. Godzina na kafelku to plan przyjazdu.
- Dotknij licznika, żeby filtrować kursy. Ponowne dotknięcie wyłącza filtr. Pozycje anulowane mają osobny licznik i nie wchodzą do liczby wymaganych wysyłek.
- W Więcej znajdziesz dodawanie kursu, obsługę szablonów, historię, ustawienia i testy. Stan ESP32 u góry otwiera log łączności. Ikona głośnika steruje dźwiękiem. Informacja pod nazwą stanowiska dotyczy drugiego telefonu.
- Po zakończeniu wybierz Rozumiem, potwierdź zwózkę u kierownika i dopiero potem użyj przycisku Potwierdzono u kierownika. Zamknięcie komunikatu samo nie kończy zmiany. Przycisk PANIC pozostaje dostępny po zamknięciu aż do nowej zwózki.
- Animacje uwzględniają systemowe ograniczenie ruchu. Powiadomienia wymagają aktywnego ekranu i połączenia z ESP32.

- Raporty CSV, HTML, JSON i ZIP rozpoczynają się datą rozpoczęcia zwózki w formacie RRRR-MM-DD. Dalej jest godzina rozpoczęcia i numer zwózki. Przy drukowaniu PDF system może nadać własną nazwę.
- Dźwięk jest domyślnie włączony po otwarciu lub przeładowaniu strony. Dotknij panelu i sprawdź sygnał na obu urządzeniach. Możesz wyciszyć bieżącą stronę.
- Menu Więcej → Instalacja na telefonie. Skrót działa bez dodatkowych programów. Do pełnej instalacji PWA na Androidzie dołączono Kursy-PWA.py do uruchomienia na telefonie. Używaj wersji z tej samej paczki co firmware. Komunikacja radiowa nadal korzysta z HTTP. Panel offline nie odbiera powiadomień.

## Pierwszy zapis

- Jeżeli kursy są na tablicy, po zalogowaniu wybierz **Więcej → Ustaw bieżącą listę jako domyślną → Zapisz na ESP32**. Kolory w trwającej zmianie pozostaną bez zmian. Zapis obejmuje zwykłe kursy, również anulowane. Pomija dostawy dodane z PANIC.
- Jeżeli masz szablon tylko na telefonie, wybierz **Więcej → Harmonogramy i szablony**. Wskaż zapisany plan, sprawdź opcję potwierdzania odbioru i naciśnij **Ustaw jako domyślny na ESP32**. Możesz również wpisać nowy plan. Jeżeli nie istnieje jeszcze domyślny plan, pierwszy niepusty plan rozpoczęty przez formularz zostanie zapisany automatycznie.
- Zapis na ESP32 jest wspólny dla administratora. „Zapisz na telefonie” pozostawia prywatny wariant na danym urządzeniu. Zmiany na bieżącej tablicy nie zastępują samoczynnie wcześniej wybranego standardu. Po trwałej zmianie rozkładu ponów zapis na ESP32.

## Każdego następnego dnia

1. Po wykonaniu zwózki potwierdź ją u kierownika recepcji i zamknij w aplikacji. Pobierz raport.
2. Na początku następnej zmiany wybierz **Wszystkie na czerwono**. Domyślnie pojawi się plan z ESP32. Możesz jednorazowo wybrać bieżące kursy zamiast niego. Sprawdź nazwy, datę i opcję odbioru.
3. Naciśnij **Rozpocznij na czerwono**. Powstaje nowa zwózka z nowym identyfikatorem. Godziny planowane przeliczane są względem aktualnego dnia. Kursy zaczynają od czerwonego koloru. Wszystkie daty faktyczne, wiadomości, potwierdzenia, prośby i alarmy rozpoczynają się od zera. Dotychczasowe dane pozostają w Archiwum zwózek. Po zaznaczeniu przyjazdu Listówka może ponownie poprosić o towar.

## Przerwanie otwartej zmiany

Wybierz **Więcej → Nowa zwózka • wszystkie na czerwono**. Sprawdź źródło i wpisz RESET. Poprzednia zwózka pozostanie w archiwum bez potwierdzenia zakończenia. Oczekujący PANIC blokuje reset, dopóki alarm nie zostanie obsłużony. Reset nie następuje automatycznie o północy, aby nie przerywać nocnej pracy.

Plik domyślny jest zapisany w LittleFS z kontrolą CRC oraz kopią poprzedniego planu. Nie kasuj pamięci systemu plików. Na wypadek awarii płytki zachowaj również CSV planu. Wersja Demo.html symuluje zapis szablonu w przeglądarce. Dane zwózki w demonstracji są odtwarzane od początku przy przeładowaniu strony.

# Kursy ESP32 2.0 RC10 — magazyn i Listówka

Wersja do prób na stanowisku. Demo.html otwórz w przeglądarce na telefonie lub komputerze. Nie wymaga sieci. Przyciski na samej górze symulują role w jednej karcie. Dane przykładowe wracają po przeładowaniu. Demo nie zastępuje testu logowania, ograniczeń serwera i trwałości pamięci.

## Przejście bezpośrednio z RC4

1. Między zmianami pobierz CSV z RC4. Sprawdź jego treść. Zachowaj zdjęcia kafelków, stary szkic i własny Config.h. Zapisz model płytki, układ partycji oraz rozmiar flash. Nie aktualizuj w trakcie pracy.
2. Rozpakuj cały ZIP. Otwórz **Kursy/Kursy.ino** jako nowy projekt w Arduino IDE z pakietem esp32 od Espressif w wersji 4.0.0. Wszystkie pliki .h z nowego katalogu muszą pozostać obok szkicu. Stare Settings.h nie jest używane. HTML jest już w Panel.h. Nie uruchamiaj narzędzia do wgrywania obrazu systemu plików.
3. Do nowego Config.h przenieś własne SSID, WIFI_PASS, ADMIN_USER i ADMIN_PASS. Zmień przykładowe hasła. Hasło sieci powinno mieć 8–63 znaki ASCII. Dla administratora użyj unikatowego hasła 12–63 bajty. RESET_SETTINGS zostaw false. Wybierz rzeczywisty model i port. Nie kasuj całego flash i nie zmieniaj schematu partycji. Zweryfikuj i wgraj.
4. Wymagana jest partycja danych z etykietą spiffs obsługująca LittleFS. Kod najpierw próbuje ją zamontować. Inicjalizuje automatycznie tylko całkowicie pustą partycję (same 0xFF) bez wskazanej bieżącej zmiany. Jeśli pojawia się błąd LittleFS na niepustej partycji, zatrzymaj wdrożenie. Zabezpiecz dane i sprawdź układ pamięci przed jakimkolwiek formatowaniem. Nie formatuj całego modułu. Monitor szeregowy pracuje przy 115200.
5. Połącz oba telefony z Wi-Fi ESP32 i pozostań w tej sieci bez internetu. Otwórz http://192.168.4.1/ w nowej karcie. Na pierwszym telefonie wybierz ikonę administratora. Jeśli RC4 zapisała własne ustawienia konta i radia, podczas pierwszego uruchomienia mają pierwszeństwo przed domyślnymi z Config.h. Bez nich login to zwykle magazyn.
6. Na telefonie magazynu wybierz **Nowa zmiana → Przenieś bieżące stany RC4**. Opcja działa przed utworzeniem pierwszej zwózki RC10. Przenosi nazwy, kolory, godziny, status próśb i aktywny alarm. Nie importuje kliknięć z poprzedniego dziennika, dlatego zachowaj CSV. Istniejący aktywny alarm zostanie zamieniony na żółtą dostawę. Jeżeli w starej liście są powtarzające się nazwy, popraw je w RC4. Możesz zamiast importu zacząć od nowego planu. RC10 nie zmienia rekordu kursy2/board. Powrót do RC4 pokaże dane sprzed migracji.
7. Na pierwszym telefonie wejdź w **Więcej → Parowanie Listówki → Pokaż kod na 2 minuty**. Na drugim wybierz Połącz Listówkę, wpisz kod i zatwierdź. Telefon zapamiętuje parowanie w pamięci przeglądarki. Ponowne parowanie zastępuje stare. Tryb prywatny może usunąć dostęp po zamknięciu karty.
8. Na obu urządzeniach dotknij panelu i sprawdź sygnał. Pozostaw strony widoczne. Zablokowany ekran, tryb oszczędzania energii lub karta w tle mogą przerwać powiadomienia. Gdy pojawi się informacja o braku kontaktu, użyj bezpośredniego kontaktu z drugim stanowiskiem.

## Praca w trakcie zmiany

- **Podgląd** widzi bieżące kursy. Tylko sparowana Listówka może wysyłać prośby, potwierdzać alarmy i opcjonalnie potwierdzać odbiór. Magazyn zarządza zwózką. Odświeżenie ekranu po zalogowaniu do magazynu wymaga ponownego logowania.
- Zielony oznacza wysłanie. Jeżeli w chwili tworzenia zmiany wybrano wymagane potwierdzenie, Listówka naciska „Odebrano”. Dopiero wtedy kurs liczy się do zakończenia. Po potwierdzeniu nie można cofnąć wysyłki. Szary to pozycja anulowana z przyczyną. Aby anulować, dotknij nazwy aktywnego kursu. Przywrócenie przywraca stan oczekiwania, w przypadku dodatkowego materiału stan magazynowy.
- Uproszczony widok ignoruje filtr. Dotknięcie kafelka otwiera czynności. W menu Widoki są także Monitor, Harmonogram, Statystyki i blokada. Przytrzymaj kłódkę 1,3 sekundy, aby odblokować. Alarmy mają pierwszeństwo nad zwykłym widokiem. Przy małych polach i długich nazwach użyj pełnego widoku.
- Żółty przycisk pod tablicą wysyła prośbę ogólną po potwierdzeniu. Przycisk w szczegółach kursu dotyczy tego kursu. Odpowiedz przez Wiadomość. Najnowszy komunikat ma potwierdzenie odczytu. Historia wcześniejszych pozostaje w raporcie. Połączenie ze stanowiskiem i status dźwięku dotyczą aktywności strony. Nie są gwarancją usłyszenia alarmu.
- Opóźnienia liczone są według lokalnego czasu ściennego. Po pierwszym logowaniu administratora po starcie ESP32 zegar korzysta z telefonu magazynu. Po restarcie potrzebne jest ponowne zalogowanie. Ręczna synchronizacja jest dostępna w Więcej. Cofnięcie czasu przed ostatni wpis jest blokowane. Przy zmianie czasu letniego, błędnej dacie lub zmianie strefy sprawdź godziny. Moduł nie ma podtrzymywanego RTC. Nie używaj jako niezależnego źródła czasu.
- Oba telefony mają lokalne ustawienia wyświetlania i przypomnień. Domyślnie odpytywanie co 2 s, kontakt opóźniony po 5 s, offline od 15 s. Po utracie sieci widać ostatnią kopię z ostrzeżeniem. Nie ma kolejki działań offline. Przy braku potwierdzenia sprawdź stan po odświeżeniu. Ostatnie 24 klucze akcji są zapamiętywane dla bezpiecznego powtórzenia. Wersje poszczególnych kursów chronią przed nadpisaniem cudzej zmiany.
- Każdy kurs ma stałe ID w obrębie zwózki. Usuwanie aktywnych kursów zastąpiono anulowaniem. Wszystkie anulowane bez żadnej wysyłki nie zamykają zwózki. Dodaj faktyczną dostawę lub przywróć kurs. Zwykły plan mieści 50 pozycji. Rezerwa mieści dodatkowe dostawy do 64 łącznych pozycji. Anulowane nadal zajmują miejsce.

## Harmonogram i szablony

W Więcej → Harmonogramy i szablony wpisz kursy po jednym w wierszu. Skorzystaj z Przyklad-planu.csv. Pierwsze pole to nazwa, kolejne to planowana godzina, priorytet 0/1 oraz uwaga. Używaj UTF-8, średników i prostego tekstu bez nagłówka. Nazwa ma do 100 bajtów i nie może zawierać średnika. Priorytet 1 dodaje wykrzyknik. Pełną datę i indywidualną tolerancję można zmienić w Edytuj kurs. Domyślna tolerancja pochodzi z preferencji telefonu. Porę wcześniejszą o ponad 8 godzin względem rozpoczęcia program traktuje jako następny dzień. Sprawdź harmonogram po północy.

Ustaw kursor w wierszu i użyj strzałek do przestawiania kursów. Zapis pod inną nazwą tworzy kopię szablonu. Dla dnia tygodnia można przypisać jeden szablon domyślny. Po otwarciu formularza program podpowie go automatycznie. Start zawsze potwierdza administrator. Szablony, preferencje, identyfikator parowania, ostatni widok i log łączności są lokalne dla przeglądarki. Przed czyszczeniem pamięci lub zmianą telefonu zapisz szablony i preferencje przez Kopie i przenoszenie.

## Zakończenie, PANIC i raporty

Po obsłużeniu kursów potwierdź osobiście u kierownika recepcji, następnie naciśnij „Potwierdzono u kierownika”. System zapisuje deklarację magazynu, nie kontaktuje się automatycznie z kierownikiem. Zamknięty plik pozostaje w LittleFS. Zostaje w archiwum także po rozpoczęciu kolejnej zmiany.

Dopóki nie rozpoczęto następnej zwózki, przycisk PANIC może ponownie otworzyć bieżącą zwózkę. Wybór znalezionych worków lub masówki tworzy żółtą pozycję i wysyła alarm. Listówka potwierdza odbiór wiadomości, magazyn przekazuje worki i wybiera „Wysłano na Listówkę”. Jeżeli wymagasz odbioru fizycznego, Listówka go potwierdza. Ponownie potwierdź u kierownika i pobierz aktualny raport. Omylne zgłoszenie odwołaj w magazynie.

Raport obejmuje stany, godziny, operacje oraz komunikaty. Czas reakcji liczony jest tylko dla przyjętych próśb. Eksport ZIP zawiera CSV, HTML i JSON. PDF powstaje przez opcję „Drukuj / zapisz jako PDF” telefonu. Przy zablokowanym oknie pobierz HTML i wydrukuj lokalnie. Pliku JSON użyj w Kopie i przenoszenie do otwarcia raportu, odtworzenia szablonu lub zapisania oddzielnego archiwum. Import nie nadpisuje bieżącej zmiany i nie przywraca jej jako aktywnej. CRC wykrywa przypadkowe uszkodzenia, nie potwierdza autorstwa pliku.

## Pamięć i odzyskiwanie

W LittleFS każda operacja dopisuje jeden wiersz zakończony CRC32. Start nowej zmiany tworzy nowy plik po weryfikacji planu. Przy wystarczającym miejscu co 32 zdarzenia powstaje kopia dziennika. Ostatnia migawka może dotyczyć poprzedniej zmiany. Przy urwanym ostatnim wierszu program próbuje zachować plik .bad i odbudować pełne wpisy. Przy błędnym CRC zatrzymuje dalsze zapisy. Wejdź w Diagnostykę i pobierz dziennik oraz migawkę. Nie kasuj pamięci. W razie problemów zachowaj pliki do analizy.

Nie ma automatycznego kasowania starych zmian. Sprawdzaj wolne miejsce. Przy mniej niż 32 KiB start nowej zmiany może być zablokowany, zwykłe zapisy mogą zostać odrzucone poniżej 12 KiB. Eksport nie zwalnia miejsca. Po weryfikacji kopii usuń zbędne archiwum po wpisaniu jego ID. Zachowuj dodatkową kopię poza ESP32.

## Dostęp

Konfiguracja konta RC10 zawiera sól i iterowany skrót SHA-256. Wcześniejsze dane RC4 są pozostawione do ewentualnego powrotu. Mogą zawierać stare hasło. Zmień hasło po migracji. Po pięciu błędach logowania lub parowania następuje 60 sekund blokady. Jedna sesja administratora jest aktywna maksymalnie 12 godzin i wygasa po 30 minutach bez komunikacji. Nowe logowanie unieważnia poprzednią sesję. Powrót przyciskiem Listówka kończy sesję administratora. Reset przez USB wykonaj, wgrywając jednorazowo RESET_SETTINGS=true, po czym wróć do false i wgraj ponownie. Reset usuwa konto RC10, parowanie, ustawienia radia oraz licznik uruchomień, pozostawiając zwózki. Zabezpiecz źródła i pliki binarne, bo zawierają dane początkowe.

Serwer pracuje lokalnie przez HTTP bez TLS. Osoba mająca dostęp do sieci może odczytać bieżący dziennik jako obserwator. Nie używaj haseł z innych usług ani danych klientów. Udostępniaj Wi-Fi wyłącznie upoważnionym osobom. W zakładzie uzgodnij możliwość używania własnego punktu dostępowego i przechowywania raportów.

## Dla programisty

Źródła widoku znajdują się w web/. Uruchom python3 build.py, aby odtworzyć Panel.h, Assets.h, Kursy-PWA.py i Demo.html. Kompilacja Arduino IDE wymaga tylko katalogu Kursy. Zależności firmware są w pakiecie Arduino-ESP32 4.0.0. Nie instaluj osobno Preferences, LittleFS ani WebServer. Testy i ograniczenia opisano w TESTY.md.

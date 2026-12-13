# Zwózka na Androida • RC10.6

Aplikacja współpracuje z wersją RC10.2 na ESP32. Wymaga Androida 8 lub nowszego i aktualnego Android System WebView. Zainstaluj plik APK na telefonie, połącz się z siecią ESP32 i wybierz pozostanie w niej mimo braku internetu. Otwórz ikonę Zwózka. W magazynie wybierz Admin i zaloguj się. Jeśli telefon jest już sparowany, zachowaj parowanie. Kod jest potrzebny przy pierwszym połączeniu. Zamknij poprzednie karty Chrome. Dane lokalne Chrome pozostają oddzielne. Przed zmianą sprawdź sygnał i zapis raportu.

Panel jest dołączony do APK. Połączenie HTTP z ESP32 pod adresem 192.168.4.1 pozostaje nieszyfrowane. Korzystaj wyłącznie w zaufanej sieci urządzenia. Program utrzymuje włączony ekran podczas pracy na pierwszym planie. Powiadomienia wymagają widocznej aplikacji. Jeśli zmienisz wersję API ESP32, sprawdź zgodność panelu.

## Budowanie

W katalogu nadrzędnym uruchom python3 build.py, aby wygenerować wspólne zasoby, następnie przejdź do katalogu Android.

Wymagane JDK 17, zip, Android SDK Platform 35 oraz Build Tools 35.0.0. Ustaw ANDROID_HOME na folder SDK. Uruchom w katalogu źródeł w Bash.

```bash
read -rsp 'Hasło klucza (minimum 6 znaków) ' STOREPASS
export STOREPASS
bash build.sh
unset STOREPASS
```

Zachowaj własny klucz ~/.zwozka.p12 i jego hasło do przyszłych aktualizacji. Klucz podpisujący dostarczoną wersję testową nie jest częścią źródeł. Przejście na własny podpis wymaga eksportu lokalnych danych i odinstalowania poprzedniej aplikacji. Dane ESP32 pozostają na płytce.

Kompilacja i weryfikacja podpisu APK v2/v3 zakończone poprawnie. Panel z APK sprawdzono w Chromium z symulacją ESP32 i interfejsu zapisu. Nie przeprowadzono prób na fizycznym Androidzie.

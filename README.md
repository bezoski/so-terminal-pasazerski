# Temat 17 – Terminal pasażerski

- **Autor:** Rafał Buczkowski, nr albumu 158128, grupa GP01
- **Przedmiot:** Systemy operacyjne – projekt, studia stacjonarne 2026/2027
- **Repozytorium:** https://github.com/bezoski/so-terminal-pasazerski

## 1. Opis projektu

W terminalu pasażerskim odbywa się proces obsługi pasażerów przylatujących
i odlatujących. Ze strefy ogólnodostępnej (landside) korzystają pasażerowie
oraz osoby towarzyszące. Znajdują się w niej:

- hala odlotów – stanowiska odprawy biletowo-bagażowej (check-in),
- hala przylotów – odbiór bagażu i wyjście z terminala.

### 1.1. Odloty

Z lotniska możliwe są loty do 5 różnych destynacji: 3 w strefie Schengen
i 2 poza strefą Schengen. Do każdego lotu przypisane jest jedno wyjście (gate).
Przy każdym z 5 wyjść czeka samolot o innych parametrach: pojemności Pi
pasażerów oraz dopuszczalnym ciężarze bagażu podręcznego Mi. Łączna liczba
samolotów jest różna dla każdej destynacji i wynosi Si, każdy o pojemności Pi.

Wejście pasażera do samolotu odbywa się według schematu:

[Odprawa (check-in) / nadanie bagażu] → [Kontrola bezpieczeństwa]
→ [Kontrola paszportowa*] → [Strefa Gate] → [Wejście na pokład (boarding)]

(\*tylko loty poza strefę Schengen)

Zasady obsługi pasażerów odlatujących:

- **Odprawa biletowo-bagażowa** – pasażer, którego bagaż waży więcej niż
  dopuszczalny limit Mi, zostaje wycofany do terminala.
- **Kontrola bezpieczeństwa** – drobiazgowa kontrola, mająca zapobiec
  wnoszeniu przedmiotów niebezpiecznych. Przeprowadzana jest równolegle
  na 3 stanowiskach, na każdym z nich mogą znajdować się równocześnie
  maksymalnie 2 osoby. Jeśli kontrolowana jest więcej niż 1 osoba
  równocześnie na stanowisku, muszą to być osoby tej samej płci.
  Pasażer oczekujący na kontrolę może przepuścić w kolejce maksymalnie
  3 innych pasażerów – dłuższe czekanie wywołuje frustrację i agresywne
  zachowanie, którego należy unikać.
- **Kontrola paszportowa** – po kontroli bezpieczeństwa część pasażerów
  (ok. 25%) udaje się na kontrolę paszportową; ok. 0,5% osób jest zawracanych.
- **Strefa Gate** – po przejściu kontroli pasażerowie oczekują przy wyjściu
  przypisanym do swojego lotu. W odpowiednim czasie dyspozytor informuje
  o gotowości przyjęcia pasażerów na pokład.
- **Wejście na pokład** – pasażerowie są wpuszczani do samolotu przez schody
  pasażerskie o pojemności K (K < Pi). Pasażerowie VIP wchodzą na pokład
  z pominięciem kolejki oczekujących, ale nie mogą ominąć schodów pasażerskich.

**Odlot samolotu:** samolot co określony czas T (np. pół godziny) wyrusza
w podróż. Przed rozpoczęciem kołowania kapitan musi dopilnować, aby na
schodach pasażerskich nie było żadnego wchodzącego pasażera, oraz aby liczba
pasażerów w samolocie nie przekroczyła Pi. Samolot może odlecieć przed czasem T
po otrzymaniu polecenia od dyspozytora. Po odlocie samolotu na jego miejsce
przy danym gate natychmiast pojawia się (jeżeli jest dostępny) nowy samolot
o takiej samej pojemności Pi i takim samym limicie bagażu Mi.

### 1.2. Przyloty

Po czasie Ti wracające samoloty przywożą z 5 kierunków (3 w strefie Schengen,
2 poza strefą Schengen) losową liczbę pasażerów. Wyjście pasażera z samolotu
odbywa się według schematu:

[Wyjście z samolotu / transfer do terminala] → [Kontrola paszportowa*]
→ [Hala przylotów / odbiór bagażu] → [Wyjście z terminala]

(\*tylko loty spoza strefy Schengen)

Zasady przyjmowania pasażerów w terminalu:

- dostępne są tylko 2 wejścia do terminala – w danym momencie pasażerowie
  mogą wysiadać najwyżej z dwóch samolotów, pozostałe samoloty muszą czekać;
- ok. 25% pasażerów udaje się na kontrolę paszportową – ok. 0,5% osób nie jest
  wpuszczanych do hali przylotów, osoby te są rejestrowane;
- kontrola paszportowa odbywa się przy tych samych stanowiskach co dla odlotów;
- pozostali pasażerowie udają się do hali przylotów i opuszczają terminal.

### 1.3. Polecenia Dyrektora portu

- **Sygnał 1** – pasażerowie nie mogą wsiąść do wskazanego samolotu: wskazany
  gate zostaje zamknięty, a pasażerowie czekający na wejście do tego samolotu
  opuszczają terminal.
- **Sygnał 2** – pasażerowie nie mogą wsiąść do żadnego samolotu – nie mogą
  wejść na odprawę biletowo-bagażową.

Samoloty kończą pracę po przewiezieniu wszystkich pasażerów.

## 2. Założenia i doprecyzowania

Opis tematu pozostawia kilka kwestii niejednoznacznych. Na potrzeby projektu
przyjęto następujące założenia:

1. **Oznaczenia** – w treści tematu pojemność samolotu oznaczana jest
   zamiennie jako Pi oraz N. W projekcie przyjęto jednolite oznaczenie Pi
   (pojemność samolotów obsługujących kierunek i). Pojemność schodów
   pasażerskich K spełnia warunek K < Pi dla każdego kierunku.

2. **Kontrola paszportowa** – kontrolę paszportową przechodzą pasażerowie
   odlatujący do 2 kierunków poza strefą Schengen oraz pasażerowie
   przylatujący z tych kierunków, zgodnie ze schematem obsługi pasażera
   („tylko loty poza strefę Schengen”). Ok. 0,5% kontrolowanych pasażerów
   zostaje zawróconych (odloty) lub niewpuszczonych do hali przylotów
   (przyloty) – każde takie zdarzenie jest rejestrowane w logu.

3. **Dyspozytor** – rolę dyspozytora pełni proces Dyrektora portu. Dyrektor
   informuje kapitana o gotowości przyjęcia pasażerów na pokład oraz może
   wydać polecenie wcześniejszego odlotu (osobnym sygnałem).

4. **Odprawa biletowo-bagażowa** – odbywa się w kioskach samoobsługowych
   w hali odlotów: pasażer sam porównuje masę swojego bagażu z limitem Mi
   dla swojego lotu. Pasażer z bagażem przekraczającym limit wraca do
   terminala i kończy działanie. Po sygnale 2 odprawa jest zamknięta.

5. **Dane pasażera** – każdy pasażer odlatujący otrzymuje losowo: kierunek
   lotu (1–5), płeć, masę bagażu podręcznego oraz to, czy jest VIP-em
   (szansę na to podaje się jako parametr).

6. **Frustracja w kolejce do kontroli bezpieczeństwa** – każdy pasażer
   w kolejce ma licznik osób, które go wyprzedziły. Gdy licznik osiągnie
   wartość 3, pasażer otrzymuje pierwszeństwo i nikt nie może go już
   wyprzedzić.

7. **Obieg samolotów** – dla kierunku i dostępnych jest Si samolotów.
   Samolot po odlocie wraca po czasie Ti z losową liczbą pasażerów
   przylatujących, a po ich wyjściu do terminala może ponownie obsługiwać
   swój kierunek. Jeżeli przy gate nie ma dostępnego samolotu, pasażerowie
   czekają w strefie Gate.

8. **Czas symulacji** – czasy z treści (np. T = pół godziny) są skrócone:
   minuta w symulacji trwa np. 100 ms, żeby nie trzeba było czekać
   godzinami na wynik.

9. **Zakończenie symulacji:**
   - normalne – po obsłużeniu wszystkich pasażerów (liczba pasażerów
     podawana jest przy uruchomieniu);
   - po sygnale 2 Dyrektora – nowi pasażerowie nie przechodzą odprawy,
     a samoloty kończą pracę po przewiezieniu pasażerów, którzy już ją
     przeszli;
   - awaryjne (Ctrl+C / SIGINT) – wszystkie procesy kończą działanie.

     Niezależnie od sposobu zakończenia program usuwa wszystkie utworzone
     semafory, segmenty pamięci dzielonej, kolejki komunikatów i łącza nazwane.

10. **Logi** – choć treść tematu tego nie wymaga, przebieg symulacji jest
    zapisywany do pliku tekstowego: każdy proces dopisuje do wspólnego pliku
    linię z czasem symulacji, swoim identyfikatorem (PID), rolą i opisem
    zdarzenia. Te same komunikaty wypisywane są w terminalu, w kolorze
    zależnym od rodzaju procesu.

## 3. Procesy

Każda rola jest osobnym programem, uruchamianym za pomocą fork() i exec().

### 3.1. Role procesów

- **Dyrektor portu** (proces główny)
  - wczytuje i sprawdza parametry symulacji,
  - tworzy zasoby potrzebne do komunikacji między procesami,
  - uruchamia procesy pracowników i kapitanów, a w losowych odstępach czasu
    tworzy kolejnych pasażerów odlatujących,
  - pełni rolę dyspozytora: ogłasza boarding i może nakazać wcześniejszy
    odlot,
  - przyjmuje polecenia użytkownika (sygnał 1 – zamknięcie gate, sygnał 2 –
    zamknięcie odprawy, wcześniejszy odlot) i przekazuje je do procesów,
  - czeka na zakończenie procesów potomnych i na końcu usuwa wszystkie
    zasoby.

- **Kapitan samolotu** (jeden proces na każdy samolot, łącznie S1 + … + S5)
  - podstawia samolot przy gate swojego kierunku, gdy gate jest wolny,
  - przyjmuje pasażerów na pokład do limitu Pi,
  - po czasie T lub na polecenie dyspozytora sprawdza, czy schody są puste,
    i odlatuje,
  - po czasie Ti wraca z losową liczbą pasażerów przylatujących, czeka na
    jedno z 2 wejść do terminala i tworzy procesy pasażerów przylatujących,
  - następnie ponownie obsługuje swój kierunek.

- **Pracownik bezpieczeństwa** (obsługuje 3 stanowiska kontroli)
  - przyjmuje pasażerów na stanowiska (maks. 2 osoby tej samej płci),
  - pilnuje, aby żaden pasażer nie został wyprzedzony więcej niż 3 razy,
  - przepuszcza pasażera dalej lub zawraca go.

- **Pracownik kontroli paszportowej**
  - kontroluje pasażerów odlatujących i przylatujących z kierunków poza
    strefą Schengen,
  - ok. 0,5% kontrolowanych zawraca lub nie wpuszcza i rejestruje w logu.

- **Pasażer odlatujący** (jeden proces na pasażera)
  - przechodzi kolejno: odprawa w kiosku → kontrola bezpieczeństwa
    → kontrola paszportowa (jeśli dotyczy) → strefa Gate → schody → samolot.

- **Pasażer przylatujący** (jeden proces na pasażera, tworzony przez kapitana)
  - przechodzi: wyjście z samolotu → kontrola paszportowa (jeśli dotyczy)
    → hala przylotów → wyjście z terminala.

### 3.2. Komunikacja i synchronizacja

Procesy komunikują się za pomocą mechanizmów IPC (m.in. semaforów, pamięci
dzielonej, kolejek komunikatów) oraz sygnałów. Polecenia Dyrektora
przekazywane są sygnałami.

Gdy proces musi na coś poczekać, np. na wolne miejsce na schodach, jest
usypiany do chwili, aż to miejsce się zwolni. Nie sprawdza w pętli, czy
może już przejść dalej.

## 4. Parametry symulacji

Parametry podawane są przy uruchomieniu programu. Przed startem symulacji
Dyrektor sprawdza ich poprawność. Przy błędnej wartości wypisuje komunikat
i kończy działanie, nie tworząc żadnych zasobów.

| Parametr         | Znaczenie                                      | Warunek poprawności             |
| ---------------- | ---------------------------------------------- | ------------------------------- |
| liczba pasażerów | liczba pasażerów odlatujących w symulacji      | liczba całkowita > 0            |
| Pi               | pojemność samolotu dla kierunku i              | Pi > 0                          |
| Mi               | dopuszczalna masa bagażu dla kierunku i        | Mi > 0                          |
| Si               | liczba samolotów dla kierunku i                | 0 < Si ≤ 10                     |
| K                | pojemność schodów pasażerskich                 | 0 < K < Pi dla każdego kierunku |
| T                | czas między odlotami                           | T > 0                           |
| Ti               | czas powrotu samolotu z kierunku i             | Ti > 0                          |
| VIP              | prawdopodobieństwo, że pasażer jest VIP-em (%) | 0 – 100                         |

Liczba pasażerów ma górny limit, aby program nie utworzył więcej procesów,
niż system pozwala uruchomić jednemu użytkownikowi.

## 5. Testy

### Test 1 – Pojemność samolotu i schodów pasażerskich

- **Cel:** sprawdzenie, czy na pokład nie wejdzie więcej pasażerów niż Pi,
  a na schodach nie będzie jednocześnie więcej niż K osób.
- **Parametry:** mała pojemność samolotu (np. Pi = 5), małe schody
  (np. K = 2), duża liczba pasażerów (np. 100).
- **Przebieg:** uruchomienie symulacji i obserwacja boardingu przy gate.
- **Oczekiwany wynik:** w samolocie nigdy nie ma więcej niż Pi pasażerów,
  a na schodach więcej niż K osób. Kapitan odlatuje dopiero wtedy, gdy
  schody są puste. Pasażerowie, którzy się nie zmieścili, czekają na
  kolejny samolot.

### Test 2 – Kontrola bezpieczeństwa

- **Cel:** sprawdzenie zasad obsługi na stanowiskach kontroli
  bezpieczeństwa.
- **Parametry:** duża liczba pasażerów (np. 200), płeć losowana.
- **Przebieg:** uruchomienie symulacji i analiza logu wejść i wyjść ze
  stanowisk.
- **Oczekiwany wynik:** na każdym stanowisku jednocześnie przebywają
  maksymalnie 2 osoby i zawsze tej samej płci. Żaden pasażer nie zostaje
  przepuszczony więcej niż 3 razy. Po trzecim przepuszczeniu pasażer
  wchodzi jako następny.

### Test 3 – Polecenia Dyrektora (sygnał 1 i sygnał 2)

- **Cel:** sprawdzenie reakcji procesów na polecenia Dyrektora.
- **Parametry:** standardowe, duża liczba pasażerów.
- **Przebieg:** w trakcie boardingu wydanie sygnału 1 dla wybranego gate,
  a po chwili sygnału 2.
- **Oczekiwany wynik:** po sygnale 1 pasażerowie czekający przy wskazanym
  gate opuszczają terminal, a pozostałe gate działają dalej. Po sygnale 2
  nowi pasażerowie nie przechodzą odprawy, samoloty zabierają pasażerów,
  którzy już ją przeszli, i symulacja kończy się bez zawieszenia
  procesów.

### Test 4 – Przyloty i wejścia do terminala

- **Cel:** sprawdzenie, czy jednocześnie tylko 2 samoloty wypuszczają
  pasażerów do terminala.
- **Parametry:** kilka samolotów na kierunek (np. Si = 3) i ten sam krótki
  czas powrotu Ti dla wszystkich kierunków, tak aby samoloty wracały
  jednocześnie.
- **Przebieg:** uruchomienie symulacji i obserwacja powrotów samolotów.
- **Oczekiwany wynik:** jednocześnie pasażerów wypuszczają maksymalnie
  2 samoloty. Pozostałe czekają na zwolnienie wejścia, a po wyjściu
  pasażerów mogą ponownie obsługiwać swój kierunek.

### Test 5 – Przerwanie symulacji i usunięcie zasobów

- **Cel:** sprawdzenie, czy po przerwaniu symulacji nie zostają żadne
  procesy ani zasoby IPC.
- **Parametry:** standardowe, duża liczba pasażerów.
- **Przebieg:** przerwanie symulacji klawiszami Ctrl+C w trakcie
  działania, a następnie wywołanie poleceń `ps` i `ipcs`.
- **Oczekiwany wynik:** wszystkie procesy symulacji kończą działanie.
  Polecenie `ps` nie pokazuje żadnego z nich, a `ipcs` nie pokazuje
  pozostawionych semaforów, segmentów pamięci dzielonej ani kolejek
  komunikatów.

## 6. Struktura projektu

```
so-terminal-pasazerski/
├── config/           pliki z parametrami do testów
│   └── test1.txt     parametry testu 1
├── include/          pliki nagłówkowe
│   ├── common.h      stałe wspólne dla wszystkich programów
│   ├── errors.h      obsługa błędów
│   ├── log.h         komunikaty symulacji
│   ├── params.h      parametry symulacji
│   ├── semaphores.h  zestaw semaforów
│   └── shared_memory.h  pamięć dzielona ze stanem terminala
├── src/              pliki źródłowe
│   ├── director.c    proces główny – Dyrektor portu
│   ├── errors.c      obsługa błędów
│   ├── log.c         komunikaty symulacji
│   ├── params.c      parametry symulacji
│   ├── passenger.c   proces pasażera odlatującego
│   ├── semaphores.c  zestaw semaforów
│   └── shared_memory.c  pamięć dzielona ze stanem terminala
├── Makefile
└── README.md
```

Skompilowane programy trafiają do katalogu `bin/`, który nie jest częścią
repozytorium.

## 7. Kompilacja i uruchomienie

Wymagania: system Linux, kompilator `gcc`, program `make`.

Kompilacja wszystkich programów:

```
make
```

Uruchomienie symulacji:

```
./bin/director <liczba_pasazerow>
```

gdzie `liczba_pasazerow` to liczba całkowita z zakresu 1–1000, np.:

```
./bin/director 100
```

Opcjonalnie można podać plik z parametrami. Wartości z pliku zastępują
domyślne, a parametry, których w nim nie ma, pozostają domyślne:

```
./bin/director 100 config/test1.txt
```

Format pliku: w każdej linii nazwa parametru i jego wartość. Dla parametrów
zależnych od kierunku (P, M, S, Ti) podaje się 5 liczb, po jednej dla
każdego kierunku. Linie zaczynające się od `#` są pomijane.

```
P 5 5 5 5 5
K 2
```

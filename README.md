# Arkanoid (C++ / SFML 3)

Gra zręcznościowa typu Arkanoid napisana obiektowo w C++ z biblioteką SFML 3.
Projekt powstał na laboratorium z informatyki w roku akademickim 2026/27
(Etap I – projekt w C++). Gra jest tu środowiskiem do nauki projektowania
obiektowego: podziału na klasy o jasnych odpowiedzialnościach, hermetyzacji,
dziedziczenia i zarządzania cyklem życia obiektów.

![Rozgrywka](dokumentacja/zrzuty_ekranu/gra.png)

## Opis gry

Sterujesz paletką u dołu planszy i odbijasz piłkę w stronę bloków. Na planszy
jest 42 bloki (7 rzędów po 6). Kolor bloku oznacza jego wytrzymałość:

| Kolor     | Punkty życia | Rzędy        |
|-----------|--------------|--------------|
| Niebieski | 3            | górny rząd   |
| Żółty     | 2            | rzędy 2–3    |
| Czerwony  | 1            | rzędy 4–7    |

Każde trafienie odejmuje jeden punkt życia, a blok, który ich nie ma, znika.

- **Wygrana:** wszystkie bloki zostały zniszczone.
- **Przegrana:** piłka spadła poniżej dolnej krawędzi planszy.

## Funkcje

- menu główne: *Nowa gra*, *Wczytaj gre*, *Ostatnie wyniki*, *Wyjscie*,
- zapis stanu gry (paletka, piłka, bloki) do pliku tekstowego i wczytanie go z menu,
- ekran ostatnich wyników: pięć ostatnich gier (wygrana lub przegrana,
  liczba pozostałych bloków, czas gry), pamiętane między uruchomieniami,
- komunikaty diagnostyczne w konsoli.

## Sterowanie

| Gdzie              | Klawisz           | Działanie                              |
|--------------------|-------------------|----------------------------------------|
| Menu               | ↑ / ↓             | zmiana zaznaczonej opcji               |
| Menu               | Enter             | zatwierdzenie opcji                    |
| Gra                | A lub ←           | ruch paletki w lewo                    |
| Gra                | D lub →           | ruch paletki w prawo                   |
| Gra                | Z                 | zapis gry do `zapis.txt`               |
| Gra                | P                 | wypisanie stanu gry w konsoli          |
| Gra, Ostatnie wyniki | Esc             | powrót do menu                         |

Po zakończeniu gry program od razu pokazuje ekran *Ostatnie wyniki*.

## Komunikaty w konsoli

| Komunikat                                | Kiedy                                   |
|------------------------------------------|-----------------------------------------|
| `HIT PADDLE`                             | piłka odbiła się od paletki             |
| `MISS! KONIEC GRY`                       | piłka spadła poniżej planszy            |
| `WSZYSTKIE BLOKI ZNISZCZONE! WYGRANA`   | zniszczono ostatni blok                 |
| `Gra zapisana!`                          | udany zapis klawiszem Z                 |
| `Nie udalo sie wczytac zapis.txt`        | brak pliku zapisu lub plik uszkodzony   |

## Wymagania i uruchomienie

**Wymagania**

- Windows, Visual Studio **[UZUPEŁNIJ: wersja]**, platforma x64,
- SFML **[UZUPEŁNIJ: dokładna wersja 3.x]**, linkowanie statyczne,
- czcionka `arial.ttf` w katalogu roboczym programu **[UZUPEŁNIJ: czy plik jest w repozytorium, czy trzeba go skopiować z `C:\Windows\Fonts`]**.

**Kroki**

1. Sklonuj repozytorium:
   ```
   git clone https://github.com/patrykkasperowicz/projekt_informatyka_2026_27.git
   ```
2. Otwórz `projekt_sfml.sln` w Visual Studio.
3. Skonfiguruj SFML **[UZUPEŁNIJ: jak biblioteka jest podpięta w projekcie, np. zmienna środowiskowa albo ścieżka względna]**. Ustawienia, które muszą się zgadzać:
   - C/C++ → Preprocessor → `SFML_STATIC`,
   - C/C++ → General → Additional Include Directories → folder `include` biblioteki SFML,
   - Linker → General → Additional Library Directories → folder `lib` biblioteki SFML,
   - Linker → Input → Additional Dependencies (Release):
     `sfml-graphics-s.lib; sfml-window-s.lib; sfml-system-s.lib; freetype.lib; harfbuzz.lib; opengl32.lib; winmm.lib; gdi32.lib`
     (w konfiguracji Debug nazwy bibliotek SFML mają przyrostek `-s-d`) **[UZUPEŁNIJ: sprawdź zgodność z ustawieniami projektu]**.
4. Wybierz konfigurację **x64**, zbuduj projekt (Ctrl+Shift+B) i uruchom (F5).

Pliki `zapis.txt` i `wyniki.txt` powstają w katalogu roboczym programu
(przy uruchamianiu z Visual Studio jest to folder z plikiem `.vcxproj`).

## Struktura repozytorium

```
projekt_informatyka_2026_27/
├── README.md
├── LICENSE
├── .gitignore
├── projekt_sfml.sln
├── projekt_sfml/              kod źródłowy gry
│   ├── main.cpp               okno, pętla główna, maszyna stanów
│   ├── Game.h / Game.cpp      reguły i stan rozgrywki
│   ├── Paletka.h / .cpp       paletka gracza
│   ├── Pilka.h / .cpp         piłka i jej odbicia
│   ├── Stone.h / .cpp         pojedynczy blok
│   ├── menu.h / menu.cpp      menu główne
│   ├── gamestate.h            migawka stanu gry i zapis do pliku
│   ├── Wyniki.h / .cpp        lista ostatnich wyników
│   ├── EkranWynikow.h / .cpp  rysowanie ekranu wyników
│   └── wymiary.h              stałe wymiarów planszy
└── dokumentacja/                      dokumentacja
```

## Dokumentacja

- [Architektura](dokumentacja/architektura.md) – klasy, diagramy, przepływ danych,
- [Formaty plików](dokumentacja/pliki.md) – `zapis.txt` i `wyniki.txt`,
- [Decyzje projektowe](dokumentacja/decyzje-projektowe.md) – uzasadnienia, ograniczenia, rozszerzanie,
- [Testy](dokumentacja/testy.md) – opis testów i sposób ich uruchamiania.

## Znane ograniczenia

- Odbicie od bloku następuje zawsze w osi pionowej, także przy uderzeniu z boku.
- Ruch jest liczony na klatkę (limit 60 FPS), więc na wolnym komputerze gra zwolni.
- Czas gry po wczytaniu zapisu liczy się od zera.
- Wynik zapisuje się tylko po zakończeniu gry – wyjście klawiszem Esc go nie zapisuje.

Pełna lista i uzasadnienia: [decyzje projektowe](dokumentacja/decyzje-projektowe.md).

## Autor i licencja

Patryk Kasperowicz, Laboratorium informatyki 2026/27.
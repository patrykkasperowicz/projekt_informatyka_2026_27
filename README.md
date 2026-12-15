# Arkanoid (C++ / SFML 3)

Gra zręcznościowa typu Arkanoid napisana obiektowo w C++ z biblioteką SFML 3.
Projekt powstał na laboratorium z informatyki w roku akademickim 2026/27
(Etap I – projekt w C++). Gra jest tu środowiskiem do nauki projektowania
obiektowego: podziału na klasy o jasnych odpowiedzialnościach, hermetyzacji,
dziedziczenia i zarządzania cyklem życia obiektów.

![Rozgrywka](dokumentacja/zrzuty_ekranu/gra.png)

## Opis gry

Gra polega na sterowaniu paletką u dołu planszy i odbijasz piłkę w stronę bloków. Na planszy
są 42 bloki (7 rzędów po 6). Kolor bloku oznacza jego hp:

| Kolor     | Punkty życia | Rzędy        |
|-----------|--------------|--------------|
| Niebieski | 3            | rząd 1       |
| Żółty     | 2            | rzędy 2–3    |
| Czerwony  | 1            | rzędy 4–7    |

Każde trafienie odejmuje jeden punkt życia, a blok, który ich nie ma, znika.

- **Wygrana:** gdy wszystkie bloki zostały zniszczone.
- **Przegrana:** gdy piłka spadła poza obszar gry.

## Funkcje

- menu główne: *Nowa gra*, *Wczytaj gre*, *Ostatnie wyniki*, *Wyjscie*,
- zapis stanu gry (paletka, piłka, bloki) do pliku tekstowego i wczytanie go z menu,
- ekran ostatnich wyników: pięć ostatnich gier (wygrana lub przegrana, liczba pozostałych bloków, czas gry),

## Sterowanie

| Tryb               | Klawisz           | Działanie                              |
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

## Ograniczenia

- Odbicie od bloku następuje zawsze w osi pionowej, także przy uderzeniu z boku.
- Czas gry po wczytaniu zapisu liczy się od zera.
- Wynik zapisuje się tylko po zakończeniu gry – wyjście klawiszem Esc go nie zapisuje.

Pełna lista i uzasadnienia: [decyzje projektowe](dokumentacja/decyzje-projektowe.md).

## Autor

Patryk Kasperowicz, Laboratorium informatyki 2026/27.
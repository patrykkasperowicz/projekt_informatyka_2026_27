# Formaty plików

Program tworzy dwa pliki tekstowe. Oba powstają w **katalogu roboczym**
programu (przy uruchamianiu z Visual Studio jest to folder z plikiem
`.vcxproj`) i można je otworzyć w dowolnym edytorze.

## zapis.txt – zapis stanu gry

Tworzony klawiszem **Z** podczas gry, wczytywany opcją *Wczytaj gre* w menu.
Każdy zapis nadpisuje poprzedni.

### Format

```
PADDLE [x] [y]
BALL [x] [y] [vx] [vy]
BLOCKS_COUNT [liczba_blokow]
[x] [y] [hp]          <- jedna linia na każdy blok
```

### Przykład

```
PADDLE 320 440
BALL 324 303 4 3
BLOCKS_COUNT 42
0 50 3
107 50 3
214 50 3
...
```

### Znaczenie pól

| Linia | Pola |
|---|---|
| `PADDLE` | współrzędne środka paletki |
| `BALL` | współrzędne środka piłki oraz składowe prędkości (piksele na klatkę) |
| `BLOCKS_COUNT` | liczba bloków, które zostały na planszy |
| kolejne linie | lewy górny róg bloku (x, y) i jego punkty życia |

### Zasady

- Zapisywane są tylko bloki, które nadal istnieją. Zniszczone znikają z wektora
  wcześniej.
- Rozmiar bloku nie jest zapisywany. Przy wczytaniu program bierze go ze stałych
  w `Game.cpp`.
- Liczby są zapisywane w domyślnym formacie strumienia (sześć cyfr znaczących),
  więc współrzędne ułamkowe mogą być lekko zaokrąglone.
- Czas gry nie jest zapisywany, więc po wczytaniu liczy się od zera.

### Walidacja przy odczycie

Wczytanie się nie powiedzie (`loadFromFile` zwraca `false`), gdy:

- plik nie istnieje,
- linie nie zaczynają się od oczekiwanych etykiet `PADDLE`, `BALL`, `BLOCKS_COUNT`,
- liczba bloków jest ujemna,
- brakuje linii z danymi któregoś z bloków lub zawierają one tekst zamiast liczb.

Przy błędzie bieżąca gra pozostaje bez zmian, a w konsoli pojawia się
komunikat `Nie udalo sie wczytac zapis.txt`.

## wyniki.txt – ostatnie wyniki

Aktualizowany automatycznie po każdej zakończonej grze (wygranej lub
przegranej). Wczytywany przy starcie programu.

### Format

```
RESULTS_COUNT [liczba_wynikow]
[wygrana] [pozostale_bloki] [czas_w_sekundach]     <- jedna linia na każdą grę
```

### Przykład

```
RESULTS_COUNT 3
0 12 53.4167
1 0 140.2
0 30 8.15
```

### Znaczenie pól

| Pole | Wartości |
|---|---|
| `wygrana` | `1` – wygrana, `0` – przegrana |
| `pozostale_bloki` | liczba bloków, które zostały na planszy w chwili końca gry |
| `czas_w_sekundach` | czas rozgrywki liczony z `dt`, w sekundach |

### Zasady

- Program pamięta **pięć ostatnich** gier. Szósty wynik usuwa najstarszy.
- W pliku najnowszy wynik jest na końcu, a ekran *Ostatnie wyniki* pokazuje
  najnowszy na górze.
- Walidacja przy odczycie działa tak samo jak dla `zapis.txt`: nieprawidłowa
  etykieta, ujemna liczba wyników albo niepełna linia oznacza odrzucenie pliku,
  a lista wyników w programie pozostaje pusta.
- Wyjście z gry klawiszem Esc nie zapisuje wyniku.

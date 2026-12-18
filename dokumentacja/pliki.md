# Formaty plików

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
| `BALL` | współrzędne środka piłki oraz składowe prędkości |
| `BLOCKS_COUNT` | liczba bloków, które zostały na planszy |
| kolejne linie | lewy górny róg bloku (x, y) i jego punkty życia |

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
LICZBA_WYNIKOW [liczba_wynikow]
[wygrana] [pozostale_bloki] [czas_w_sekundach]     <- jedna linia na każdą grę
```

### Przykład

```
LICZBA_WYNIKOW 3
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

- Program pamięta **pięć ostatnich** gier. Szósty wynik usuwa najstarszy.
- W pliku najnowszy wynik jest na końcu, a ekran *Ostatnie wyniki* pokazuje
  najnowszy na górze.
- Wyjście z gry klawiszem Esc nie zapisuje wyniku.
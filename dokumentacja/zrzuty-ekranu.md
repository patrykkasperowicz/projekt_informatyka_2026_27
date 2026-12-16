# Zrzuty ekranu

Zrzuty pokazują działanie programu. Wszystkie pliki leżą w folderze
`zrzuty_ekranu` obok tego dokumentu.

## Menu główne

![Menu główne](zrzuty_ekranu/menu.png)

Cztery opcje: *Nowa gra*, *Wczytaj gre*, *Ostatnie wyniki*, *Wyjscie*.
Zaznaczona opcja jest podświetlona i pogrubiona, a nawigacja
działa strzałkami góra i dół.

## Rozgrywka

![Rozgrywka](zrzuty_ekranu/gra.png)

Paletka u dołu planszy, piłka nad nią i 42 bloki w trzech kolorach:
niebieskie (3 HP), żółte (2 HP) i czerwone (1 HP).

![Rozgrywka w trakcie](zrzuty_ekranu/gra_w_trakcie.png)

Po kilku trafieniach część bloków zniknęła, a pozostałe zmieniły kolor
zgodnie z liczbą punktów życia.

## Komunikaty w konsoli

Zdarzenia w grze są raportowane w konsoli.

![Odbicie od paletki](zrzuty_ekranu/konsola_hit_paddle.png)

`HIT PADDLE` pojawia się przy każdym odbiciu piłki od paletki.

![Przegrana](zrzuty_ekranu/konsola_miss.png)

`MISS! KONIEC GRY` pojawia się, gdy piłka spadnie poniżej dolnej krawędzi.

![Wygrana](zrzuty_ekranu/konsola_wygrana.png)

`WSZYSTKIE BLOKI ZNISZCZONE! WYGRANA` pojawia się po zniszczeniu ostatniego bloku.

![Zapis współrzędnych piłki, paletki i bloków](zrzuty_ekranu/konsola_odbicie_sciana.png)

Klawisz P wypisuje stan gry.

## Zapis i wczytanie gry

![Zapis gry](zrzuty_ekranu/zapis.png)

Klawisz Z zapisuje stan gry i wypisuje w konsoli `Gra zapisana!`.

![Plik zapisu](zrzuty_ekranu/zapis_plik.png)

Zawartość pliku `zapis.txt` (format opisuje [pliki.md](pliki.md)).

![Wczytana gra](zrzuty_ekranu/wczytanie.png)

Gra wznowiona z menu opcją *Wczytaj gre*: paletka, piłka i bloki są w tych
samych miejscach, w których zapisano grę.

## Ostatnie wyniki

![Ekran ostatnich wyników](zrzuty_ekranu/wyniki.png)

Po zakończeniu gry program pokazuje pięć ostatnich wyników: wygrana lub
przegrana, liczbę pozostałych bloków i czas gry. Najnowszy wynik jest na górze.

![Plik wyników](zrzuty_ekranu/wyniki_plik.png)

Zawartość pliku `wyniki.txt`.
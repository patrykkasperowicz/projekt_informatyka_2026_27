# Decyzje projektowe

Dokument zbiera najważniejsze decyzje podjęte przy projektowaniu gry wraz
z uzasadnieniem, a także znane ograniczenia i sposoby rozbudowy. Układ
odpowiada kryteriom oceny projektu.

## 1. Podział na klasy i odpowiedzialności

Każda klasa ma jedno zadanie, które da się opisać jednym zdaniem:

- `Paletka` i `Pilka` – stan i ruch jednego obiektu,
- `Stone` – blok z punktami życia,
- `Game` – reguły rozgrywki,
- `GameState` – migawka stanu i zapis do pliku,
- `Wyniki` – lista wyników, `EkranWynikow` – jej rysowanie,
- `Menu` – menu główne.

Dzięki temu zmiana w jednym miejscu (np. wyglądu ekranu wyników) nie wymusza
zmian w logice gry.

## 2. `Game` nie posiada okna

**Decyzja:** okno, zegar i pętla główna są w `main`. `Game` ma tylko
`update(dt)` i `render(target)`.

**Uzasadnienie:** polecenie projektu wymaga takiego podziału, ale ma też
konkretną zaletę: `Game` rysuje na dowolnym `sf::RenderTarget` i działa bez
okna, więc można ją testować i podłączyć do kolejnych ekranów (menu, wyniki)
bez zmian.

## 3. Maszyna stanów w `main` i nazwa `AppState`

**Decyzja:** stan aplikacji to `enum class AppState { Menu, Playing, Scores, Exiting }`.

**Uzasadnienie:** w jednym poleceniu enum nazywa się `GameState`, a w innym tak
samo nazywa się klasa przechowująca migawkę stanu gry. Dwie rzeczy o tej samej
nazwie nie mogą istnieć w jednym zakresie, więc enum dostał nazwę `AppState`.
Opisuje zresztą stan całej aplikacji, a nie samej gry.

## 4. `Stone` dziedziczy po `sf::RectangleShape`

**Decyzja:** blok publicznie dziedziczy po prostokącie SFML.

**Uzasadnienie:** wymaga tego polecenie. Blok jest prostokątem, więc dostaje za
darmo pozycję, rozmiar i możliwość rysowania, a `Stone` dodaje własny stan
(punkty życia, flagę zniszczenia) i regułę rysowania.

**Kompromis:** dziedziczenie publiczne wystawia na zewnątrz cały interfejs
kształtu (np. `setFillColor`), więc hermetyzacja jest słabsza niż przy
trzymaniu prostokąta jako pola prywatnego. Alternatywą jest kompozycja
(prywatne pole `sf::RectangleShape` i własne gettery).

## 5. Hermetyzacja i `const`

- Wszystkie pola klas są prywatne. Dostęp odbywa się przez metody publiczne.
- Gettery i metody tylko odczytujące są oznaczone `const`, podobnie `draw`.
- Obiekty przekazywane tylko do odczytu trafiają przez `const&` (`capture`,
  `collidePaddle`), a obiekty, które funkcja ma zmienić, przez `&` (`apply`).
  Dzięki temu nie ma niepotrzebnego kopiowania, a kompilator pilnuje, żeby
  funkcja nie zmieniła tego, czego nie powinna.

## 6. Pozycja i prędkość jako `sf::Vector2f`

**Decyzja:** zamiast osobnych `getX()` i `getY()` klasy udostępniają
`getPosition()` (oraz `getVelocity()` w `Pilka`), zwracające `sf::Vector2f`.

**Uzasadnienie:** pozycja to jedna wielkość. Interfejs jest węższy, zgodny
z `setPosition(sf::Vector2f)` i `reset(...)` oraz z polami `GameState`,
które też są wektorami. `sf::Vector2f` to para liczb `x`, `y`, a nie
`std::vector`, który jest dynamiczną tablicą.

## 7. Stałe wymiarów w jednym miejscu

**Decyzja:** rozmiary logicznej planszy leżą w `wymiary.h`
(`Plansza::SZEROKOSC`, `Plansza::WYSOKOSC`), a wymiary siatki bloków w
anonimowej przestrzeni nazw w `Game.cpp`.

**Uzasadnienie:** zmiana wymiaru wymaga edycji jednego miejsca, a nie
wyszukiwania liczb 640 i 480 w kilku plikach.

## 8. Plansza 640 × 480 skalowana do okna 800 × 600

**Decyzja:** logika gry liczy współrzędne na planszy 640 × 480, a `Game::render`
ustawia widok, który skaluje ją do okna.

**Uzasadnienie:** polecenie o menu wymaga okna 800 × 600, a wcześniejsze
polecenia (paletka, piłka, bloki) zakładają wymiary 640 × 480. Widok pozwala
spełnić oba bez przeliczania współrzędnych. Proporcje są identyczne (4:3).

## 9. Zarządzanie pamięcią i cyklem życia obiektów

- `Game` przechowuje paletkę, piłkę i wektor bloków **przez wartość**.
  Obiekty powstają razem z grą i znikają razem z nią. W projekcie nie ma `new`
  ani `delete`, bo pamięcią bloków zarządza `std::vector`.
- Bloki są tworzone w miejscu (`emplace_back`) po wcześniejszym `reserve`.
- Zniszczone bloki usuwa idiom `erase` z `remove_if`, więc zniszczony blok nie
  zajmuje miejsca ani nie trafia do zapisu.
- Nowa gra to `game = Game();` – powstaje świeży obiekt, który zastępuje stary.
  Bez okna w klasie `Game` takie przypisanie jest możliwe.

## 10. `GameState`: same dane i bezpieczny odczyt

**Decyzja:** `GameState` jest kontenerem danych (bez rysowania i kolizji).
`loadFromFile` wczytuje całość do zmiennych tymczasowych, a dane w obiekcie
nadpisuje dopiero po udanym odczycie. `apply` odtwarza paletkę, piłkę
i bloki w obiektach gry.

**Uzasadnienie:** uszkodzony plik nie może zostawić gry w połowie
wczytanym stanie. Format plików opisuje [pliki.md](pliki.md).

## 11. Format tekstowy z etykietami

**Decyzja:** pliki zapisu są tekstowe i mają etykiety (`PADDLE`, `BALL`,
`BLOCKS_COUNT`).

**Uzasadnienie:** można je przeczytać i poprawić ręcznie, a etykiety pozwalają
odrzucić plik w niewłaściwym formacie. Użyto prostych strumieni `ofstream`
i `ifstream`, tak jak w materiałach z zajęć.

## 12. Wyniki jako osobne klasy

**Decyzja:** `Game` nie zna klasy wyników. Udostępnia gettery (`isWon`,
`getPozostaleBloki`, `getCzasGry`), z których `main` składa `WynikGry`
i przekazuje go do `Wyniki`. `Wyniki` nie zna SFML, a `EkranWynikow` tylko
rysuje.

**Uzasadnienie:** każdą z tych klas można zrozumieć i sprawdzić osobno.
`Wyniki` da się testować bez okna i bez czcionki.

## 13. Warunki końca gry

- **Wygrana:** po usunięciu zniszczonych bloków wektor jest pusty.
- **Przegrana:** dolny punkt piłki jest poniżej dolnej krawędzi planszy.

W obu przypadkach `Game` ustawia flagę `m_koniecGry`, a decyzję, co dalej
(zapis wyniku, zmiana stanu), podejmuje `main`.

## 14. Obsługa klawiszy

- Akcje jednorazowe (menu, Z, P, Esc) są zdarzeniami `KeyPressed`, a powtarzanie
  klawisza jest wyłączone. Zapis klawiszem Z odbywa się więc raz na naciśnięcie,
  a nie raz na klatkę.
- Ruch paletki wymaga ciągłego odczytu klawiszy, więc `Game::update` używa
  `sf::Keyboard::isKeyPressed`.

## 15. Zabezpieczenie przed brakiem czcionki

`Menu` wypisuje komunikat, gdy nie znajdzie `arial.ttf`, i chroni metody
`przesunG`, `przesunD` przed pustym wektorem tekstów. `EkranWynikow` wypisuje
taki sam komunikat. Dzięki temu brak pliku czcionki nie kończy się awarią
w menu.

## Znane ograniczenia

| Ograniczenie | Skutek | Możliwa poprawa |
|---|---|---|
| Odbicie od bloku zawsze w osi pionowej | uderzenie z boku odbija jak od góry lub dołu | wybór osi odbicia według mniejszego nakładania się piłki i bloku |
| Ruch liczony na klatkę | na wolnym komputerze gra zwalnia | prędkość w pikselach na sekundę mnożona przez `dt` |
| Czas gry po wczytaniu zapisu liczy się od zera | wynik po wczytanej grze ma krótszy czas | dopisanie czasu do pliku zapisu |
| Wynik zapisywany tylko po końcu gry | wyjście klawiszem Esc nie zostawia śladu | zapis wyniku z oznaczeniem „przerwana” |
| Brak pauzy | Esc porzuca rozgrywkę | dodatkowy stan `Paused` w `AppState` |
| Jeden plik zapisu | każdy zapis nadpisuje poprzedni | kilka slotów zapisu |

## Rozszerzalność – jak dodać nową funkcję

- **Nowy poziom wytrzymałości bloku (np. 4 HP):** zwiększyć rozmiar tablicy
  `m_colorLUT` w `Stone.h` i `Stone.cpp`, dodać kolor i zmienić wzór `L`
  w generatorze poziomu w `Game.cpp`.
- **Inne wymiary planszy lub siatki bloków:** zmienić `wymiary.h`
  oraz stałe w `Game.cpp`. Wymiary okna są w `main`.
- **Nowy ekran (np. pomoc):** dodać wartość w `AppState`, obsługę klawiszy
  i rysowanie w `main` oraz klasę rysującą na wzór `EkranWynikow`.
- **Dodatkowe dane w wyniku (np. punkty):** dopisać pole do `WynikGry`
  i jedną kolumnę w zapisie i odczycie `Wyniki`.

## Powiązanie z kryteriami oceny

| Kryterium | Gdzie opisane |
|---|---|
| Projekt rozwiązania i modelowanie scenerii | [architektura.md](architektura.md), punkt 1 niniejszego dokumentu |
| Modułowy kod i paradygmaty obiektowe | punkty 1, 2, 12 |
| Hermetyzacja | punkty 4, 5, 6 |
| Dynamiczna obsługa obiektów | punkt 9 |
| Niezależność klas i testowalność | punkty 2, 12 oraz [testy.md](testy.md) |
| Rozszerzalność i czytelność | punkty 3, 7 oraz sekcja o rozszerzaniu |

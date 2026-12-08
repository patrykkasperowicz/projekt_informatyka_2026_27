# Architektura

Dokument opisuje, z jakich klas składa się gra, za co każda odpowiada i jak
współpracują. Diagramy są zapisane w Mermaid, więc GitHub wyświetla je
bezpośrednio w przeglądarce.

## 1. Przegląd

Program ma trzy warstwy:

- **dane i reguły gry:** `Paletka`, `Pilka`, `Stone` oraz `Game`, która je
  posiada i prowadzi rozgrywkę,
- **trwałość:** `GameState` (zapis i odczyt stanu gry) oraz `Wyniki` (lista
  ostatnich wyników),
- **prezentacja i sterowanie:** `Menu`, `EkranWynikow` i `main`, który
  zarządza oknem, zdarzeniami i stanem aplikacji.

Klasa `Game` nie zna okna, menu ani wyników. Dostaje czas (`update`) i cel
rysowania (`render`) od `main`.

## 2. Struktura plików

```
projekt_sfml/
├── main.cpp
├── Game.h / Game.cpp
├── Paletka.h / Paletka.cpp
├── Pilka.h / Pilka.cpp
├── Stone.h / Stone.cpp
├── menu.h / menu.cpp
├── gamestate.h
├── Wyniki.h / Wyniki.cpp
├── EkranWynikow.h / EkranWynikow.cpp
└── wymiary.h
```

## 3. Klasy i odpowiedzialności

| Klasa / plik | Odpowiedzialność | Kluczowy interfejs |
|---|---|---|
| `Paletka` | stan i ruch paletki gracza, pilnowanie granic planszy | `moveLeft`, `moveRight`, `clampToBounds`, `getPosition`, `setPosition` |
| `Pilka` | ruch piłki, odbicia od ścian i od paletki | `move`, `bounceX`, `bounceY`, `collideWalls`, `collidePaddle`, `getPosition`, `getVelocity`, `reset` |
| `Stone` | pojedynczy blok: punkty życia, kolor, zniszczenie; dziedziczy po `sf::RectangleShape` | `trafienie`, `aktualizujKolor`, `isDestroyed`, `getHP`, `draw` |
| `Game` | reguły rozgrywki: ruch, kolizje piłki z blokami, warunki końca, czas gry, zapis i odczyt | `update`, `render`, `isGameOver`, `isWon`, `getPozostaleBloki`, `getCzasGry`, `saveGame`, `loadGame` |
| `GameState` | migawka stanu gry (same dane, bez reguł), zapis do pliku i odczyt, odtworzenie obiektów gry | `capture`, `saveToFile`, `loadFromFile`, `apply` |
| `Menu` | wyświetlanie i nawigacja menu głównego | `przesunG`, `przesunD`, `getSelectedItem`, `draw` |
| `Wyniki` | lista ostatnich wyników (maksymalnie 5), zapis i odczyt `wyniki.txt`; nie zależy od SFML | `dodaj`, `getLista`, `saveToFile`, `loadFromFile` |
| `EkranWynikow` | rysowanie ekranu wyników | `draw` |
| `main.cpp` | okno, zegar, pętla główna, obsługa zdarzeń, maszyna stanów `AppState` | – |
| `wymiary.h` | stałe wymiarów logicznej planszy (`Plansza::SZEROKOSC`, `Plansza::WYSOKOSC`) | – |

Struktury pomocnicze: `BlockData` (`Stone.h`: pozycja i HP bloku) oraz
`WynikGry` (`Wyniki.h`: wygrana, pozostałe bloki, czas).

## 4. Diagram klas

```mermaid
classDiagram
    class RectangleShape {
        <<SFML>>
    }

    class Game {
        -Paletka m_paletka
        -Pilka m_pilka
        -vector~Stone~ m_bloki
        -bool m_koniecGry
        -bool m_wygrana
        -Time m_czasGry
        +update(Time dt)
        +render(RenderTarget target)
        +isGameOver() bool
        +isWon() bool
        +getPozostaleBloki() int
        +getCzasGry() float
        +saveGame(string filename) bool
        +loadGame(string filename) bool
        +printState()
    }

    class Paletka {
        -float x
        -float y
        -float szerokosc
        -float wysokosc
        -float predkosc
        +moveLeft()
        +moveRight()
        +clampToBounds(float width)
        +draw(RenderTarget target)
        +getPosition() Vector2f
        +setPosition(Vector2f pos)
    }

    class Pilka {
        -float x
        -float y
        -float vx
        -float vy
        -float radius
        +move()
        +bounceX()
        +bounceY()
        +collideWalls(float width, float height)
        +collidePaddle(Paletka p) bool
        +draw(RenderTarget target)
        +getPosition() Vector2f
        +getVelocity() Vector2f
        +reset(Vector2f pos, Vector2f vel)
    }

    class Stone {
        -int m_punktyZycia
        -bool m_jestZniszczony
        -array~Color~ m_colorLUT
        +trafienie()
        +aktualizujKolor()
        +isDestroyed() bool
        +getHP() int
        +draw(RenderTarget target)
    }

    class GameState {
        -Vector2f paddlePosition
        -Vector2f ballPosition
        -Vector2f ballVelocity
        -vector~BlockData~ blocks
        +capture(Paletka pa, Pilka pi, vector~Stone~ stone)
        +saveToFile(string filename) bool
        +loadFromFile(string filename) bool
        +apply(Paletka p, Pilka b, vector~Stone~ stones, Vector2f blockSize)
    }

    class BlockData {
        +float x
        +float y
        +int hp
    }

    class Wyniki {
        -vector~WynikGry~ m_lista
        +dodaj(WynikGry wynik)
        +getLista() vector~WynikGry~
        +saveToFile(string filename) bool
        +loadFromFile(string filename) bool
    }

    class WynikGry {
        +bool wygrana
        +int pozostaleBloki
        +float czasSekundy
    }

    class Menu {
        -Font font
        -vector~Text~ menu
        -int selectedItem
        +przesunG()
        +przesunD()
        +getSelectedItem() int
        +draw(RenderWindow window)
    }

    class EkranWynikow {
        -Font m_font
        +draw(RenderTarget target, Wyniki wyniki)
    }

    Stone --|> RectangleShape
    Game *-- Paletka
    Game *-- Pilka
    Game "1" *-- "*" Stone
    Pilka ..> Paletka : odczytuje pozycję paletki
    Game ..> GameState : zapis i odczyt
    GameState ..> Paletka : capture i apply
    GameState ..> Pilka : capture i apply
    GameState ..> Stone : capture i apply
    GameState *-- BlockData
    Wyniki *-- WynikGry
    EkranWynikow ..> Wyniki : rysuje
```

`Game` jest właścicielem paletki, piłki i bloków (kompozycja: obiekty powstają i
znikają razem z grą). `GameState` tylko odczytuje stan obiektów i zapisuje go
z powrotem, nie przechowuje żadnych wskaźników do nich.

## 5. Maszyna stanów aplikacji

`main` przechowuje bieżący stan w zmiennej typu `enum class AppState`.

```mermaid
stateDiagram-v2
    [*] --> Menu
    Menu --> Playing : Enter na Nowa gra lub udane Wczytaj gre
    Menu --> Scores : Enter na Ostatnie wyniki
    Menu --> Exiting : Enter na Wyjscie
    Playing --> Menu : Esc
    Playing --> Scores : koniec gry (wygrana lub przegrana)
    Scores --> Menu : Esc
    Exiting --> [*]
```

| Stan | Obsługiwane klawisze | Logika | Rysowanie |
|---|---|---|---|
| `Menu` | ↑, ↓, Enter | brak | `menu.draw(window)` |
| `Playing` | Esc, Z, P (oraz A, D, ←, → odczytywane w `Game::update`) | `game.update(dt)` | `game.render(window)` |
| `Scores` | Esc | brak | `ekranWynikow.draw(window, wyniki)` |
| `Exiting` | – | zamknięcie okna | – |

Klawisze jednorazowe (menu, Z, P, Esc) obsługiwane są jako zdarzenia
`KeyPressed` w pętli zdarzeń. Powtarzanie klawisza jest wyłączone
(`setKeyRepeatEnabled(false)`), więc jedno naciśnięcie wywołuje jedną akcję.
Ruch paletki wymaga ciągłego odczytu, dlatego `Game::update` pyta o stan
klawiszy (`isKeyPressed`).

## 6. Pętla główna

```mermaid
flowchart TD
    A["dt = deltaClock.restart()"] --> B["Obsługa zdarzeń (pollEvent)"]
    B --> C{"Stan Exiting?"}
    C -- tak --> Z["window.close()"]
    C -- nie --> D{"Stan Playing?"}
    D -- tak --> E["game.update(dt)"]
    E --> F{"Koniec gry?"}
    F -- tak --> G["Dodanie wyniku, zapis wyniki.txt, stan = Scores"]
    F -- nie --> H
    D -- nie --> H["window.clear()"]
    G --> H
    H --> I["Rysowanie zależne od stanu: menu, gra lub wyniki"]
    I --> J["window.display()"]
    J --> A
```

Limit `setFramerateLimit(60)` sprawia, że jedna iteracja trwa około 16,7 ms.
`dt` służy do liczenia czasu gry. Ruch obiektów jest liczony w pikselach
na klatkę.

## 7. Jedna klatka gry (`Game::update`)

1. Do czasu gry dodawane jest `dt`.
2. Klawisze A / ← i D / → przesuwają paletkę, potem `clampToBounds`
   zatrzymuje ją na krawędziach planszy.
3. Piłka wykonuje ruch (`move`), potem `collideWalls` odbija ją od lewej,
   prawej i górnej ściany.
4. `collidePaddle` odbija piłkę od paletki, jeśli nadleciała od góry
   (wtedy w konsoli pojawia się `HIT PADDLE`).
5. Pętla po blokach znajduje pierwszy blok, który nachodzi na piłkę. Taki blok
   dostaje `trafienie()`, piłka odbija się w osi Y, a pętla się przerywa
   (najwyżej jedno trafienie na klatkę).
6. Zniszczone bloki są usuwane z wektora (`erase` z `remove_if`).
7. Sprawdzenie końca gry: brak bloków oznacza wygraną, piłka poniżej dolnej
   krawędzi oznacza przegraną. W obu przypadkach ustawiana jest flaga
   `m_koniecGry`, którą odczytuje `main`.

## 8. Zapis i wczytanie gry

```mermaid
sequenceDiagram
    participant M as main
    participant G as Game
    participant S as GameState
    participant F as zapis.txt

    M->>G: saveGame zapis.txt (klawisz Z)
    G->>S: capture paletka, pilka, bloki
    G->>S: saveToFile zapis.txt
    S->>F: PADDLE, BALL, BLOCKS_COUNT, bloki

    Note over M,F: Wczytanie z menu
    M->>G: loadGame zapis.txt
    G->>S: loadFromFile zapis.txt
    S->>F: odczyt i sprawdzenie formatu
    G->>S: apply paletka, pilka, bloki, rozmiar bloku
```

`loadFromFile` najpierw wczytuje całość do zmiennych tymczasowych. Dane
w obiekcie są nadpisywane dopiero po udanym odczycie, więc uszkodzony plik
nie psuje bieżącego stanu. Format pliku opisuje [pliki.md](pliki.md).

## 9. Współrzędne i skalowanie

Cała logika gry działa na logicznej planszy 640 × 480
(`Plansza::SZEROKOSC`, `Plansza::WYSOKOSC`). Okno ma 800 × 600, a metoda
`Game::render` ustawia widok (`sf::View`) o rozmiarze planszy, więc SFML sam
skaluje obraz na całe okno. Proporcje obu rozmiarów są takie same (4:3), więc
obraz nie jest zniekształcony. Po narysowaniu gry przywracany jest domyślny
widok, na którym rysuje się menu.

## 10. Kto o kim wie

- `Game` nie zna `Menu`, `Wyniki`, `EkranWynikow` ani okna. Udostępnia
  gettery, z których `main` składa wynik gry.
- `Wyniki` nie zna SFML i nie zna `Game`.
- `EkranWynikow` tylko rysuje to, co dostanie.
- `GameState` zawiera same dane i operacje na plikach. Nie rysuje i nie
  liczy kolizji.
- Jedyne klasy, które łączy `main`, to `Menu`, `Game`, `Wyniki` i `EkranWynikow`.

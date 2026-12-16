#include <SFML/Graphics.hpp>
#include <iostream>
#include "Game.h"
#include "menu.h"
#include "wyniki.h"
#include "ekranWynikow.h"

enum class AppState { Menu, Playing, Scores, Exiting };

int main()
{
	sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Arkanoid");
	window.setFramerateLimit(60);
	window.setKeyRepeatEnabled(false);

	Menu menu(window.getSize().x, window.getSize().y);
	Game game;
	AppState currentState = AppState::Menu;
	sf::Clock deltaClock;

	Wyniki wyniki;
	if (wyniki.loadFromFile("wyniki.txt"))
		std::cout << "Wczytano wyniki: " << wyniki.getLista().size() << "\n";
	else {
		std::cout << "Nie udalo sie wczytac wyniki.txt (lub pierwsze uruchomienie)\n";
	}
	EkranWynikow ekranWynikow;

	while (window.isOpen())
	{
		sf::Time dt = deltaClock.restart();

		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				window.close();

			if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
			{
				switch (currentState){
				case AppState::Menu:
					if (keyPressed->scancode == sf::Keyboard::Scancode::Up) {
						menu.przesunG();
					}
						
					else if (keyPressed->scancode == sf::Keyboard::Scancode::Down) {
						menu.przesunD();
					}	
					else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter){
						switch (menu.getSelectedItem()){
						case 0:
							game = Game();
							currentState = AppState::Playing;
							break;
						case 1:
							if (game.loadGame("zapis.txt"))
								currentState = AppState::Playing;
							else
								std::cout << "Nie udalo sie wczytac zapis.txt\n";
							break;
						case 2:
							currentState = AppState::Scores;
							break;
						case 3:
							currentState = AppState::Exiting;
							break;
						}
					}
					break;

				case AppState::Playing:
					if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
						currentState = AppState::Menu;
					else if (keyPressed->scancode == sf::Keyboard::Scancode::Z)
					{
						if (game.saveGame("zapis.txt"))
							std::cout << "Gra zapisana!\n";
						else
							std::cout << "Blad zapisu!\n";
					}
					else if (keyPressed->scancode == sf::Keyboard::Scancode::P)
						game.printState();
					break;

				case AppState::Scores:
					if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
						currentState = AppState::Menu;
					break;
				}

			}
		}

		if (currentState == AppState::Exiting)
		{
			window.close();
			continue;
		}

		if (currentState == AppState::Playing)
		{
			game.update(dt);
			if (game.isGameOver()) {
				wyniki.dodaj({ game.isWon(), game.getPozostaleBloki(), game.getCzasGry() });
				if (!wyniki.saveToFile("wyniki.txt")) {
					std::cout << "Blad zapisu wynikow!\n";
				}
				currentState = AppState::Scores;
			}
		}

		window.clear(sf::Color(20, 20, 30));
		if (currentState == AppState::Menu) {
			menu.draw(window);
		}
		else if (currentState == AppState::Playing) {
			game.render(window);
		}
		else if (currentState == AppState::Scores) {
			ekranWynikow.draw(window, wyniki);
		}
		window.display();
	}
	return 0;
}

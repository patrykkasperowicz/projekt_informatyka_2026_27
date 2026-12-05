#include <SFML/Graphics.hpp>
#include <algorithm>
#include "Game.h"
#include "gamestate.h"
#include <iostream>

namespace {
	const int ILOSC_KOLUMN = 6;
	const int ILOSC_WIERSZY = 7;
	const float ROZMIAR_BLOKU_Y = 25.f;
	const float ROZMIAR_BLOKU_X = (640.f - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;
}

Game::Game():/* m_window(sf::VideoMode({ 640, 480 }), "Arkanoid test"),*/
	m_paletka(320.f, 440.f, 100.f, 20.f, 8.f),
	m_pilka(320.f, 200.f, 4.f, 3.f, 8.f){
	//m_window.setFramerateLimit(60);
	m_bloki.reserve(ILOSC_KOLUMN * ILOSC_WIERSZY);

	for (int y = 0; y < ILOSC_WIERSZY; y++) {
		for (int x = 0; x < ILOSC_KOLUMN; x++) {
			sf::Vector2f pos(x * (ROZMIAR_BLOKU_X + 2.f), (y * (ROZMIAR_BLOKU_Y + 2.f)));
			sf::Vector2f size(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y);
			int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;
			m_bloki.emplace_back(pos, size, L);
		}
	}
}

//void Game::run() {
//	while (m_window.isOpen()) {
//		sf::Time dt = m_deltaClock.restart();
//		processEvents();
//		update(dt);
//		render();
//	}
//}
//
//void Game::processEvents() {
//	while (const std::optional event = m_window.pollEvent()) {
//		if (event->is<sf::Event::Closed>()) {
//			m_window.close();
//		}
//	}
//}

void Game::update(sf::Time dt) {
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
		m_paletka.moveLeft();
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
		m_paletka.moveRight();
	}

	//bool wcisniete = false;
	//if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::P) && !wcisniete) {
	//	GameState gamestate;
	//	gamestate.capture(m_paletka, m_pilka, m_bloki);
	//	gamestate.print();
	//	wcisniete = true;
	//}

	m_paletka.clampToBounds(640.f);

	m_pilka.move();
	m_pilka.collideWalls(640.f, 480.f);

	if (m_pilka.collidePaddle(m_paletka)) {
		std::cout << "HIT PADDLE\n";
	}

	for (auto& blok : m_bloki) {
		if (!blok.isDestroyed()) {
			sf::Vector2f bPos = blok.getPosition();
			sf::Vector2f bSize = blok.getSize();
			float px = m_pilka.getX();
			float py = m_pilka.getY();
			float r = m_pilka.getRadius();

			if (px + r >= bPos.x && px - r <= bPos.x + bSize.x &&
				py + r >= bPos.y && py - r <= bPos.y + bSize.y) {
				blok.trafienie();
				m_pilka.bounceY();
				break;
			}
		}
	}
	m_bloki.erase(
		std::remove_if(m_bloki.begin(), m_bloki.end(),
			[](const Stone& b) { return b.isDestroyed(); }),
		m_bloki.end()
	);

	if (m_pilka.getY() - m_pilka.getRadius() > 480.f) {
		std::cout << "MISS! KONIEC GRY\n";
		m_koniecGry = true;
	}
}

void Game::render(sf::RenderTarget& target) {
	sf::View view(sf::FloatRect({ 0.f, 0.f }, { 640.f, 480.f }));
	target.setView(view);

	m_paletka.draw(target);
	m_pilka.draw(target);
	for (const Stone& blok : m_bloki) {
		blok.draw(target);
	}
	target.setView(target.getDefaultView());
}

bool Game::saveGame(const std::string& filename) {
	GameState state;
	state.capture(m_paletka, m_pilka, m_bloki);
	return state.saveToFile(filename);
}

bool Game::loadGame(const std::string& filename) {
	GameState state;
	if (!state.loadFromFile(filename)) {
		return false;
	}
	state.apply(m_paletka, m_pilka, m_bloki, sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y));
	m_koniecGry = false;
	return true;
}

void Game::printState() {
	GameState state;
	state.capture(m_paletka, m_pilka, m_bloki);
	state.print();
}
#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include "Stone.h"
#include "Paletka.h"
#include "Pilka.h"
#include <string>

class Game {
private:
	//sf::RenderWindow m_window;
	//sf::Clock m_deltaClock;
	Paletka m_paletka;
	Pilka m_pilka;
	std::vector<Stone> m_bloki;
	bool m_koniecGry = false;

	//void processEvents();

public:
	Game();
	void update(sf::Time dt);
	void render(sf::RenderTarget& target);
	bool isGameOver() const { return m_koniecGry; }
	//void run();
	bool saveGame(const std::string& filename);
	bool loadGame(const std::string& filename);
	void printState();
};
#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include "Stone.h"
#include "Paletka.h"
#include "Pilka.h"

class Game {
private:
	sf::RenderWindow m_window;
	sf::Clock m_deltaClock;
	Paletka m_paletka;
	Pilka m_pilka;
	std::vector<Stone> m_bloki;

	void processEvents();
	void update(sf::Time dt);
	void render();

public:
	Game();
	void run();
};
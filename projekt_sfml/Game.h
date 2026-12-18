#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Stone.h"
#include "Paletka.h"
#include "Pilka.h"
#include <string>

class Game {
private:
	Paletka m_paletka;
	Pilka m_pilka;
	std::vector<Stone> m_bloki;
	bool m_koniecGry = false;
	sf::Time m_czasGry = sf::Time::Zero;
	bool m_wygrana = false;

public:
	Game();
	void update(sf::Time dt);
	void render(sf::RenderTarget& target);
	bool isGameOver() const { return m_koniecGry; }
	bool saveGame(const std::string& filename);
	bool loadGame(const std::string& filename);
	void printState();
	bool isWon() const { return m_wygrana; }
	float getCzasGry() const { return m_czasGry.asSeconds(); }
	int getPozostaleBloki() const { return static_cast<int>(m_bloki.size()); }
};
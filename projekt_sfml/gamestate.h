#pragma once
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include <SFML/Graphics.hpp>

struct BlockData {
	float x, y;
	int hp;
};

class GameState {
private:
	sf::Vector2f paddlePosition; //– pozycja paletki.
	sf::Vector2f ballPosition; //– pozycja pi³ki.
	sf::Vector2f ballVelocity; //– wektor prêdkoœci pi³ki(niezbêdny, by po wczytaniu pi³ka lecia³a w tê sam¹ stronê).
	std::vector<BlockData> blocks;

public:
	void capture(Paletka& pa, Pilka& pi);
	void print();
};

void GameState::capture(Paletka& pa, Pilka& pi) {
	paddlePosition = pa.getPosition();
	ballPosition = sf::Vector2f({ pi.getX(), pi.getY() });
}

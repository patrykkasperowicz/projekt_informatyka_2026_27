#pragma once
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include <SFML/Graphics.hpp>
#include "Stone.h"
#include <iostream>


class GameState {
private:
	sf::Vector2f paddlePosition; //– pozycja paletki.
	sf::Vector2f ballPosition; //– pozycja pi³ki.
	sf::Vector2f ballVelocity; //– wektor prêdkoœci pi³ki(niezbêdny, by po wczytaniu pi³ka lecia³a w tê sam¹ stronê).
	std::vector<BlockData> blocks;

public:
	void capture(Paletka& pa, Pilka& pi, const std::vector<Stone>& stone);
	void print();
};

void GameState::capture(Paletka& pa, Pilka& pi, const std::vector<Stone>& stone) {
	paddlePosition = { pa.getX(), pa.getY() };
	ballPosition = { pi.getX(), pi.getY() };
	ballVelocity = { pi.getVx(), pi.getVy() };

	blocks.clear();
	for (const Stone& blok : stone) {
		BlockData blockdata;
		const sf::Vector2f position = blok.getPosition();
		const sf::Vector2f size = blok.getSize();
		blockdata.x = position.x;
		blockdata.y = position.y;
		blockdata.hp = blok.getHP();
		blocks.push_back(blockdata);
	}
}

void GameState::print() {
	std::cout << "PADDLE [x] [y] " << paddlePosition.x << " " << paddlePosition.y << "\n";
	std::cout << "BALL [x] [y] [vx] [vy] " << ballPosition.x << " " << ballPosition.y << " " << ballVelocity.x << " " << ballVelocity.y << "\n";
	std::cout << "BLOCKS_COUNT " << blocks.size() << "\n";
	for (int i = 0; i < blocks.size(); i++) {
		std::cout << "[x] [y] [hp] " << blocks[i].x << " " << blocks[i].y << " " << blocks[i].hp << "\n";
	}
}

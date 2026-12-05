#pragma once
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include <SFML/Graphics.hpp>
#include "Stone.h"
#include <iostream>
#include <fstream>
#include <string>

class GameState {
private:
	sf::Vector2f paddlePosition; //– pozycja paletki.
	sf::Vector2f ballPosition; //– pozycja pi³ki.
	sf::Vector2f ballVelocity; //– wektor prêdkoœci pi³ki(niezbêdny, by po wczytaniu pi³ka lecia³a w tê sam¹ stronê).
	std::vector<BlockData> blocks;

public:
	void capture(Paletka& pa, Pilka& pi, const std::vector<Stone>& stone);
	void print();
	bool saveToFile(const std::string& filename) const;
	bool loadFromFile(const std::string& filename);
	void apply(Paletka& p, Pilka& b, std::vector<Stone>& stones, sf::Vector2f blockSize) const;
};

inline void GameState::capture(Paletka& pa, Pilka& pi, const std::vector<Stone>& stone) {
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

inline void GameState::print() {
	std::cout << "PADDLE [x] [y] " << paddlePosition.x << " " << paddlePosition.y << "\n";
	std::cout << "BALL [x] [y] [vx] [vy] " << ballPosition.x << " " << ballPosition.y << " " << ballVelocity.x << " " << ballVelocity.y << "\n";
	std::cout << "BLOCKS_COUNT " << blocks.size() << "\n";
	for (int i = 0; i < blocks.size(); i++) {
		std::cout << "[x] [y] [hp] " << blocks[i].x << " " << blocks[i].y << " " << blocks[i].hp << "\n";
	}
}

inline bool GameState::saveToFile(const std::string& filename) const {
	std::ofstream file(filename);
	if (!file.is_open()) return false;

	file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
	file << "BALL " << ballPosition.x << " " << ballPosition.y << " "
		<< ballVelocity.x << " " << ballVelocity.y << "\n";
	file << "BLOCKS_COUNT " << blocks.size() << "\n";
	for (const auto& block : blocks) {
		file << block.x << " " << block.y << " " << block.hp << "\n";
	}
	file.close();
	return true;
}

inline bool GameState::loadFromFile(const std::string& filename) {
	std::ifstream file(filename);
	if (!file.is_open()) return false;

	std::string label;
	sf::Vector2f pad, ballPos, ballVel;
	int count = 0;

	if (!(file >> label >> pad.x >> pad.y) || label != "PADDLE") return false;
	if (!(file >> label >> ballPos.x >> ballPos.y >> ballVel.x >> ballVel.y) || label != "BALL") return false;
	if (!(file >> label >> count) || label != "BLOCKS_COUNT" || count < 0) return false;

	std::vector<BlockData> tmp;
	for (int i = 0; i < count; ++i) {
		BlockData d;
		if (!(file >> d.x >> d.y >> d.hp)) return false;
		tmp.push_back(d);
	}

	paddlePosition = pad;
	ballPosition = ballPos;
	ballVelocity = ballVel;
	blocks = tmp;
	file.close();
	return true;
}

inline void GameState::apply(Paletka& p, Pilka& b, std::vector<Stone>& stones, sf::Vector2f blockSize) const {
	p.setPosition(paddlePosition);
	b.reset(ballPosition, ballVelocity);

	stones.clear();
	for (const auto& data : blocks) {
		stones.emplace_back(sf::Vector2f(data.x, data.y), blockSize, data.hp);
	}
}

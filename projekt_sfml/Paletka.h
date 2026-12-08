#pragma once
#include <SFML/Graphics.hpp>


class Paletka {
private:
	float x;
	float y;
	float szerokosc;
	float wysokosc;
	float predkosc;
	sf::RectangleShape shape;

public:
	Paletka(float s_x, float s_y, float s_szerokosc, float s_wysokosc, float s_predkosc);
	void moveLeft();
	void moveRight();
	void clampToBounds(float width);
	void draw(sf::RenderTarget& target) const;
	sf::Vector2f getPosition() const { return { x, y }; }
	float getSzerokosc() const { return szerokosc; }
	float getWysokosc() const { return wysokosc; }
	void setPosition(sf::Vector2f pos) {
		x = pos.x;
		y = pos.y;
		shape.setPosition({ x, y });
	}
};
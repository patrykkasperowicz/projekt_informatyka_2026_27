#include <SFML/Graphics.hpp>
#include <cmath>
#include "Pilka.h"
#include "wymiary.h"

Pilka::Pilka(float p_x, float p_y, float p_vx, float p_vy, float p_radius) {
	if (p_x >= 0 && p_x <= Plansza::SZEROKOSC) {
		x = p_x;
	}
	else x = 100;

	if (p_y >= 0 && p_y <= Plansza::WYSOKOSC) {
		y = p_y;
	}
	else y = 100;
	vx = p_vx;
	vy = p_vy;
	radius = p_radius;
	shape.setRadius(radius);
	shape.setOrigin({ radius, radius });
	shape.setPosition({ x, y });
	shape.setFillColor(sf::Color::White);
}

void Pilka::move() {
	x += vx;
	y += vy;
	shape.setPosition({ x, y });
}

void Pilka::bounceX() {
	vx = -vx;
}

void Pilka::bounceY() {
	vy = -vy;
}

void Pilka::collideWalls(float width, float height) {
	if (x - radius <= 0) {
		x = radius;
		bounceX();
	}
	else if(x + radius >= width){
		x = width - radius;
		bounceX();
	}
	if (y - radius <= 0) {
		y = radius;
		bounceY();
	}
	shape.setPosition({ x, y });
}

bool Pilka::collidePaddle(const Paletka& p) {
	const sf::Vector2f pPos = p.getPosition();
	float p_X = pPos.x;
	float p_Y = pPos.y;
	float p_szerokosc = p.getSzerokosc();
	float p_wysokosc = p.getWysokosc();

	if ((y + radius) >= (p_Y - p_wysokosc / 2) && (y - radius) < (p_Y - p_wysokosc / 2) && x >= (p_X - p_szerokosc / 2) && x <= (p_X + p_szerokosc / 2)) {
		vy = -std::abs(vy);
		y = (p_Y - p_wysokosc / 2) - radius;
		shape.setPosition({ x, y });
		return true;
	}
	return false;
}

void Pilka::draw(sf::RenderTarget& target) const{
	target.draw(shape);
}
#pragma once
#include <SFML/Graphics.hpp>
#include "Paletka.h"

class Pilka {
private:
	float x;
	float y;
	float vx;
	float vy;
	float radius;
	sf::CircleShape shape;

public:
	Pilka(float p_x, float p_y, float p_vx, float p_vy, float p_radius);
	void move();
	void bounceX();
	void bounceY();
	void collideWalls(float width, float height);
	bool collidePaddle(const Paletka& p);
	void draw(sf::RenderTarget& target) const;
	float getX() const { return x; }
	float getY() const { return y; }
	float getVx() const { return vx; }
	float getVy() const { return vy; }
	float getRadius() const { return radius; }
	void reset(sf::Vector2f pos, sf::Vector2f vel) {
		x = pos.x;
		y = pos.y;
		vx = vel.x;
		vy = vel.y;
		shape.setPosition({ x, y });
	}
};

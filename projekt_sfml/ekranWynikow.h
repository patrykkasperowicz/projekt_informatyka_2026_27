#pragma once
#include <SFML/Graphics.hpp>
#include "wyniki.h"

class EkranWynikow {
private:
	sf::Font m_font;

public:
	EkranWynikow();
	void draw(sf::RenderTarget& target, const Wyniki& wyniki) const;
};
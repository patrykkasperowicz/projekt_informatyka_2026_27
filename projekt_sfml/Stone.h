#pragma once
#include <SFML/Graphics.hpp>
#include <array>

struct BlockData {
	float x, y;
	int hp;
};

class Stone: public sf::RectangleShape {
private:
	int m_punktyZycia;
	bool m_jestZniszczony;
	static const std::array<sf::Color, 4> m_colorLUT;

public:
	Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
		: m_punktyZycia(L), m_jestZniszczony(false){
		this -> setPosition(startPos);
		this -> setSize(rozmiar);
		setOutlineThickness(2.f);
		aktualizujKolor();
	}

	int getHP() const { return m_punktyZycia; }
	bool isDestroyed() const { return m_jestZniszczony; }

	void trafienie() {
		if (m_jestZniszczony == true) {
			return;
		}
		else {
			m_punktyZycia -= 1;
			aktualizujKolor();
		}
		if (m_punktyZycia <= 0) {
			m_jestZniszczony = true;
		}
	}

	void draw(sf::RenderTarget &target) const {
		if (m_jestZniszczony == false) {
			target.draw(*this);
		}
	}

	void aktualizujKolor() {
		if (m_punktyZycia >= 0 && m_punktyZycia < m_colorLUT.size()) {
			this -> setFillColor(m_colorLUT[m_punktyZycia]);
		}
	}
};
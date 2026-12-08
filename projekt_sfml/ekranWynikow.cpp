#include "ekranWynikow.h"
#include <iostream>
#include <string>

EkranWynikow::EkranWynikow() {
	if (!m_font.openFromFile("arial.ttf")) {
		std::cout << "Nie znaleziono pliku czcionki\n";
	}
}

void EkranWynikow::draw(sf::RenderTarget& target, const Wyniki& wyniki) const {
	sf::Text tytul(m_font, "5 ostatnich wynikow", 36);
	tytul.setPosition({ 80.f, 30.f });
	target.draw(tytul);

	const std::vector<WynikGry>& lista = wyniki.getLista();
	if (lista.empty()) {
		sf::Text brak(m_font, "Brak wynikow", 24);
		brak.setPosition({ 80.f, 110.f });
		target.draw(brak);
	}

	float y = 110.f;
	for (int i = static_cast<int>(lista.size()) - 1; i >= 0; i--) {   // od najnowszego
		const WynikGry& w = lista[i];
		std::string linia = std::to_string(lista.size()-i) + " Wynik gry: " + std::string(w.wygrana ? "Wygrana" : "Przegrana")
		   + "   pozostale bloki: " + std::to_string(w.pozostaleBloki)
			+ "   czas trwania gry: " + std::to_string(static_cast<int>(w.czasSekundy)) + " s";
		sf::Text t(m_font, linia, 24);
		t.setPosition({ 60.f, y });
		target.draw(t);
		y += 40.f;
	}
}
#include "wyniki.h"
#include <fstream>
#include <iostream>

void Wyniki::dodaj(const WynikGry& wynik) {
	m_lista.push_back(wynik);
	if (m_lista.size() > MAX_WYNIKOW) {
		m_lista.erase(m_lista.begin());
	}
}

bool Wyniki::saveToFile(const std::string& filename) const {
	std::ofstream file(filename);
	if (!file.is_open()) return false;

	file << "LICZBA_WYNIKOW " << m_lista.size() << "\n";
	for (const auto& w : m_lista) {
		file << w.wygrana << " " << w.pozostaleBloki << " " << w.czasSekundy << "\n";
	}
	file.close();
	return true;
}

bool Wyniki::loadFromFile(const std::string& filename) {
	std::ifstream file(filename);
	if (!file.is_open()) {
		std::cout << "[loadFromFile] Nie otwarto pliku: " << filename << "\n";
		return false;
	}

	std::string label;
	int ilosc = 0;
	if (!(file >> label >> ilosc) || label != "LICZBA_WYNIKOW" || ilosc < 0) {
		std::cout << "[loadFromFile] Bledny naglowek lub ilosc\n";
		return false;
	}

	std::vector<WynikGry> tmp;
	for (int i = 0; i < ilosc; ++i) {
		int wygrana = 0;
		WynikGry w;
		if (!(file >> wygrana >> w.pozostaleBloki >> w.czasSekundy)) {
			std::cout << "[loadFromFile] Blad odczytu rekordu nr " << i << "\n";
			return false;
		}
		w.wygrana = (wygrana != 0);
		tmp.push_back(w);
	}

	m_lista = tmp;
	file.close();
	return true;
}
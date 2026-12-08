#pragma once
#include <string>
#include <vector>

struct WynikGry {
	bool wygrana = false;
	int pozostaleBloki = 0;
	float czasSekundy = 0.f;
};

class Wyniki {
private:
	static const int MAX_WYNIKOW = 5;
	std::vector<WynikGry> m_lista;

public:
	void dodaj(const WynikGry& wynik);
	const std::vector<WynikGry>& getLista() const { return m_lista; }
	bool saveToFile(const std::string& filename) const;
	bool loadFromFile(const std::string& filename);
};
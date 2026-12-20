#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class Scores
{
private:
	int rekord = 0;
	std::vector<int> punkty;
	sf::Font font;
public:
	Scores();
	void zapiszWynik(int n);
	void draw(float width, float height, sf::RenderWindow& window);
	int getRekord();
	void WyznaczRekord();
};

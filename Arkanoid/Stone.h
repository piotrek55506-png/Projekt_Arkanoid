#pragma once
#include <SFML/Graphics.hpp>
#include <array>

class Stone : public sf::RectangleShape
{
private:
	float x, y, szerokosc, wysokosc;
	int punktyZycia;
	bool jestZniszczony;
	static const std::array<sf::Color, 4> colorLUT;
public:
	Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L);
	void aktualizujKolor();
	void trafienie();
	bool isDestroyed() const;
	void draw(sf::RenderTarget& target);
	int getHP() const;
	float getX() const;
	float getY() const;
	float getSzerokosc() const;
	float getWysokosc() const;
};
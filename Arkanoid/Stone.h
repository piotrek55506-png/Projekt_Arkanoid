#pragma once
#include <SFML/Graphics.hpp>

class Stone : public sf::RectangleShape
{
private:
	int punktyZycia;
	bool jestZniszczony;
	static const std::array<sf::Color, 4> colorLUT;
public:
	Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L);
	void aktualizujKolor();
	void trafienie();
	bool isDestroyed();
	void draw(sf::RenderTarget& target);
};
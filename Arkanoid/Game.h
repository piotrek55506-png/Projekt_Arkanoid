#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

class Game
{
private:
	static const float width;
	static const float height;

	Paletka m_paletka;
	Pilka m_pilka;
	std::vector<Stone> m_bloki;
	int m_licznik;
	bool m_gameOver;

public:
	Game();
	void reset();
	void update(sf::Time dt);
	void render(sf::RenderTarget& target);
};

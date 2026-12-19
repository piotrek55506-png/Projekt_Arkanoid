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

	sf::RenderWindow m_window;
	sf::Clock m_deltaClock;
	Paletka m_paletka;
	Pilka m_pilka;
	std::vector<Stone> m_bloki;
	int m_licznik;

	void processEvents();
	void update(sf::Time dt);
	void render();
public:
	Game();
	void run();
};


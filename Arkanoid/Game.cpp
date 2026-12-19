#include "Game.h"
#include <iostream>

const float Game::width = 640.f;
const float Game::height = 480.f;

Game::Game()
	: m_window({ static_cast<unsigned int>(width), static_cast<unsigned int>(height) }, "Gra"),
	m_deltaClock(),
	m_paletka(320.f, 440.f, 100.f, 20.f, 8.f),
	m_pilka(320.f, 250.f, 4.f, 3.f, 8.f),
	m_bloki(),
	m_licznik(0)
{
	m_window.setFramerateLimit(60);
	const int ILOSC_KOLUMN = 6;
	const int ILOSC_WIERSZY = 7;
	const float ROZMIAR_BLOKU_Y = 25.f;
	const float ROZMIAR_BLOKU_X = (width - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

	for (int y = 0; y < ILOSC_WIERSZY; y++)
	{
		for (int x = 0; x < ILOSC_KOLUMN; x++)
		{
			float posX = x * (ROZMIAR_BLOKU_X + 2.f);
			float posY = 50.f + y * ROZMIAR_BLOKU_Y;
			int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;
			m_bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
		}
	}
}
void Game::run()
{
	while (m_window.isOpen())
	{
		sf::Time dt = m_deltaClock.restart();
		processEvents();
		update(dt);
		render();
	}
}
void Game::processEvents()
{
	sf::Event event;
	while (m_window.pollEvent(event))
	{
		if (event.type == sf::Event::Closed)
		{
			m_window.close();
		}
	}
}
void Game::update(sf::Time dt)
{
	(void)dt;

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
	{
		m_paletka.moveLeft();
		m_paletka.clampToBounds(width);
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
	{
		m_paletka.moveRight();
		m_paletka.clampToBounds(width);
	}
	m_pilka.move();
	m_pilka.collideWalls(width, height);

	if (m_pilka.collidePaddle(m_paletka))
	{
		std::cout << "HIT PADDLE!\n";
	}
	if (m_pilka.getY() - m_pilka.getR() >= height)
	{
		std::cout << "YOU LOST!\nGAME OVER!\nGained points: " << m_licznik << "\n";
		m_window.close();
	}

	sf::FloatRect ballBounds(
		m_pilka.getX() - m_pilka.getR(),
		m_pilka.getY() - m_pilka.getR(),
		m_pilka.getR() * 2.f,
		m_pilka.getR() * 2.f
	);

	for (int i = 0; i < m_bloki.size(); i++)
	{
		if (!m_bloki[i].isDestroyed() && ballBounds.intersects(m_bloki[i].getGlobalBounds()))
		{
			m_bloki[i].trafienie();
			m_licznik++;
			std::cout << "HIT BLOCK!, Points: " << m_licznik << "\n";
			m_pilka.bounceY();
			break;
		}
	}

	int destroyedCounter = 0;
	for (int i = 0; i < m_bloki.size(); i++)
	{
		if (m_bloki[i].isDestroyed())
		{
			destroyedCounter++;
		}
	}
	if (destroyedCounter == m_bloki.size())
	{
		std::cout << "YOU WON!\nGained Points: " << m_licznik << "\n";
		m_window.close();
	}
}

void Game::render()
{
	m_window.clear();
	m_paletka.draw(m_window);
	m_pilka.draw(m_window);
	for (int i = 0; i < m_bloki.size(); i++)
	{
		m_bloki[i].draw(m_window);
	}
	m_window.display();
}
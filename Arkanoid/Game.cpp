#include <iostream>
#include "Game.h"
#include "gameState.h"

const float Game::width = 640.f;
const float Game::height = 480.f;

Game::Game()
	: m_paletka(320.f, 440.f, 100.f, 20.f, 8.f),
	m_pilka(320.f, 250.f, 4.f, 3.f, 8.f),
	m_bloki(),
	m_state(),
	m_licznik(0),
	m_gameOver(false),
	m_scores()
{
	reset();
}

sf::Vector2f Game::WymiaryBloku() const
{
	const float ROZMIAR_BLOKU_X = (width - (ILOSC_KOLUMN - 1) * ODSTEP_X) / ILOSC_KOLUMN;
	return sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y);
}

void Game::reset()
{
	m_paletka = Paletka(width / 2.f, height - 40.f, 100.f, 20.f, 8.f);
	m_pilka = Pilka(width / 2.f, height / 2.f, 4.f, 3.f, 8.f);
	m_bloki.clear();
	m_licznik = 0;
	m_gameOver = false;

	const float ROZMIAR_BLOKU_X = WymiaryBloku().x;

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

void Game::update(sf::Time dt)
{
	(void)dt;

	if (m_gameOver)
	{
		return;
	}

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
		std::cout << "HIT PADDLE!\n\n";
	}
	if (m_pilka.getY() - m_pilka.getR() >= height)
	{
		std::cout << "YOU LOST!\nGAME OVER!\nGained points: " << m_licznik << "\n\n";
		m_gameOver = true;
		return;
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
			std::cout << "HIT BLOCK!, Points: " << m_licznik << "\n\n";
			m_pilka.bounceY();
			break;
		}
	}

	int destroyedCounter = 0;
	for (std::size_t i = 0; i < m_bloki.size(); i++)
	{
		if (m_bloki[i].isDestroyed())
		{
			destroyedCounter++;
		}
	}
	if (destroyedCounter == m_bloki.size())
	{
		std::cout << "YOU WON!\nGained Points: " << m_licznik << "\n\n";
		m_gameOver = true;
	}
}

void Game::render(sf::RenderTarget& target)
{
	m_paletka.draw(target);
	m_pilka.draw(target);
	for (int i = 0; i < m_bloki.size(); i++)
	{
		m_bloki[i].draw(target);
	}
}

bool Game::captureState()
{
	m_state.capture(m_scores.getRekord(), m_licznik, m_paletka, m_pilka, m_bloki);
	if (!m_state.saveToFile("zapis.txt"))
	{
		return false;
	}
	if (!m_state.saveRekord("rekord.txt"))
	{
		return false;
	}
	return true;
}

bool Game::load()
{
	if (!m_state.loadFromFile("zapis.txt"))
	{
		return false;
	}
	if (!m_state.loadRekord("rekord.txt"))
	{
		return false;
	}
	m_state.apply(m_paletka, m_pilka, m_bloki, m_scores, m_licznik, WymiaryBloku());
	m_gameOver = false;
	return true;
}

void Game::zaladujLicznik(int l)
{
	m_licznik = l;
}

void Game::scores(sf::RenderWindow& window)
{
	m_scores.draw(width, height, window);
}

void Game::zapiszWynik()
{
	m_scores.zapiszWynik(m_licznik);
	m_scores.WyznaczRekord();
}

bool Game::saveRekord()
{
	m_state.capture(m_scores.getRekord(), m_licznik, m_paletka, m_pilka, m_bloki);
	if (!m_state.saveRekord("rekord.txt"))
	{
		return false;
	}
	return true;
}
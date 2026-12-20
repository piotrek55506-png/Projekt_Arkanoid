#include <SFML/Graphics.hpp>
#include <fstream>
#include <string>
#include "gameState.h"
#include "Game.h"
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

void gameState::capture(int r, int l, const Paletka& pal, const Pilka& pil, const std::vector<Stone>& bloki)
{
	rekord = r;
	licznik = l;
	paddlePosition = sf::Vector2f(pal.getX(), pal.getY());
	ballPosition = sf::Vector2f(pil.getX(), pil.getY());
	ballVelocity = sf::Vector2f(pil.getVx(), pil.getVy());

	blocks.clear();
	for (std::size_t i = 0; i < bloki.size(); i++)
	{
		blocks.emplace_back(bloki[i].getX(), bloki[i].getY(), bloki[i].getHP());
	}
}

bool gameState::saveToFile(const std::string& filename)
{
	std::ofstream file(filename);
	if (!file.is_open())
	{
		return false;
	}

	file << paddlePosition.x << " " << paddlePosition.y << "\n";
	file << ballPosition.x << " " << ballPosition.y << " " << ballVelocity.x << " " << ballVelocity.y << "\n";
	file << licznik << "\n";
	file << blocks.size() << "\n";

	for (std::size_t i = 0; i < blocks.size(); i++)
	{
		file << blocks[i].x << " " << blocks[i].y << " " << blocks[i].hp << "\n";
	}

	file.close();
	return true;
}

bool gameState::saveRekord(const std::string& filename)
{
	std::ofstream file(filename);
	if (!file.is_open())
	{
		return false;
	}

	file << rekord << "\n";
	file.close();
	return true;
}

bool gameState::loadFromFile(const std::string& filename)
{
	std::ifstream file(filename);
	if (!file.is_open())
	{
		return false;
	}

	if (!(file >> paddlePosition.x >> paddlePosition.y))
	{
		return false;
	}

	if (!(file >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y))
	{
		return false;
	}

	if (!(file >> licznik))
	{
		return false;
	}

	int blocksCount;
	if (!(file >> blocksCount))
	{
		return false;
	}

	blocks.clear();
	for (int i = 0; i < blocksCount; ++i)
	{
		float x, y;
		int hp;
		if (!(file >> x >> y >> hp))
		{
			return false;
		}
		blocks.push_back(BlockData{ x, y, hp });
	}

	file.close();
	return true;
}

bool gameState::loadRekord(const std::string& filename)
{
	std::ifstream file(filename);
	if (!file.is_open())
	{
		return false;
	}

	if (!(file >> rekord))
	{
		return false;
	}

	file.close();
	return true;
}

void gameState::apply(Paletka& p, Pilka& b, std::vector<Stone>& stones, Scores& s, int& l, const sf::Vector2f wymiaryBloku)
{
	p.setPosision(paddlePosition);
	b.reset(ballPosition, ballVelocity);
	l = licznik;
	s.zapiszWynik(rekord);
	s.WyznaczRekord();

	sf::Vector2f size(wymiaryBloku.x, wymiaryBloku.y);
	stones.clear();
	for (const auto& data : blocks)
	{
		stones.emplace_back(sf::Vector2f(data.x, data.y), size, data.hp);
	}
}
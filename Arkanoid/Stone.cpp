#include <SFML/Graphics.hpp>
#include "Stone.h"
#include <array>

const std::array<sf::Color, 4> Stone::colorLUT = {
	  sf::Color::Transparent, // L = 0
	  sf::Color::Red,         // L = 1
	  sf::Color::Yellow,      // L = 2
	  sf::Color::Blue         // L = 3
};

Stone::Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
{
	x = startPos.x;
	y = startPos.y;
	szerokosc = rozmiar.x;
	wysokosc = rozmiar.y;
	punktyZycia = L;
	if (punktyZycia == 0)
	{
		jestZniszczony = true;
	}
	else
	{
		jestZniszczony = false;
	}
	this->setPosition(startPos);
	this->setSize(rozmiar);
	this->setOutlineThickness(2.f);
	this->setOutlineColor(sf::Color::Black);
	aktualizujKolor();
}

void Stone::aktualizujKolor()
{
	if (punktyZycia >= 0 && punktyZycia <= 3)
	{
		this->setFillColor(colorLUT[punktyZycia]);
	}
}


void Stone::trafienie()
{
	if (jestZniszczony == false)
	{
		punktyZycia--;
		aktualizujKolor();
		if (punktyZycia <= 0)
		{
			jestZniszczony = true;
		}
	}
}

bool Stone::isDestroyed() const
{
	return jestZniszczony;
}

void Stone::draw(sf::RenderTarget& target)
{
	if (jestZniszczony == false)
	{
		target.draw(*this);
	}
}

int Stone::getHP() const
{
	return punktyZycia;
}

float Stone::getX() const
{
	return x;
}

float Stone::getY() const
{
	return y;
}

float Stone::getSzerokosc() const
{
	return szerokosc;
}

float Stone::getWysokosc() const
{
	return wysokosc;
}
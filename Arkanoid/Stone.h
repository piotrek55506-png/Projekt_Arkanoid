#pragma once
#include <SFML/GRaphics.hpp>
#include <array>

class Stone : public sf::RectangleShape
{
private:
	int m_punktyZycia;
	bool m_jestZniszczony;
	static const std::array<sf::Color, 4> m_ColorLUT;
public:
	Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L);
	void trafienie();
	void aktualizujKolor();
	bool isDestroyed();
	void draw(sf::RenderTarget& target);
};

Stone::Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
{
	m_punktyZycia = L;
	m_jestZniszczony = false;
	this->setPosition(startPos);
	this->setSize(rozmiar);
	this->setOutlineThickness(2.f);
	this->setOutlineColor(sf::Color::Black);
	aktualizujKolor();
}

void Stone::trafienie()
{
	if (m_jestZniszczony == false)
	{
		m_punktyZycia--;
		aktualizujKolor();
		if (m_punktyZycia <= 0)
		{
			m_jestZniszczony = true;
		}
	}
}

void Stone::aktualizujKolor()
{
	if (m_punktyZycia >= 0 && m_punktyZycia <= 3)
	{
		this->setFillColor(m_ColorLUT[m_punktyZycia]);
	}
}

bool Stone::isDestroyed()
{
	return m_jestZniszczony;
}

void Stone::draw(sf::RenderTarget& target)
{
	if (m_jestZniszczony == false)
	{
		target.draw(*this);
	}
}

const std::array<sf::Color, 4> Stone::m_ColorLUT = {
	sf::Color::Transparent, // L = 0
	sf::Color::Red, // L = 1
	sf::Color::Yellow, // L = 2
	sf::Color::Blue // L = 3
};
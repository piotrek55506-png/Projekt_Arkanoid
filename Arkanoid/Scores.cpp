#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>
#include "Scores.h"

Scores::Scores()
{
	if (!font.loadFromFile("arial.ttf"))
	{
		std::cerr << "\nNie udalo sie zaladowac arial.ttf!\n\n";
		return;
	}
}

void Scores::zapiszWynik(int n)
{
	if (punkty.size() == 8)
	{
		punkty.erase(punkty.begin());
	}
	punkty.push_back(n);
}

void Scores::draw(float width, float height, sf::RenderWindow& window)
{
	sf::Text wpis;
	wpis.setFont(font);
	wpis.setFillColor(sf::Color::White);
	wpis.setCharacterSize(50);
	wpis.setString("Ostatnie Wyniki");
	wpis.setPosition(sf::Vector2f(width / 4, 50.f));
	window.draw(wpis);

	std::string s;

	if (punkty.size() == 0)
	{
		wpis.setString("Brak ostatnich wynikow");
		wpis.setCharacterSize(20);
		wpis.setPosition(sf::Vector2f(width / 4, 150.f));
		window.draw(wpis);
	}
	else
	{
		wpis.setCharacterSize(20);
		for (std::size_t i = 0; i < punkty.size(); i++)
		{
			s = std::to_string(i + 1) + ".	" + std::to_string(punkty[i]) + " pkt";
			wpis.setString(s);
			wpis.setPosition(sf::Vector2f(100.f, 100.f + 30.f * (i + 1)));
			window.draw(wpis);
		}
	}

	wpis.setCharacterSize(30);
	if (rekord == 0)
	{
		wpis.setString("Brak rekordu");
		wpis.setPosition(sf::Vector2f(width / 4, 400.f));
		window.draw(wpis);
	}
	else
	{
		s = "Rekord: " + std::to_string(rekord) + " pkt";
		wpis.setString(s);
		wpis.setPosition(sf::Vector2f(width / 4, 400.f));
		window.draw(wpis);
	}
}

int Scores::getRekord()
{
	return rekord;
}

void Scores::WyznaczRekord()
{
	for (std::size_t i = 0; i < punkty.size(); i++)
	{
		if (punkty[i] > rekord)
		{
			rekord = punkty[i];
		}
	}
}
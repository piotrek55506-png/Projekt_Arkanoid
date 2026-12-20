#include <iostream>
#include <SFML/Graphics.hpp>
#include "Game.h"
#include "Menu.h"

enum class GameState { Menu, Playing, Load, Scores, Exiting };

int main()
{
	//sterowanie
	std::cout << "--Sterowanie--\n\n"
		<< "[DownArrow] / [UpArrow] - wybor opcji w menu\n"
		<< "[Enter] - Zatwierdz opcje\n"
		<< "[Esc] - Powrot do menu\n"
		<< "[LeftArrow] - ruch paletki w lewo\n"
		<< "[RightArrow] - ruch paletki w prawo\n"
		<< "[F5] - zapis gry\n\n";

	sf::RenderWindow window(sf::VideoMode(640.f, 480.f), "Arkanoid");
	window.setFramerateLimit(60);

	Menu menu(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
	Game game;
	GameState currentState = GameState::Menu;

	sf::Clock m_deltaClock;

	while (window.isOpen())
	{
		sf::Time dt = m_deltaClock.restart();

		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
			{
				window.close();
			}

			if (event.type == sf::Event::KeyPressed)
			{
				if (currentState == GameState::Menu)
				{
					if (event.key.code == sf::Keyboard::Up)
					{
						menu.przesunG();
					}
					else if (event.key.code == sf::Keyboard::Down)
					{
						menu.przesunD();
					}
					else if (event.key.code == sf::Keyboard::Enter)
					{
						int selected = menu.getSelectedItem();
						if (selected == 0)
						{
							game.reset();
							currentState = GameState::Playing;
						}
						else if (selected == 1)
						{
							currentState = GameState::Load;
						}
						else if (selected == 2)
						{
							std::cout << "Ostatnie wyniki\n\n";
							currentState = GameState::Scores;
						}
						else if (selected == 3)
						{
							currentState = GameState::Exiting;
							window.close();
						}
					}
				}
				else if (currentState == GameState::Playing)
				{
					if (event.key.code == sf::Keyboard::Escape)
					{
						game.zapiszWynik();
						if (!game.saveRekord())
						{
							std::cerr << "Blad wczytania zapisu!\n\n";
						}
						currentState = GameState::Menu;
					}
					else if (event.key.code == sf::Keyboard::F5)
					{
						game.zapiszWynik();
						if (!game.captureState())
						{
							std::cerr << "Blad wczytania zapisu!\n\n";
						}
						else
						{
							std::cout << "Gra zapisana!\n\n";
						}
					}
				}
				else if (currentState == GameState::Scores)
				{
					if (event.key.code == sf::Keyboard::Escape)
					{
						currentState = GameState::Menu;
					}
				}
			}
		}
		if (currentState == GameState::Playing)
		{
			game.update(dt);
		}

		window.clear();

		if (currentState == GameState::Menu)
		{
			menu.draw(window);
		}
		else if (currentState == GameState::Playing)
		{
			game.render(window);
		}
		else if (currentState == GameState::Load)
		{
			if (game.load())
			{
				std::cout << "Wczytywanie gry\n\n";
				currentState = GameState::Playing;
			}
			else
			{
				std::cerr << "Blad wczytania zapisu!\n\n";
				currentState = GameState::Menu;
			}
		}
		else if (currentState == GameState::Scores)
		{
			game.scores(window);
		}

		window.display();
	}

	return 0;
}

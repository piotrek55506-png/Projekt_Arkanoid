#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"
#include "gameState.h"
#include "Scores.h"

class Game
{
private:
	static const float width;
	static const float height;
	static constexpr int ILOSC_KOLUMN = 6;
	static constexpr int ILOSC_WIERSZY = 7;
	static constexpr float ROZMIAR_BLOKU_Y = 25.f;
	static constexpr float ODSTEP_X = 2.f;

	Paletka m_paletka;
	Pilka m_pilka;
	std::vector<Stone> m_bloki;
	gameState m_state;
	int m_licznik;
	bool m_gameOver;
	Scores m_scores;

	sf::Vector2f WymiaryBloku() const;

public:
	Game();
	void reset();
	void update(sf::Time dt);
	void render(sf::RenderTarget& target);
	bool captureState();
	bool load();
	void zaladujLicznik(int l);
	void scores(sf::RenderWindow& window);
	void zapiszWynik();
	bool saveRekord();
};

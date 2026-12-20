#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class Paletka;
class Pilka;
class Stone;
class Scores;

struct BlockData {
	float x, y;
	int hp;
};

class gameState {
private:
	int licznik = 0;
	int rekord = 0;
	sf::Vector2f paddlePosition;
	sf::Vector2f ballPosition;
	sf::Vector2f ballVelocity;
	std::vector<BlockData> blocks;
public:
	void capture(int r, int l, const Paletka& pal, const Pilka& pil, const std::vector<Stone>& bloki);
	bool saveToFile(const std::string& filename);
	bool saveRekord(const std::string& filename);
	bool loadFromFile(const std::string& filename);
	bool loadRekord(const std::string& filename);
	void apply(Paletka& p, Pilka& b, std::vector<Stone>& stones, Scores& s, int& l, const sf::Vector2f wymiaryBloku);
};
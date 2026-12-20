#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class Paletka;
class Pilka;
class Stone;

struct BlockData {
	float x, y;
	int hp;
};

class gameState {
private:
	int licznik = 0;
	sf::Vector2f paddlePosition;
	sf::Vector2f ballPosition;
	sf::Vector2f ballVelocity;
	std::vector<BlockData> blocks;
public:
	void capture(int l, const Paletka& pal, const Pilka& pil, const std::vector<Stone>& bloki);
	bool saveToFile(const std::string& filename);
	bool loadFromFile(const std::string& filename);
	void apply(Paletka& p, Pilka& b, std::vector<Stone>& stones, int& l, const sf::Vector2f wymiaryBloku);
};

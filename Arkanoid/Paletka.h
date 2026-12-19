#pragma once
#include <SFML/Graphics.hpp>

class Paletka
{
private:
    float x;
    float y;
    float szerokosc;
    float wysokosc;
    float predkosc;
    sf::RectangleShape shape;
public:
    Paletka(float x1, float y1, float szerkosc1, float wysokosc1, float predkosc1);
    void moveLeft();
    void moveRight();
    void clampToBounds(float width);
    void draw(sf::RenderTarget& target);
    float getX();
    float getY();
    float getSzerokosc();
    float getWysokosc();
};



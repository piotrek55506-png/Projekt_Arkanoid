#include <SFML/Graphics.hpp>
#include "Paletka.h"

Paletka::Paletka(float x1, float y1, float szerkosc1, float wysokosc1, float predkosc1)
{
    x = x1;
    y = y1;
    szerokosc = szerkosc1;
    wysokosc = wysokosc1;
    predkosc = predkosc1;
    shape.setSize({ szerokosc, wysokosc });
    shape.setOrigin({ szerokosc / 2, wysokosc / 2 });
    shape.setPosition(x, y);
    shape.setFillColor(sf::Color::Yellow);
}

void Paletka::moveLeft()
{
    x = x - predkosc;
    shape.setPosition(x, y);
}

void Paletka::moveRight()
{
    x = x + predkosc;
    shape.setPosition(x, y);
}

void Paletka::clampToBounds(float width)
{
    if (x - szerokosc / 2 <= 0)
    {
        x = szerokosc / 2;
        shape.setPosition(x, y);
    }
    if (x + szerokosc / 2 >= width)
    {
        x = width - szerokosc / 2;
        shape.setPosition(x, y);
    }
}

void Paletka::draw(sf::RenderTarget& target)
{
    target.draw(shape);
}

void Paletka::setPosision(sf::Vector2f paddlePosision)
{
    x = paddlePosision.x;
    y = paddlePosision.y;
    shape.setPosition(x, y);
}

float Paletka::getX() const
{
    return x;
}

float Paletka::getY() const
{
    return y;
}

float Paletka::getSzerokosc() const
{
    return szerokosc;
}

float Paletka::getWysokosc() const
{
    return wysokosc;
}
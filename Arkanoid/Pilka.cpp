#include <SFML/Graphics.hpp>
#include "Pilka.h"
#include "Paletka.h"
#include <cmath>

Pilka::Pilka(float x1, float y1, float Vx1, float Vy1, float promien1)
{
    x = x1;
    y = y1;
    promien = promien1;
    Vx = Vx1;
    Vy = Vy1;
    shape.setRadius(promien);
    shape.setOrigin(promien, promien);
    shape.setPosition(x, y);
    shape.setFillColor(sf::Color::Red);
}

void Pilka::move()
{
    x += Vx;
    y += Vy;
    shape.setPosition(x, y);
}

void Pilka::bounceX()
{
    Vx = -Vx;
    x += Vx;
    shape.setPosition(x, y);
}

void Pilka::bounceY()
{
    Vy = -Vy;
    y += Vy;
    shape.setPosition(x, y);
}

void Pilka::collideWalls(float width, float height)
{
    if (x - promien <= 0 || x + promien >= width)
    {
        bounceX();

    }
    if (y - promien <= 0)
    {
        bounceY();
    }
}

bool Pilka::collidePaddle(Paletka& p)
{
    if (y + promien >= p.getY() - p.getWysokosc() / 2 && y - promien < p.getY() + p.getWysokosc() / 2 && x >= p.getX() - p.getSzerokosc() / 2 && x <= p.getX() + p.getSzerokosc() / 2)
    {
        Vy = -std::abs(Vy);
        y += Vy;
        shape.setPosition(x, y);
        return true;
    }
    else
    {
        return false;
    }
}

void Pilka::draw(sf::RenderTarget& target)
{
    target.draw(shape);
}

float Pilka::getX()
{
    return x;
}

float Pilka::getY()
{
    return y;
}

float Pilka::getVx()
{
    return Vx;
}

float Pilka::getVy()
{
    return Vy;
}

float Pilka::getR()
{
    return promien;
}

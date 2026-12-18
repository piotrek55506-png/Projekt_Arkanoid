#include <SFML/Graphics.hpp> 
#include <iostream>
#include "Stone.h"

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

float Paletka::getX()
{
    return x;
}

float Paletka::getY()
{
    return y;
}

float Paletka::getSzerokosc()
{
    return szerokosc;
}

float Paletka::getWysokosc()
{
    return wysokosc;
}

class Pilka
{
private:
    float x;
    float y;
    float promien;
    float Vx;
    float Vy;
    sf::CircleShape shape;
public:
    Pilka(float x1, float y1, float promien1, float Vx1, float Vy1);
    void move();
    void bounceX();
    void bounceY();
    void coliideWalls(float width, float height);
    bool collidePaddle(Paletka& p);
    void draw(sf::RenderTarget& target);
    float getX();
    float getY();
    float getVx();
    float getVy();
    float getR();
};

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

void Pilka::coliideWalls(float width, float height)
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

int main()
{
    const float width = 640.f;
    const float height = 480.f;
    sf::RenderWindow window({ (unsigned)width, (unsigned)height }, "Gra");
    window.setFramerateLimit(60);

    std::vector<Stone> bloki;
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (width - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; y++)
    {
        for (int x = 0; x < ILOSC_KOLUMN; x++)
        {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = 50.f + y * ROZMIAR_BLOKU_Y;
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;
            bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }


    Paletka pal(320.f, 440.f, 100.f, 20.f, 8.f);
    Pilka pil(320.f, 200.f, 4.f, 3.f, 8.f);

    int licznik = 0;

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
        {
            pal.moveLeft();
            pal.clampToBounds(width);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
        {
            pal.moveRight();
            pal.clampToBounds(width);
        }

        pil.move();
        pil.coliideWalls(width, height);
        if (pil.collidePaddle(pal))
        {
            licznik++;
            std::cout << "HIT PADDLE, Points: " << licznik << "\n";
        }

        if (pil.getY() - pil.getR() >= height)
        {
            std::cout << "YOU LOST!\nGAME OVER!, Gained points: " << licznik << "\n";
            window.close();
        }

        window.clear();
        pal.draw(window);
        pil.draw(window);
        for (int i = 0; i < ILOSC_WIERSZY * ILOSC_KOLUMN; i++)
        {
            bloki[i].draw(window);
        }
        window.display();
    }


    return 0;
}
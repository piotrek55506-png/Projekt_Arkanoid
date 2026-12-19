#pragma once
#include <SFML/Graphics.hpp>

class Paletka;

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
    Pilka(float x1, float y1, float Vx1, float Vy1, float promien1);
    void move();
    void bounceX();
    void bounceY();
    void collideWalls(float width, float height);
    bool collidePaddle(Paletka& p);
    void draw(sf::RenderTarget& target);
    float getX();
    float getY();
    float getVx();
    float getVy();
    float getR();
};

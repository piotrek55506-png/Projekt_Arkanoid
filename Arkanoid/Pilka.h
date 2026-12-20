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
    void reset(sf::Vector2f ballPosision, sf::Vector2f ballVelocity);
    float getX() const;
    float getY() const;
    float getVx() const;
    float getVy() const;
    float getR() const;
};
#include <iostream>

class Pilka {
private:
    int x;
    int y;
    int Vx;
    int Vy;
    int R;
public:
    Pilka(int sx, int sy, int sVx, int sVy, int sR);
    void przesun();
    void odbijX();
    void odbijY();
    bool kolizjaScianaX();
    bool kolizjaScianaY();
    int getx() { return x; }
    int gety() { return y; }
    int getVx() { return Vx; }
    int getVy() { return Vy; }
};

Pilka::Pilka(int sx, int sy, int sVx, int sVy, int sR)
{
    if (sx >= 0)
    {
        x = sx;
    }
    else
    {
        x = 100;
    }

    if (sy >= 0)
        y = sy;
    else
        y = 100;

    Vx = sVx;
    Vy = sVy;
    R = sR;
}

void Pilka::przesun()
{
    x = x + Vx;
    y = y + Vy;
}

void Pilka::odbijX()
{
    Vx = -Vx;
}

void Pilka::odbijY()
{
    Vy = -Vy;
}

bool Pilka::kolizjaScianaX()
{
    bool k = false;
    //procedura kolizji ze sciana
    if (x + R > 640 || x - R < 0)
    {
        //kolizja
        odbijX();
        k = true;
    }
    return k;
}

bool Pilka::kolizjaScianaY()
{
    bool k = false;
    //procedura kolizji ze sciana
    if (y + R > 480 || y - R < 0)
    {
        //kolizja
        odbijY();
        k = true;
    }
    return k;
}


int main()
{
    Pilka p1(100, 100, -4, 10, 20);
    bool czyKolizjaX;
    bool czyKolizjaY;
    for (int i = 0; i < 100; i++)
    {
        p1.przesun();
        czyKolizjaX = p1.kolizjaScianaX();
        czyKolizjaY = p1.kolizjaScianaY();
        std::cout << "x = " << p1.getx() << " y = " << p1.gety() << " Vx = " << p1.getVx() << " Vy = " << p1.getVy() << " kolx = " << czyKolizjaX << " koly = " << czyKolizjaY << "\n";
    }
    return 0;
}
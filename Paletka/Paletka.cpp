#include <iostream>

class Paletka {
private:
    int x;
    int y;
    int Vx;
    int szerokosc;
public:
    Paletka(int sx, int sy, int sVx, int s_szerokosc);
    void przesunL();
    void przesunP();
    bool ograniczRuch();
    int getX() { return x; }
    int getY() { return y; }
    int getSzerokosc() { return szerokosc; }
};

Paletka::Paletka(int sx, int sy, int sVx, int s_szerokosc)
{
    x = sx;
    if (sy > 480 || sy < 0)
    {
        y = 450;
    }
    else
    {
        y = sy;
    }
    Vx = sVx;
    szerokosc = s_szerokosc;
}

void Paletka::przesunL()
{
    x = x - Vx;
}

void Paletka::przesunP()
{
    x = x + Vx;
}

bool Paletka::ograniczRuch()
{
    if (x + szerokosc / 2 > 640)
    {
        std::cout << "\nPrawa Granica!\n";
        return true;
    }
    else if (x - szerokosc / 2 < 0)
    {
        std::cout << "\nLewa Granica!\n";
        return true;
    }
    else
    {
        return false;
    }
}

int main()
{
    Paletka pal(320, 450, 5, 10);
    bool czyGranica = false;

    for (int i = 0; i < 100; i++)
    {
        pal.przesunP();
        czyGranica = pal.ograniczRuch();
        if (czyGranica)
        {
            break;
        }
        std::cout << "x: " << pal.getX() << "  y: " << pal.getY() << "\n";
    }

    return 0;
}
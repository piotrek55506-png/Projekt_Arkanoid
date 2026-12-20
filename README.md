# Projekt_Arkanoid
Projekt realizujący działanie gry komputerowej Arkanoid przy użyciu biblioteki SFML w wersji 2.6
Projekt został rozbity na poszczególne klasy wykonujące odpowiednią część projektu.
Klasa paletki realizuje ruch tego obiektu w osi poziomej (lewo-prawo), ograniczony przez szerokość okna gry, a także jej wizualizację graficzną.
Klasa piłki inicjuje ruch w płaszczyźnie okna gry, kolizje ze ścianami i z paletką oraz wygląd piłki.
Klasa Stone opisuje wygląd bloczków, ich punkty życia oraz odpowiadający temu kolor wypełnienia:
  niebieski -> 3hp
  żółty -> 2hp
  czerwony -> 1hp
  przezroczysty -> 0hp (zbity)
Klasa Game realizuje przebieg i działanie gry, a także rysowanie obiektów w oparciu o pozostałe klasy.
Klasa Menu odpowiada za interfejs oraz sposób wybierania opcji w menu głównym gry:
  Nowa gra -> resetuje stan gry oraz pozycje paletki, piłki i bloczków
  Wczytaj grę -> wczytuje zapis stanu gry oraz rozmieszczenie paletki, piłki i bloczków z osobnego pliku zapis.txt
  Ostatnie wyniki -> ukazuje 8 ostatnich wyników w obecnej grze oraz rekord odczytywany z pliku rekord.txt
  Wyjście -> kończy działanie programu
Klasa gameState inicjuje zapisywanie oraz odczytywanie stanu gry, z wykorzystaniem osobnych plików tekstowych:
  zapis.txt -> przechowuje stan gry w formacie:
    pozycja_X_paletki pozycja_Y_paletki
    pozycja_X_pilki pozycja_Y_pilki predkosc_X_pilki predkosc_Y_pilki
    zliczone_punkty
    ilosc_bloczkow
    pozycja_X_bloku pozycja_Y_bloku punkty_zycia_bloku [0]
    pozycja_X_bloku pozycja_Y_bloku punkty_zycia_bloku [1]
    ...
    pozycja_X_bloku pozycja_Y_bloku punkty_zycia_bloku [n]
  rekord.txt -> przechowuje rekord zdobytych punktów
Klasa Scores opisuje interfejs ostatnich 8 wyników oraz aktualnego rekordu (wyznacza także rekord jako największą z liczby punktów uzyskanych z ostatnich 8 wyników oraz zapisanego w pliku wcześniejszego rekordu)
W main.cpp opisano sposób przełączania pomiędzy stanami gry oraz wykonywania odpowiednich funkcji w danym stanie gry.

--Sterowanie--
[DownArrow] / [UpArrow] - wybor opcji w menu
[Enter] - Zatwierdź opcje
[Esc] - Powrót do menu (W przypadku kliknięcia w trakcie gry, podczas powracania do menu automatycznie aktualizuje liczbę punktów oraz zapisuje aktualny rekord do pilku rekord.txt)
[LeftArrow] - ruch paletki w lewo
[RightArrow] - ruch paletki w prawo
[F5] - zapis gry (zapis stanu gry do zapis.txt oraz aktualnego rekordu do rekord.txt)

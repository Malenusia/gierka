#pragma once
#include <string>
#include "Istota.cpp"

class Przeciwnik : public Istota {
private:
    int x, y;

public:
    Przeciwnik(int startX = 0, int startY = 0, char sym = 'P', std::string nazwaWroga = "Straznik", int zycie = 50, int sila = 2, int obr = 1, int koscBroni = 6)
        : Istota(nazwaWroga, sym, zycie, sila, obr, koscBroni) {
        x = startX;
        y = startY;
    }

    int getX() { return x; }
    int getY() { return y; }



    // Poziom 1: Najslabszy - samotnie niegrozny
    static Przeciwnik stworzSzczura(int x = 0, int y = 0) {
        return Przeciwnik(x, y, 'S', "Szczur Labiryntowy (Poz. 1)", 22, 1, 0, 6);
    }

    // Poziom 2: Slaby - przegra
    static Przeciwnik stworzStraznika(int x = 0, int y = 0) {
        return Przeciwnik(x, y, 'P', "Straznik (Poz. 2)", 55, 3, 1, 8);
    }

    // Poziom 3: Rowny - szanse 1:1
    static Przeciwnik stworzBoldozerce(int x = 0, int y = 0) {
        return Przeciwnik(x, y, 'B', "Boldozerca (Poz. 3)", 85, 3, 2, 8);
    }

    // Poziom 4: Ogromne zagrozenie
    static Przeciwnik stworzWirusaPozogi(int x = 0, int y = 0) {
        return Przeciwnik(x, y, 'W', "Wirus Pozogi (Poz. 4)", 110, 5, 3, 10);
    }

    // Poziom 5: Boss - 0% szans bez broni
    static Przeciwnik stworzWladceCieni(int x = 0, int y = 0) {
        return Przeciwnik(x, y, 'K', "Wladca Cieni (Poz. 5)", 150, 7, 4, 12);
    }
};
#pragma once
#include <iostream>
#include <vector>
#include <cstdlib>
#include <string>
#include "Istota.cpp"
#include "Mapa.cpp"
#include "Przeciwnik.cpp"

class Postac : public Istota {
private:
    int x, y;
    int punkty;
    int stanKroku; // 0=nic, 1=sciana, 2=wrog zabity, 3=brak gwiazdek, 4=pudlo, 5=trafienie, 6=brak celu w zasiegu, 7=bandaz, 8=apteczka, 9=miecz, 10=luk
    int zadaneObr;
    int otrzymaneObr;
    bool wygrana;
    std::string nazwaBroni;
    int zasiegBroni;

public:
    Postac(int startX, int startY) : Istota("Bohater", '@', 100, 3, 2, 6) {
        x = startX;
        y = startY;
        punkty = 0;
        stanKroku = 0;
        zadaneObr = 0;
        otrzymaneObr = 0;
        wygrana = false;
        nazwaBroni = "PIESCI (1k6)";
        zasiegBroni = 1;
    }

    int getPunkty() { return punkty; }
    int getX() { return x; }
    int getY() { return y; }
    bool czyWygrala() { return wygrana; }
    std::string getNazwaBroni() { return nazwaBroni; }
    int getZasiegBroni() { return zasiegBroni; }

    void dodajPunkty(int ile) {
        punkty += ile;
    }

    void zalozLuk() {
        atak = 5;
        kosc = 8;
        zasiegBroni = 3;
        nazwaBroni = "LUK (1k8, zasieg 3)";
    }

    void zalozMiecz() {
        atak = 7;
        kosc = 10;
        zasiegBroni = 1;
        nazwaBroni = "MIECZ (1k10, wrecz)";
    }

    void Komunikat() {
        if (stanKroku == 1) std::cout << "\033[31mSCIANA! NIE MA PRZEJSCIA!\033[0m\n";
        if (stanKroku == 2) std::cout << "\033[32mPRZECIWNIK POKONANY! (Zadano " << zadaneObr << " obr.)\033[0m\n";
        if (stanKroku == 3) std::cout << "\033[33mBrak odpowiedniej ilosci gwiazdek!!!\033[0m\n";
        if (stanKroku == 4) std::cout << "\033[33mPUDLO! Cios nie trafil.\033[0m\n";
        if (stanKroku == 5) std::cout << "\033[36mTRAFIENIE za " << zadaneObr << " obr.! Wrog jeszcze zyje.\033[0m\n";
        if (stanKroku == 6) std::cout << "\033[33mBrak wroga w zasiegu (" << zasiegBroni << " kratki)!\033[0m\n";
        if (stanKroku == 7) std::cout << "\033[32mUzyto BANDAZA! (+25 HP)\033[0m\n";
        if (stanKroku == 8) std::cout << "\033[32mUzyto APTECZKI! (+100 HP - pelne zdrowie!)\033[0m\n";
        if (stanKroku == 9) std::cout << "\033[35mPodniesiono MIECZ! (Atak 7, kosc 1k10, walka wrecz)\033[0m\n";
        if (stanKroku == 10) std::cout << "\033[35mPodniesiono LUK! (Atak 5, kosc 1k8, zasieg 3)\033[0m\n";

        if (otrzymaneObr > 0) {
            std::cout << "\033[31mWrog Cie uderzyl! Tracisz " << otrzymaneObr << " HP.\033[0m\n";
        }
    }

    bool czyToWrog(char pole) {
        return pole == 'S' || pole == 'P' || pole == 'B' || pole == 'W' || pole == 'K';
    }

    void idz(char ruch, Mapa &mapa) {
        int nowyX = x;
        int nowyY = y;
        stanKroku = 0;
        zadaneObr = 0;
        otrzymaneObr = 0;

        if (ruch == 'w' || ruch == 'W') nowyY--;
        if (ruch == 's' || ruch == 'S') nowyY++;
        if (ruch == 'a' || ruch == 'A') nowyX--;
        if (ruch == 'd' || ruch == 'D') nowyX++;

        char pole = mapa.sprawdzPole(nowyX, nowyY);

        if (pole == '#') {
            stanKroku = 1;
        } else if (czyToWrog(pole)) {
            return;
        } else if (pole == '*') {
            dodajPunkty(2);
            mapa.usunElement(nowyX, nowyY);
            x = nowyX;
            y = nowyY;
        } else if (pole == 'H') { // Bandaz (+25 HP)
            ulecz(25);
            stanKroku = 7;
            mapa.usunElement(nowyX, nowyY);
            x = nowyX;
            y = nowyY;
        } else if (pole == 'A') { // Apteczka (+100 HP)
            ulecz(100);
            stanKroku = 8;
            mapa.usunElement(nowyX, nowyY);
            x = nowyX;
            y = nowyY;
        } else if (pole == 'M') { // Miecz
            zalozMiecz();
            stanKroku = 9;
            mapa.usunElement(nowyX, nowyY);
            x = nowyX;
            y = nowyY;
        } else if (pole == 'L') { // Luk
            zalozLuk();
            stanKroku = 10;
            mapa.usunElement(nowyX, nowyY);
            x = nowyX;
            y = nowyY;
        } else if (pole == 'X') {
            if (punkty >= 12) {
                x = nowyX;
                y = nowyY;
                wygrana = true;
            } else {
                stanKroku = 3;
            }
        } else if (pole == '.') {
            x = nowyX;
            y = nowyY;
        }
    }

    void atakuj(Mapa &mapa, std::vector<Przeciwnik> &wrogowie) {
        stanKroku = 6; // domyslnie: brak celu w zasiegu
        zadaneObr = 0;
        otrzymaneObr = 0;

        int dx[4] = {0, 0, -1, 1};
        int dy[4] = {-1, 1, 0, 0};

        for (int kierunek = 0; kierunek < 4; kierunek++) {
            for (int krok = 1; krok <= zasiegBroni; krok++) {
                int celX = x + dx[kierunek] * krok;
                int celY = y + dy[kierunek] * krok;

                if (mapa.czySciana(celX, celY)) break;

                if (czyToWrog(mapa.sprawdzPole(celX, celY))) {
                    for (int i = 0; i < (int)wrogowie.size(); i++) {
                        if (wrogowie[i].czyZyje() && wrogowie[i].getX() == celX && wrogowie[i].getY() == celY) {
                            zadaneObr = atakujIstote(wrogowie[i], false);

                            if (zadaneObr == 0) {
                                stanKroku = 4;
                            } else if (!wrogowie[i].czyZyje()) {
                                mapa.usunElement(celX, celY);
                                stanKroku = 2;
                            } else {
                                stanKroku = 5;
                            }
                            return;
                        }
                    }
                }
            }
        }
    }

    void sprawdzKontratakWrogow(std::vector<Przeciwnik> &wrogowie) {
        for (int i = 0; i < (int)wrogowie.size(); i++) {
            if (wrogowie[i].czyZyje()) {
                int odl = std::abs(wrogowie[i].getX() - x) + std::abs(wrogowie[i].getY() - y);
                if (odl == 1) {
                    otrzymaneObr += wrogowie[i].atakujIstote(*this, false);
                }
            }
        }
    }
};
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <cmath>
#include "Istota.cpp"
#include "Przeciwnik.cpp"
#include "Mapa.cpp"
#include "Postac.cpp"
#include "MenuITesty.cpp"

struct Punkt {
    int x;
    int y;
};


void rozmiescPrzedmioty(Mapa &mapa, char symbol, int ile, std::vector<Punkt> &zajete, int minOdstep = 6) {
    int postawione = 0;
    int proby = 0;

    while (postawione < ile && proby < 2000) {
        proby++;
        int rx = (std::rand() % (MAP_WIDTH - 2)) + 1;
        int ry = (std::rand() % (MAP_HEIGHT - 2)) + 1;

        if (!mapa.czyMoznaPostawicPrzedmiot(rx, ry, zajete[0].x, zajete[0].y)) {
            continue;
        }

        // Sprawdzamy, czy pole nie jest zbyt blisko gracza ani innego przedmiotu
        bool zaBlisko = false;
        for (int i = 0; i < (int)zajete.size(); i++) {
            int dystans = std::abs(rx - zajete[i].x) + std::abs(ry - zajete[i].y);
            if (dystans < minOdstep) {
                zaBlisko = true;
                break;
            }
        }

        if (!zaBlisko) {
            mapa.postawElement(rx, ry, symbol);
            zajete.push_back({rx, ry});
            postawione++;
        }
    }
}


Punkt losujPozycjeWroga(Mapa &mapa, std::vector<Punkt> &zajeteWrogowie, int minOdstepOdGracza = 5) {
    for (int proby = 0; proby < 2000; proby++) {
        int rx = (std::rand() % (MAP_WIDTH - 2)) + 1;
        int ry = (std::rand() % (MAP_HEIGHT - 2)) + 1;

        if (!mapa.czyMoznaPostawicIstote(rx, ry, zajeteWrogowie[0].x, zajeteWrogowie[0].y)) {
            continue;
        }

        bool zaBlisko = false;
        for (int i = 0; i < (int)zajeteWrogowie.size(); i++) {
            int dystans = std::abs(rx - zajeteWrogowie[i].x) + std::abs(ry - zajeteWrogowie[i].y);
            int prog = (i == 0) ? minOdstepOdGracza : 4; // i==0 to gracz, reszta to inni wrogowie
            if (dystans < prog) {
                zaBlisko = true;
                break;
            }
        }

        if (!zaBlisko) {
            zajeteWrogowie.push_back({rx, ry});
            return {rx, ry};
        }
    }
    return {35, 13};
}

int main() {
    std::srand(std::time(0));

    Postac postac(1, 1);
    Mapa mapa;
    std::vector<Przeciwnik> wrogowie;


    std::vector<Punkt> zajetePrzedmioty = {{postac.getX(), postac.getY()}};
    std::vector<Punkt> zajeteWrogowie = {{postac.getX(), postac.getY()}};


    Punkt p1 = losujPozycjeWroga(mapa, zajeteWrogowie, 4);
    Punkt p2 = losujPozycjeWroga(mapa, zajeteWrogowie, 6);
    Punkt p3 = losujPozycjeWroga(mapa, zajeteWrogowie, 8);
    Punkt p4 = losujPozycjeWroga(mapa, zajeteWrogowie, 10);
    Punkt p5 = losujPozycjeWroga(mapa, zajeteWrogowie, 12);

    Przeciwnik listaStartowa[] = {
        Przeciwnik::stworzSzczura(p1.x, p1.y),       // Poz. 1 ('S')
        Przeciwnik::stworzStraznika(p2.x, p2.y),     // Poz. 2 ('P')
        Przeciwnik::stworzBoldozerce(p3.x, p3.y),    // Poz. 3 ('B')
        Przeciwnik::stworzWirusaPozogi(p4.x, p4.y), // Poz. 4 ('W')
        Przeciwnik::stworzWladceCieni(p5.x, p5.y)  // Poz. 5 ('K')
    };

    for (int i = 0; i < 5; i++) {
        mapa.umiescIstote(listaStartowa[i].getX(), listaStartowa[i].getY(), listaStartowa[i].getSymbol(), postac.getX(), postac.getY());
        wrogowie.push_back(listaStartowa[i]);
    }

    rozmiescPrzedmioty(mapa, 'M', 1, zajetePrzedmioty, 7); // 1x Miecz ('M')
    rozmiescPrzedmioty(mapa, 'L', 1, zajetePrzedmioty, 7); // 1x Luk ('L')
    rozmiescPrzedmioty(mapa, 'A', 1, zajetePrzedmioty, 7); // 1x Apteczka ('A')
    rozmiescPrzedmioty(mapa, 'H', 2, zajetePrzedmioty, 7); // 2x Bandaz ('H')

    char ruch;

    while (true) {
        std::system("cls");
        mapa.rysujMape(postac.getX(), postac.getY(), postac.getSymbol());

        if (!postac.czyZyje()) {
            std::cout << "\n\033[31m========================================\n";
            std::cout << "   PRZEGRALES! TWOJE HP SPADLO DO 0!\n";
            std::cout << "========================================\033[0m\n";
            std::cout << "Wpisz znak i kliknij Enter, aby zakonczyc: ";
            std::cin >> ruch;
            break;
        }

        if (postac.czyWygrala()) {
            std::cout << "\n\033[32m========================================\n";
            std::cout << "   GRATULACJE! WYGRALES!\n";
            std::cout << "   Zebrane punkty: " << postac.getPunkty() << "\n";
            std::cout << "========================================\033[0m\n";
            std::cout << "Wpisz znak i kliknij Enter, aby zakonczyc: ";
            std::cin >> ruch;
            break;
        }

        std::cout << "HP: " << postac.getHp() << "/" << postac.getMaxHp()
                  << " | Punkty: " << postac.getPunkty() << " / 12 | Bron: \033[35m"
                  << postac.getNazwaBroni() << "\033[0m\n";

        postac.Komunikat();

        std::cout << "\033[0m\nRuch (W/A/S/D), F-Atak, R-Raport, T-Testy mapy, K-Testy walki, M-Menu, Q-Wyjscie: ";
        std::cin >> ruch;

        if (ruch == 'q' || ruch == 'Q') break;

        switch (ruch) {
            case 'r':
            case 'R':
                mapa.generujRaport(postac.getX(), postac.getY());
                std::cout << "Nacisnij dowolny znak + Enter, aby wrocic do gry...";
                std::cin >> ruch;
                break;

            case 'm':
            case 'M':
                menuEdycji(mapa, postac, wrogowie);
                break;

            case 't':
            case 'T':
                testyMapy();
                break;

            case 'k':
            case 'K':
                testyWalki();
                break;

            case 'f':
            case 'F':
                postac.atakuj(mapa, wrogowie);
                postac.sprawdzKontratakWrogow(wrogowie);
                break;

            default:
                postac.idz(ruch, mapa);
                postac.sprawdzKontratakWrogow(wrogowie);
                break;
        }
    }
    return 0;
}
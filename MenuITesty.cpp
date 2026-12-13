#pragma once
#include <iostream>
#include <cstdlib>
#include <vector>
#include "Istota.cpp"
#include "Przeciwnik.cpp"
#include "Mapa.cpp"
#include "Postac.cpp"

void menuEdycji(Mapa &mapa, Postac &postac, std::vector<Przeciwnik> &wrogowie) {
    char wybor;
    int x, y;

    while (true) {
        std::system("cls");
        mapa.rysujMape(postac.getX(), postac.getY(), postac.getSymbol());

        std::cout << "\n--- EDYCJA MAPY ---\n";
        std::cout << "[P] Dodaj wroga\n";
        std::cout << "[L] Dodaj luk\n";
        std::cout << "[*] Dodaj gwiazdke\n";
        std::cout << "[#] Dodaj sciane\n";
        std::cout << "[U] Usun element\n";
        std::cout << "[0] Wyjdz\n";
        std::cout << "Wybor: ";
        std::cin >> wybor;

        if (wybor == '0') break;

        std::cout << "Podaj X: ";
        std::cin >> x;
        std::cout << "Podaj Y: ";
        std::cin >> y;

        if (wybor == 'P' || wybor == 'p') {
            if (mapa.czyMoznaPostawicIstote(x, y, postac.getX(), postac.getY())) {
                Przeciwnik nowy(x, y);
                mapa.umiescIstote(x, y, nowy.getSymbol(), postac.getX(), postac.getY());
                wrogowie.push_back(nowy);
                std::cout << "Dodano wroga.\n";
            } else {
                std::cout << "Nie mozna tu postawic wroga.\n";
            }
        } else if (wybor == 'L' || wybor == 'l') {
            if (mapa.czyMoznaPostawicPrzedmiot(x, y, postac.getX(), postac.getY())) {
                mapa.postawElement(x, y, 'L');
                std::cout << "Dodano luk.\n";
            } else {
                std::cout << "Nie mozna tu polozyc luku.\n";
            }
        } else if (wybor == '*') {
            if (mapa.czyMoznaPostawicPrzedmiot(x, y, postac.getX(), postac.getY())) {
                mapa.postawElement(x, y, '*');
                std::cout << "Dodano gwiazdke.\n";
            } else {
                std::cout << "Nie mozna tu polozyc gwiazdki.\n";
            }
        } else if (wybor == '#') {
            if (x == postac.getX() && y == postac.getY()) {
                std::cout << "Tu stoi gracz.\n";
            } else {
                mapa.ustawPole(x, y, '#');
                std::cout << "Postawiono sciane.\n";
            }
        } else if (wybor == 'u' || wybor == 'U') {
            mapa.usunElement(x, y);
            for (int i = 0; i < wrogowie.size(); i++) {
                if (wrogowie[i].getX() == x && wrogowie[i].getY() == y) {
                    wrogowie.erase(wrogowie.begin() + i);
                    break;
                }
            }
            std::cout << "Usunieto.\n";
        }

        char pauza;
        std::cout << "Dalej (znak + Enter): ";
        std::cin >> pauza;
    }
}

void testyMapy() {
    std::system("cls");
    std::cout << "--- TESTY MAPY ---\n";

    Mapa m;
    Postac gracz(2, 2);
    m.stworzPustaMape();
    m.ustawPole(4, 4, '#');

    std::cout << "Przedmiot na scianie (4,4): " << m.czyMoznaPostawicPrzedmiot(4, 4, 2, 2) << "\n";
    std::cout << "Przedmiot na wolnym (3,3): " << m.czyMoznaPostawicPrzedmiot(3, 3, 2, 2) << "\n";

    m.postawElement(3, 3, '*');
    m.umiescIstote(6, 2, 'P', 2, 2);
    std::cout << "Istota na polu wroga (6,2): " << m.czyMoznaPostawicIstote(6, 2, 2, 2) << "\n";

    m.rysujMape(2, 2, '@');
    m.generujRaport(2, 2);

    m.usunElement(3, 3);
    m.usunElement(6, 2);
    m.generujRaport(2, 2);

    char znak;
    std::cout << "Wroc (znak + Enter): ";
    std::cin >> znak;
}

void symulujWalki(Istota &a, Istota &b, int ile) {
    int wygraneA = 0;
    int turyRazem = 0;

    for (int i = 0; i < ile; i++) {
        a.resetujHp(); //przed kazda walka przywracamy pelne zycko
        b.resetujHp();
        int tury = 0;

        while (a.czyZyje() && b.czyZyje() && tury < 100) {
            tury++;
            a.atakujIstote(b, false);
            if (b.czyZyje()) b.atakujIstote(a, false);
        }

        turyRazem += tury;
        if (a.czyZyje()) wygraneA++;
    }

    std::cout << a.getNazwa() << " vs " << b.getNazwa() << ": "
              << wygraneA << "/" << ile << " wygranych (sr. "
              << (turyRazem / ile) << " tur)\n";
}

void testyWalki() {
    std::system("cls");
    std::cout << "--- TESTY WALKI (M05: BIBLIOTEKA POTWOROW 100 HP) ---\n";

    // 1. Ranienie, bandaz (+25), apteczka (+100), smierc
    Istota test("Test", '@', 100, 3, 2, 6);
    test.ran(60);
    std::cout << "Po ran(60): " << test.getHp() << "/100\n";
    test.ulecz(25); // symulacja bandaza
    std::cout << "Po bandazu (+25): " << test.getHp() << "/100\n";
    test.ulecz(100); // symulacja apteczki (nie przekroczy 100)
    std::cout << "Po apteczce (+100): " << test.getHp() << "/100\n";
    test.ran(150);
    std::cout << "Po ran(150): " << test.getHp() << ", zyje: " << test.czyZyje() << "\n";

    // 2. Pojedyncza walka
    std::cout << "\nPojedyncza walka:\n";
    Postac gracz(1, 1);
    Przeciwnik poz2 = Przeciwnik::stworzStraznika();

    while (gracz.czyZyje() && poz2.czyZyje()) {
        gracz.atakujIstote(poz2, true);
        if (poz2.czyZyje()) poz2.atakujIstote(gracz, true);
    }

    // 3. Symulacja 100 walk dla 5 poziomow wyzwania (bohater 100 HP bez broni)
    std::cout << "\nSymulacja 100 walk (5 poziomow wyzwania - bohater bez broni):\n";
    Przeciwnik poz1 = Przeciwnik::stworzSzczura();
    Przeciwnik poz3 = Przeciwnik::stworzBoldozerce();
    Przeciwnik poz4 = Przeciwnik::stworzWirusaPozogi();
    Przeciwnik poz5 = Przeciwnik::stworzWladceCieni();

    symulujWalki(gracz, poz1, 100); // Poz. 1: ~99/100
    symulujWalki(gracz, poz2, 100); // Poz. 2: ~88/100
    symulujWalki(gracz, poz3, 100); // Poz. 3: ~50/100
    symulujWalki(gracz, poz4, 100); // Poz. 4: ~18/100
    symulujWalki(gracz, poz5, 100); // Poz. 5: ~0/100

    // 4. Test Poziomu 5 po zdobyciu Luku i Miecza
    std::cout << "\nSymulacja 100 walk z Bossem po uzbrojeniu:\n";
    Postac zLukiem(1, 1);
    zLukiem.zalozLuk();
    symulujWalki(zLukiem, poz5, 100);

    Postac zMieczem(1, 1);
    zMieczem.zalozMiecz();
    symulujWalki(zMieczem, poz5, 100);

    char znak;
    std::cout << "\nWroc (znak + Enter): ";
    std::cin >> znak;
}
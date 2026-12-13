#pragma once
#include <iostream>
#include <cstdlib>
#include <string>

int rzutKoscia(int sciany) {
    return (std::rand() % sciany) + 1;
}
 
class Istota {
protected:
    std::string nazwa;
    char symbol;
    int hp;
    int maxHp;
    int atak;
    int obrona;
    int kosc;

public:
    Istota(std::string n, char s, int zycie, int sila, int obr, int koscBroni) {
        nazwa = n;
        symbol = s;
        hp = zycie;
        maxHp = zycie;
        atak = sila;
        obrona = obr;
        kosc = koscBroni;
    }

    std::string getNazwa() { return nazwa; }
    char getSymbol() { return symbol; }
    int getHp() { return hp; }
    int getMaxHp() { return maxHp; }
    int getAtak() { return atak; }
    int getObrona() { return obrona; }
    int getKosc() { return kosc; }

    bool czyZyje() {
        return hp > 0;
    }

    void ran(int ile) {
        hp = hp - ile;
        if (hp < 0) {
            hp = 0;
        }
    }

    void ulecz(int ile) {
        if (czyZyje()) {
            hp = hp + ile;
            if (hp > maxHp) {
                hp = maxHp;

            }
        }
    }

    void resetujHp() { //pelne hp
        hp = maxHp;
    }
    void ulepszBron(int nowaKosc, int bonusAtaku) {
        kosc = nowaKosc;             // zmienia kość z 6 na 8 (1k8)
        atak = atak + bonusAtaku;    // zwiększa atak z 3 na 4 (3 + 1)
    }

    int atakujIstote(Istota &cel, bool pokazOpis) {
        if (!czyZyje() || !cel.czyZyje()) {
            return 0;
        }

        int rzut20 = rzutKoscia(20); //czy w ogole trafimy czy spudłujemy

        // 1 pudlo
        if (rzut20 == 1) {
            if (pokazOpis) {
                std::cout << nazwa << " spudlowal (wyrzucil 1)!\n";
            }
            return 0;
        }


        if (rzut20 != 20 && (rzut20 + atak) < (10 + cel.getObrona())) { // Jesli nie wypadla 20, i suma rzutu mniejsza niz prog obrony to coz cios nie przeija pancerza i zwracamy 0 
            if (pokazOpis) {
                std::cout << nazwa << " nie trafil w " << cel.getNazwa() << "!\n";
            }
            return 0;
        }

        // Rzut na obrazenia
        int obr = rzutKoscia(kosc);
        if (rzut20 == 20) {
            obr = obr + rzutKoscia(kosc); // krytyk = podwojny rzut
        }

        obr = (atak + obr) - cel.getObrona(); // ostateczna sila ciosu: wartosc ataku + wylosowana z kosci - obrona rywala
        if (obr < 1) {
            obr = 1;
        }

        cel.ran(obr);

        if (pokazOpis) {
            std::cout << nazwa << " trafia " << cel.getNazwa() << " za " << obr << " obr. ";
            std::cout << "(Zostalo HP: " << cel.getHp() << "/" << cel.getMaxHp() << ")\n";
        }

        return obr;
    }
};

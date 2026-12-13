#pragma once
#include <iostream>

const int MAP_WIDTH = 40;
const int MAP_HEIGHT = 15;

class Mapa {
private:
    char grid[MAP_HEIGHT][MAP_WIDTH + 1];

public:
    Mapa() {
        const char domyslnaMapa[MAP_HEIGHT][MAP_WIDTH + 1] = {
            "########################################",
            "#..*.....#...*.....#.........#.....*...#",
            "#..###...#...###...#.#######.#.###.###.#",
            "#..#.....#.....#...#.#.....#.#...#...#.#",
            "#....#...*...#.....#.#.###.#.###.###.#.#",
            "#.*..#.......#.....#...#.#.#...#.....#.#",
            "#..#.....#.....#.*.#####.#.###.#.#####.#",
            "#..###...#...###...#.....#...#.#.#.....#",
            "#.....*..#.........#.#####.#.#...#.###.#",
            "######.#####.#####.#.#.....#.#.#.#.#...#",
            "#......#.....#.....#.#.#####.#.#.#.#.#.#",
            "#.######.#####.#####.#.#.....#.#.#.#.#.#",
            "#......#.#.........#.#.#######.#.#.#.#.#",
            "#..*...#...*...#.....*.........#......X#",
            "########################################"
        };
        for (int y = 0; y < MAP_HEIGHT; y++) {
            for (int x = 0; x < MAP_WIDTH + 1; x++) {
                grid[y][x] = domyslnaMapa[y][x];
            }
        }
    }

    bool czySymbolWroga(char z) {
        return z == 'S' || z == 'P' || z == 'B' || z == 'W' || z == 'K';
    }

    void stworzPustaMape() {
        for (int y = 0; y < MAP_HEIGHT; y++) {
            for (int x = 0; x < MAP_WIDTH; x++) {
                if (y == 0 || y == MAP_HEIGHT - 1 || x == 0 || x == MAP_WIDTH - 1) {
                    grid[y][x] = '#';
                } else {
                    grid[y][x] = '.';
                }
            }
            grid[y][MAP_WIDTH] = '\0';
        }
    }

    void ustawPole(int x, int y, char znak) {
        if (x >= 0 && x < MAP_WIDTH && y >= 0 && y < MAP_HEIGHT) {
            grid[y][x] = znak;
        }
    }

    bool czySciana(int x, int y) {
        return grid[y][x] == '#';
    }

    char sprawdzPole(int x, int y) {
        return grid[y][x];
    }

    bool czyMoznaPostawicPrzedmiot(int x, int y, int graczX, int graczY) {
        if (x < 0 || x >= MAP_WIDTH || y < 0 || y >= MAP_HEIGHT) return false;
        if (grid[y][x] != '.') return false;
        if (x == graczX && y == graczY) return false;
        return true;
    }

    bool czyMoznaPostawicIstote(int x, int y, int graczX, int graczY) {
        if (x < 0 || x >= MAP_WIDTH || y < 0 || y >= MAP_HEIGHT) return false;
        if (grid[y][x] == '#' || czySymbolWroga(grid[y][x])) return false;
        if (x == graczX && y == graczY) return false;
        return true;
    }

    void postawElement(int x, int y, char symbol) {
        if (x >= 0 && x < MAP_WIDTH && y >= 0 && y < MAP_HEIGHT && grid[y][x] == '.') {
            grid[y][x] = symbol;
        }
    }

    void usunElement(int x, int y) {
        if (x >= 0 && x < MAP_WIDTH && y >= 0 && y < MAP_HEIGHT) {
            grid[y][x] = '.';
        }
    }

    void umiescIstote(int x, int y, char symbol, int graczX, int graczY) {
        if (czyMoznaPostawicIstote(x, y, graczX, graczY)) {
            grid[y][x] = symbol;
        }
    }

    void rysujMape(int graczX, int graczY, char graczSymbol) {
        for (int y = 0; y < MAP_HEIGHT; y++) {
            for (int x = 0; x < MAP_WIDTH; x++) {
                char pole = grid[y][x];
                if (x == graczX && y == graczY) {
                    std::cout << "\033[34m" << graczSymbol << "\033[0m"; // Gracz na niebiesko
                } else if (czySymbolWroga(pole)) {
                    std::cout << "\033[31m" << pole << "\033[0m";        // Wszyscy wrogowie (S,P,B,W,K) na czerwono
                } else if (pole == 'M' || pole == 'L') {
                    std::cout << "\033[35m" << pole << "\033[0m";        // Bronie (Miecz, Luk) na fioletowo
                } else if (pole == 'A' || pole == 'H') {
                    std::cout << "\033[32m" << pole << "\033[0m";        // Leczenie (Apteczka, Bandaz) na zielono
                } else if (pole == '*') {
                    std::cout << "\033[33m" << pole << "\033[0m";        // Gwiazdki na zolto
                } else if (pole == 'X') {
                    std::cout << "\033[32m" << pole << "\033[0m";        // Wyjscie na zielono
                } else {
                    std::cout << pole;
                }
            }
            std::cout << "\n";
        }
    }

    void generujRaport(int graczX, int graczY) {
        std::cout << "\n--- RAPORT ISTOT I PRZEDMIOTOW NA MAPIE ---\n";
        std::cout << "[ISTOTA] Postac Gracza (@): (" << graczX << ", " << graczY << ")\n";

        std::cout << "[ISTOTY] Przeciwnicy: ";
        bool znalezionoWroga = false;
        for (int y = 0; y < MAP_HEIGHT; y++) {
            for (int x = 0; x < MAP_WIDTH; x++) {
                if (czySymbolWroga(grid[y][x])) {
                    std::cout << grid[y][x] << "(" << x << "," << y << ") ";
                    znalezionoWroga = true;
                }
            }
        }
        if (!znalezionoWroga) std::cout << "Brak (wszyscy pokonani)";
        std::cout << "\n";

        std::cout << "[BRONIE] Miecze (M) i Luki (L): ";
        bool znalezionoBron = false;
        for (int y = 0; y < MAP_HEIGHT; y++) {
            for (int x = 0; x < MAP_WIDTH; x++) {
                if (grid[y][x] == 'M' || grid[y][x] == 'L') {
                    std::cout << grid[y][x] << "(" << x << "," << y << ") ";
                    znalezionoBron = true;
                }
            }
        }
        if (!znalezionoBron) std::cout << "Brak";
        std::cout << "\n";

        std::cout << "[LECZENIE] Apteczki (A) i Bandaze (H): ";
        bool znalezionoLeczenie = false;
        for (int y = 0; y < MAP_HEIGHT; y++) {
            for (int x = 0; x < MAP_WIDTH; x++) {
                if (grid[y][x] == 'A' || grid[y][x] == 'H') {
                    std::cout << grid[y][x] << "(" << x << "," << y << ") ";
                    znalezionoLeczenie = true;
                }
            }
        }
        if (!znalezionoLeczenie) std::cout << "Brak";
        std::cout << "\n";

        std::cout << "[PRZEDMIOTY] Gwiazdki (*): ";
        bool znaleziono = false;
        for (int y = 0; y < MAP_HEIGHT; y++) {
            for (int x = 0; x < MAP_WIDTH; x++) {
                if (grid[y][x] == '*') {
                    std::cout << "(" << x << "," << y << ") ";
                    znaleziono = true;
                }
            }
        }
        if (!znaleziono) std::cout << "Brak";
        std::cout << "\n";
    }
};
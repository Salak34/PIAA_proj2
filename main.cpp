#include <iostream>
#include <string>
#include "Game.h"

static int readInt(const std::string& prompt, int minVal, int defVal) {
    std::cout << prompt;
    int val;
    if (!(std::cin >> val)) {
        std::cin.clear();
        std::string discard;
        std::getline(std::cin, discard);
        std::cout << "  -> uzyto wartosci domyslnej: " << defVal << "\n";
        return defVal;
    }
    if (val < minVal) {
        std::cout << "  -> wartosc za mala, uzyto: " << minVal << "\n";
        return minVal;
    }
    return val;
}

int main() {
    std::cout << "=== Projekt PIAA: Kolko i krzyzyk (MinMax z alfa-beta) ===\n\n";

    int n = readInt("Rozmiar planszy N (np. 3): ", 3, 3);
    int k = readInt("Liczba znakow w rzedzie do wygranej K (np. 3): ", 3, 3);
    if (k > n) {
        std::cout << "K nie moze byc wieksze niz N. Ustawiono K = " << n << "\n";
        k = n;
    }
    int depth = readInt("Maksymalna glebokosc przeszukiwania (np. 9 dla 3x3): ", 1, 9);

    std::cout << "Czy chcesz zaczynac? (1 = tak, 0 = nie): ";
    int s;
    if (!(std::cin >> s)) {
        std::cin.clear();
        std::string discard;
        std::getline(std::cin, discard);
        s = 1;
    }
    bool humanStarts = (s != 0);

    playGame(n, k, depth, humanStarts);

    std::cout << "\n=== Koniec gry ===\n";
    return 0;
}

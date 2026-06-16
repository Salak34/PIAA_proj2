#include "Game.h"
#include "Board.h"
#include "Minimax.h"
#include <iostream>
#include <string>
#include <cstdlib>

static int readCoord(const std::string& label, int maxVal) {
    while (true) {
        std::cout << label;
        int v;
        if (!(std::cin >> v)) {
            if (std::cin.eof()) {
                std::cout << "\nKoniec wejscia. Zamykanie gry.\n";
                std::exit(0);
            }
            std::cin.clear();
            std::string discard;
            std::getline(std::cin, discard);
            std::cout << "Niepoprawna wartosc. Podaj liczbe od 1 do " << maxVal << ".\n";
            continue;
        }
        if (v < 1 || v > maxVal) {
            std::cout << "Wartosc poza zakresem 1.." << maxVal << ". Sprobuj ponownie.\n";
            continue;
        }
        return v;
    }
}

static Move readHumanMove(const Board& board) {
    while (true) {
        std::cout << "Twoj ruch:\n";
        int r = readCoord("  wiersz (1-" + std::to_string(board.size) + "): ", board.size) - 1;
        int c = readCoord("  kolumna (1-" + std::to_string(board.size) + "): ", board.size) - 1;
        if (!board.isEmpty(r, c)) {
            std::cout << "Pole zajete. Sprobuj ponownie.\n";
            continue;
        }
        return {r, c};
    }
}

void playGame(int n, int k, int maxDepth, bool humanStarts) {
    Board board(n, k);
    std::cout << "\nLegenda: X = czlowiek, O = komputer (AI)\n";
    board.print();

    char current = humanStarts ? HUMAN : AI;
    Move last = {-1, -1};
    char lastPlayer = EMPTY;

    while (true) {
        if (current == HUMAN) {
            Move m = readHumanMove(board);
            board.place(m.row, m.col, HUMAN);
            last = m;
            lastPlayer = HUMAN;
        } else {
            std::cout << "Komputer mysli...\n";
            SearchResult res = findBestMove(board, AI, HUMAN, maxDepth);
            board.place(res.bestMove.row, res.bestMove.col, AI);
            std::cout << "Komputer zagral: " << (res.bestMove.row + 1) << " "
                      << (res.bestMove.col + 1)
                      << "  (ocena: " << res.score
                      << ", odwiedzone wezly: " << res.nodes << ")\n";
            last = res.bestMove;
            lastPlayer = AI;
        }

        board.print();

        if (board.isWinningMove(last.row, last.col, lastPlayer)) {
            if (lastPlayer == HUMAN) std::cout << "Wygrales! Gratulacje.\n";
            else                     std::cout << "Wygral komputer.\n";
            return;
        }
        if (board.isFull()) {
            std::cout << "Remis.\n";
            return;
        }
        current = (current == HUMAN) ? AI : HUMAN;
    }
}

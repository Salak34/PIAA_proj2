#include "Board.h"
#include <iostream>
#include <iomanip>

Board::Board(int n, int k) : size(n), winLength(k), cells(n * n, EMPTY) {}

char& Board::at(int r, int c) { return cells[r * size + c]; }
char  Board::at(int r, int c) const { return cells[r * size + c]; }

bool Board::inBounds(int r, int c) const {
    return r >= 0 && r < size && c >= 0 && c < size;
}

bool Board::isEmpty(int r, int c) const { return at(r, c) == EMPTY; }

bool Board::isFull() const {
    for (char cell : cells)
        if (cell == EMPTY) return false;
    return true;
}

std::vector<Move> Board::availableMoves() const {
    std::vector<Move> moves;
    for (int r = 0; r < size; r++)
        for (int c = 0; c < size; c++)
            if (at(r, c) == EMPTY) moves.push_back({r, c});
    return moves;
}

void Board::place(int r, int c, char player) { at(r, c) = player; }
void Board::remove(int r, int c) { at(r, c) = EMPTY; }

bool Board::isWinningMove(int r, int c, char player) const {
    static const int dirs[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};
    for (auto& d : dirs) {
        int count = 1;
        int rr = r + d[0], cc = c + d[1];
        while (inBounds(rr, cc) && at(rr, cc) == player) {
            count++; rr += d[0]; cc += d[1];
        }
        rr = r - d[0]; cc = c - d[1];
        while (inBounds(rr, cc) && at(rr, cc) == player) {
            count++; rr -= d[0]; cc -= d[1];
        }
        if (count >= winLength) return true;
    }
    return false;
}

void Board::print() const {
    std::cout << "\n    ";
    for (int c = 0; c < size; c++)
        std::cout << std::setw(3) << (c + 1);
    std::cout << "\n";
    for (int r = 0; r < size; r++) {
        std::cout << std::setw(3) << (r + 1) << " ";
        for (int c = 0; c < size; c++)
            std::cout << std::setw(3) << at(r, c);
        std::cout << "\n";
    }
    std::cout << "\n";
}

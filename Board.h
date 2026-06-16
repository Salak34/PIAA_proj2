#ifndef BOARD_H
#define BOARD_H

#include <vector>

const char EMPTY = '.';
const char HUMAN = 'X';
const char AI    = 'O';

struct Move {
    int row;
    int col;
};

class Board {
public:
    int size;
    int winLength;
    std::vector<char> cells;

    Board(int n, int k);

    char& at(int r, int c);
    char  at(int r, int c) const;

    bool inBounds(int r, int c) const;
    bool isEmpty(int r, int c) const;
    bool isFull() const;

    std::vector<Move> availableMoves() const;
    void place(int r, int c, char player);
    void remove(int r, int c);

    bool isWinningMove(int r, int c, char player) const;

    void print() const;
};

#endif

#ifndef MINIMAX_H
#define MINIMAX_H

#include "Board.h"

struct SearchResult {
    Move bestMove;
    int  score;
    long long nodes;
};

SearchResult findBestMove(Board& board, char aiPlayer, char opponent, int maxDepth);

#endif

#include "Minimax.h"
#include <algorithm>
#include <cmath>
#include <climits>

static const int WIN_SCORE = 1000000;

static std::vector<Move> candidateMoves(const Board& board) {
    int n = board.size;

    bool anyOccupied = false;
    for (char cell : board.cells)
        if (cell != EMPTY) { anyOccupied = true; break; }
    if (!anyOccupied)
        return { { n / 2, n / 2 } };

    std::vector<Move> moves;
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (board.at(r, c) != EMPTY) continue;
            bool hasNeighbor = false;
            for (int dr = -1; dr <= 1 && !hasNeighbor; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    if (dr == 0 && dc == 0) continue;
                    int rr = r + dr, cc = c + dc;
                    if (board.inBounds(rr, cc) && board.at(rr, cc) != EMPTY) {
                        hasNeighbor = true;
                        break;
                    }
                }
            }
            if (hasNeighbor) moves.push_back({r, c});
        }
    }

    double mid = (n - 1) / 2.0;
    std::sort(moves.begin(), moves.end(), [&](const Move& a, const Move& b) {
        double da = std::abs(a.row - mid) + std::abs(a.col - mid);
        double db = std::abs(b.row - mid) + std::abs(b.col - mid);
        return da < db;
    });
    return moves;
}

static int evaluate(const Board& board, char aiPlayer, char opponent) {
    int n = board.size;
    int K = board.winLength;
    static const int dirs[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};

    int score = 0;
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            for (auto& d : dirs) {
                int endR = r + d[0] * (K - 1);
                int endC = c + d[1] * (K - 1);
                if (!board.inBounds(endR, endC)) continue;

                int aiCount = 0, oppCount = 0;
                for (int i = 0; i < K; i++) {
                    char cell = board.at(r + d[0] * i, c + d[1] * i);
                    if (cell == aiPlayer) aiCount++;
                    else if (cell == opponent) oppCount++;
                }
                if (aiCount > 0 && oppCount > 0) continue;
                if (aiCount > 0)  score += (int)std::pow(10, aiCount - 1);
                else if (oppCount > 0) score -= (int)std::pow(10, oppCount - 1);
            }
        }
    }
    return score;
}

static int minimax(Board& board, int depth, int alpha, int beta, bool maximizing,
                   char aiPlayer, char opponent,
                   int lastR, int lastC, char lastPlayer, long long& nodes) {
    nodes++;

    if (lastR >= 0 && board.isWinningMove(lastR, lastC, lastPlayer)) {
        if (lastPlayer == aiPlayer) return WIN_SCORE + depth;
        else                        return -(WIN_SCORE + depth);
    }
    if (board.isFull()) return 0;
    if (depth == 0) return evaluate(board, aiPlayer, opponent);

    std::vector<Move> moves = candidateMoves(board);

    if (maximizing) {
        int best = INT_MIN;
        for (auto& m : moves) {
            board.place(m.row, m.col, aiPlayer);
            int val = minimax(board, depth - 1, alpha, beta, false,
                              aiPlayer, opponent, m.row, m.col, aiPlayer, nodes);
            board.remove(m.row, m.col);
            best = std::max(best, val);
            alpha = std::max(alpha, best);
            if (alpha >= beta) break;
        }
        return best;
    } else {
        int best = INT_MAX;
        for (auto& m : moves) {
            board.place(m.row, m.col, opponent);
            int val = minimax(board, depth - 1, alpha, beta, true,
                              aiPlayer, opponent, m.row, m.col, opponent, nodes);
            board.remove(m.row, m.col);
            best = std::min(best, val);
            beta = std::min(beta, best);
            if (alpha >= beta) break;
        }
        return best;
    }
}

SearchResult findBestMove(Board& board, char aiPlayer, char opponent, int maxDepth) {
    SearchResult result;
    result.nodes = 0;
    result.score = INT_MIN;
    result.bestMove = {-1, -1};

    int alpha = INT_MIN, beta = INT_MAX;
    std::vector<Move> moves = candidateMoves(board);

    for (auto& m : moves) {
        board.place(m.row, m.col, aiPlayer);
        int val = minimax(board, maxDepth - 1, alpha, beta, false,
                          aiPlayer, opponent, m.row, m.col, aiPlayer, result.nodes);
        board.remove(m.row, m.col);
        if (val > result.score) {
            result.score = val;
            result.bestMove = m;
        }
        alpha = std::max(alpha, val);
    }
    return result;
}

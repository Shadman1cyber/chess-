#include "queen.hpp"
#include <cmath>

Queen::Queen(bool is_white, std::string name): Piece(is_white, name) {}

bool Queen::canMove(const Board& board, const std::string& from, const std::string& destination) const {

    int dc = abs(destination[0] - from[0]);
    int dr = abs(destination[1] - from[1]);

    // Queen moves like Rook or Bishop
    bool is_straight = (from[0] == destination[0] || from[1] == destination[1]);
    bool is_diagonal = (dc == dr && dc > 0);

    if (is_straight || is_diagonal) {
        // Check path is clear
        int file_step = 0;
        int rank_step = 0;

        if (is_straight) {
            // Rook-like movement
            if (from[0] == destination[0]) {
                // Same file, moving along rank
                rank_step = (destination[1] > from[1]) ? 1 : -1;
            } else {
                // Same rank, moving along file
                file_step = (destination[0] > from[0]) ? 1 : -1;
            }
        } else {
            // Bishop-like movement (diagonal)
            file_step = (destination[0] > from[0]) ? 1 : -1;
            rank_step = (destination[1] > from[1]) ? 1 : -1;
        }

        char cur_file = from[0] + file_step;
        char cur_rank = from[1] + rank_step;

        while (cur_file != destination[0] || cur_rank != destination[1]) {
            std::string pos;
            pos += cur_file;
            pos += cur_rank;
            if (board.get_piece(pos) != nullptr)
                return false;
            cur_file += file_step;
            cur_rank += rank_step;
        }

        Piece* target = board.get_piece(destination);
        if (!target || target->getColor() != getColor())
            return true;
    }

    return false;
}

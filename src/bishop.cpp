#include "bishop.hpp"
#include <cmath>

Bishop::Bishop(bool is_white, std::string name): Piece(is_white, name) {}

bool Bishop::canMove(const Board& board, const std::string& from, const std::string& destination) const {

    int dc = abs(destination[0] - from[0]);
    int dr = abs(destination[1] - from[1]);

    if (dc == dr && dc > 0) {
        // Check path is clear (diagonal movement)
        int file_step = (destination[0] > from[0]) ? 1 : -1;
        int rank_step = (destination[1] > from[1]) ? 1 : -1;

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

#include "knight.hpp"
#include <cmath>

Knight::Knight(bool is_white, std::string name): Piece(is_white, name) {}

bool Knight::canMove(const Board& board, const std::string& from, const std::string& destination) const {

    int dc = abs(destination[0] - from[0]);
    int dr = abs(destination[1] - from[1]);

    if ((dc == 2 && dr == 1) || (dc == 1 && dr == 2)) {
        Piece* target = board.get_piece(destination);
        if (!target || target->getColor() != getColor())
            return true;
    }

    return false;
}

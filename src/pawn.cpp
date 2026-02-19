#include "pawn.hpp"
#include <cmath>

Pawn::Pawn(bool is_white, std::string name)
    : Piece(is_white, name) {}

bool Pawn::canMove(const Board& board, const std::string& from, const std::string& destination) const {

    int direction = getColor() ? 1 : -1;

    int dc = destination[0] - from[0];
    int dr = destination[1] - from[1];

    Piece* target = board.get_piece(destination);

    // Move forward
    if (dc == 0 && dr == direction && !target)
        return true;

    // Double move
    if (dc == 0 && dr == 2 * direction) {
        if ((getColor() && from[1] == '2') || (!getColor() && from[1] == '7')) {

            std::string mid;
            mid += from[0];
            mid += from[1] + direction;

            if (!board.get_piece(mid) && !target)
                return true;
        }
    }

    // Capture
    if (abs(dc) == 1 && dr == direction && target &&
        target->getColor() != getColor())
        return true;

    return false;
}

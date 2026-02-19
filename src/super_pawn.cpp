	#include "super_pawn.hpp"
	#include <cmath>

	SuperPawn::SuperPawn(bool is_white, std::string name)
	    : Pawn(is_white, std::move(name)) {}

	bool SuperPawn::canMove(const Board& board, const std::string& from, const std::string& destination) const {

	    int direction = getColor() ? 1 : -1;

	    int dc = destination[0] - from[0];
	    int dr = destination[1] - from[1];

	    Piece* target = board.get_piece(destination);

	    // Normal forward move (no capture)
	    if (dc == 0 && dr == direction && !target)
	        return true;

	    // Double move from starting rank (no capture)
	    if (dc == 0 && dr == 2 * direction) {
	        if ((getColor() && from[1] == '2') || (!getColor() && from[1] == '7')) {

	            std::string mid;
	            mid += from[0];
	            mid += from[1] + direction;

	            if (!board.get_piece(mid) && !target)
	                return true;
	        }
	    }

	    // Diagonal capture (same as normal pawn)
	    if (std::abs(dc) == 1 && dr == direction && target &&
	        target->getColor() != getColor())
	        return true;

	    // EXTRA: SuperPawn can also capture straight ahead if an enemy stands there
	    if (dc == 0 && dr == direction && target &&
	        target->getColor() != getColor())
	        return true;

	    return false;
	}


	#include "spy.hpp"
	#include "board.hpp"
	#include <cmath>

	Spy::Spy(bool is_white, std::string name)
	    : Piece(is_white, std::move(name)) {}

	bool Spy::canMove(const Board& board, const std::string& from, const std::string& destination) const {

	    int dc = std::abs(destination[0] - from[0]);
	    int dr = std::abs(destination[1] - from[1]);

	    // Queen-like movement (combination of rook + bishop)
	    bool is_straight = (from[0] == destination[0] || from[1] == destination[1]);
	    bool is_diagonal = (dc == dr && dc > 0);
	    
	    if (!(is_straight || is_diagonal))
	        return false;

	    // Check path is clear
	    int file_step = 0;
	    int rank_step = 0;

	    if (is_straight) {
	        if (from[0] == destination[0]) {
	            rank_step = (destination[1] > from[1]) ? 1 : -1;
	        } else {
	            file_step = (destination[0] > from[0]) ? 1 : -1;
	        }
	    } else {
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
	    if (target && target->getColor() == getColor())
	        return false;

	    return true;
	}


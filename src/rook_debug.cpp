#include "rook.hpp"
#include <cmath>
#include <iostream>


Rook::Rook(bool is_white,std::string name) : Piece(is_white,name) {}

bool Rook::canMove(const Board& board, std::string destination) const {

    std::string start = board.find_by_piece(symbol());
    std::cerr << "Rook::canMove: start=" << start << ", dest=" << destination << std::endl;
    
    if (start.empty())
        return false;

    std::cerr << "  start[0]=" << start[0] << ", dest[0]=" << destination[0] << std::endl;
    std::cerr << "  start[1]=" << start[1] << ", dest[1]=" << destination[1] << std::endl;
    std::cerr << "  same_file=" << (start[0] == destination[0]) << ", same_rank=" << (start[1] == destination[1]) << std::endl;

    if (start[0] == destination[0] || start[1] == destination[1]) {
        // Check path is clear
        int file_step = 0;
        int rank_step = 0;

        if (start[0] == destination[0]) {
            // Same file, moving along rank
            rank_step = (destination[1] > start[1]) ? 1 : -1;
        } else {
            // Same rank, moving along file
            file_step = (destination[0] > start[0]) ? 1 : -1;
        }

        std::cerr << "  file_step=" << file_step << ", rank_step=" << rank_step << std::endl;

        char cur_file = start[0] + file_step;
        char cur_rank = start[1] + rank_step;

        std::cerr << "  cur_file=" << cur_file << ", cur_rank=" << cur_rank << std::endl;
        std::cerr << "  dest[0]=" << destination[0] << ", dest[1]=" << destination[1] << std::endl;
        std::cerr << "  loop condition: " << (cur_file != destination[0] || cur_rank != destination[1]) << std::endl;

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
        std::cerr << "  target=" << (void*)target << std::endl;
        if (target) {
            std::cerr << "  target->getColor()=" << target->getColor() << ", this->getColor()=" << getColor() << std::endl;
            std::cerr << "  different colors=" << (target->getColor() != getColor()) << std::endl;
        }
        
        if (!target || target->getColor() != getColor())
            return true;
    }

    return false;
}

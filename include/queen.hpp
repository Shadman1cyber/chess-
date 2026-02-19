#ifndef QUEEN_HPP
#define QUEEN_HPP

#include "piece.hpp"
#include "board.hpp"

class Queen : public Piece {

    public:
        Queen(bool is_white, std::string name);
        bool canMove(const Board& board, const std::string& from, const std::string& destination) const override;
};

#endif // QUEEN_HPP
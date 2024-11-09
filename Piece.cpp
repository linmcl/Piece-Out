#include "Piece.hpp"
#include "iostream"

void Piece::trigger(const std::pair<int,int> & coord ) { 
    std::cout <<"Piece::trigger" << std::endl; 
    trigger(coord, *this);
}

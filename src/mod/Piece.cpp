#include "Piece.hpp"
#include "iostream"

Piece::~Piece() {         
}


void Piece::trigger(const Coordonnee & coord ) { 
    //std::cout <<"Piece::trigger" << std::endl; 
    trigger(coord, *this);
}

#include "Piece.hpp"
#include "iostream"

/* fonctions Initialisation Destructeur */
Piece::~Piece() {         
}

/* fonctions */

void Piece::trigger(const Coordonnee & coord ) { 
    std::cout <<"Piece::trigger" << std::endl; 
    trigger(coord, *this);
}

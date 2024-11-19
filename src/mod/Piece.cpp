#include "Piece.hpp"
#include "OrientationSymetrie.hpp"
#include "iostream"

/* fonctions Initialisation Destructeur */
Piece::~Piece() {         
}

/* fonctions */

void Piece::trigger(const Coordonnee & coord ) { 
    //std::cout <<"Piece::trigger" << std::endl; 
    trigger(coord, *this);
}


void Piece::trigger(const Coordonnee & coord, OrientationDeplacement o){
    //std::cout <<"Piece::trigger"<<std::endl;
    trigger(coord,o,*this);
}
void Piece::trigger(const Coordonnee& coord, OrientationRotation o){
    //std::cout <<"Piece::trigger"<<std::endl;
    trigger(coord,o,*this);
}
void Piece::trigger(const Coordonnee& coord, OrientationSymetrie o){
    //std::cout <<"Piece::trigger"<<std::endl;
    trigger(coord,o,*this);
}


std::ostream& operator<<(std::ostream& out , const Piece& p){
	out << p.to_string();
	return out ;
} 

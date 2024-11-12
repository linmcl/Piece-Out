#include "PieceOperateur.hpp"
#include "PieceConcrete.hpp"
#include <iostream>

PieceOperateur::PieceOperateur(PieceConcrete& source,Coordonnee& position,int idxpos): source{source},position{position},idxposition{idxpos} {
	source.addOperators(this);
}
PieceOperateur::~PieceOperateur() {};

const std::vector<Coordonnee>& PieceOperateur::getCoordinates() const {return source.getCoordinates();}

void PieceOperateur::trigger(const Coordonnee & relativePos, Piece &origin) {
    //std::cout << "PieceOperateur::trigger" << std::endl ; 
	if (relativePos==position) origin.accept(*this);
	//else source.trigger(relativePos, origin);
}
	
void PieceOperateur::visit(PieceConcrete &p) const { 
    //std::cout << "PieceOperateur::visit" << std::endl; 
	for(Coordonnee& x : p.coordinates) mapPosition(x);
}
	
const Coordonnee& PieceOperateur::getPosition() const {
	return this->position ;
}
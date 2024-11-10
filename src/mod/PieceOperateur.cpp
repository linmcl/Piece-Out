#include "PieceOperateur.hpp"
#include "PieceConcrete.hpp"
#include <iostream>

PieceOperateur::PieceOperateur(Piece & source, const std::pair<int,int> & position): source{source},position{position} {}

const std::vector<std::pair<int, int>>& PieceOperateur::getCoordinates() const {return source.getCoordinates();}

void PieceOperateur::trigger(const std::pair<int,int> & relativePos, Piece &origin) {
    std::cout << "PieceOperateur::trigger" << std::endl ; 
	if (relativePos==position) origin.accept(*this);
	else source.trigger(relativePos, origin);
}
	
void PieceOperateur::visit(PieceConcrete &p) const { 
    std::cout << "PieceOperateur::visit" << std::endl; 
	for (std::pair<int,int> &x : p.coordinates)  mapPosition(x);
}
	
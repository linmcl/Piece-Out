#include "OperateurDeplacement.hpp"
#include "Piece.hpp"
#include <iostream>
OperateurDeplacement::OperateurDeplacement(PieceConcrete & source, Coordonnee & position,int idxpos, OrientationDeplacement sens) : PieceOperateur(source,position,idxpos) , sens{sens} {};
void OperateurDeplacement::accept(const PieceOperateur &v) {
	//std::cout << "OperateurDeplacment::accept" << std::endl ; 
	v.visit(*this); 
}

void OperateurDeplacement::visit(OperateurDeplacement &x) const {
    //std::cout << "OperateurDeplacement::visite " << std::endl;
	x.source.accept(*this); 
}
void OperateurDeplacement::visit(OperateurRotation &x) const {}; //TODO?
void OperateurDeplacement::visit(OperateurSymetrie &x) const {}; //TODO?

void OperateurDeplacement::mapPosition(Coordonnee & pos) const {
	//std::cout<< "OperateurDeplacement::mapPosition" << std::endl ; 
	switch (sens) {
		case NORD : pos.plus(0,-1); break;
		case SUD : pos.plus(0,1); break;
		case EST : pos.plus(1,0); break;
		case OUEST : pos.plus(-1,0); break;
	}
}
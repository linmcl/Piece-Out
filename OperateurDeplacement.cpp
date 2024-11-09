#include "OperateurDeplacement.hpp"
#include "Piece.hpp"
#include <iostream>
OperateurDeplacement::OperateurDeplacement(Piece & source, const std::pair<int,int> & position, OrientationDeplacement sens) : PieceOperateur(source,position) , sens{sens} {};
void OperateurDeplacement::accept(const PieceOperateur &v) {
	std::cout << "OperateurDeplacment::accept" << std::endl ; 
	v.visit(*this); 
}

void OperateurDeplacement::visit(OperateurDeplacement &x) const {
	// le deplacement ne modifie pas le sens
    std::cout << "OperateurDeplacement::visite " << std::endl;
	mapPosition(x.position);
	x.source.accept(*this); 
}

void OperateurDeplacement::visit(OperateurRotation &x) const {}; //TODO?
void OperateurDeplacement::visit(OperateurSymetrie &x) const {}; //TODO?

void OperateurDeplacement::mapPosition(std::pair<int, int> & pos) const {
	std::cout<< "OperateurDeplacement::mapPosition" << std::endl ; 
	switch (sens) {
		case NORD : pos.second--; break;
		case SUD : pos.second++; break;
		case EST : pos.first++; break;
		case OUEST : pos.first--; break;
	}
}
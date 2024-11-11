#include "OperateurRotation.hpp"
#include "Piece.hpp"
#include <iostream>
OperateurRotation::OperateurRotation(PieceConcrete & source, Coordonnee & position,int idxpos, OrientationRotation sens) : PieceOperateur(source,position,idxpos) , sens{sens} {};
void OperateurRotation::accept(const PieceOperateur &v) {
	//std::cout << "OperateurRotation::accept" << std::endl ; 
	v.visit(*this); 
}

void OperateurRotation::visit(OperateurDeplacement &x) const {}; //TODO?

void OperateurRotation::visit(OperateurRotation &x) const {
    //std::cout << "OperateurRotation::visite " << std::endl;
	x.source.accept(*this); 
}; 
void OperateurRotation::visit(OperateurSymetrie &x) const {}; //TODO?

void OperateurRotation::mapPosition(Coordonnee & pos) const {
	//std::cout<< "OperateurRotation::mapPosition" << std::endl ; 
    Coordonnee centre{position}; 
    Coordonnee tmppos(pos);
	switch (sens) {
		case ANTIHORAIRE :  
            pos.setX((tmppos.getY()-centre.getY())+centre.getX());
            pos.setY(-(tmppos.getX()-centre.getX())+centre.getY());
            break ; 
        case HORAIRE : 
            pos.setX(-(tmppos.getY()-centre.getY())+centre.getX());
            pos.setY(tmppos.getX()-centre.getX()+centre.getY());
            break ; 
	}
}
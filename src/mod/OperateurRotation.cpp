#include "OperateurRotation.hpp"
#include "OperateurDeplacement.hpp"
#include "OperateurSymetrie.hpp"
#include "OrientationSymetrie.hpp"
#include "Piece.hpp"
#include "PieceOperateur.hpp"
#include <iostream>

/* fonctions d'initialisation , destructeur */

OperateurRotation::OperateurRotation(Piece * source, Coordonnee  position,int idxpos, OrientationRotation sens) : PieceOperateur(source,position,idxpos) , sens{sens} {};
OperateurRotation::OperateurRotation(const OperateurRotation& x):PieceOperateur{x},sens{x.sens} {};
/* fonctions */

void OperateurRotation::accept(const PieceOperateur &v) {
	//std::cout << "OperateurRotation::accept(PieceOperateur)" << std::endl ; 
	v.visit(*this); 
}
void OperateurRotation::visit(OperateurDeplacement &x) const {
    //std::cout << "OperateurRotation::visite(OperateurDeplacement) " << std::endl;
    mapPosition(x.position);
	x.source->accept(*this); 
}; 
void OperateurRotation::visit(OperateurRotation &x) const {
    //std::cout << "OperateurRotation::visite(OperateurRotation) " << std::endl;
    mapPosition(x.position);
	x.source->accept(*this); 
};
void OperateurRotation::visit(OperateurSymetrie &x) const {
 //std::cout << "OperateurRotation::visite(OperateurSymetrie) " << std::endl;
    mapPosition(x.position);
	x.source->accept(*this);         
};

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

bool OperateurRotation::isRotation(OrientationRotation o)const {
    return sens==o;
}
bool OperateurRotation::isDeplacement(OrientationDeplacement o)const{
    return false;
}
bool OperateurRotation::isSymetrie(OrientationSymetrie o) const {
  return false;
}


Piece* OperateurRotation::clone()const{
    return new OperateurRotation(*this);
}

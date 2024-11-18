#include "OperateurDeplacement.hpp"
#include "OrientationSymetrie.hpp"
#include "Piece.hpp"
#include "OperateurRotation.hpp"
#include "OperateurSymetrie.hpp"
#include <iostream>


/* fonctions Initialisation Destructeur */

OperateurDeplacement::OperateurDeplacement(Piece* source, Coordonnee position,int idxpos, OrientationDeplacement sens) : PieceOperateur(source,position,idxpos) , sens{sens} {};
OperateurDeplacement::OperateurDeplacement(const OperateurDeplacement& x):PieceOperateur{x},sens{x.sens} {};

/* fonctions */

void OperateurDeplacement::accept(const PieceOperateur &v) {
	//std::cout << "OperateurDeplacment::accept(PieceOperateur)" << std::endl ; 
	v.visit(*this); 
}

void OperateurDeplacement::mapPosition(Coordonnee & pos) const {
	//std::cout<< "OperateurDeplacement::mapPosition" << std::endl ; 
	switch (sens) {
		case NORD : pos.plus(0,-1); break;
		case SUD : pos.plus(0,1); break;
		case EST : pos.plus(1,0); break;
		case OUEST : pos.plus(-1,0); break;
	}
}

/* fonction visit*/


bool OperateurDeplacement::isRotation(OrientationRotation)const {
    return false; 
}
bool OperateurDeplacement::isDeplacement(OrientationDeplacement o)const{
    return sens==o; 
}
bool OperateurDeplacement::isSymetrie(OrientationSymetrie)const {
    return false; 
}

Piece* OperateurDeplacement::clone()const{
	return new OperateurDeplacement(*this);
}


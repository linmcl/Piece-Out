#include "OperateurRotation.hpp"
#include "OperateurSymetrie.hpp"
#include "OperateurDeplacement.hpp"
#include "OrientationSymetrie.hpp"
#include "Piece.hpp"
#include "PieceOperateur.hpp"
#include <iostream>

/* fonctions d'initialisation , destructeur */

OperateurSymetrie::OperateurSymetrie(Piece *source, Coordonnee position,
                                     int idxpos, OrientationSymetrie sens)
    : PieceOperateur(source, position, idxpos), sens{sens} {};

OperateurSymetrie::OperateurSymetrie(const OperateurSymetrie &x)
    : PieceOperateur{x}, sens{x.sens} {};


/* fonctions */

void OperateurSymetrie::accept(const PieceOperateur &v) {
	//std::cout << "OperateurSymetrie::accept(PieceOperateur)" << std::endl ; 
	v.visit(*this); 
}

void OperateurSymetrie::mapOperateur(OperateurDeplacement& o) const{
	if(sens==VERTICALE){
        if(o.sens == EST || o.sens == OUEST){
            o.sens = (OrientationDeplacement) ((o.sens+2)%4);
        }
    }else {
        if(o.sens == NORD || o.sens == EST ){
            o.sens = (OrientationDeplacement) ((o.sens+2)%4);
        } 
    }
};
void OperateurSymetrie::mapOperateur(OperateurRotation& o)const{
	o.sens =  (OrientationRotation) ((o.sens +1 )%2);
};
void OperateurSymetrie::mapOperateur(OperateurSymetrie& o)const{
    //do nothing 
}

void OperateurSymetrie::mapPosition(Coordonnee & pos) const {
	//std::cout<< "OperateurRotation::mapPosition" << std::endl ; 
    Coordonnee centre{position}; 
    Coordonnee pivot{position};
    int distX = pos.getX() - pivot.getX();
    int distY = pos.getY() - pivot.getY();
    switch (sens) {
    case VERTICALE :
      pos.setX(pivot.getX()- distX);
      break;
    case HORIZONTALE :
      pos.setY(pivot.getY()- distY);
      break;
    }
}

void OperateurSymetrie::visit(OperateurDeplacement&x)const{
    //std::cout << "OperateurSymetrie::visite(OperateurDeplacement) " << std::endl;
	  mapPosition(x.position);
      mapOperateur(x);
	  x.source->accept(*this); 
};
void OperateurSymetrie::visit(OperateurRotation&x)const{
    //std::cout << "OperateurSymetrie::visite(OperateurRotation) " << std::endl;
	  mapPosition(x.position);
      mapOperateur(x);
	  x.source->accept(*this); 
};
void OperateurSymetrie::visit(OperateurSymetrie&x )const{
    //std::cout << "OperateurSymetrie::visite(OperateurSymetrie) " << std::endl;
	  mapPosition(x.position);
      mapOperateur(x);
	  x.source->accept(*this); 
};

Piece* OperateurSymetrie::clone()const{
    return new OperateurSymetrie(*this);
}


std::string OperateurSymetrie::to_string_operator() const{
	return to_string_orientationSymetrie(sens);
} ; 
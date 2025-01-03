#include "OperateurRotation.hpp"
#include "OperateurSymetrie.hpp"
#include "OperateurDeplacement.hpp"
#include "OrientationSymetrie.hpp"
#include "Piece.hpp"
#include "PieceOperateur.hpp"
#include <iostream>

/* fonctions d'initialisation , destructeur */

OperateurSymetrie::OperateurSymetrie(Piece *source, Coordinate position, OrientationSymetrie sens)
    : PieceOperateur(source, position), sens{sens} {};

OperateurSymetrie::OperateurSymetrie(const OperateurSymetrie &x)
    : PieceOperateur{x}, sens{x.sens} {};


/* fonctions */

void OperateurSymetrie::accept(const PieceOperateur &v) {
	v.visit(*this); 
}

void OperateurSymetrie::mapOperateur(OperateurDeplacement& o) const{
	if(sens==VERTICAL){
        if(o.sens ==EAST|| o.sens == WEST){
            o.sens = (OrientationDeplacement) ((o.sens+2)%4);
        }
    }else {
        if(o.sens == NORTH || o.sens == SOUTH ){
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

void OperateurSymetrie::mapPosition(Coordinate & pos) const {
    Coordinate centre{position}; 
    Coordinate pivot{position};
    int distX = pos.getX() - pivot.getX();
    int distY = pos.getY() - pivot.getY();
    switch (sens) {
    case VERTICAL :
      pos.setX(pivot.getX()- distX);
      break;
    case HORIZONTAL :
      pos.setY(pivot.getY()- distY);
      break;
    }
}

void OperateurSymetrie::visit(OperateurDeplacement&x)const{
	  mapPosition(x.position);
      mapOperateur(x);
	  x.source->accept(*this); 
};
void OperateurSymetrie::visit(OperateurRotation&x)const{
	  mapPosition(x.position);
      mapOperateur(x);
	  x.source->accept(*this); 
};
void OperateurSymetrie::visit(OperateurSymetrie&x )const{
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
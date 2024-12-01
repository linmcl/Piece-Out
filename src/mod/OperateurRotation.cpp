#include "OperateurRotation.hpp"
#include "OperateurDeplacement.hpp"
#include "OperateurSymetrie.hpp"
#include "OrientationSymetrie.hpp"
#include "Piece.hpp"
#include "PieceOperateur.hpp"
#include <iostream>

/* fonctions d'initialisation , destructeur */

OperateurRotation::OperateurRotation(Piece * source, Coordonnee  position, OrientationRotation sens) : PieceOperateur(source,position) , sens{sens} {};
OperateurRotation::OperateurRotation(const OperateurRotation& x):PieceOperateur{x},sens{x.sens} {};
/* fonctions */

void OperateurRotation::accept(const PieceOperateur &v) {
	//std::cout << "OperateurRotation::accept(PieceOperateur)" << std::endl ; 
	v.visit(*this); 
}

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

void OperateurRotation::mapOperateur(OperateurDeplacement& o) const{
  if(sens==HORAIRE){
    o.sens = (OrientationDeplacement) ((((o.sens+1)%4)+4)%4);
  }
  else{
   o.sens = (OrientationDeplacement) ((((o.sens-1)%4)+4)%4);
   std::cout << o.sens<<"aaaaaa"<< std::endl; 
  }
};
void OperateurRotation::mapOperateur(OperateurRotation& o)const{
    //do nothing
};
void OperateurRotation::mapOperateur(OperateurSymetrie& o)const{
    o.sens = (OrientationSymetrie) ((((o.sens+2)%4)+4)%4);
}

void OperateurRotation::visit(OperateurDeplacement&x)const{
    //std::cout << "OperateurRotation::visite(OperateurDeplacement) " << std::endl;
	  mapPosition(x.position);
      mapOperateur(x);
	  x.source->accept(*this); 
};
void OperateurRotation::visit(OperateurRotation&x)const{
    //std::cout << "OperateurRotation::visite(OperateurRotation) " << std::endl;
	  mapPosition(x.position);
      mapOperateur(x);
	  x.source->accept(*this); 
};
void OperateurRotation::visit(OperateurSymetrie&x )const{
    //std::cout << "OperateurSymetrie::visite(OperateurSymetrie) " << std::endl;
	  mapPosition(x.position);
      mapOperateur(x);
	  x.source->accept(*this); 
};


Piece* OperateurRotation::clone()const{
    return new OperateurRotation(*this);
}


std::string OperateurRotation::to_string_operator() const{
	return to_string_orientationRotation(sens);
} ; 

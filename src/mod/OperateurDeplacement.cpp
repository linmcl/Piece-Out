#include "OperateurDeplacement.hpp"
#include "OrientationSymetrie.hpp"
#include "Piece.hpp"
#include "OperateurRotation.hpp"
#include "OperateurSymetrie.hpp"
#include "PieceConcrete.hpp"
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
  int s = PieceConcrete::size_block;
  switch (sens) {
  case NORD : pos.plus(0,-s); break;
  case SUD : pos.plus(0,s); break;
  case EST : pos.plus(s,0); break;
  case OUEST : pos.plus(-s,0); break;
  }
}
void OperateurDeplacement::mapOperateur(OperateurDeplacement& o) const{
	//do nothing
};
void OperateurDeplacement::mapOperateur(OperateurRotation& o)const{
	//do nothing
};
void OperateurDeplacement::mapOperateur(OperateurSymetrie& o)const{
	//do nothing
}


void OperateurDeplacement::visit(OperateurDeplacement&x)const{
    //std::cout << "OperateurDeplacement::visite(OperateurDeplacement) " << std::endl;
	  mapPosition(x.position);
	  mapOperateur(x);
	  x.source->accept(*this); 
};
void OperateurDeplacement::visit(OperateurRotation&x)const{
    //std::cout << "OperateurDeplacement::visite(OperateurDeplacement) " << std::endl;
	  mapPosition(x.position);
	  mapOperateur(x);
	  x.source->accept(*this); 
};
void OperateurDeplacement::visit(OperateurSymetrie&x )const{
    //std::cout << "OperateurDeplacement::visite(OperateurDeplacement) " << std::endl;
	  mapPosition(x.position);
	  mapOperateur(x);
	  x.source->accept(*this); 
};

Piece* OperateurDeplacement::clone()const{
	return new OperateurDeplacement(*this);
}

std::string OperateurDeplacement::to_string_operator() const{
	return to_string_orientationDeplacement(sens);
} ; 

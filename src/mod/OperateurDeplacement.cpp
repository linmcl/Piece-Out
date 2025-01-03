#include "OperateurDeplacement.hpp"
#include "OrientationSymetrie.hpp"
#include "Piece.hpp"
#include "OperateurRotation.hpp"
#include "OperateurSymetrie.hpp"
#include "PieceConcrete.hpp"
#include <iostream>


/* fonctions Initialisation Destructeur */

OperateurDeplacement::OperateurDeplacement(Piece* source, Coordinate position, OrientationDeplacement sens) : PieceOperateur(source,position) , sens{sens} {};
OperateurDeplacement::OperateurDeplacement(const OperateurDeplacement& x):PieceOperateur{x},sens{x.sens} {};

/* fonctions */

void OperateurDeplacement::accept(const PieceOperateur &v) {
	v.visit(*this); 
}

void OperateurDeplacement::mapPosition(Coordinate & pos) const {
  int s = PieceConcrete::BLOCK_SIZE;
  switch (sens) {
  case NORTH : pos.plus(0,-s); break;
  case SOUTH : pos.plus(0,s); break;
  case EAST: pos.plus(s,0); break;
  case WEST : pos.plus(-s,0); break;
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
	  mapPosition(x.position);
	  mapOperateur(x);
	  x.source->accept(*this); 
};
void OperateurDeplacement::visit(OperateurRotation&x)const{
	  mapPosition(x.position);
	  mapOperateur(x);
	  x.source->accept(*this); 
};
void OperateurDeplacement::visit(OperateurSymetrie&x )const{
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

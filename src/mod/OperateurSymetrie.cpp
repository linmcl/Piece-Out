#include "OperateurSymetrie.hpp"
#include "Piece.hpp"
#include "PieceConcrete.hpp"
#include "PieceOperateur.hpp"
#include <iostream>
#include <ostream>

OperateurSymetrie::OperateurSymetrie(PieceConcrete & source, Coordonnee & position,int idxpos, OrientationSymetrie sens) : PieceOperateur(source,position,idxpos), sens(sens) {};


void OperateurSymetrie::accept(const PieceOperateur &v) {
	//std::cout << "OperateurRotation::accept" << std::endl ; 
	v.visit(*this);
}

void OperateurSymetrie::visit(OperateurDeplacement &x) const {}; //TODO?

void OperateurSymetrie::visit(OperateurRotation &x) const {}; //TODO?

void OperateurSymetrie::visit(OperateurSymetrie &x) const {
    //std::cout << "OperateurRotation::visite " << std::endl;
	x.source.accept(*this);
};

void OperateurSymetrie::mapPosition(Coordonnee & pos) const {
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

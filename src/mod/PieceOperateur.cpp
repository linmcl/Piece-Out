#include "PieceOperateur.hpp"
#include "OrientationSymetrie.hpp"
#include "PieceConcrete.hpp"
#include <iostream>

/* fonctions Initialisation Destructeur*/

PieceOperateur::PieceOperateur(Piece* source,Coordonnee position,int idxpos): source{source},position{position},idxposition{idxpos} {
}
PieceOperateur::~PieceOperateur() {
	delete source ; 
	std::cout << "Destructeur Operateur" << std::endl;
};

PieceOperateur::PieceOperateur(const PieceOperateur& x):source{x.source->clone()},position{x.position},idxposition{x.idxposition} {};


/* fonctions Setter Getter*/

const Coordonnee& PieceOperateur::getPosition() const {
	return this->position ;
}
const int PieceOperateur::getidxPosition()const{
	return idxposition;
}

 /* fonctions */

const std::vector<Coordonnee>& PieceOperateur::getCoordinates() const {return source->getCoordinates();}
void PieceOperateur::trigger(const Coordonnee & relativePos, Piece &origin) {
    //std::cout << "PieceOperateur::trigger" << std::endl ; 
	if (relativePos==position) origin.accept(*this);
	else source->trigger(relativePos, origin);
}

void PieceOperateur::visit(PieceConcrete &p) const { 
    //std::cout << "PieceOperateur::visit" << std::endl; 
	for(Coordonnee& x : p.coordinates) mapPosition(x);
}

void PieceOperateur::visit(PieceOperateur &x) const {
	//std::cout << "OperateurDeplacement::visite(OperateurRotation) " << std::endl;
	mapPosition(x.position);
	x.source->accept(*this); 
};

void PieceOperateur::trigger(const Coordonnee& relativePos,OrientationDeplacement o, Piece& origin){
 	//std::cout << "PieceOperateur::trigger" << std::endl ; 
	if (relativePos==position && isDeplacement(o)) origin.accept(*this);
	else source->trigger(relativePos,o, origin);
};
void PieceOperateur::trigger(const Coordonnee& relativePos,OrientationRotation o, Piece& origin){
	//std::cout << "PieceOperateur::trigger" << std::endl ; 
	if (relativePos==position && isRotation(o) ) origin.accept(*this);
	else source->trigger(relativePos,o, origin);
};
void PieceOperateur::trigger(const Coordonnee& relativePos,OrientationSymetrie o, Piece& origin){
	//std::cout << "PieceOperateur::trigger" << std::endl ; 
	if (relativePos==position && isSymetrie(o) ) origin.accept(*this);
	else source->trigger(relativePos,o, origin);
};

std::string PieceOperateur::to_string()const{
	return source->to_string();
} 




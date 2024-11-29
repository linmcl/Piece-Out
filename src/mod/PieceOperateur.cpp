#include "PieceOperateur.hpp"
#include "OrientationSymetrie.hpp"
#include "PieceConcrete.hpp"
#include <iostream>
#include <utility>
#include "Coordonnee.hpp"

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
bool PieceOperateur::trigger(const Coordonnee & relativePos, Piece &origin) {
    //std::cout << "PieceOperateur::trigger" << std::endl ; 
	if (relativePos==position) {
		origin.accept(*this); 
		return true ;
	}
	else{ 
		return source->trigger(relativePos, origin);	
	}
}

void PieceOperateur::visit(PieceConcrete &p) const { 
    //std::cout << "PieceOperateur::visit" << std::endl; 
	for(Coordonnee& x : p.coordinates) mapPosition(x);
}

std::string PieceOperateur::to_string_concrete()const{
	return source->to_string_concrete();
} 

void PieceOperateur::get_all_operator(std::vector<std::pair<Coordonnee,std::string>>& vect)const {
	std::cout << "a1"<<std::endl;
	vect.push_back(std::make_pair(Coordonnee{position},to_string_concrete()));
	std::cout << "a2"<<std::endl;
	PieceOperateur* ptr = dynamic_cast<PieceOperateur*>(source);
	if(ptr!= nullptr){
		ptr->get_all_operator(vect);
	}
}; 


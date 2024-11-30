#include "PieceOperateur.hpp"
#include "OrientationSymetrie.hpp"
#include "PieceConcrete.hpp"
#include <iostream>
#include <utility>
#include "Coordonnee.hpp"

/* fonctions Initialisation Destructeur*/

PieceOperateur::PieceOperateur(Piece* source,Coordonnee position): source{source},position{position} {
}
PieceOperateur::~PieceOperateur() {
	delete source ; 
	//std::cout << "Destructeur Operateur" << std::endl;
};

PieceOperateur::PieceOperateur(const PieceOperateur& x):source{x.source->clone()},position{x.position} {};


/* fonctions Setter Getter*/

const Coordonnee& PieceOperateur::getPosition() const {
	return this->position ;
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
	vect.push_back(std::make_pair(Coordonnee{position},to_string_operator()));
	PieceOperateur* ptr = dynamic_cast<PieceOperateur*>(source);
	if(ptr!= nullptr){
		ptr->get_all_operator(vect);
	}
}; 

Couleur PieceOperateur::getCouleur()const{
	return source->getCouleur();
}


bool PieceOperateur::is_equivalent(const Piece& p)const{
    return source->is_equivalent(p);
};

#include "PieceOperateur.hpp"
#include "OrientationSymetrie.hpp"
#include "PieceConcrete.hpp"
#include <iostream>
#include <utility>
#include "Coordinate.hpp"

/* fonctions Initialisation Destructeur*/

PieceOperateur::PieceOperateur(Piece* source,Coordinate position): source{source},position{position} {
}
PieceOperateur::~PieceOperateur() {
	delete source ; 
};

PieceOperateur::PieceOperateur(const PieceOperateur& x):source{x.source->clone()},position{x.position} {};


/* fonctions Setter Getter*/

const Coordinate& PieceOperateur::getPosition() const {
	return this->position ;
}

 /* fonctions */

const std::vector<Coordinate>& PieceOperateur::getCoordinates() const {return source->getCoordinates();}
bool PieceOperateur::trigger(const Coordinate & relativePos, Piece &origin) {
	if (relativePos==position) {
		origin.accept(*this); 
		return true ;
	}
	else{ 
		return source->trigger(relativePos, origin);	
	}
}

void PieceOperateur::visit(PieceConcrete &p) const { 
	for(Coordinate& x : p.coordinates) mapPosition(x);
}

std::string PieceOperateur::to_string_concrete()const{
	return source->to_string_concrete();
} 

void PieceOperateur::get_all_operator(std::vector<std::pair<Coordinate,std::string>>& vect)const {
	vect.push_back(std::make_pair(Coordinate{position},to_string_operator()));
	PieceOperateur* ptr = dynamic_cast<PieceOperateur*>(source);
	if(ptr!= nullptr){
		ptr->get_all_operator(vect);
	}
}; 

Color PieceOperateur::getColor()const{
	return source->getColor();
}


bool PieceOperateur::is_equivalent(const Piece& p)const{
    return source->is_equivalent(p);
};

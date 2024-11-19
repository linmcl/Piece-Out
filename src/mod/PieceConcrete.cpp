#include "PieceConcrete.hpp"
#include "PieceOperateur.hpp"
#include "Coordonnee.hpp"
#include <iostream> 

/* fonctions Initialisation Destructeur*/

PieceConcrete::PieceConcrete(std::initializer_list<Coordonnee> liste):coordinates{liste} {};
PieceConcrete::~PieceConcrete(){
    std::cout << "Destructeur PieceConcrete " << std::endl;
}
PieceConcrete::PieceConcrete(const PieceConcrete& x):coordinates{x.coordinates} {}; 


/* fonctions */

const std::vector<Coordonnee>& PieceConcrete::getCoordinates() const { return coordinates; }

void PieceConcrete::trigger(const Coordonnee & coord, Piece &origin) {
    //std::cout << "PieceConcrete::trigger" << std::endl; 
} 
void PieceConcrete::trigger(const Coordonnee& relativePos,OrientationDeplacement o, Piece& origin){
    //std::cout << "PieceOperateur::trigger" << std::endl ; 
};
void PieceConcrete::trigger(const Coordonnee& relativePos,OrientationRotation o, Piece& origin){
	//std::cout << "PieceOperateur::trigger" << std::endl ; 
};
void PieceConcrete::trigger(const Coordonnee& coord, OrientationSymetrie, Piece& origin){
  //std::cout << "PieceOperateur::trigger" << std::endl ;
};


void PieceConcrete::accept(const PieceOperateur & v) {
    //std::cout << "PieceConcrete::accept" << std::endl ; 
    v.visit(*this);
}  


std::string PieceConcrete::to_string()const{
    std::string res ="[ "; 
    for (const Coordonnee& c : coordinates){
        res+=c.to_string()+" ";
    }
    res+="]";
    return res; 
}

Piece* PieceConcrete::clone() const{
    return new PieceConcrete(*this);
}


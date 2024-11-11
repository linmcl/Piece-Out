#include "PieceConcrete.hpp"
#include "PieceOperateur.hpp"
#include <iostream> 


PieceConcrete::PieceConcrete(std::initializer_list<Coordonnee> liste):coordinates{liste} {};

const std::vector<Coordonnee>& PieceConcrete::getCoordinates() const { return coordinates; }
void PieceConcrete::trigger(const Coordonnee & coord, Piece &origin) {
    //std::cout << "PieceConcrete::trigger" << std::endl; 
} 
void PieceConcrete::accept(const PieceOperateur & v) {
    //std::cout << "PieceConcrete::accept" << std::endl ; 
    v.visit(*this);
}  

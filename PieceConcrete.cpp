#include "PieceConcrete.hpp"
#include "PieceOperateur.hpp"
#include <iostream> 


PieceConcrete::PieceConcrete(const std::vector<std::pair<int,int>>& coords): coordinates(coords) {};
const std::vector<std::pair<int, int>>& PieceConcrete::getCoordinates() const { return coordinates; }
void PieceConcrete::trigger(const std::pair<int,int> & coord, Piece &origin) {
    std::cout << "PieceConcrete::trigger" << std::endl; 
} 
void PieceConcrete::accept(const PieceOperateur & v) {
    std::cout << "PieceConcrete::accept" << std::endl ; 
    v.visit(*this);
    }  

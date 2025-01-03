#include "PieceConcrete.hpp"
#include "Color.hpp"
#include "PieceOperateur.hpp"
#include "Coordinate.hpp"
#include <iostream> 
#include <algorithm>
/* fonctions Initialisation Destructeur*/

PieceConcrete::PieceConcrete(std::initializer_list<Coordinate> liste):coordinates{liste} {};
PieceConcrete::PieceConcrete(): coordinates({}) {};
PieceConcrete::~PieceConcrete(){
}
PieceConcrete::PieceConcrete(const PieceConcrete& x):coordinates{x.coordinates},col{x.col} {}; 


/* fonctions */

const std::vector<Coordinate>& PieceConcrete::getCoordinates() const { return coordinates; }

bool PieceConcrete::trigger(const Coordinate & coord, Piece &origin) {
    return false; 
}

void PieceConcrete::accept(const PieceOperateur & v) {
    v.visit(*this);
}

void PieceConcrete::addCoord(const Coordinate& coord) { coordinates.push_back(coord); }

void PieceConcrete::addCoords(std::initializer_list<Coordinate> liste){
  for(Coordinate c: liste){
    coordinates.push_back(c);
  }
}

void PieceConcrete::setColor(const Color& c) { this->col = c; }

Color PieceConcrete::getColor() const { return col; }

std::string PieceConcrete::to_string_concrete()const{
    std::string res ="[ "; 
    for (const Coordinate& c : coordinates){
        res+=c.to_string()+" ";
    }
    res+="]";
    return res; 
}
bool PieceConcrete::is_equivalent(const Piece& p)const{
    std::vector<Coordinate> c1{coordinates};
    std::vector<Coordinate> c2{p.getCoordinates()};
    std::sort(c1.begin(),c1.end(),[](const Coordinate& a , const Coordinate& b ){
        return a<b;});
    std::sort(c2.begin(),c2.end(),[](const Coordinate& a , const Coordinate& b ){
        return a<b;});
    return c1 == c2 ; 
        
}



Piece* PieceConcrete::clone() const{
    return new PieceConcrete(*this);
}


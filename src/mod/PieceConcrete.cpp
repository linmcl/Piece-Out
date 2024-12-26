#include "PieceConcrete.hpp"
#include "Couleurs.hpp"
#include "PieceOperateur.hpp"
#include "Coordonnee.hpp"
#include <iostream> 
#include <algorithm>
/* fonctions Initialisation Destructeur*/

PieceConcrete::PieceConcrete(std::initializer_list<Coordonnee> liste):coordinates{liste} {};
PieceConcrete::PieceConcrete(): coordinates({}) {};
PieceConcrete::~PieceConcrete(){
}
PieceConcrete::PieceConcrete(const PieceConcrete& x):coordinates{x.coordinates},col{x.col} {}; 


/* fonctions */

const std::vector<Coordonnee>& PieceConcrete::getCoordinates() const { return coordinates; }

bool PieceConcrete::trigger(const Coordonnee & coord, Piece &origin) {
    return false; 
}

void PieceConcrete::accept(const PieceOperateur & v) {
    v.visit(*this);
}

void PieceConcrete::addCoord(const Coordonnee& coord) { coordinates.push_back(coord); }

void PieceConcrete::addCoords(std::initializer_list<Coordonnee> liste){
  for(Coordonnee c: liste){
    coordinates.push_back(c);
  }
}

void PieceConcrete::setCouleur(const Couleur& c) { this->col = c; }

Couleur PieceConcrete::getCouleur() const { return col; }

std::string PieceConcrete::to_string_concrete()const{
    std::string res ="[ "; 
    for (const Coordonnee& c : coordinates){
        res+=c.to_string()+" ";
    }
    res+="]";
    return res; 
}
bool PieceConcrete::is_equivalent(const Piece& p)const{
    std::vector<Coordonnee> c1{coordinates};
    std::vector<Coordonnee> c2{p.getCoordinates()};
    std::sort(c1.begin(),c1.end(),[](const Coordonnee& a , const Coordonnee& b ){
        return a<b;});
    std::sort(c2.begin(),c2.end(),[](const Coordonnee& a , const Coordonnee& b ){
        return a<b;});
    return c1 == c2 ; 
        
}



Piece* PieceConcrete::clone() const{
    return new PieceConcrete(*this);
}


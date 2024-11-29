#include "Piece.hpp"
#include "OrientationSymetrie.hpp"
#include "iostream"
#include <set>
#include <vector>


/* fonctions Initialisation Destructeur */
Piece::~Piece() {         
}

/* fonctions */

bool Piece::trigger(const Coordonnee & coord ) { 
    //std::cout <<"Piece::trigger" << std::endl; 
    return trigger(coord, *this);
}

std::ostream& operator<<(std::ostream& out , const Piece& p){
	out << p.to_string_concrete();
	return out ;
} 
bool operator==(const Piece&p1 ,const Piece&p2){
    const std::vector<Coordonnee> coords1 = p1.getCoordinates();
    const std::vector<Coordonnee> coords2 = p2.getCoordinates();
    
    // Vérifier que chaque élément de "coords2" est dans "coords1set"
    bool find; 
    for (const Coordonnee& elem2 : coords2) {
        find = false;
        for(const Coordonnee& elem1 : coords1){
            if(elem2 == elem1) find = find || true ;
        }
        if (!find)return false; 
    }
    return true; 
}
bool operator!=(const Piece&p1 ,const Piece&p2){
    return !(p1 == p2) ; 
}




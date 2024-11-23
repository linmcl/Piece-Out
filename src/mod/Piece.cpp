#include "Piece.hpp"
#include "OrientationSymetrie.hpp"
#include "iostream"
#include <set>
#include <vector>


/* fonctions Initialisation Destructeur */
Piece::~Piece() {         
}

/* fonctions */

void Piece::trigger(const Coordonnee & coord ) { 
    //std::cout <<"Piece::trigger" << std::endl; 
    trigger(coord, *this);
}

std::ostream& operator<<(std::ostream& out , const Piece& p){
	out << p.to_string();
	return out ;
} 
bool operator==(const Piece&p1 ,const Piece&p2){
    const std::vector<Coordonnee> coords1 = p1.getCoordinates();
    const std::vector<Coordonnee> coords2 = p2.getCoordinates();
    
    // Vérifier que chaque élément de "coords2" est dans "coords1set"
    for (const Coordonnee& elem : coords2) {
        if (std::find(coords1.begin(),coords1.end(),elem) == coords1.end()) {
            return false; // Un élément n'est pas dans "coords1"
        }
    }
    return true; 
}
bool operator!=(const Piece&p1 ,const Piece&p2){
    return !(p1 == p2) ; 
}




#include "Jeu.hpp"

Jeu::Jeu(Plateau& p ):board{p}{
    
}

Jeu::~Jeu(){
}

bool Jeu::trigger(const Coordonnee& c ){
    return board.trigger(c);
}
#include "Jeu.hpp"

Jeu::Jeu(Plateau& p ):board{p},history{}{

}

Jeu::~Jeu(){
    for(unsigned i = 0; i<history.size(); i++){
        for(unsigned j =0 ; j<history[i].size();j++){
            delete history[i][j];
        }
    }
    history.clear();
}

bool Jeu::trigger(const Coordonnee& c ){
    return board.trigger(c,history);
}
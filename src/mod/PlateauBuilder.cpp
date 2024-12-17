#include "PlateauBuilder.hpp"
#include <iostream>
#include <array>
#include <vector>
/* fonctions d'initialisation */

PlateauBuilder::PlateauBuilder() : unblocked{}, soluce{}, pieces{}
{
    for (std::array<bool, Plateau::ROW_SIZE> &row : unblocked)
    {
        row.fill(true);
    }
};

PlateauBuilder::~PlateauBuilder() {
};

/* fonctions de PlateauBuilder */
PlateauBuilder& PlateauBuilder::setUnblocked(const Coordonnee &c, bool value) {
    Plateau::setUnblocked(unblocked,c,value);
    return *this;

};

PlateauBuilder &PlateauBuilder::setUnblocked(const std::vector<Coordonnee> coords, bool value){   
    for(Coordonnee c  : coords ){
        Plateau::setUnblocked(unblocked,c,value);
    }
    return *this;
}


PlateauBuilder& PlateauBuilder::setRowUnblocked(const Coordonnee &c,bool value){
    for(int x = 0; x<Plateau::ROW_SIZE;x++){
        Plateau::setUnblocked(unblocked,{x,c.getY()},value);
    }
    return *this;
}
PlateauBuilder& PlateauBuilder::setColUnblocked(const Coordonnee&c,bool value){
    for(int y = 0; y<Plateau::COL_SIZE;y++){
        Plateau::setUnblocked(unblocked,{c.getX(),y},value);
    }
    return *this;
}



PlateauBuilder& PlateauBuilder::setUnblockAllFalse(){
       for (std::array<bool, Plateau::ROW_SIZE> &row : unblocked)
    {
        row.fill(false);
    }
    return *this;
};
PlateauBuilder& PlateauBuilder::setUnblockAllTrue(){
   for (std::array<bool, Plateau::ROW_SIZE> &row : unblocked)
    {
        row.fill(true);
    }
    return *this ; 
};

PlateauBuilder& PlateauBuilder::addPiece(Piece *p) {
    pieces.emplace_back(p);
    return *this; 
};
PlateauBuilder& PlateauBuilder::addSoluce(Piece *sol) {
    soluce.emplace_back(sol);
    return *this;
};

Plateau* PlateauBuilder::build(){
    Plateau * board = new Plateau(unblocked);
    for(Piece* p : pieces){
        board->addPiece(p);
    }
    pieces.clear();
    board->setSoluce(soluce);
    return board;
} 
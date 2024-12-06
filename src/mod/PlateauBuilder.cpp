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
    //TODO
};

/* fonctions de PlateauBuilder */
PlateauBuilder& PlateauBuilder::setUnblocked(const Coordonnee &c, bool value) {
    Plateau::setUnblocked(unblocked,c,value);
    return *this;

};
PlateauBuilder& PlateauBuilder::addPiece(Piece *p) {
    pieces.emplace_back(p);
    return *this; 
};
PlateauBuilder& PlateauBuilder::addSoluce(Piece *sol) {
    soluce.emplace_back(sol);
    return *this;
};

PlateauBuilder& PlateauBuilder::setUnblockAllFalse(){
       for (std::array<bool, Plateau::ROW_SIZE> &row : unblocked)
    {
        row.fill(false);
    }
};
PlateauBuilder& PlateauBuilder::setUnblockAllTrue(){
   for (std::array<bool, Plateau::ROW_SIZE> &row : unblocked)
    {
        row.fill(true);
    }
};
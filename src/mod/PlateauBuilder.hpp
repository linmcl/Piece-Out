#ifndef _PLATEAUBUILDER
#define _PLATEAUBUILDER

#include <iostream>
#include "Plateau.hpp"
#include <array>
#include <vector>

class PlateauBuilder
{
private:
    std::array<std::array<bool, Plateau::ROW_SIZE>, Plateau::COL_SIZE> unblocked;
    std::vector<Piece *> soluce;
    std::vector<Piece *> pieces;

public:
    /* fonctions d'initialisation */

    /* par default unblocked est initialisé a false */
    PlateauBuilder();
    ~PlateauBuilder();

    /* fonctions de PlateauBuilder */
    PlateauBuilder &setUnblocked(const Coordonnee &c, bool value);
    PlateauBuilder &setUnblocked(const std::vector<Coordonnee>, bool value);
    PlateauBuilder &setRowUnblocked(const Coordonnee &c, bool value);
    PlateauBuilder &setColUnblocked(const Coordonnee &c, bool value);
    PlateauBuilder &setUnblockAllFalse();
    PlateauBuilder &setUnblockAllTrue();
    PlateauBuilder &addPiece(Piece *);
    PlateauBuilder &addSoluce(Piece *);

    Plateau *build();
};

#endif

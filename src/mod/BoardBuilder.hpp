#ifndef _PLATEAUBUILDER
#define _PLATEAUBUILDER

#include <iostream>
#include "Board.hpp"
#include <array>
#include <vector>

class BoardBuilder
{
private:
    std::array<std::array<bool, Board::ROW_SIZE>, Board::COL_SIZE> unblocked;
    std::vector<Piece *> soluce;
    std::vector<Piece *> pieces;

public:
    /* fonctions d'initialisation */

    /* par default unblocked est initialisé a false */
    BoardBuilder();
    ~BoardBuilder();

    /* fonctions de BoardBuilder */
    BoardBuilder &setUnblocked(const Coordinate &c, bool value);
    BoardBuilder &setUnblocked(const std::vector<Coordinate>, bool value);
    BoardBuilder &setRowUnblocked(const Coordinate &c, bool value);
    BoardBuilder &setColUnblocked(const Coordinate &c, bool value);
    BoardBuilder &setUnblockAllFalse();
    BoardBuilder &setUnblockAllTrue();
    BoardBuilder &addPiece(Piece *);
    BoardBuilder &addSoluce(Piece *);

    Board *build();
};

#endif

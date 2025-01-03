#include "BoardBuilder.hpp"
#include <iostream>
#include <array>
#include <vector>
/* fonctions d'initialisation */

BoardBuilder::BoardBuilder() : unblocked{}, soluce{}, pieces{}
{
    for (std::array<bool, Board::ROW_SIZE> &row : unblocked)
    {
        row.fill(true);
    }
};

BoardBuilder::~BoardBuilder() {
};

/* fonctions de BoardBuilder */
BoardBuilder& BoardBuilder::setUnblocked(const Coordinate &c, bool value) {
    Board::setUnblocked(unblocked,c,value);
    return *this;

};

BoardBuilder &BoardBuilder::setUnblocked(const std::vector<Coordinate> coords, bool value){   
    for(Coordinate c  : coords ){
        Board::setUnblocked(unblocked,c,value);
    }
    return *this;
}


BoardBuilder& BoardBuilder::setRowUnblocked(const Coordinate &c,bool value){
    for(int x = 0; x<Board::ROW_SIZE;x++){
        Board::setUnblocked(unblocked,{x,c.getY()},value);
    }
    return *this;
}
BoardBuilder& BoardBuilder::setColUnblocked(const Coordinate&c,bool value){
    for(int y = 0; y<Board::COL_SIZE;y++){
        Board::setUnblocked(unblocked,{c.getX(),y},value);
    }
    return *this;
}



BoardBuilder& BoardBuilder::setUnblockAllFalse(){
       for (std::array<bool, Board::ROW_SIZE> &row : unblocked)
    {
        row.fill(false);
    }
    return *this;
};
BoardBuilder& BoardBuilder::setUnblockAllTrue(){
   for (std::array<bool, Board::ROW_SIZE> &row : unblocked)
    {
        row.fill(true);
    }
    return *this ; 
};

BoardBuilder& BoardBuilder::addPiece(Piece *p) {
    pieces.emplace_back(p);
    return *this; 
};
BoardBuilder& BoardBuilder::addSoluce(Piece *sol) {
    soluce.emplace_back(sol);
    return *this;
};

Board* BoardBuilder::build(){
    Board * board = new Board(unblocked);
    for(Piece* p : pieces){
        board->addPiece(p);
    }
    pieces.clear();
    board->setSoluce(soluce);
    return board;
} 
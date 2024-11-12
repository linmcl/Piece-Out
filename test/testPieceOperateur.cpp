#include <iostream>
#include "../src/mod/Piece.hpp"
#include "../src/mod/PieceOperateur.hpp"
#include "../src/mod/OperateurDeplacement.hpp"
#include "../src/mod/OperateurRotation.hpp"
#include "../src/mod/PieceConcrete.hpp"

#define TEST_PIECEOPERATEUR 1

using namespace std;

int testConstructorPieceOperateur(){
    //With
    PieceConcrete * tetris_L = new PieceConcrete({{0, 0}, {0, 1}, {0, 2}, {1, 2}}) ;
    Piece *p = new OperateurDeplacement{*tetris_L,{tetris_L->getCoordinates()[0]},0,EST};
    Piece *p1 = new OperateurDeplacement(*p,{tetris_L->getCoordinates()[2]},2,SUD);
    bool b =  &tetris_L->getCoordinates()[0] != &((PieceOperateur*)p)->getPosition() && &tetris_L->getCoordinates()[2] != &((PieceOperateur*)p1)->getPosition();
    b = b && tetris_L->getCoordinates()[0] == ((PieceOperateur*)p)->getPosition() && tetris_L->getCoordinates()[2] == ((PieceOperateur*)p1)->getPosition();

    delete p1;    
    return b  ;
}


int testAllPieceOperateur(){
    int res =0; 
    cout << "testing : testGetCoordinates";
    if(testConstructorPieceOperateur()){
        cout << " Passed"<<endl;
        res+=1;
    }else {
        cout << " Failed"<<endl;
    }
    return res; 
}
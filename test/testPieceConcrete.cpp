#include <iostream>
#include "../src/mod/Piece.hpp"
#include "../src/mod/PieceOperateur.hpp"
#include "../src/mod/OperateurDeplacement.hpp"
#include "../src/mod/OperateurRotation.hpp"
#include "../src/mod/PieceConcrete.hpp"

#define TEST_PIECECONCRETE 1

using namespace std;

class testPieceConcrete
{
public:

static int testgetCoordinates(){
    //With
    PieceConcrete * tetris_L = new PieceConcrete({{20, 0}, {0, 1}}) ;
    
    //When
    bool b=1;
    vector<Coordinate> positions= tetris_L->getCoordinates();
    b= b && positions[0].getX()==20 && positions[0].getY() == 0 ;
    b= b && positions[1].getX()==0 && positions[1].getY() == 1 ;

    delete tetris_L; 
    return b ;
}


static int testAllPiece(){
    int res =0; 
    cout << "testing : testGetCoordinates";
    if(testgetCoordinates()){
        cout << " Passed"<<endl;
        res+=1;
    }else {
        cout << " Failed"<<endl;
    }
    return res; 
}
};

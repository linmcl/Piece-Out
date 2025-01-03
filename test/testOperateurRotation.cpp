#include <iostream>
#include "../src/mod/Piece.hpp"
#include "../src/mod/PieceOperateur.hpp"
#include "../src/mod/OperateurDeplacement.hpp"
#include "../src/mod/OperateurRotation.hpp"
#include "../src/mod/PieceConcrete.hpp"
#include "../src/mod/Coordinate.hpp"
#include "../src/mod/PieceBuilder.hpp"

#define TEST_OPERATEURROTATION 3

using namespace std;

class testOperateurRotation
{
public:

static int testtriggerRotation1(){
  //With
  PieceBuilder pb {};
  Piece *p = pb.addOperateurRotation(HORAIRE, {1,1})
    . build();
  
  //When
  p->trigger(Coordinate{-1,0});

  //assert
  vector<Coordinate> positions = p->getCoordinates();
  bool a0 = positions[0] == Coordinate { 0, 0 };
  bool a1 = positions[1] == Coordinate { 0, 1 };
  bool a2 = positions[2] == Coordinate { 0, 2 };
  bool a3 = positions[3] == Coordinate { 1, 0 };
  bool a4 = positions[4] == Coordinate { 1, 1 } && ((PieceOperateur * )p) ->getPosition() == Coordinate{1,1};
  bool a5 = positions[5] == Coordinate { 1, 2 };
  bool a6 = positions[6] == Coordinate { 2, 0 };
  bool a7 = positions[7] == Coordinate { 2, 1 };
  bool a8 = positions[8] == Coordinate { 2, 2 };

  delete p; 

  return a0 && a1 && a2 && a3 && a4 && a5 && a6 && a7&& a8  ;

}

static int testtriggerRotation2(){
  //With  
  PieceBuilder pb {};
  Piece *p = pb.addOperateurRotation(HORAIRE, Coordinate{4,1})
    . addBlock(Coordinate{4,4})
    . build();

  //When
  p->trigger(Coordinate{4,1});

  //assert
  vector<Coordinate> positions = p->getCoordinates();
  bool a0 = positions[0] == Coordinate { 5, 0 };
  bool a1 = positions[1] == Coordinate { 4, 0 };
  bool a2 = positions[2] == Coordinate { 3, 0 };
  bool a3 = positions[3] == Coordinate { 5, 1 };
  bool a4 = positions[4] == Coordinate { 4, 1 }&& ((PieceOperateur * )p) ->getPosition() == positions[4];
  bool a5 = positions[5] == Coordinate { 3, 1 };
  bool a6 = positions[6] == Coordinate { 5, 2 };
  bool a7 = positions[7] == Coordinate { 4, 2 };
  bool a8 = positions[8] == Coordinate { 3, 2 };

  
  bool a10 = positions[9] == Coordinate { 2, 0 };
  bool a11 = positions[10] == Coordinate { 1, 0 };
  bool a12 = positions[11] == Coordinate { 0, 0 };
  bool a13 = positions[12] == Coordinate { 2, 1 };
  bool a14 = positions[13] == Coordinate { 1, 1 };
  bool a15 = positions[14] == Coordinate { 0, 1 };
  bool a16 = positions[15] == Coordinate { 2, 2 };
  bool a17 = positions[16] == Coordinate { 1, 2 };
  bool a18 = positions[17] == Coordinate { 0, 2 };
  

  
  delete p;

  return a0 && a1 && a2 && a3 && a4 && a5 && a6 && a7 && a8
    &&
    a10 && a11 && a12 && a13 && a14 && a15 && a16 && a17 && a18;
}


static int testtriggerRotation3(){
  //With  
  PieceBuilder pb {};
  Piece *p = pb.addOperateurRotation(ANTIHORAIRE, Coordinate{4,1})
    . addBlock(Coordinate{4,4})
    . build();

  //When
  p->trigger(Coordinate{4,1});

  //assert
  vector<Coordinate> positions = p->getCoordinates();  
  bool a0 = positions[8] == Coordinate { 5, 0 };
  bool a1 = positions[7] == Coordinate { 4, 0 };
  bool a2 = positions[6] == Coordinate { 3, 0 };
  bool a3 = positions[5] == Coordinate { 5, 1 };
  bool a4 = positions[4] == Coordinate { 4, 1 }&& ((PieceOperateur * )p) ->getPosition() == positions[4];
  bool a5 = positions[3] == Coordinate { 3, 1 };
  bool a6 = positions[2] == Coordinate { 5, 2 };
  bool a7 = positions[1] == Coordinate { 4, 2 };
  bool a8 = positions[0] == Coordinate { 3, 2 };

  bool a10 = positions[9] == Coordinate { 6, 2 };
  bool a11 = positions[10] == Coordinate { 7, 2 };
  bool a12 = positions[11] == Coordinate { 8, 2 };
  bool a13 = positions[12] == Coordinate { 6, 1 };
  bool a14 = positions[13] == Coordinate { 7, 1 };
  bool a15 = positions[14] == Coordinate { 8, 1 };
  bool a16 = positions[15] == Coordinate { 6, 0 };
  bool a17 = positions[16] == Coordinate { 7, 0 };
  bool a18 = positions[17] == Coordinate { 8, 0 };
  
  delete p;
  
  return a0 && a1 && a2 && a3 && a4 && a5 && a6 && a7 && a8
    &&
    a10 && a11 && a12 && a13 && a14 && a15 && a16 && a17 && a18;
}



static int testAllOperateurRotation(){
    int res =0; 
    cout << "testing : testtrigger1";
    if(testtriggerRotation1()){
        cout << " Passed"<<endl;
        res+=1;
    }else {
        cout << " Failed"<<endl;
    }
    cout << "testing : testtrigger2";
    if(testtriggerRotation2()){
        cout << " Passed"<<endl;
        res+=1;
    }else {
        cout << " Failed"<<endl;
    }
    cout << "testing : testtrigger3";
    if(testtriggerRotation3()){
        cout << " Passed"<<endl;
        res+=1;
    }else {
        cout << " Failed"<<endl;
    }
    return res; 
}

};

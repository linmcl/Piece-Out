#include <iostream>
#include "../src/mod/Piece.hpp"
#include "../src/mod/PieceOperateur.hpp"
#include "../src/mod/OperateurDeplacement.hpp"
#include "../src/mod/OperateurRotation.hpp"
#include "../src/mod/PieceConcrete.hpp"
#include "../src/mod/Coordonnee.hpp"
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
  p->trigger(Coordonnee{-1,0});

  //assert
  vector<Coordonnee> positions = p->getCoordinates();
  bool a0 = positions[0] == Coordonnee { 0, 0 };
  bool a1 = positions[1] == Coordonnee { 0, 1 };
  bool a2 = positions[2] == Coordonnee { 0, 2 };
  bool a3 = positions[3] == Coordonnee { 1, 0 };
  bool a4 = positions[4] == Coordonnee { 1, 1 } && ((PieceOperateur * )p) ->getPosition() == Coordonnee{1,1};
  bool a5 = positions[5] == Coordonnee { 1, 2 };
  bool a6 = positions[6] == Coordonnee { 2, 0 };
  bool a7 = positions[7] == Coordonnee { 2, 1 };
  bool a8 = positions[8] == Coordonnee { 2, 2 };

  delete p; 

  return a0 && a1 && a2 && a3 && a4 && a5 && a6 && a7&& a8  ;

}

static int testtriggerRotation2(){
  //With  
  PieceBuilder pb {};
  Piece *p = pb.addOperateurRotation(HORAIRE, Coordonnee{4,1})
    . addBlock(Coordonnee{4,4})
    . build();

  //When
  p->trigger(Coordonnee{4,1});

  //assert
  vector<Coordonnee> positions = p->getCoordinates();
  bool a0 = positions[0] == Coordonnee { 5, 0 };
  bool a1 = positions[1] == Coordonnee { 4, 0 };
  bool a2 = positions[2] == Coordonnee { 3, 0 };
  bool a3 = positions[3] == Coordonnee { 5, 1 };
  bool a4 = positions[4] == Coordonnee { 4, 1 }&& ((PieceOperateur * )p) ->getPosition() == positions[4];
  bool a5 = positions[5] == Coordonnee { 3, 1 };
  bool a6 = positions[6] == Coordonnee { 5, 2 };
  bool a7 = positions[7] == Coordonnee { 4, 2 };
  bool a8 = positions[8] == Coordonnee { 3, 2 };

  
  bool a10 = positions[9] == Coordonnee { 2, 0 };
  bool a11 = positions[10] == Coordonnee { 1, 0 };
  bool a12 = positions[11] == Coordonnee { 0, 0 };
  bool a13 = positions[12] == Coordonnee { 2, 1 };
  bool a14 = positions[13] == Coordonnee { 1, 1 };
  bool a15 = positions[14] == Coordonnee { 0, 1 };
  bool a16 = positions[15] == Coordonnee { 2, 2 };
  bool a17 = positions[16] == Coordonnee { 1, 2 };
  bool a18 = positions[17] == Coordonnee { 0, 2 };
  

  
  delete p;

  return a0 && a1 && a2 && a3 && a4 && a5 && a6 && a7 && a8
    &&
    a10 && a11 && a12 && a13 && a14 && a15 && a16 && a17 && a18;
}


static int testtriggerRotation3(){
  //With  
  PieceBuilder pb {};
  Piece *p = pb.addOperateurRotation(ANTIHORAIRE, Coordonnee{4,1})
    . addBlock(Coordonnee{4,4})
    . build();

  //When
  p->trigger(Coordonnee{4,1});

  //assert
  vector<Coordonnee> positions = p->getCoordinates();  
  bool a0 = positions[8] == Coordonnee { 5, 0 };
  bool a1 = positions[7] == Coordonnee { 4, 0 };
  bool a2 = positions[6] == Coordonnee { 3, 0 };
  bool a3 = positions[5] == Coordonnee { 5, 1 };
  bool a4 = positions[4] == Coordonnee { 4, 1 }&& ((PieceOperateur * )p) ->getPosition() == positions[4];
  bool a5 = positions[3] == Coordonnee { 3, 1 };
  bool a6 = positions[2] == Coordonnee { 5, 2 };
  bool a7 = positions[1] == Coordonnee { 4, 2 };
  bool a8 = positions[0] == Coordonnee { 3, 2 };

  bool a10 = positions[9] == Coordonnee { 6, 2 };
  bool a11 = positions[10] == Coordonnee { 7, 2 };
  bool a12 = positions[11] == Coordonnee { 8, 2 };
  bool a13 = positions[12] == Coordonnee { 6, 1 };
  bool a14 = positions[13] == Coordonnee { 7, 1 };
  bool a15 = positions[14] == Coordonnee { 8, 1 };
  bool a16 = positions[15] == Coordonnee { 6, 0 };
  bool a17 = positions[16] == Coordonnee { 7, 0 };
  bool a18 = positions[17] == Coordonnee { 8, 0 };
  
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

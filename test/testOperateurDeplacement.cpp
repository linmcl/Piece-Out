#include <iostream>
#include "../src/mod/Piece.hpp"
#include "../src/mod/PieceOperateur.hpp"
#include "../src/mod/OperateurDeplacement.hpp"
#include "../src/mod/OperateurRotation.hpp"
#include "../src/mod/PieceConcrete.hpp"
#include "../src/mod/Coordonnee.hpp"
#include "../src/mod/PieceBuilder.hpp"

#define TEST_OPERATEURDEPLACEMENT 3

using namespace std;

class testOperateurDeplacement
{
public:

static int testtriggerDeplacement1(){
  //With
  PieceBuilder pb {};
  Piece * p = pb.addOperateurDeplacement(EST, {0,0})
    . build();
  //When
  cout<<"\n"<< pb.getLastSource()<<endl;
  cout<<"\n"<< pb.getListeCoord().size()<<endl;
  p->trigger(Coordonnee{-1,0});

  //assert
  vector<Coordonnee> positions = p->getCoordinates();
  bool a0 = positions[0] == Coordonnee{ 0, 0 } && ((PieceOperateur * )p) ->getPosition() == positions[0];
  bool a1 = positions[1] == Coordonnee{ 0, 1 };
  bool a2 = positions[2] == Coordonnee{ 0,  2 };
  bool a3 = positions[3] == Coordonnee { 1, 0 };
  bool a4 = positions[4] == Coordonnee { 1, 1 };
  bool a5 = positions[5] == Coordonnee {  1,  2 };
  bool a6 = positions[6] == Coordonnee { 2,  0 };
  bool a7 = positions[7] == Coordonnee { 2, 1 };
  bool a8 = positions[8] == Coordonnee { 2, 2 };
  
  delete p;
  

  return a0 && a1 && a2 && a3 && a4 && a5 && a6 && a7&& a8  ;

}

static int testtriggerDeplacement2(){
  //With
  PieceBuilder pb {};
  Piece * p = pb.addOperateurDeplacement(EST, {0,0})
    . build();
  //When
  p->trigger(Coordonnee{0,0});

  //assert
  vector<Coordonnee> positions = p->getCoordinates();
  bool a0 = positions[0] == Coordonnee{ 3, 0 } && ((PieceOperateur * )p) ->getPosition() == positions[0];
  bool a1 = positions[1] == Coordonnee{ 3, 1 };
  bool a2 = positions[2] == Coordonnee{ 3,  2 };
  bool a3 = positions[3] == Coordonnee { 4, 0 };
  bool a4 = positions[4] == Coordonnee { 4, 1 };
  bool a5 = positions[5] == Coordonnee {  4,  2 };
  bool a6 = positions[6] == Coordonnee { 5,  0 };
  bool a7 = positions[7] == Coordonnee { 5, 1 };
  bool a8 = positions[8] == Coordonnee { 5, 2 };

  delete p; 

  return a0 && a1 && a2 && a3 && a4 && a5 && a6 && a7&& a8  ;
}


static int testCopieOperateurDeplacement(){
  
  PieceBuilder pb {};
  Piece * p = pb.addOperateurDeplacement(EST, {0,0})
    . build();
  
  //When
  Piece* p2_copy = p->clone();
  p->trigger(Coordonnee{0,0});
  p2_copy->trigger({0,2});
  
  //assert
  vector<Coordonnee> positions = p->getCoordinates();
  bool a0 = positions[0] == Coordonnee{ 3, 0 } && ((PieceOperateur * )p) ->getPosition() == positions[0];
  bool a1 = positions[1] == Coordonnee{ 3, 1 };
  bool a2 = positions[2] == Coordonnee{ 3,  2 };
  bool a3 = positions[3] == Coordonnee { 4, 0 };
  bool a4 = positions[4] == Coordonnee { 4, 1 };
  bool a5 = positions[5] == Coordonnee {  4,  2 };
  bool a6 = positions[6] == Coordonnee { 5,  0 };
  bool a7 = positions[7] == Coordonnee { 5, 1 };
  bool a8 = positions[8] == Coordonnee { 5, 2 };

  
  vector<Coordonnee> positions2 = p2_copy->getCoordinates();
  bool a02 = positions2[0] == Coordonnee{ 0, 0 } && ((PieceOperateur * )p2_copy) ->getPosition() == positions2[0];
  bool a12 = positions2[1] == Coordonnee{ 0, 1 };
  bool a22 = positions2[2] == Coordonnee{ 0,  2 };
  bool a32 = positions2[3] == Coordonnee { 1, 0 };
  bool a42 = positions2[4] == Coordonnee { 1, 1 };
  bool a52 = positions2[5] == Coordonnee {  1,  2 };
  bool a62 = positions2[6] == Coordonnee { 2,  0 };
  bool a72 = positions2[7] == Coordonnee { 2, 1 };
  bool a82 = positions2[8] == Coordonnee { 2, 2 };

  delete p; 
  delete p2_copy;
  return a0 && a1 && a2 && a3 && a4 && a5 && a6 && a7 && a8
    &&
    a02 && a12 && a22 && a32 && a42 && a52 && a62 && a72 && a82;
}


static int testAllOperateurDeplacement(){
  int res =0; 
  cout << "testing : testtrigger1";
  if(testtriggerDeplacement1()){
    cout << " Passed"<<endl;
    res+=1;
  }else {
    cout << " Failed"<<endl;
    }
  cout << "testing : testtrigger2";
  if(testtriggerDeplacement2()){
    cout << " Passed"<<endl;
    res+=1;
  }else {
    cout << " Failed"<<endl;
  }
  cout << "testing : testcopieoperateurdeplacement";
  if(testCopieOperateurDeplacement()){
    cout << " Passed"<<endl;
    res+=1;
  }else {
    cout << " Failed"<<endl;
  }
  return res; 
}

};

#include <iostream>
#include "../src/mod/Piece.hpp"
#include "../src/mod/PieceOperateur.hpp"
#include "../src/mod/OperateurDeplacement.hpp"
#include "../src/mod/OperateurRotation.hpp"
#include "../src/mod/OperateurSymetrie.hpp"
#include "../src/mod/PieceConcrete.hpp"
#include "../src/mod/Coordonnee.hpp"

#define TEST_OPERATEURSYMETRIE 3

using namespace std;


int testtriggerSymetrieNonAction(){
  //With
  PieceConcrete * tetris_L = new PieceConcrete({{0, 0}, {0, 1}, {0, 2}, {1, 2}}) ;
  Piece *p = new OperateurDeplacement{tetris_L,tetris_L->getCoordinates()[0],0,EST};
  Piece *p1 = new OperateurDeplacement(tetris_L,tetris_L->getCoordinates()[2],2,SUD);
  Piece *p2 = new OperateurSymetrie(tetris_L,tetris_L->getCoordinates()[3],3,HORIZONTALE);
  p2->trigger({-1,0});


  
  //When
  vector<Coordonnee> positions = tetris_L->getCoordinates(); 
  bool a =  positions[0]== Coordonnee{0,0} && positions[0] == ((PieceOperateur*)p)->getPosition(); 
  bool b =  positions[1]== Coordonnee{0,1};
  bool c =  positions[2]== Coordonnee{0,2} && positions[2] == ((PieceOperateur*)p1)->getPosition();
  bool d = positions[3]== Coordonnee{1,2}  && positions[3] == ((PieceOperateur*)p2)->getPosition();

  delete tetris_L; 

  return a && b && c && d ;

}

int testtriggerSymetrieHorizontalAction(){
  //With
  PieceConcrete * tetris_L = new PieceConcrete({{0, 0}, {0, 1}, {0, 2}, {1, 2}}) ;
  Piece *p = new OperateurDeplacement{tetris_L,tetris_L->getCoordinates()[0],0,EST};
  Piece *p1 = new OperateurDeplacement(tetris_L,tetris_L->getCoordinates()[2],2,SUD);
  Piece *p2 = new OperateurSymetrie(tetris_L,tetris_L->getCoordinates()[3],3,HORIZONTALE);
  p2->trigger({1,2});


  
  //When
  vector<Coordonnee> positions = tetris_L->getCoordinates(); 
  bool a =  positions[0]== Coordonnee{0,4} && positions[0] == ((PieceOperateur*)p)->getPosition(); 
  bool b =  positions[1]== Coordonnee{0,3};
  bool c =  positions[2]== Coordonnee{0,2} && positions[2] == ((PieceOperateur*)p1)->getPosition();
  bool d = positions[3]== Coordonnee{1,2}  && positions[3] == ((PieceOperateur*)p2)->getPosition();

  delete tetris_L; 

  return a && b && c && d ;

}


int testtriggerSymetrieVerticalAction(){
  //With
  PieceConcrete * tetris_L = new PieceConcrete({{0, 0}, {0, 1}, {0, 2}, {1, 2}});
  
  Piece *p = new OperateurDeplacement{tetris_L,tetris_L->getCoordinates()[0],0,EST};
  Piece *p1 = new OperateurDeplacement(tetris_L,tetris_L->getCoordinates()[2],2,SUD);
  Piece *p2 = new OperateurSymetrie(tetris_L,tetris_L->getCoordinates()[3],3,VERTICALE);
  p2->trigger({1,2});
  cout << '\n';

  for (int i = 0; i<4; i+=1) {
    cout << tetris_L->getCoordinates()[i]<<endl;
  }
  cout<<"a " << ((PieceOperateur*)p)->getPosition() <<endl;
  cout<<"a "<< ((PieceOperateur*)p1)->getPosition() <<endl;
  cout<<"a "<< ((PieceOperateur*)p2)->getPosition() <<endl;
  //When
  vector<Coordonnee> positions = tetris_L->getCoordinates(); 
  bool a =  positions[0]== Coordonnee{2,0} && positions[0] == ((PieceOperateur*)p)->getPosition();; 
  bool b =  positions[1]== Coordonnee{2,1} ;
  bool c =  positions[2]== Coordonnee{2,2} && positions[2] == ((PieceOperateur*)p1)->getPosition();;
  bool d = positions[3]== Coordonnee{1,2} && positions[3] == ((PieceOperateur*)p2)->getPosition();;   


  delete tetris_L; 

  return a && b && c && d ;

  }

int testAllOperateursymetrie(){
  int res =0; 
  cout << "testing : testtriggerSymetrieNonAction";
  if(testtriggerSymetrieNonAction()){
    cout << " Passed"<<endl;
    res+=1;
  }else {
    cout << " Failed"<<endl;
  }
  cout << "testing : testtriggerSymetrieHorizontalAction";
  if(testtriggerSymetrieHorizontalAction()){
    cout << " Passed"<<endl;
    res+=1;
  }else {
    cout << " Failed"<<endl;
  }
  cout << "testing : testtriggerSymetrieVerticalAction";
  if(testtriggerSymetrieVerticalAction()){
    cout << " Passed"<<endl;
    res+=1;
  }else {
    cout << " Failed"<<endl;
  }
  return res; 
}

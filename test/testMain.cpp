#include <exception>
#include <iostream>
#include "testCoord.cpp"
#include "testPieceConcrete.cpp"
#include "testPieceOperateur.cpp"
#include "testOperateurDeplacement.cpp"
#include "testOperateurRotation.cpp"

using namespace std;
int main(){
  int testTot=0;
  int testReussi= 0;
  
  //Pour chaque fichier test on lance les test et print les result
  cout << "Test for Coordonnee.cpp "<< endl;
  int a = testAllCoord();
  cout << "\n\n" << TEST_COORD << " test runned : " << a << " passed, " << a - TEST_COORD << " failed"<<endl;
  testTot +=TEST_COORD;
  testReussi +=a;

  cout << "Test for PieceConcrete.cpp"<< endl; 
  a = testAllPiece(); 
  cout << "\n\n" << TEST_PIECECONCRETE << " test runned : " << a << " passed, " << a - TEST_PIECECONCRETE << " failed"<<endl;
  testTot +=TEST_PIECECONCRETE;
  testReussi +=a;

  cout << "Test for PieceOperateur.cpp"<< endl; 
  a = testAllPieceOperateur(); 
  cout << "\n\n" << TEST_PIECEOPERATEUR << " test runned : " << a << " passed, " << a - TEST_PIECEOPERATEUR << " failed"<<endl;
  testTot +=TEST_PIECEOPERATEUR;
  testReussi +=a;

  
  cout << "Test for OperateurDeplacement.cpp"<< endl; 
  a = testAllOperateurDeplacement(); 
  cout << "\n\n" << TEST_OPERATEURDEPLACEMENT << " test runned : " << a << " passed, " << a - TEST_OPERATEURDEPLACEMENT << " failed"<<endl;
  testTot +=TEST_OPERATEURDEPLACEMENT;
  testReussi +=a;


  cout << "Test for OperateurRotation.cpp"<< endl; 
  a = testAllOperateurRotation(); 
  cout << "\n\n" << TEST_OPERATEURROTATION << " test runned : " << a << " passed, " << a - TEST_OPERATEURROTATION << " failed"<<endl;
  testTot +=TEST_OPERATEURROTATION;
  testReussi +=a;


    
  //A la fin on dit combien on passer de test et les stats
  int testRate = testReussi - testTot;
  cout <<"\n\n\n";
  cout << "Total : " << testTot << " test runned : " << testReussi << " passed, " << testRate << " failed"<<endl;  
}

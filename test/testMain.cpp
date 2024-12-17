#include <exception>
#include <iostream>
#include "testCoord.cpp"
#include "testPieceConcrete.cpp"
#include "testOperateurDeplacement.cpp"
#include "testOperateurRotation.cpp"
#include "testOperateurSymetrie.cpp"
#include "testBuilderPiece.cpp"
#include "testPlateau.cpp"
#include "testPlateauBuilder.cpp"

using namespace std;
int main(){
  int testTot=0;
  int testReussi= 0;
  int a = 0;
  
  //Pour chaque fichier test on lance les test et print les result
  cout << "Test for Coordonnee.cpp "<< endl;
  a = testCoord::testAllCoord();
  cout << "\n" << TEST_COORD << " test runned : " << a << " passed, " << TEST_COORD  -a << " failed"<<endl;
  testTot +=TEST_COORD;
  testReussi +=a;
  cout<<"\n\n";

  cout << "Test for PieceConcrete.cpp"<< endl; 
  a = testPieceConcrete::testAllPiece(); 
  cout << "\n" << TEST_PIECECONCRETE << " test runned : " << a << " passed, " << TEST_PIECECONCRETE  -a << " failed"<<endl;
  testTot +=TEST_PIECECONCRETE;
  testReussi +=a;
  cout<<"\n\n";
  
  cout << "Test for OperateurDeplacement.cpp"<< endl; 
  a = testOperateurDeplacement::testAllOperateurDeplacement(); 
  cout << "\n" << TEST_OPERATEURDEPLACEMENT << " test runned : " << a << " passed, " << TEST_OPERATEURDEPLACEMENT  -a << " failed"<<endl;
  testTot +=TEST_OPERATEURDEPLACEMENT;
  testReussi +=a;
  cout<<"\n\n";

  cout << "Test for OperateurRotation.cpp"<< endl; 
  a =  testOperateurRotation::testAllOperateurRotation(); 
  cout << "\n" << TEST_OPERATEURROTATION << " test runned : " << a << " passed, " << TEST_OPERATEURROTATION  -a << " failed"<<endl;
  testTot +=TEST_OPERATEURROTATION;
  testReussi +=a;
  cout<<"\n\n";
  
  cout << "Test for OperateurSymetrie.cpp"<< endl; 
  a = testOperateurSymetrie::testAllOperateursymetrie(); 
  cout << "\n" << TEST_OPERATEURSYMETRIE<< " test runned : " << a << " passed, " << TEST_OPERATEURSYMETRIE - a << " failed"<<endl;
  testTot +=TEST_OPERATEURSYMETRIE;
  testReussi +=a;
  cout<<"\n\n";
  
  cout << "Test for PieceBuilder.cpp"<< endl; 
  a = testBuilderPiece::testAllPieceBuilder(); 
  cout << "\n" << TEST_PIECEBUILDER<< " test runned : " << a << " passed, " << TEST_PIECEBUILDER - a << " failed"<<endl;
  testTot +=TEST_PIECEBUILDER;
  testReussi +=a;
  cout<<"\n\n";

  cout << "Test for Plateau.cpp"<< endl; 
  a = testPlateau::testAllPlateau(); 
  cout << "\n" << TEST_PLATEAU<< " test runned : " << a << " passed, " << TEST_PLATEAU - a << " failed"<<endl;
  testTot +=TEST_PLATEAU;
  testReussi +=a;
  cout<<"\n\n";

  cout << "Test for PlateauBuilder.cpp"<< endl; 
  a = testPlateauBuilder::testAllPlateauBuilder(); 
  cout << "\n" << TEST_PLATEAUBUILDER<< " test runned : " << a << " passed, " << TEST_PLATEAUBUILDER - a << " failed"<<endl;
  testTot +=TEST_PLATEAUBUILDER;
  testReussi +=a;
  cout<<"\n\n";

    
  //A la fin on dit combien on passer de test et les stats
  int testRate = testTot- testReussi;
  cout <<"\n\n\n";
  cout << "Total : " << testTot << " test runned : " << testReussi << " passed, " << testRate << " failed"<<endl;  
}

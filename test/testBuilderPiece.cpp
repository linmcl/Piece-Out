#include <iostream>
#include "../src/mod/PieceBuilder.hpp"

#define TEST_PIECEBUILDER 7
using namespace std;

int testAddOpSymRotWithoutBlock (){
  //With
  PieceBuilder pBuilder{};
  
  //When
  pBuilder.addOperateurSymetrie(HORIZONTALE, 0, Coordonnee{1,1});

  //assert
  bool a =  pBuilder.getLastSource() != nullptr && pBuilder.getPieceConcrete() != nullptr
    && pBuilder.getListeCentre().size() == 1 && pBuilder.getListeCoordOp().size() == 1
    && pBuilder.getListeCoord().size() == 9;

  delete pBuilder.getPieceConcrete();
  //delete pBuilder.getLastSource();

  return a;
}

int testAddOpSymRotOnExistentBlock(){
  //With
  PieceBuilder pBuilder{};
  
  //When
  pBuilder.addBlock(Coordonnee{1,1});
  pBuilder.addOperateurSymetrie(HORIZONTALE, 0, Coordonnee{1,1});

  //assert
  bool a = pBuilder.getLastSource() != nullptr && pBuilder.getPieceConcrete() != nullptr
    && pBuilder.getListeCentre().size() == 1 && pBuilder.getListeCoordOp().size() == 1
    && pBuilder.getListeCoord().size() == 9;

  delete pBuilder.getPieceConcrete();
  //delete pBuilder.getLastSource();

  return a;
}

int testAddOpSymRotBesideExistentBlock(){
  //With
  PieceBuilder pBuilder{};
  
  //When
  pBuilder.addBlock(Coordonnee{4,4})
    .addOperateurRotation(ANTIHORAIRE, 0, Coordonnee{4,1})
    .addOperateurSymetrie(HORIZONTALE, 0, Coordonnee{1,4})
    .addOperateurRotation(ANTIHORAIRE, 0, Coordonnee{4,7})
    .addOperateurRotation(ANTIHORAIRE, 0, Coordonnee{7,4});

  
  
  //assert
  bool a = pBuilder.getLastSource() != nullptr && pBuilder.getPieceConcrete() != nullptr
    && pBuilder.getListeCentre().size() == 5 && pBuilder.getListeCoordOp().size() == 4
    && pBuilder.getListeCoord().size() == (9*5);

  delete pBuilder.getPieceConcrete();
  //delete pBuilder.getLastSource();
  
  return a;
}

int testAddDeplacementWithoutBlock(){
  //With
  PieceBuilder pBuilder{};
  
  //When
  pBuilder.addOperateurDeplacement(NORD, 0, Coordonnee{0,1});
  
  //assert
  bool a =  pBuilder.getLastSource() != nullptr && pBuilder.getPieceConcrete() != nullptr
    && pBuilder.getListeCentre().size() == 1 && pBuilder.getListeCoordOp().size() == 1
    && pBuilder.getListeCoord().size() == 9;

  
  delete pBuilder.getPieceConcrete();
  //delete pBuilder.getLastSource();

  return a;
}

int testAddDeplacementOnExistentBlock(){
  //With
  PieceBuilder pBuilder{};
  
  //When
  pBuilder.addBlock(Coordonnee{1,1})
    .addOperateurDeplacement(NORD, 0, Coordonnee{0,1});
  
  //assert
  bool a = pBuilder.getLastSource() != nullptr && pBuilder.getPieceConcrete() != nullptr
    && pBuilder.getListeCentre().size() == 1 && pBuilder.getListeCoordOp().size() == 1
    && pBuilder.getListeCoord().size() == 9;

  
  delete pBuilder.getPieceConcrete();
  //delete pBuilder.getLastSource();

  return a;
}

int testAddMutipleDeplacementOnExistentBlock(){
  //With
  PieceBuilder pBuilder{};
  
  //When
  pBuilder.addBlock(Coordonnee{1,1})
    . addOperateurDeplacement(NORD, 0, Coordonnee{0,1})
    . addOperateurDeplacement(OUEST, 0, Coordonnee{0,0})
    . addOperateurDeplacement(SUD, 0, Coordonnee{2,0})
    . addOperateurDeplacement(EST, 0, Coordonnee{0,2});

  //assert
  bool a = pBuilder.getLastSource() != nullptr && pBuilder.getPieceConcrete() != nullptr
    && pBuilder.getListeCentre().size() == 1 && pBuilder.getListeCoordOp().size() == 4
    && pBuilder.getListeCoord().size() == 9;
  
  delete pBuilder.getPieceConcrete();
  //delete pBuilder.getLastSource();

  return a;
}

int testAddOpDeplacementBesideExistentBlock(){
  //With
  PieceBuilder pBuilder{};
  
  //When
  pBuilder.addBlock(Coordonnee{4,4})
    . addOperateurDeplacement(NORD, 0, Coordonnee{4,1})
    . addOperateurDeplacement(EST, 0, Coordonnee{1,4})
    . addOperateurDeplacement(OUEST, 0, Coordonnee{4,7})
    . addOperateurDeplacement(SUD, 0, Coordonnee{7,4});

  
  Piece* a  = pBuilder.build();
  cout<< "AAAA " << a ->getCoordinates().size() <<endl;
  
  //assert
  bool b =  pBuilder.getLastSource() != nullptr && pBuilder.getPieceConcrete() != nullptr
    && pBuilder.getListeCentre().size() == 5 && pBuilder.getListeCoordOp().size() == 4
    && pBuilder.getListeCoord().size() == (9*5);

  
  delete pBuilder.getPieceConcrete();
  //delete pBuilder.getLastSource();
  return b;
}

int testAllPieceBuilder(){
  int res =0; 
  cout << "testing : testAddOpSymRotWithoutBlock";
  if(testAddOpSymRotWithoutBlock()){
    cout << " Passed"<<endl;
    res+=1;
  }else {
    cout << " Failed"<<endl;
  }

  cout << "testing : testAddOpSymRotOnExistentBlock";
  if(testAddOpSymRotOnExistentBlock()){
    cout << " Passed"<<endl;
    res+=1;
  }else {
    cout << " Failed"<<endl;
  }

  cout << "testing : testAddOpSymRotBesideExistentBlock";
  if(testAddOpSymRotBesideExistentBlock()){
    cout << " Passed"<<endl;
    res+=1;
  }else {
    cout << " Failed"<<endl;
  }

  cout << "testing : testAddDeplacementWithoutBlock";
  if(testAddDeplacementWithoutBlock()){
    cout << " Passed"<<endl;
    res+=1;
  }else {
    cout << " Failed"<<endl;
  }
  
  cout << "testing : testAddDeplacementOnExistentBlock";
  if(testAddDeplacementOnExistentBlock()){
    cout << " Passed"<<endl;
    res+=1;
  }else {
    cout << " Failed"<<endl;
  }
  
  cout << "testing : testAddMutipleDeplacementOnExistentBlock";
  if(testAddMutipleDeplacementOnExistentBlock()){
    cout << " Passed"<<endl;
    res+=1;
  }else {
    cout << " Failed"<<endl;
  }

  cout << "testing : testAddMutipleDeplacementOnExistentBlock";
  if(testAddOpDeplacementBesideExistentBlock()){
    cout << " Passed"<<endl;
    res+=1;
  }else {
    cout << " Failed"<<endl;
  }
  
  return res;
}

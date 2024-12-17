#include <iostream>
#include "../src/mod/PieceBuilder.hpp"

#define TEST_PIECEBUILDER 7
using namespace std;

class testBuilderPiece
{

public:

static int testAddOpSymRotWithoutBlock (){
  //With
  PieceBuilder pBuilder{};
  
  //When
  pBuilder.addOperateurSymetrie(HORIZONTALE, Coordonnee{1,1});

  //assert
  bool a =  pBuilder.getLastSource() != nullptr && pBuilder.getPieceConcrete() != nullptr
    && pBuilder.getListeCentre().size() == 1 && pBuilder.getListeCoordOp().size() == 1
    && pBuilder.getListeCoord().size() == 9;

  delete pBuilder.getLastSource();

  return a;
}

static int testAddOpSymRotOnExistentBlock(){
  //With
  PieceBuilder pBuilder{};
  
  //When
  pBuilder.addBlock(Coordonnee{1,1});
  pBuilder.addOperateurSymetrie(HORIZONTALE, Coordonnee{1,1});

  //assert
  bool a = pBuilder.getLastSource() != nullptr && pBuilder.getPieceConcrete() != nullptr
    && pBuilder.getListeCentre().size() == 1 && pBuilder.getListeCoordOp().size() == 1
    && pBuilder.getListeCoord().size() == 9;

  //delete pBuilder.getPieceConcrete();
  delete pBuilder.getLastSource();

  return a;
}

static int testAddOpSymRotBesideExistentBlock(){
  //With
  PieceBuilder pBuilder{};
  
  //When
  pBuilder.addBlock(Coordonnee{4,4})
    .addOperateurRotation(ANTIHORAIRE, Coordonnee{4,1})
    .addOperateurSymetrie(HORIZONTALE, Coordonnee{1,4})
    .addOperateurRotation(ANTIHORAIRE, Coordonnee{4,7})
    .addOperateurRotation(ANTIHORAIRE, Coordonnee{7,4});

  
  
  //assert
  bool a = pBuilder.getLastSource() != nullptr && pBuilder.getPieceConcrete() != nullptr
    && pBuilder.getListeCentre().size() == 5 && pBuilder.getListeCoordOp().size() == 4
    && pBuilder.getListeCoord().size() == (9*5);

  //delete pBuilder.getPieceConcrete();
  delete pBuilder.getLastSource();
  
  return a;
}

static int testAddDeplacementWithoutBlock(){
  //With
  PieceBuilder pBuilder{};
  
  //When
  pBuilder.addOperateurDeplacement(NORD, Coordonnee{0,1});
  
  //assert
  bool a =  pBuilder.getLastSource() != nullptr && pBuilder.getPieceConcrete() != nullptr
    && pBuilder.getListeCentre().size() == 1 && pBuilder.getListeCoordOp().size() == 1
    && pBuilder.getListeCoord().size() == 9;

  
  //delete pBuilder.getPieceConcrete();
  delete pBuilder.getLastSource();

  return a;
}

static int testAddDeplacementOnExistentBlock(){
  //With
  PieceBuilder pBuilder{};
  
  //When
  pBuilder.addBlock(Coordonnee{1,1})
    .addOperateurDeplacement(NORD, Coordonnee{0,1});
  
  //assert
  bool a = pBuilder.getLastSource() != nullptr && pBuilder.getPieceConcrete() != nullptr
    && pBuilder.getListeCentre().size() == 1 && pBuilder.getListeCoordOp().size() == 1
    && pBuilder.getListeCoord().size() == 9;

  
  //delete pBuilder.getPieceConcrete();
  delete pBuilder.getLastSource();

  return a;
}

static int testAddMutipleDeplacementOnExistentBlock(){
  //With
  PieceBuilder pBuilder{};
  
  //When
  pBuilder.addBlock(Coordonnee{1,1})
    . addOperateurDeplacement(NORD, Coordonnee{0,1})
    . addOperateurDeplacement(OUEST, Coordonnee{0,0})
    . addOperateurDeplacement(SUD, Coordonnee{2,0})
    . addOperateurDeplacement(EST, Coordonnee{0,2});

  //assert
  bool a = pBuilder.getLastSource() != nullptr && pBuilder.getPieceConcrete() != nullptr
    && pBuilder.getListeCentre().size() == 1 && pBuilder.getListeCoordOp().size() == 4
    && pBuilder.getListeCoord().size() == 9;
  
  //delete pBuilder.getPieceConcrete();
  delete pBuilder.getLastSource();

  return a;
}

static int testAddOpDeplacementBesideExistentBlock(){
  //With
  PieceBuilder pBuilder{};
  
  //When
  pBuilder.addBlock(Coordonnee{4,4})
    . addOperateurDeplacement(NORD, Coordonnee{4,1})
    . addOperateurDeplacement(EST, Coordonnee{1,4})
    . addOperateurDeplacement(OUEST, Coordonnee{4,7})
    . addOperateurDeplacement(SUD, Coordonnee{7,4});

  
  Piece* a  = pBuilder.build();
  cout<< "AAAA " << a ->getCoordinates().size() <<endl;
  
  //assert
  bool b =  pBuilder.getLastSource() != nullptr && pBuilder.getPieceConcrete() != nullptr
    && pBuilder.getListeCentre().size() == 5 && pBuilder.getListeCoordOp().size() == 4
    && pBuilder.getListeCoord().size() == (9*5);

  
  //delete pBuilder.getPieceConcrete();
  delete pBuilder.getLastSource();
  return b;
}

static int testAllPieceBuilder(){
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

};



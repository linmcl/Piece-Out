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
  pBuilder.addOperateurSymetrie(HORIZONTAL, Coordinate{1,1});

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
  pBuilder.addBlock(Coordinate{1,1});
  pBuilder.addOperateurSymetrie(HORIZONTAL, Coordinate{1,1});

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
  pBuilder.addBlock(Coordinate{4,4})
    .addOperateurRotation(ANTIHORAIRE, Coordinate{4,1})
    .addOperateurSymetrie(HORIZONTAL, Coordinate{1,4})
    .addOperateurRotation(ANTIHORAIRE, Coordinate{4,7})
    .addOperateurRotation(ANTIHORAIRE, Coordinate{7,4});

  
  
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
  pBuilder.addOperateurDeplacement(NORTH, Coordinate{0,1});
  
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
  pBuilder.addBlock(Coordinate{1,1})
    .addOperateurDeplacement(NORTH, Coordinate{0,1});
  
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
  pBuilder.addBlock(Coordinate{1,1})
    . addOperateurDeplacement(NORTH, Coordinate{0,1})
    . addOperateurDeplacement(WEST, Coordinate{0,0})
    . addOperateurDeplacement(SOUTH, Coordinate{2,0})
    . addOperateurDeplacement(EAST, Coordinate{0,2});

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
  pBuilder.addBlock(Coordinate{4,4})
    . addOperateurDeplacement(NORTH, Coordinate{4,1})
    . addOperateurDeplacement(EAST, Coordinate{1,4})
    . addOperateurDeplacement(WEST, Coordinate{4,7})
    . addOperateurDeplacement(SOUTH, Coordinate{7,4});

  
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



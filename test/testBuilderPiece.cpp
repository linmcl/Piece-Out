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
  return pBuilder.getLastSource() != nullptr && pBuilder.getPieceConcrete() != nullptr
    && pBuilder.getListeCentre().size() == 1 && pBuilder.getListeCoordOp().size() == 1
    && pBuilder.getListeCoord().size() == 9;
}

int testAddOpSymRotOnExistentBlock(){
  //With
  PieceBuilder pBuilder{};
  
  //When
  pBuilder.addBlock(Coordonnee{1,1});
  pBuilder.addOperateurSymetrie(HORIZONTALE, 0, Coordonnee{1,1});

  //assert
  return pBuilder.getLastSource() != nullptr && pBuilder.getPieceConcrete() != nullptr
    && pBuilder.getListeCentre().size() == 1 && pBuilder.getListeCoordOp().size() == 1
    && pBuilder.getListeCoord().size() == 9;
}

int testAddOpSymRotBesideExistentBlock(){
  //With
  PieceBuilder pBuilder{};
  
  //When
  pBuilder.addBlock(Coordonnee{4,4})
    -> addOperateurRotation(ANTIHORAIRE, 0, Coordonnee{4,1})
    -> addOperateurSymetrie(HORIZONTALE, 0, Coordonnee{1,4})
    -> addOperateurRotation(ANTIHORAIRE, 0, Coordonnee{4,7})
    -> addOperateurRotation(ANTIHORAIRE, 0, Coordonnee{7,4});

  
  
  //assert
  return pBuilder.getLastSource() != nullptr && pBuilder.getPieceConcrete() != nullptr
    && pBuilder.getListeCentre().size() == 5 && pBuilder.getListeCoordOp().size() == 4
    && pBuilder.getListeCoord().size() == (9*5);
}

int testAddDeplacementWithoutBlock(){
  //With
  PieceBuilder pBuilder{};
  
  //When
  pBuilder.addOperateurDeplacement(NORD, 0, Coordonnee{0,1});
  
  //assert
  return pBuilder.getLastSource() != nullptr && pBuilder.getPieceConcrete() != nullptr
    && pBuilder.getListeCentre().size() == 1 && pBuilder.getListeCoordOp().size() == 1
    && pBuilder.getListeCoord().size() == 9;
}

int testAddDeplacementOnExistentBlock(){
  //With
  PieceBuilder pBuilder{};
  
  //When
  pBuilder.addBlock(Coordonnee{1,1})
    -> addOperateurDeplacement(NORD, 0, Coordonnee{0,1});
  
  //assert
  return pBuilder.getLastSource() != nullptr && pBuilder.getPieceConcrete() != nullptr
    && pBuilder.getListeCentre().size() == 1 && pBuilder.getListeCoordOp().size() == 1
    && pBuilder.getListeCoord().size() == 9;
}

int testAddMutipleDeplacementOnExistentBlock(){
  //With
  PieceBuilder pBuilder{};
  
  //When
  pBuilder.addBlock(Coordonnee{1,1})
    -> addOperateurDeplacement(NORD, 0, Coordonnee{0,1})
    -> addOperateurDeplacement(OUEST, 0, Coordonnee{0,0})
    -> addOperateurDeplacement(SUD, 0, Coordonnee{2,0})
    -> addOperateurDeplacement(EST, 0, Coordonnee{0,2});

  //assert
  return pBuilder.getLastSource() != nullptr && pBuilder.getPieceConcrete() != nullptr
    && pBuilder.getListeCentre().size() == 1 && pBuilder.getListeCoordOp().size() == 4
    && pBuilder.getListeCoord().size() == 9;
}

int testAddOpDeplacementBesideExistentBlock(){
  //With
  PieceBuilder pBuilder{};
  
  //When
  pBuilder.addBlock(Coordonnee{4,4})
    -> addOperateurDeplacement(NORD, 0, Coordonnee{4,1})
    -> addOperateurDeplacement(EST, 0, Coordonnee{1,4})
    -> addOperateurDeplacement(OUEST, 0, Coordonnee{4,7})
    -> addOperateurDeplacement(SUD, 0, Coordonnee{7,4});

  
  Piece* a  = pBuilder.build();
  cout<< "AAAA " << a ->getCoordinates().size() <<endl;
  
  //assert
  return pBuilder.getLastSource() != nullptr && pBuilder.getPieceConcrete() != nullptr
    && pBuilder.getListeCentre().size() == 5 && pBuilder.getListeCoordOp().size() == 4
    && pBuilder.getListeCoord().size() == (9*5);
}

int testAllPieceBuilder(){
  int res =0; 
  /*

  cout << "testing : ";
  if(test()){
    cout << " Passed"<<endl;
    res+=1;
  }else {
    cout << " Failed"<<endl;
  }

  */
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

/*int main() {
    try {
        // Simuler une situation d'erreur
        throw std::runtime_error("Une erreur s'est produite !");
    } catch (const std::runtime_error& e) {
        // Attraper l'exception de type std::runtime_error
        std::cout << "Exception capturée: " << e.what() << std::endl;
    }
    
    return 0;
    }*/

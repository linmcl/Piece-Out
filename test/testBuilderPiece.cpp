#include <iostream>
#include "../src/mod/PieceBuilder.hpp"

#define TEST_PIECEBUILDER 1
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
};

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

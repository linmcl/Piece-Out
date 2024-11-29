#include <iostream>
#include <array>
#include "mod/PieceConcrete.hpp"
#include "mod/OperateurDeplacement.hpp"
#include "mod/Coordonnee.hpp"
#include "mod/OperateurRotation.hpp"
#include "mod/Plateau.hpp"
#include "mod/OperateurSymetrie.hpp"
#include "mod/Jeu.hpp"

using namespace std ; 

int main(int argc, char const *argv[])
{
  PieceConcrete * tetris_square = new PieceConcrete({{9,9},{10,9},{11,9},{9,10},{10,10},{11,10},{9,11},{10,11},{11,11}});
  Piece *psquare = new OperateurDeplacement(tetris_square,{10,9},1,NORD);
  Piece *psquare1 = new OperateurDeplacement(psquare,{9,10},3,OUEST);
  Piece *psquare2 = new OperateurDeplacement(psquare1,{11,10},5,EST);
  Piece *psquare3 = new OperateurDeplacement(psquare2,{10,11},7,SUD);
  Piece *psquare4 = new OperateurSymetrie(psquare3,{10,10},5,VERTICALE);
  std::array<std::array<bool,24>,24> arr{} ;

  Plateau::addUnblock(arr,{2,3});
  Plateau::addUnblock(arr,{4,0});
  Plateau::addUnblock(arr,{0,0});
  Plateau::addUnblock(arr,{6,1});
  Plateau::addUnblock(arr,{6,4});
  Plateau::addUnblock(arr,{11,11});
  Plateau::addUnblock(arr,{14,11});
  Plateau::addUnblock(arr,{8,11});
  Plateau::addUnblock(arr,{9,3});
  Plateau::addUnblock(arr,{9,6});
  std::cout << "debut board"<< std::endl; 
  Plateau* board = new Plateau{arr};

  Plateau* board2 = new Plateau{*board};
  std::cout << "addpiece" << std::endl; 
  board2->addPiece(psquare4);

  std::cout << "test d'egalité" << std::endl ;
  std::cout << "board:"<<std::endl;
  std::cout << *board << std::endl;
  std::cout << "board2"<<std::endl;
  std::cout << *board2 << std::endl ; 

  Jeu jeu{*board2};
  jeu.trigger({11,10});
  if(!jeu.trigger({12,10})){std::cout << "action impossible 1"<<std::endl;};
  if(!jeu.trigger({10,9})){std::cout << "action impossible 2"<<std::endl;};
  std::cout << *psquare3<< std::endl;
  if(!jeu.trigger({10,7})){std::cout << "action impossible 3"<<std::endl;};

  std::cout << *board2 << std::endl ; 


  delete board2;
  delete board ; 


  return 0;
}

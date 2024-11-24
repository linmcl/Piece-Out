#include <iostream>
#include <array>
#include "mod/PieceConcrete.hpp"
#include "mod/OperateurDeplacement.hpp"
#include "mod/Coordonnee.hpp"
#include "mod/OperateurRotation.hpp"
#include "mod/Plateau.hpp"

using namespace std ; 

int main(int argc, char const *argv[])
{
  
  PieceConcrete * tetris_L = new PieceConcrete({{0, 0}, {0, 1}, {0, 2}, {1, 2}}) ;
  Piece *p = new OperateurDeplacement{tetris_L,{tetris_L->getCoordinates()[0]},0,EST};
  Piece *p1 = new OperateurDeplacement(p,{tetris_L->getCoordinates()[1]},0,SUD);
  Piece *p2 = new OperateurRotation(p1,{tetris_L->getCoordinates()[3]},3,ANTIHORAIRE);
  std::cout << *p2 << std::endl;
  PieceConcrete * tetris_square = new PieceConcrete({{9,9},{10,9},{11,9},{9,10},{10,10},{11,10},{9,11},{10,11},{11,11}});
  Piece *psquare = new OperateurDeplacement(tetris_square,{10,9},1,NORD);
  Piece *psquare1 = new OperateurDeplacement(psquare,{9,10},3,OUEST);
  Piece *psquare2 = new OperateurDeplacement(psquare1,{11,10},5,EST);
  Piece *psquare3 = new OperateurDeplacement(psquare2,{10,11},7,SUD);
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

  Plateau* board = new Plateau{arr};
  std::cout << board->addPiece(p2)<< std::endl ;
  std::cout << board->addPiece(p)<< std::endl ;
//  std::cout << board->addPiece(psquare3)<<std::endl ;

  Plateau* board2 = new Plateau{*board};
  board2->addPiece(psquare3);

  std::cout << "test d'egalité" << std::endl ; 

  std::cout << board->containPiece(p1) << std::endl;
  std::cout << *board << std::endl;
  std::cout << *board2 << std::endl ; 
  board2->trigger({11,10});
  if(!board2->trigger({10,11})){std::cout << "action impossible"<<std::endl;};
  std::cout << *board2 << std::endl ; 


  delete board2;
  delete board ; 


  return 0;
}

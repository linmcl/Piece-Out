#include <iostream>
#include <array>
#include "mod/PieceConcrete.hpp"
#include "mod/OperateurDeplacement.hpp"
#include "mod/Coordonnee.hpp"
#include "mod/OperateurRotation.hpp"
#include "mod/Plateau.hpp"
#include "mod/OperateurSymetrie.hpp"
#include "mod/PieceBuilder.hpp"
#include "mod/PlateauBuilder.hpp"
#include "mod/PlateauFactory.hpp"

using namespace std;

int main(int argc, char const *argv[])
{

  Plateau *board{PlateauFactory::createPlateau(1)};
  std::cout << board->is_win() << std::endl;
  board->trigger({2, 10});
  board->trigger({5, 10});
  board->trigger({8, 10});
  board->trigger({11, 10});
  board->trigger({14,10});

  std::cout << board->is_win() << std::endl;

  std::cout << *board << std::endl;

  Plateau * b_copy = new  Plateau{*board};
  b_copy->undo();
  b_copy->undo(); 
  std::cout <<*b_copy<< std::endl; 


  delete b_copy;
  delete board ;

  /*
    PieceBuilder pib{};
    pib.addBlock({1, 1}).addBlock({4, 1});
    pib.setCouleurs(VERT);
    pib.addOperateurDeplacement(EST, {2, 1});
    pib.addOperateurDeplacement(NORD, {1, 0});
    pib.addOperateurRotation(ANTIHORAIRE, {4, 1});
    Piece *tetris_2{pib.build()};

    PlateauBuilder pb{};
    pb.setUnblockAllTrue()
        .setUnblocked({23, 0}, false)
        .setUnblocked({17, 0}, false)
        .setRowUnblocked({0, 16}, false)
        .setColUnblocked({6, 0}, false);
    pb.addPiece(tetris_2);
    Plateau *board{pb.build()};

     board->trigger({4,1});
     board->trigger({3,4});
     board->undo();
     board->undo();
    std::cout << *board << std::endl;
  */

  return 0;
}

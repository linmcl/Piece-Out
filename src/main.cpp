#include <iostream>
#include <array>
#include <SFML/Graphics.hpp>

#include "gui/TextureManager.hpp"
#include "mod/PieceConcrete.hpp"
#include "mod/OperateurDeplacement.hpp"
#include "mod/Coordonnee.hpp"
#include "mod/OperateurRotation.hpp"
#include "mod/Plateau.hpp"
#include "mod/OperateurSymetrie.hpp"
#include "mod/PieceBuilder.hpp"
#include "mod/PlateauBuilder.hpp"
#include "mod/PlateauFactory.hpp"
#include "cont/Controller.hpp"

using namespace std;
using namespace sf;


int main(int argc, char const *argv[])
{
  /*
  Plateau *board{PlateauFactory::createPlateau(2)};
  board->trigger({2,13});
  board->trigger({10,10});
  board->trigger({10,10});
  board->trigger({10,10});
  board->trigger({5,13});
  board->trigger({10,10});
  board->trigger({8,13});
  board->trigger({11,13});
  board->trigger({10,10});
  board->trigger({13,12});
  board->trigger({13,9});
  board->trigger({13,6});
  board->trigger({10,10});
  board->trigger({12,7});
  board->trigger({10,6});
  board->trigger({10,3});
  std::cout << *board << std::endl ;

  std::cout << board->is_win()<< std::endl;

  delete board ;*/


  /*PieceBuilder pib{};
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
     std::cout << *board << std::endl;*/
  
    cout<< "aAA";
    
   
    Controller a{2};

    a.runJeu();

   // TextureManager::cleanAllLoadedTextures();
    return 0;
}

#include <iostream>
#include <array>
#include "mod/PieceConcrete.hpp"
#include "mod/OperateurDeplacement.hpp"
#include "mod/Coordonnee.hpp"
#include "mod/OperateurRotation.hpp"
#include "mod/Plateau.hpp"
#include "mod/OperateurSymetrie.hpp"
#include "mod/PieceBuilder.hpp"

using namespace std;

int main(int argc, char const *argv[])
{

  PieceConcrete *tetris_square = new PieceConcrete({{9, 9}, {10, 9}, {11, 9}, {9, 10}, {10, 10}, {11, 10}, {9, 11}, {10, 11}, {11, 11}});
  tetris_square->setCouleur(ROSE);
  Piece *psquare = new OperateurDeplacement(tetris_square, {10, 9}, NORD);
  Piece *psquare1 = new OperateurDeplacement(psquare, {9, 10}, OUEST);
  Piece *psquare2 = new OperateurDeplacement(psquare1, {11, 10}, EST);
  // Piece *psquare3 = new OperateurDeplacement(psquare2,{10,11},SUD);
  Piece *psquare4 = new OperateurSymetrie(psquare2, {10, 10}, HORIZONTALE);

  PieceBuilder pb{};
  pb.addBlock({1, 1}).addBlock({4, 1});
  pb.setCouleurs(VERT);
  pb.addOperateurDeplacement(EST, {2, 1});
  pb.addOperateurDeplacement(NORD, {1, 0});
  pb.addOperateurRotation(ANTIHORAIRE, {4, 1});
  Piece *tetris_2{pb.build()};

  std::cout << *tetris_2 << std::endl; 

  Piece *tetris_2_clone{tetris_2->clone()};
  std::cout << *tetris_2 << std::endl;


//ETAPE 1)  on définie les case libres du plateau 
  std::array<std::array<bool, 24>, 24> arr{};

  Plateau::setUnblocked(arr, {2, 3},true);
  Plateau::setUnblocked(arr, {4, 0},true);
  Plateau::setUnblocked(arr, {0, 0},true);
  Plateau::setUnblocked(arr, {6, 1},true);
  Plateau::setUnblocked(arr, {6, 4},true);
  Plateau::setUnblocked(arr, {11, 11},true);
  Plateau::setUnblocked(arr, {14, 11},true);
  Plateau::setUnblocked(arr, {8, 11},true);
  Plateau::setUnblocked(arr, {9, 3},true);
  Plateau::setUnblocked(arr, {9, 6},true);
  // Plateau::setBlocked(arr,{3,3});

// ETAPE 2 CREATION D'UN PLATEAU VIDE (SANS PIECE / SOLUCE )
// AVEC SEULEMENT SES CASES LIBRES POSSIBLE(arr)  (pas utilisé plus tard car sera cloné (copié))
  Plateau *board = new Plateau{arr};

  // ETAPE 3 CREATION DE LA SOLUTION : 
  //CLONE DE LA PIECES QUI DOIT ETRE DANS SOLUTION
  Piece *psol{tetris_2->clone()};

  //DEPLACER LA SOLUTION A LA POSITION SOUHAITE
  
  psol->trigger({2, 1});
  psol->trigger({7, 1});
  std::vector<Piece *> sol{psol};

// TEST DE CLONE DE board 
  Plateau *board2 = new Plateau{*board};

  std::cout << "addpiece" << std::endl;
  board2->addPiece(psquare4);
  if (board2->addPiece(tetris_2))
    std::cout << "ajout de tetris2" << endl;
  std::cout << "test d'egalité" << std::endl;
  std::cout << "board:" << std::endl;
  std::cout << *board << std::endl;
  std::cout << "board2" << std::endl;
  std::cout << *board2 << std::endl;

  board2->setSoluce(sol);

  board2->trigger({11, 10});
  cout << "test1" << endl;
  if (!board2->trigger({12, 10}))
  {
    std::cout << "action impossible 1" << std::endl;
  };

  cout << "test2" << endl;
  if (!board2->trigger({10, 9}))
  {
    std::cout << "action impossible 2" << std::endl;
  };
  // std::cout << *psquare3<< std::endl;
  if (!board2->trigger({10, 7}))
  {
    std::cout << "action impossible 3" << std::endl;
  };
  if (board2->is_win())
  {
    std::cout << "gagner !!" << std::endl;
  }
  else
  {
    std::cout << "pas encore gagner :c" << endl;
  }
  cout << "test3" << endl;
  if (!board2->trigger({2, 1}))
  {
    std::cout << "action impossible 4" << std::endl;
  };
  std::cout << *board2 << endl; 

  cout << "test4" << endl;
  if (!board2->trigger({7, 1}))
  {
    std::cout << "action impossible 5" << std::endl;
  };
  if (board2->is_win())
  {
    std::cout << "gagner !!" << std::endl;
  }

  std::cout << *board2 << std::endl;

  std::cout << tetris_2 << std::endl;
  //  tetris_2->trigger({6,4});
  //  std::cout << *tetris_2 << std::endl;

  cout << "test5" << endl;
  if (!board2->trigger({6, 4}))
  {
    std::cout << "action impossible 6" << std::endl;
  };
  std::cout << *board2 << std::endl;

  board2->undo();
  board2->undo();
  std::cout << *board2 << std::endl;

  delete tetris_2_clone;

  delete board2;
  delete board;

  return 0;
}

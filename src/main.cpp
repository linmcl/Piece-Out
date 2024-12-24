#include <iostream>
#include <array>
#include <SFML/Graphics.hpp>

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
  cout << "Piece out" <<endl;
  cout << "menu terminal" << endl;
   
    Controller a{5};
    //a.mainMenu();
    a.runJeu();
    return 0;
}

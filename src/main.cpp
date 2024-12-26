#include <cstdlib>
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
#include <cstdlib>
#include <iostream>

using namespace std;
using namespace sf;

int main(int argc, char const *argv[])
{
  cout << "Piece out" <<endl;
  cout << "menu terminal" << endl;

  string cmdIn = "";
  while (true) {
    cout << "Choisir un niveau [1 -> 6] quitter [exit/quit/e/q] :";
    cin >> cmdIn;
    transform(cmdIn.begin(), cmdIn.end(), cmdIn.begin(),
              ::tolower);
    
    if(cmdIn.compare("exit") == 0||
       cmdIn.compare("e") == 0||
       cmdIn.compare("quit") == 0||
       cmdIn.compare("q") == 0){
      cout << "Au revoir"<<endl;
      exit(0);
    }
    if(cmdIn.length() == 1) {
      int i = atoi(cmdIn.c_str());
      switch (i) {
      case (1) : {
	Controller a{1};
	a.runJeu();
	break;
      }
      case (2) : {	
	Controller a{2};
        a.runJeu();
        break;
      }
      case (3) : {
	Controller a{3};
	a.runJeu();
	break;
      }
      case (4) : {
	Controller a{4};
	a.runJeu();
	break;
      }
      case (5) : {
	Controller a{5};
	a.runJeu();
	break;
      }
      case (6) : {
	Controller a{6};
	a.runJeu();
	break;
      }
      default: {
	throw "Niveau inconnue";
      }
      }
    }
  }
    
    return 0;
}

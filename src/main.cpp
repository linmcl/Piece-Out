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
    int i = atoi(cmdIn.c_str());

    try
    {
      Controller a{i};
      a.runJeu();  
    }
    catch (invalid_argument const& ex)
    {
      cout << "Ce niveau n'existe pas désolé (niveau entre 1 et 6)"<<endl;
    }
  }
    
  return 0;
}

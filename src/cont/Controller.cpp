#include "Controller.hpp"
#include <vector>

using namespace std;

Controller::Controller(int i) : pb(PlateauBuilder()) , plateau(PlateauFactory::createPlateau(i)), wm(){
}

COLORS couleurToColors(Couleur c){
  switch (c) {
  case ROUGE:
    return RED;  
  case BLANC:
    return WHITE;
  case BLEUE:
    return BLUE;
  case NOIRE:
    return BLACK;
  case VERT:
    return GREEN;
  case ORANGE:
    return ORANGE_2;
  case ROSE:
    return PINK;
  case MARRON:
    return BROWN;
  case JAUNE:
    return YELLOW;    
  default:
    return TRANSPARENT;
  }
}

bool Controller::trigger(const Coordonnee& c){
  return false;
}

void Controller::setPlateau() {}

void Controller::fef2(){
  array<array<bool, Plateau::ROW_SIZE>, Plateau::COL_SIZE> unblocked = plateau -> getUnblocked();
  auto mapOperateur = plateau -> getMapOperateur();
  auto map = plateau -> getMap();
  auto mapSoluce = plateau -> getMapsoluce();
  for (int j = 0; j < plateau -> COL_SIZE; j++)
    {
      for (int i = 0; i < plateau -> ROW_SIZE; i++)
        {
	  if (unblocked[i][j] == false)
            {
	      //res += "*";
            }
	  else if (mapOperateur[i][j] != "\0")
            {
	      //res += Plateau::to_string_mapOperator_value(mapOperateur[i][j]);
            }
	  else if (map[i][j])
            {

	      //res += std::to_string(int(b.map[i][j]->getCouleur()));
            }
	  else if(mapSoluce[i][j]!="\0"){
	    //res+= "$";
	  }
	  else
            {
	      //res += "-";
            }
        }
      //res += '\n';
    }
  wm.setPlateau();
  wm.fef();
}

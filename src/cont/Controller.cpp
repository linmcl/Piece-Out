#include "Controller.hpp"
#include <vector>

using namespace std;

Controller::Controller(int i) :
  plateau(PlateauFactory::createPlateau(i)),
  pb(PlateauBuilder()),
  wm(MARGIN_LEFT + MARGIN_RIGHT + NB_COL * TILE_SIZE,
     MARGIN_LEFT + MARGIN_RIGHT + NB_COL * TILE_SIZE,
     "Piece OUT"){
  WindowManager::initTexturesAndImages();
}

bool Controller::trigger(const Coordonnee& c){
  string oldBoard = getViewString();
  cout<<"TRIGGER"<<endl;
  plateau -> trigger(c);
  string newBoard = getViewString();
  cout << newBoard << endl;
  return oldBoard.compare(newBoard);
}

char Controller::charSolToCharView(char c) {
  switch (c) {
  case '0' : return 'r';
  case '1' : return 'b';
  case '2' : return 'g';
  case '3' : return 'f';
  case '4' : return 'p';
  case '5' : return 'm';
  case '6' : return 'y';
  default  : return '?';
  }
}


string  Controller::getViewString() {
  auto unblocked = plateau -> getUnblocked();
  auto mapOperateur = plateau -> getMapOperateur();
  auto map = plateau -> getMap();
  auto mapSoluce = plateau -> getMapsoluce();
  
  string plateauSTR = "";
  for (int j = 0; j < Plateau::COL_SIZE; j++)
    {
      for (int i = 0; i < Plateau::ROW_SIZE; i++)
        {
	  if (unblocked[i][j] == false)
            {
	      plateauSTR += "*";
            }
	  else if (mapOperateur[i][j] != "\0")
            {
	      plateauSTR += Plateau::to_string_mapOperator_value(mapOperateur[i][j]);
            }
	  else if (map[i][j])
            {

	      plateauSTR += std::to_string(int(map[i][j]->getCouleur()));
            }
	  else if(mapSoluce[i][j]!="\0"){
	    plateauSTR += charSolToCharView(mapSoluce[i][j][0]);
	  }
	  else
            {
	      plateauSTR += "-";
            }
        }
      plateauSTR += '\n';
    }
  plateauSTR+='\0';
  return plateauSTR;
}

void Controller::runJeu(){
  wm.setPlateau(getViewString());
  pair<Coordonnee* , ACTIONS> lastAction {nullptr, NONE};
  while (wm.isWindowOpen()) {
    switch (lastAction.second) {
    case TRIGGER :
      if(lastAction.first != nullptr){
	if(trigger(*lastAction.first)){
	  wm.cleanSceanParticuliere();
	  wm.setPlateau(getViewString());
	}
      }
      break;
    case ANNULATION :
      break;
    case RETURN_MENU :
      break;
    case HELP:
      break;
    case NONE:
      break;
    default:
      break;
    }
    
    
   lastAction = wm.mainLoop();   
  }
}


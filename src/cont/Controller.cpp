#include "Controller.hpp"
#include "../mod/Coordonnee.hpp"
#include <SFML/System/Sleep.hpp>
#include <SFML/System/Time.hpp>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

Controller::Controller()
    : model(), wm(MARGIN_LEFT + MARGIN_RIGHT + NB_COL * TILE_SIZE,
                  MARGIN_TOP + MARGIN_LEFT + NB_COL * TILE_SIZE, "Piece OUT") {}

Controller::Controller(int i)
  : model(i), wm(MARGIN_LEFT + MARGIN_RIGHT + NB_COL * TILE_SIZE,
		MARGIN_TOP + MARGIN_LEFT + NB_COL * TILE_SIZE, "Piece OUT") {}

bool Controller::trigger(const Coordonnee &c)
{
  cout << "TRIGGER at "<< c << endl;
  return model.triggerBoard(c);
}

void Controller::mainMenu(){
  string cmdIn = "";
  while (true) {
    cout << "Choisir un niveau [1 -> 4] quitter [exit/quit/e/q] :";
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
    if(cmdIn.length() == 1){
      switch (cmdIn[0]) {
      case ('1') : {
	model.setLevel(1);
	break;
      }
      case ('2') : {
	model.setLevel(2);
	break;
      }
      case ('3') : {
	model.setLevel(3);
	break;
      }
      case ('4') : {
	model.setLevel(4);
	break;
      }
      case ('5') : {
	model.setLevel(5);
	break;
      }
      case ('6') : {
	model.setLevel(6);
	break;
      }
      case ('7') : {
	model.setLevel(7);
	break;
	
      }
      case ('8') : {
	model.setLevel(8);
	break;
	
      }
      case ('9') : {
	model.setLevel(9);
	break;
      }
      }
      cout << "before level" << endl;
      runJeu();
      cout << "after "<<endl;
    }
  }
}

void Controller::runJeu()
{
  wm.drawBoardView(model.get_unblocked(), model.get_map_concrete(), model.get_map_operateur(), model.get_map_soluce());
  wm.display();
  while (wm.isWindowOpen())
  {
    pair<Coordonnee, ACTIONS> lastAction = wm.getUserAction();
    switch (lastAction.second)
    {
    case TRIGGER:
      if (!(lastAction.first == Coordonnee{-1, -1}))
      {
        if (trigger(lastAction.first))
        {
          wm.clearView();
          wm.drawBoardView(model.get_unblocked(), model.get_map_concrete(), model.get_map_operateur(), model.get_map_soluce());
          if (model.isHelpOn())
          {
            wm.drawHelpIndicator(model.query_solution());
          }
          if (model.isWin())
          {
            wm.drawWintext();
	    sf::sleep(sf::seconds(3));
	    wm.closeWindow();
	  }
          wm.display();
        }
      }
      break;
    case UNDO:
      model.undoBoard();
      wm.clearView();
      wm.drawBoardView(model.get_unblocked(), model.get_map_concrete(), model.get_map_operateur(), model.get_map_soluce());
      if (model.isHelpOn())
      {
        wm.drawHelpIndicator(model.query_solution());
      }
      wm.display();
      break;
    case RETURN_MENU:
      return;
    case HELP:
      wm.clearView();
      wm.drawBoardView(model.get_unblocked(), model.get_map_concrete(), model.get_map_operateur(), model.get_map_soluce());
      if (model.isWin()){
        wm.drawWintext();
	sf::sleep(sf::seconds(3));
	wm.closeWindow();
	return;
      }
      if (model.switchHelp())
      {
        wm.drawHelpIndicator(model.query_solution());
      };
      wm.display();

      break;
    case NONE:
      break;
    default:
      break;
    }
  }
}

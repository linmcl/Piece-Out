#include "Controller.hpp"
#include "../mod/Coordonnee.hpp"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

Controller::Controller(int i) : model(i),
                                wm(MARGIN_LEFT + MARGIN_RIGHT + NB_COL * TILE_SIZE,
                                   MARGIN_TOP + MARGIN_LEFT + NB_COL * TILE_SIZE,
                                   "Piece OUT") {}

bool Controller::trigger(const Coordonnee &c)
{
  cout << "TRIGGER" << endl;
  return model.triggerBoard(c);
}

void Controller::mainMenu(){
  string cmdIn = "";
  while (true) {
    cout << "Quelle cmd : ";
    cin >> cmdIn;
    cout<< "we hade ;" << cmdIn << endl;
    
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
      break;
    case HELP:
      wm.clearView();
      wm.drawBoardView(model.get_unblocked(), model.get_map_concrete(), model.get_map_operateur(), model.get_map_soluce());
      if (model.isWin())
        wm.drawWintext();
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

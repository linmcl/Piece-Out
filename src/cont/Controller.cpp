#include "Controller.hpp"
#include "../mod/Coordinate.hpp"
#include <SFML/System/Sleep.hpp>
#include <SFML/System/Time.hpp>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

Controller::Controller(int i)
    : model(i), wm(MARGIN_LEFT + MARGIN_RIGHT + NB_COL * TILE_SIZE,
                   MARGIN_TOP + MARGIN_LEFT + NB_COL * TILE_SIZE, "Piece OUT") {}

bool Controller::trigger(const Coordinate &c)
{
  cout << "TRIGGER at " << c << endl;
  return model.triggerBoard(c);
}

void Controller::runJeu()
{
  wm.drawBoardView(model.get_unblocked(), model.get_map_concrete(), model.get_map_operateur(), model.get_map_soluce());
  wm.display();
  while (wm.isWindowOpen())
  {
    pair<Coordinate, ACTIONS> lastAction = wm.getUserAction();
    switch (lastAction.second)
    {
    case TRIGGER:
      if (!(lastAction.first == Coordinate{-1, -1}))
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
      return;
    case HELP:
      wm.clearView();
      wm.drawBoardView(model.get_unblocked(), model.get_map_concrete(), model.get_map_operateur(), model.get_map_soluce());
      if (model.isWin())
      {
        wm.drawWintext();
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

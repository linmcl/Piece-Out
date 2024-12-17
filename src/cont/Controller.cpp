#include "Controller.hpp"
#include <vector>

using namespace std;

Controller::Controller(int i) : model(i),
                                wm(MARGIN_LEFT + MARGIN_RIGHT + NB_COL * TILE_SIZE,
                                   MARGIN_TOP + MARGIN_LEFT + NB_COL * TILE_SIZE,
                                   "Piece OUT")
{
}

bool Controller::trigger(const Coordonnee &c)
{
  cout << "TRIGGER" << endl;
  return model.triggerBoard(c);
}

void Controller::runJeu()
{
  wm.setBoardView(model.get_unblocked(), model.get_map_concrete(), model.get_map_operateur(), model.get_map_soluce());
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
          wm.setBoardView(model.get_unblocked(), model.get_map_concrete(), model.get_map_operateur(), model.get_map_soluce());
        }
      }
      break;
    case UNDO:
      break;
    case RETURN_MENU:
      break;
    case HELP:
      break;
    case NONE:
      break;
    default:
      break;
    }
  }
  wm.cleanSceneGeneral();
}

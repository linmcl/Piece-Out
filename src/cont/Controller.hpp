#ifndef _CONTROLLER
#define _CONTROLLER

#include "./../mod/Plateau.hpp"
#include "./../mod/PlateauBuilder.hpp"
#include "./../mod/PlateauFactory.hpp"
#include "./../mod/Coordonnee.hpp"
#include "./../gui/WindowManager.hpp"
#include <array>

class Controller {
private :
  Plateau *plateau;
  PlateauBuilder pb;

  COLORS couleurToColors(Couleur);

  WindowManager wm;
  std::array<std::array<COLORS, NB_COL>, NB_LIGNE> view{};
 

public :
  Controller(int i);
  
  bool trigger (const Coordonnee& c);

  //Fonctions pour le builder de plateau pas encore implementer (pour la creation de niveau)
  bool PlateauBuildercreatePlateau();

  bool PlateauBuilderInit();

  void fef2();
  
  std::string getViewString();

  void runJeu();
};


#endif

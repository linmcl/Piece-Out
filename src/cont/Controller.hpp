#ifndef _CONTROLLER
#define _CONTROLLER

#include "./../mod/Plateau.hpp"
#include "./../mod/PlateauBuilder.hpp"
#include "./../mod/PlateauFactory.hpp"
#include "./../mod/Coordonnee.hpp"
#include "./../gui/WindowManager.hpp"
#include <array>

enum COLORS {RED, WHITE, BLUE, BLACK, GREEN, ORANGE_2, PINK, BROWN, YELLOW, TRANSPARENT};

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

  //Fonction pour les affichages
  void setPlateau();

  void fef2();

};


#endif

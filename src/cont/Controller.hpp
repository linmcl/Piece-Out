#ifndef _CONTROLLER
#define _CONTROLLER

#include "./../mod/Model.hpp"
#include "./../gui/WindowManager.hpp"
#include <array>


class Controller {
private :
  Model model;

  WindowManager wm;

  char charSolToCharView(char c);
  
public :
  Controller(int i);
  
  bool trigger (const Coordonnee& c);

  //Fonctions pour le builder de plateau pas encore implementer (pour la creation de niveau)
  bool PlateauBuildercreatePlateau();

  bool PlateauBuilderInit();
  
  std::string getViewString();

  void runJeu();
};


#endif

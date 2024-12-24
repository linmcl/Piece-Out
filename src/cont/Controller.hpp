#ifndef _CONTROLLER
#define _CONTROLLER

#include "./../mod/Model.hpp"
#include "./../gui/WindowManager.hpp"
#include <array>

class Controller
{
private:
  Model model;
  WindowManager wm;

public:
  Controller();
  Controller(int i);
  // Fonctions pour le builder de plateau pas encore implementer (pour la creation de niveau)
  bool PlateauBuildercreatePlateau();
  bool PlateauBuilderInit();

  void runJeu();

  void mainMenu();
  
private : 
  bool trigger(const Coordonnee &c);


};

#endif

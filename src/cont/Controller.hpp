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
  Controller(int i);
  // Fonctions pour le builder de board pas encore implementer (pour la creation de niveau)

  void runJeu();
  
private : 
  bool trigger(const Coordinate &c);


};

#endif

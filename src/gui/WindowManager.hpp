#ifndef _WINDOWMANAGER
#define _WINDOWMANAGER

#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Drawable.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Window/Window.hpp>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include "../mod/Coordonnee.hpp"
#include "TextureManager.hpp"
#include "Actions.hpp"

#define MARGIN_LEFT 25
#define MARGIN_RIGHT 25
#define MARGIN_TOP 25
#define MARGIN_BOTTOM 25
#define TILE_SIZE 28
#define NB_COL 24
#define NB_LIGNE 24

#define V_OPACITY 128

class WindowManager{
private:
  sf::RenderWindow window;
  sf::RectangleShape backPane{sf::Vector2f(NB_COL*TILE_SIZE+MARGIN_BOTTOM,NB_LIGNE*TILE_SIZE+MARGIN_BOTTOM)};
  sf::RectangleShape centralPane{sf::Vector2f(NB_COL*TILE_SIZE,NB_LIGNE*TILE_SIZE)};
  std::vector<sf::Drawable*> scene_generale;
  std::vector<sf::Drawable*> scene_particuliere;
  void initCentralPane();
  sf::Texture* charToTexture(char c);
  
  // Differentes texture initialisé une seul fois pour les reutiliser
  bool textureInit = false;
  
public:
  WindowManager( unsigned int x,unsigned int y, std::string title);
  void setPlateau(std::string view);

  sf::Window getWindow();
  void setWindowTitle(std::string title);

  bool isWindowOpen();

  std::pair<Coordonnee*, ACTIONS> mainLoop();
  void cleanSceneParticuliere();

  static void initTexturesAndImages();

  void cleanSceneGeneral();
};

#endif

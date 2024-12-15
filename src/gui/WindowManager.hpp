#ifndef _WINDOWMANAGER
#define _WINDOWMANAGER

#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Drawable.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Window/Window.hpp>
#include <iostream>
#include <string>
#include <vector>
#include "../mod/Coordonnee.hpp"
#include "../cont/Colors.hpp"

#define MARGIN_LEFT 10
#define MARGIN_RIGHT 10
#define MARGIN_TOP 10
#define MARGIN_BOTTOM 10
#define TILE_SIZE 21
#define NB_COL 24
#define NB_LIGNE 24

#define V_OPACITY 128

class WindowManager{
private:
  sf::RenderWindow window;
  sf::RectangleShape centralPane{sf::Vector2f(NB_COL*TILE_SIZE,NB_LIGNE*TILE_SIZE)};
  std::vector<sf::Drawable*> scene_generale;
  std::vector<sf::Drawable*> scene_particuliere;


  void initCentralPane();
  void initTexturesAndImages();
  sf::Texture* charToTexture(char c);
  
  // Differentes texture initialisé une seul fois pour les reutiliser
  bool textureInit = false;
  // Texture des piece et du fond
  sf::Texture t_RED {};
  sf::Texture t_BLUE {};
  sf::Texture t_GREEN {};
  sf::Texture t_ORA {};
  sf::Texture t_PINK {};
  sf::Texture t_BRO {};
  sf::Texture t_YELLOW {};
  sf::Texture t_FOND {};
  sf::Texture t_TRANSPARENT{};

  //Texture des victoire
  sf::Texture t_RED_V {};
  sf::Texture t_BLUE_V {};
  sf::Texture t_GREEN_V {};
  sf::Texture t_ORA_V {};
  sf::Texture t_PINK_V {};
  sf::Texture t_BRO_V {};
  sf::Texture t_YELLOW_V{};



  //Images pour les textures
  sf::Image i_RED {};
  sf::Image i_BLUE {};
  sf::Image i_GREEN {};
  sf::Image i_ORA {};
  sf::Image i_PINK {};
  sf::Image i_BRO {};
  sf::Image i_YELLOW {};
  sf::Image i_FOND {};
  sf::Image i_RED_V {};
  sf::Image i_BLUE_V {};
  sf::Image i_GREEN_V {};
  sf::Image i_ORA_V {};
  sf::Image i_PINK_V {};
  sf::Image i_BRO_V {};
  sf::Image i_YELLOW_V{};
  sf::Image i_TRANSPARENT{};
  
public:
  WindowManager( unsigned int x,unsigned int y, std::string title);
  void fef(std::string view);
  void setPlateau(const std::array<std::array<COLORS, NB_COL>, NB_LIGNE>& view);
  void setPlateau(std::string view);

  sf::Window getWindow();
  void setWindowTitle(std::string title);

  bool isWindowOpen();

  Coordonnee* mainLoop();
  void cleanSceanParticuliere();
};

#endif

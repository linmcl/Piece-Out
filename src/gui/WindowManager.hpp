#ifndef _WINDOWMANAGER
#define _WINDOWMANAGER

#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Drawable.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Window/Window.hpp>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include <array>
#include "../mod/Coordonnee.hpp"
#include "TextureFlyweight.hpp"
#include "Actions.hpp"

#define MARGIN_LEFT 50
#define MARGIN_RIGHT 50
#define MARGIN_TOP 150
#define MARGIN_BOTTOM 100
#define TILE_SIZE 24
#define NB_COL 24
#define NB_LIGNE 24

#define V_OPACITY 128

class WindowManager
{
private:
  sf::RenderWindow window;
  sf::RectangleShape centralPane;
  sf::RectangleShape undoButton;
  sf::RectangleShape helpButton;
  sf::RectangleShape helpIndicator;
  sf::Text winText;
  sf::Text undoText;
  sf::Text helpText;
  std::vector<sf::RectangleShape> general_scene;
  std::vector<sf::RectangleShape> board_scene;
  std::vector<sf::Sprite> operators_scene;

  void initGeneralScene();
  void initViewText();
  sf::Color charToColor(const std::string c);
  sf::Texture &getTextureOperator(std::string s);
  sf::Sprite &getOperatorSprite(sf::Sprite &sp, sf::Texture &texture_operator, std::string s, int i, int j);


  bool isWin;
public:
  WindowManager(unsigned int x, unsigned int y, std::string title);
  void drawBoardView(const std::array<std::array<bool, NB_LIGNE>, NB_COL> &unblocked, const std::array<std::array<std::string, NB_LIGNE>, NB_COL> &mapconcrete, const std::array<std::array<std::string, NB_LIGNE>, NB_COL> &operators, const std::array<std::array<std::string, NB_LIGNE>, NB_COL> &soluce);
  void drawWintext();
  void drawHelpIndicator(const Coordonnee &c);
  void clearView();
  void display();
  bool isWindowOpen();
  const std::pair<Coordonnee, ACTIONS> getUserAction();
  void cleanScene();
  void cleanSceneGeneral();
  void closeWindow();
};

#endif

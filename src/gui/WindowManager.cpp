#include "./WindowManager.hpp"
#include "TextureManager.hpp"
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Image.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/VertexArray.hpp>

using namespace sf;
using namespace std;

unsigned int nbPix_x = MARGIN_LEFT + MARGIN_RIGHT + NB_COL * TILE_SIZE;
unsigned int nbPix_y = MARGIN_TOP + MARGIN_BOTTOM + NB_LIGNE * TILE_SIZE;

WindowManager::WindowManager(unsigned int x, unsigned int y, std::string title)
    : window(VideoMode{x, y}, title),
      centralPane(Vector2f(NB_COL * TILE_SIZE, NB_LIGNE * TILE_SIZE)),
      general_scene(),
      board_scene(),
      pieces_scene(),
      operators_scene()

{
  // Appel pour ajouter creer les differentes textures et images necessaire a l'affichages (une seul fois appeler et creer par objet)
  // initTexturesAndImages();
  initGeneralScene();
}

// Ajoute le cadriallage de fond
void WindowManager::initGeneralScene()
{
  centralPane.setPosition(MARGIN_LEFT, MARGIN_TOP);
  centralPane.setFillColor(Color(255, 255, 255));
  sf::RectangleShape backPane(Vector2f(nbPix_x, nbPix_y));
  backPane.setFillColor(Color(213, 239, 250));
  backPane.setPosition(0, 0);
  sf::RectangleShape toolBar(Vector2f(nbPix_x, MARGIN_TOP / 2));
  toolBar.setFillColor(Color(0, 0, 0));
  toolBar.setPosition(0, 0);

  general_scene.push_back(backPane);
  general_scene.push_back(centralPane);
  general_scene.push_back(toolBar);
}

void WindowManager::setBoardView(const array<array<bool, NB_LIGNE>, NB_COL> &unblocked, const array<array<string, NB_LIGNE>, NB_COL> &mapconcrete, const array<array<string, NB_LIGNE>, NB_COL> &operators, const array<array<string, NB_LIGNE>, NB_COL> &soluce)
{

  window.clear();
  window.setView(window.getDefaultView());
  board_scene.clear();
  operators_scene.clear();
  pieces_scene.clear();

  for (int j = 0; j < NB_COL; j++)
  {
    for (int i = 0; i < NB_LIGNE; i++)
    {

      if (unblocked[i][j] == false)
      {
        RectangleShape boardcase(Vector2f(TILE_SIZE, TILE_SIZE));
        boardcase.setPosition(MARGIN_LEFT + i * TILE_SIZE, MARGIN_TOP + j * TILE_SIZE);
        boardcase.setFillColor(charToColor("*"));
        board_scene.push_back(boardcase);
        continue;
      }

      if (mapconcrete[i][j] != "\0")
      {

        RectangleShape boardcase(Vector2f(TILE_SIZE, TILE_SIZE));
        boardcase.setPosition(MARGIN_LEFT + i * TILE_SIZE, MARGIN_TOP + j * TILE_SIZE);
        boardcase.setFillColor(charToColor(mapconcrete[i][j]));
        pieces_scene.push_back(boardcase);
        if (operators[i][j] != "\0")
        {
          RectangleShape boardcase(Vector2f(TILE_SIZE, TILE_SIZE));
          boardcase.setPosition(MARGIN_LEFT + i * TILE_SIZE, MARGIN_TOP + j * TILE_SIZE);
          boardcase.setFillColor(charToColor(operators[i][j]));
          pieces_scene.push_back(boardcase);
        }
        continue;
      }
      if (mapconcrete[i][j] == "\0" && soluce[i][j] != "\0")
      {
        RectangleShape boardcase(Vector2f(TILE_SIZE, TILE_SIZE));
        boardcase.setPosition(MARGIN_LEFT + i * TILE_SIZE, MARGIN_TOP + j * TILE_SIZE);
        boardcase.setFillColor(charToColor(soluce[i][j]));
        pieces_scene.push_back(boardcase);
        continue;
      }
      else
      {
        RectangleShape boardcase(Vector2f(TILE_SIZE, TILE_SIZE));
        boardcase.setPosition(MARGIN_LEFT + i * TILE_SIZE, MARGIN_TOP + j * TILE_SIZE);
        boardcase.setFillColor(charToColor("-"));
        pieces_scene.push_back(boardcase);
      }
    }
  }
  // les affichages
  for (Drawable &x : general_scene)
    window.draw(x);
  for (Drawable &x : board_scene)
    window.draw(x);
    for (Drawable &x : pieces_scene)
    window.draw(x);
  for (Drawable &x : operators_scene)
    window.draw(x);

  window.display();
}

bool WindowManager::isWindowOpen() { return window.isOpen(); }

void WindowManager::cleanScene()
{
  board_scene.clear();
  operators_scene.clear();
}

void WindowManager::cleanSceneGeneral()
{
  general_scene.clear();
}

// TODO Change return to pair <enum ACTION,coordonée> with action be rollback ,TRIGGER , RETURN_MENU, HELP etc etc
const pair<Coordonnee, ACTIONS> WindowManager::getUserAction()
{
  ACTIONS action;

  int trig_x = -1, trig_y = -1;
  Vector2i mousePos = Mouse::getPosition(window);
  Vector2f mouseWorldPos = window.mapPixelToCoords(mousePos);
  string message = "Mouse Position: (" + to_string(int(mouseWorldPos.x)) + ", " +
                   to_string(int(mouseWorldPos.y)) + ")";
  if (centralPane.getGlobalBounds().contains(mouseWorldPos))
  {
    Vector2f topLeft = centralPane.getPosition();
    trig_x = (mouseWorldPos.x - topLeft.x) / TILE_SIZE;
    trig_y = (mouseWorldPos.y - topLeft.y) / TILE_SIZE;
    message += " case :" + to_string(trig_x) + " ; " + to_string(trig_y);
  }

  Event event;
  while (window.pollEvent(event))
  {
    if (event.type == Event::Closed ||
        (event.type == Event::KeyPressed && event.key.code == Keyboard::Escape))
      window.close();
    if (event.type == Event::MouseButtonReleased && event.mouseButton.button == Mouse::Left && centralPane.getGlobalBounds().contains(mouseWorldPos))
    {
      action = TRIGGER;
    }
  }

  return std::make_pair(Coordonnee{trig_x, trig_y}, action);
}

sf::Color WindowManager::charToColor(const std::string c)
{
  int s = toascii(c[0]);
  switch (s)
  {
  case '0':
  {
    return sf::Color::Red;
  }
  case '1':
  {
    return sf::Color::Blue;
  }
  case '2':
  {
    return sf::Color::Green;
  }
  case '3':
  {
    return sf::Color::Yellow;
  }
  case '4':
  {
    return sf::Color{255, 165, 0};
  }
  case '5':
  {

    return sf::Color(255, 192, 203);
  }
  case '6':
  {

    return sf::Color(139, 69, 19);
  }
  case 'r':
  {
    return sf::Color(255, 0, 0, V_OPACITY);
  }
  case 'b':
  {
    return sf::Color(0, 0, 255, V_OPACITY);
  }
  case 'g':
  {
    return sf::Color(0, 255, 0, V_OPACITY);
  }
  case 'f':
  {
    return sf::Color(255, 255, 0, V_OPACITY);
  }
  case 'p':
  {
    return sf::Color(255, 165, 0, V_OPACITY);
  }
  case 'm':
  {
    return sf::Color(255, 192, 203, V_OPACITY);
  }
  case 'y':
  {
    return sf::Color(139, 69, 19, V_OPACITY);
  }
  case '-':
    return sf::Color::White;
  case '*':
    return sf::Color(213, 239, 250);
  default:
  {
    return sf::Color(200, 200, 200);
  }
  }
}

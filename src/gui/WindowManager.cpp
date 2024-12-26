#include "WindowManager.hpp"
#include "TextureFlyweight.hpp"
#include "FontFlyweight.hpp"
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Image.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <string>
using namespace sf;
using namespace std;

unsigned int nbPix_x = MARGIN_LEFT + MARGIN_RIGHT + NB_COL * TILE_SIZE;
unsigned int nbPix_y = MARGIN_TOP + MARGIN_BOTTOM + NB_LIGNE * TILE_SIZE;

WindowManager::WindowManager(unsigned int x, unsigned int y, std::string title)
    : window(VideoMode{x, y}, title),
      centralPane(Vector2f(NB_COL * TILE_SIZE, NB_LIGNE * TILE_SIZE)),
      undoButton(Vector2f(75, 75)),
      helpButton(Vector2f(75, 75)),
      helpIndicator{},
      winText{"WIN", FontFlyweight::getInstance().getFont("Minecraft.ttf")},
      undoText{"<<", FontFlyweight::getInstance().getFont("Minecraft.ttf")},
      helpText{"?", FontFlyweight::getInstance().getFont("Minecraft.ttf")},
      general_scene(),
      board_scene(),
      operators_scene(),
      isWin(false)
{
  // Appel pour ajouter creer les differentes textures et images necessaire a l'affichages (une seul fois appeler et creer par objet)
  // initTexturesAndImages();
  initGeneralScene();
  initViewText();
}

// Ajoute le cadriallage de fond
void WindowManager::initGeneralScene()
{
  centralPane.setPosition(MARGIN_LEFT, MARGIN_TOP);
  centralPane.setFillColor(Color(255, 255, 255));
  undoButton.setPosition(nbPix_x * 69 / 100, 0);
  undoButton.setFillColor(Color::Black);
  helpButton.setPosition(nbPix_x * 69 / 100 + 120, 0);
  helpButton.setFillColor(Color::Black);

  sf::RectangleShape backPane(Vector2f(nbPix_x, nbPix_y));
  backPane.setFillColor(Color(183, 216, 248));
  backPane.setPosition(0, 0);
  sf::RectangleShape toolBar(Vector2f(nbPix_x, MARGIN_TOP / 2));
  toolBar.setFillColor(Color(0, 0, 0));
  toolBar.setPosition(0, 0);

  general_scene.push_back(backPane);
  general_scene.push_back(centralPane);
  general_scene.push_back(toolBar);
  general_scene.push_back(undoButton);
  general_scene.push_back(helpButton);
}
void WindowManager::initViewText()
{
  winText.setPosition(nbPix_x / 2 - 100, nbPix_y / 2 - 100);
  winText.setFillColor(Color::Black);
  winText.setCharacterSize(100);
  winText.setOutlineThickness(2);

  undoText.setPosition(undoButton.getPosition().x + 10, undoButton.getPosition().y);
  undoText.setFillColor(Color::White);
  undoText.setCharacterSize(65);
  undoText.setOutlineThickness(2);

  helpText.setPosition(helpButton.getPosition().x + 20, helpButton.getPosition().y);
  helpText.setFillColor(Color::White);
  helpText.setCharacterSize(63);
  helpText.setOutlineThickness(2);
}

void WindowManager::clearView()
{
  window.clear();
  window.setView(window.getDefaultView());
  board_scene.clear();
  operators_scene.clear();
}

void WindowManager::drawBoardView(const array<array<bool, NB_LIGNE>, NB_COL> &unblocked, const array<array<string, NB_LIGNE>, NB_COL> &mapconcrete, const array<array<string, NB_LIGNE>, NB_COL> &operators, const array<array<string, NB_LIGNE>, NB_COL> &soluce)
{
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
        board_scene.push_back(boardcase);
        if (operators[i][j] != "\0")
        {
          if (operators[i][j] != "\0")
          {
            Sprite s{};
            s = getOperatorSprite(s, getTextureOperator(operators[i][j]), operators[i][j], i, j);
            operators_scene.push_back(s);
          }
        }
        continue;
      }
      if (mapconcrete[i][j] == "\0" && soluce[i][j] != "\0")
      {
        RectangleShape boardcase(Vector2f(TILE_SIZE, TILE_SIZE));
        boardcase.setPosition(MARGIN_LEFT + i * TILE_SIZE, MARGIN_TOP + j * TILE_SIZE);
        boardcase.setFillColor(charToColor(soluce[i][j]));
        board_scene.push_back(boardcase);
        continue;
      }
      else
      {
        RectangleShape boardcase(Vector2f(TILE_SIZE, TILE_SIZE));
        boardcase.setPosition(MARGIN_LEFT + i * TILE_SIZE, MARGIN_TOP + j * TILE_SIZE);
        boardcase.setFillColor(charToColor("-"));
        board_scene.push_back(boardcase);
      }
    }
  }
  // les affichages
  for (Drawable &x : general_scene)
    window.draw(x);
  window.draw(undoText);
  window.draw(helpText);
  for (Drawable &x : board_scene)
    window.draw(x);
  for (Drawable &x : operators_scene)
    window.draw(x);
}

void WindowManager::drawHelpIndicator(const Coordonnee &c)
{
  if (c.getX() == -2 && c.getY() == -2)
    return;
  if (c.getX() == -1 && c.getY() == -1)
  {
    helpIndicator.setSize(Vector2f(undoButton.getSize().x, undoButton.getSize().y - 20));
    helpIndicator.setFillColor(Color::Transparent);
    helpIndicator.setOutlineThickness(10);
    helpIndicator.setOutlineColor(Color::Green);
    helpIndicator.setPosition(undoButton.getPosition().x, undoButton.getPosition().y + 10);
  }
  else
  {
    helpIndicator.setSize(Vector2f(TILE_SIZE, TILE_SIZE));
    helpIndicator.setFillColor(Color::Green);
    helpIndicator.setFillColor(Color::Transparent);
    helpIndicator.setOutlineThickness(3);
    helpIndicator.setOutlineColor(Color::Black);
    helpIndicator.setPosition(MARGIN_LEFT + c.getX() * TILE_SIZE, MARGIN_TOP + c.getY() * TILE_SIZE);
  }
  window.draw(helpIndicator);
}

void WindowManager::closeWindow(){
  window.close();
}

void WindowManager::drawWintext()
{
  isWin = true;
  window.draw(winText);
}

void WindowManager::display()
{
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

const pair<Coordonnee, ACTIONS> WindowManager::getUserAction()
{
  ACTIONS action = NONE;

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
    if (event.type == Event::MouseButtonReleased && event.mouseButton.button == Mouse::Left)
    {
      if(!isWin){
	if (centralPane.getGlobalBounds().contains(mouseWorldPos))
	  {
	    action = TRIGGER;
	  }
	else if (undoButton.getGlobalBounds().contains(mouseWorldPos))
	  {
	    action = UNDO;
	  }
	else if (helpButton.getGlobalBounds().contains(mouseWorldPos))
	  {
	    action = HELP;
	  }
      } else {
	 action = RETURN_MENU;
      }
    } else if (event.type == Event::KeyPressed)
      {
	if (event.key.code == Keyboard::Q) // Vérifie si la touche Q est pressée
	  {
	    action = RETURN_MENU;
	  }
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
    return sf::Color(183, 216, 248);
  default:
  {
    return sf::Color(230, 230, 230);
  }
  }
}

Texture &WindowManager::getTextureOperator(string s)
{
  int c = toascii(s[0]);
  switch (c)
  {
  case 'v':
  case 'h':
  {
    return TextureFlyweight::getInstance().getTexture("symetrie");
  }
  case 'd':
  case 'a':
  {
    return TextureFlyweight::getInstance().getTexture("rotation");
  }
  case 'n':
  case 's':
  case 'e':
  case 'o':
  {
    return TextureFlyweight::getInstance().getTexture("deplacement");
  }
  default:
  {
    throw "Operator unkown";
  }
  }
}

Sprite &WindowManager::getOperatorSprite(sf::Sprite &sp, sf::Texture &texture_operator, std::string s, int i, int j)
{
  sp.setTexture(texture_operator);
  Vector2u textureSize = texture_operator.getSize();
  sp.setScale(static_cast<float>(TILE_SIZE) / textureSize.x,
              static_cast<float>(TILE_SIZE) / textureSize.y);
  sp.setPosition(Vector2f(MARGIN_LEFT + i * TILE_SIZE, MARGIN_TOP + j * TILE_SIZE));
  switch (s[0])
  {
  case 'a':
  {
    sp.setScale(-static_cast<float>(TILE_SIZE * 1.2) / textureSize.x,
                static_cast<float>(TILE_SIZE * 1.2) / textureSize.y);
    sp.setPosition(Vector2f(MARGIN_LEFT + (i + 1) * TILE_SIZE,
                            MARGIN_TOP + (j)*TILE_SIZE));
    return sp;
  }
  case 'n':
  {
    sp.setRotation(270);
    sp.setPosition(Vector2f(MARGIN_LEFT + i * TILE_SIZE, MARGIN_TOP + (j + 1) * TILE_SIZE));
    return sp;
  }
  case 'h':
  case 's':
  {
    sp.setRotation(90);
    sp.setPosition(Vector2f(MARGIN_LEFT + (i + 1) * TILE_SIZE, MARGIN_TOP + j * TILE_SIZE));
    return sp;
  }
  case 'o':
  {
    sp.setRotation(180);
    sp.setPosition(Vector2f(MARGIN_LEFT + (i + 1) * TILE_SIZE, MARGIN_TOP + (j + 1) * TILE_SIZE));
    return sp;
  }
  default:
  {
    return sp;
  }
  }
}

#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Drawable.hpp>
#include <iostream>
#include <vector>

#define MARGIN_LEFT 10
#define MARGIN_RIGHT 10
#define MARGIN_TOP 10
#define MARGIN_BOTTOM 10
#define TILE_SIZE 64
#define NB_COL 13
#define NB_LIGNE 13

class WindowManager{
private:
  sf::RenderWindow window;
  sf::RectangleShape centralPane{sf::Vector2f(NB_COL*TILE_SIZE,NB_LIGNE*TILE_SIZE)};
  std::vector<sf::Drawable*> scene_generale;
  std::vector<sf::Drawable*> scene_particuliere;


  void initCentralPane();
  void setUnblocked();
  void setOperateur();
  void setSoluce();
  void setPiece();
  
public:
  WindowManager();
  void fef();
  void setPlateau();
 
};


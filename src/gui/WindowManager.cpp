#include "./WindowManager.hpp"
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
    backPane(Vector2f(MARGIN_LEFT+MARGIN_RIGHT+(NB_COL * TILE_SIZE), MARGIN_TOP+MARGIN_BOTTOM+(NB_LIGNE * TILE_SIZE))),
    centralPane(Vector2f(NB_COL * TILE_SIZE, NB_LIGNE * TILE_SIZE)),
    scene_generale(),
    scene_particuliere(){
  //Appel pour ajouter creer les differentes textures et images necessaire a l'affichages (une seul fois appeler et creer par objet)
  initTexturesAndImages();
  initCentralPane();

}

//Ajoute le cadriallage de fond 
void WindowManager::initCentralPane() {
  backPane.setFillColor(Color(242,242,242));
  backPane.setPosition(0,0);
  centralPane.setPosition(MARGIN_LEFT,MARGIN_TOP);
  centralPane.setFillColor(Color(242,242,242));
  VertexArray* trame=  new VertexArray(Lines,(NB_COL+1+NB_LIGNE+1)*2); 
  // pour les lignes horizontales
  int n=0;
  for (int i = 0; i <= NB_LIGNE; i+=3){
    (*trame)[n++].position = Vector2f(MARGIN_LEFT, MARGIN_TOP + i * TILE_SIZE);
    (*trame)[n].color = Color::Black;
    (*trame)[n++].position = Vector2f(nbPix_x-MARGIN_RIGHT, MARGIN_TOP + i * TILE_SIZE);
  }
  // pour les verticales
  for (int i = 0; i <= NB_COL; i+=3){
    (*trame)[n++].position = Vector2f(MARGIN_LEFT + i * TILE_SIZE, MARGIN_TOP );
    (*trame)[n].color = Color::Black;
    (*trame)[n++].position = Vector2f(MARGIN_LEFT + i * TILE_SIZE, nbPix_y-MARGIN_BOTTOM);
  }
  scene_generale.push_back(&backPane);
  scene_generale.push_back(&centralPane);
  scene_generale.push_back(trame);
}

void WindowManager::setPlateau(string view) {
  int cpt = 0;
  int i = 0;
  int j = 0;
  char c = 'a';
  while ( (c = view[cpt])){
    if(c == '\n'){
      j += 1;
      i = -1;
      
    } else {
    
      Sprite* sprite=new Sprite;
      Texture* texture = charToTexture(c);
      if(texture != nullptr){
	
	sprite -> setTexture(*texture);
	Vector2u textureSize = texture->getSize();
	sprite->setScale(static_cast<float>(TILE_SIZE) / textureSize.x, 
			 static_cast<float>(TILE_SIZE) / textureSize.y);
	sprite->setPosition(centralPane.getPosition()+Vector2f(i*TILE_SIZE,j*TILE_SIZE));
	scene_particuliere.push_back(sprite);
      }
    }
    i+=1;
    cpt+=1;
  }
}

bool WindowManager::isWindowOpen() { return window.isOpen(); }

void WindowManager::cleanSceanParticuliere() {
  scene_particuliere.clear();
}


//TODO Change return to pair <enum ACTION,coordonée> with action be rollback ,TRIGGER , RETURN_MENU, HELP etc etc
pair<Coordonnee*, ACTIONS> WindowManager::mainLoop(){
  pair<Coordonnee*, ACTIONS> res {nullptr, NONE};
  int trig_x=-1, trig_y=-1;
  Vector2i mousePos = Mouse::getPosition(window);
  Vector2f mouseWorldPos = window.mapPixelToCoords(mousePos);
  string message = "Mouse Position: (" + to_string(int(mouseWorldPos.x)) + ", " +
    to_string(int(mouseWorldPos.y)) + ")";
  if (centralPane.getGlobalBounds().contains(mouseWorldPos)) {
    Vector2f topLeft = centralPane.getPosition();
    trig_x=(mouseWorldPos.x - topLeft.x)/ TILE_SIZE;
    trig_y=(mouseWorldPos.y - topLeft.y)/ TILE_SIZE;
    message += " case :" + to_string(trig_x) + " ; " + to_string(trig_y);
  }
    
  Event event;
  while (window.pollEvent(event)) {
    if (event.type == Event::Closed || 
	(event.type == Event::KeyPressed && event.key.code == Keyboard::Escape)
	)
      window.close();
    if (event.type == Event::MouseButtonPressed 
	&& event.mouseButton.button == Mouse::Left 
	&& centralPane.getGlobalBounds().contains(mouseWorldPos)) {
      res.first = new Coordonnee{trig_x, trig_y};
      res.second = TRIGGER;
    }
  }
        	
  window.clear();
  window.setView(window.getDefaultView());

  // les affichages
  for (Drawable * x:scene_generale) window.draw(*x);
  for (Drawable * x:scene_particuliere) window.draw(*x);
  window.display();
  
  return res;
}

//Fonctions qui permette de recupere des textures et de les initialisé

Texture* WindowManager::charToTexture(char c){
  TextureManager textureManager = TextureManager::getInstance();
  switch (c) {
  case '0':  {
    Texture* texture = textureManager.getTexture("RED");
    if(texture == nullptr){
      textureManager.loadTexture("RED", Color::Red);
      texture = textureManager.getTexture("RED");
    }
    return texture;
  }
  case '1':  {
    Texture* texture = textureManager.getTexture("BLUE");
    if(texture == nullptr){
      textureManager.loadTexture("BLUE",Color::Blue);
      texture = textureManager.getTexture("BLUE");
    }
    return texture;
  }
  case '2':  {
    Texture* texture = textureManager.getTexture("GREEN");
    if(texture == nullptr){
      textureManager.loadTexture("GREEN",Color::Green);
      texture = textureManager.getTexture("GREEN");
    }
    return texture;
  }
  case '3':  {
    Texture* texture = textureManager.getTexture("YELLOW");
    if(texture == nullptr){
      textureManager.loadTexture("YELLOW", Color::Yellow);
      texture = textureManager.getTexture("YELLOW");
    }
    return texture;
  }
  case '4':  {
    Texture* texture = textureManager.getTexture("ORA");
    if(texture == nullptr){
      textureManager.loadTexture("ORA",Color(255, 165, 0));
      texture = textureManager.getTexture("ORA");
    }
    return texture;
  }
  case '5':  {
    Texture* texture = textureManager.getTexture("PINK");
    if(texture == nullptr){
      textureManager.loadTexture("PINK",Color(255, 192, 203));
      texture = textureManager.getTexture("PINK");
    }
    return texture;
  }
  case '6':  {
    Texture* texture = textureManager.getTexture("BRO");
    if(texture == nullptr){
      textureManager.loadTexture("BRO", Color(139, 69, 19));
      texture = textureManager.getTexture("BRO");
    }
    return texture;
  } 
  case 'r':  {
    Texture* texture = textureManager.getTexture("RED_V");
    if(texture == nullptr){
      textureManager.loadTexture("RED_V", Color(255, 0, 0, V_OPACITY));
      texture = textureManager.getTexture("RED_V");
    }
    return texture;
  }
  case 'b':  {
    Texture* texture = textureManager.getTexture("BLUE_V");
    if(texture == nullptr){
      textureManager.loadTexture("BLUE_V", Color(0, 0, 255, V_OPACITY));
      texture = textureManager.getTexture("BLUE_V");
    }
    return texture;
  }
  case 'g':  {
    Texture* texture = textureManager.getTexture("GREEN_V");
    if(texture == nullptr){
      textureManager.loadTexture("GREEN_V", Color(0, 255, 0, V_OPACITY));
      texture = textureManager.getTexture("GREEN_V");
    }
    return texture;
  }
  case 'f':  {
    Texture* texture = textureManager.getTexture("YELLOW_V");
    if(texture == nullptr){
      textureManager.loadTexture("YELLOW_V", Color(255, 255, 0, V_OPACITY));
      texture = textureManager.getTexture("YELLOW_V");
    }
    return texture;
  }
  case 'p':  {
    Texture* texture = textureManager.getTexture("ORA_V");
    if(texture == nullptr){
      textureManager.loadTexture("ORA_V", Color(255, 165, 0, V_OPACITY));
      texture = textureManager.getTexture("ORA_V");
    }
    return texture;
  }
  case 'm':  {
    Texture* texture = textureManager.getTexture("PINK_V");
    if(texture == nullptr){
      textureManager.loadTexture("PINK_V",Color(255, 192, 203, V_OPACITY + 25));
      texture = textureManager.getTexture("PINK_V");
    }
    return texture;
  }
  case 'y':  {
    Texture* texture = textureManager.getTexture("BRO_V");
    if(texture == nullptr){
      textureManager.loadTexture("BRO_V", Color(139, 69, 19, V_OPACITY));
      texture = textureManager.getTexture("BRO_V");
    }
    return texture;
  }
  case '-':  return nullptr;
  case '*':  {
    Texture* texture = textureManager.getTexture("FOND");
    if(texture == nullptr){
      textureManager.loadTexture("FOND", Color(142, 142, 142));
      texture = textureManager.getTexture("FOND");
    }
    return texture;
  }
  default:   return nullptr; //TODO pour les op reflechire
  }
}

void WindowManager::initTexturesAndImages(){
  // Référence au singleton TextureManager
  TextureManager& textureManager = TextureManager::getInstance();

  // Chargement des textures dans le TextureManager
  textureManager.loadTexture("TRANSPARENT", Color::Transparent);
}

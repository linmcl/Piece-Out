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
  : scene_generale(), scene_particuliere(),
    centralPane(Vector2f(NB_COL * TILE_SIZE, NB_LIGNE * TILE_SIZE)),
    window(VideoMode{x, y}, title) {
  //Appel pour ajouter creer les differentes textures et images necessaire a l'affichages (une seul fois appeler et creer par objet)
  initTexturesAndImages();
    initCentralPane();

}


void WindowManager::initCentralPane() {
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
    }
    
    Sprite* sprite=new Sprite;
    Texture* texture = charToTexture(c);
    if(texture != nullptr){
      
      sprite -> setTexture(*texture);
      Vector2u textureSize = texture->getSize();
      sprite->setScale(static_cast<float>(TILE_SIZE) / textureSize.x, 
		       static_cast<float>(TILE_SIZE) / textureSize.y);
      sprite->setPosition(centralPane.getPosition()+Vector2f(i*TILE_SIZE,j*TILE_SIZE));
      auto t = centralPane.getPosition()+Vector2f(i*TILE_SIZE,j*TILE_SIZE);
      scene_particuliere.push_back(sprite);
    }
    i+=1;
    cpt+=1;
  }
}

bool WindowManager::isWindowOpen() { return window.isOpen(); }

void WindowManager::cleanSceanParticuliere() {
  scene_particuliere.clear();
}

Coordonnee* WindowManager::mainLoop(){
  Coordonnee* click = nullptr;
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

      
      cout<< "avant " << scene_particuliere.size() <<endl;
      //setPlateau(view);
      cout<< "cliquer en x " << (trig_x*TILE_SIZE) << endl;
      cout<< "cliquer en y " << (trig_y*TILE_SIZE) << endl;
       click = new Coordonnee{trig_x, trig_y}; 
      cout<<  "apres " << scene_particuliere.size() <<endl;
    
      cout << "trigger " << trig_x << " " << trig_y << endl;
	
    }
  }
        	
  window.clear();
  window.setView(window.getDefaultView());

  // les affichages
  for (Drawable * x:scene_generale) window.draw(*x);
  for (Drawable * x:scene_particuliere) window.draw(*x);
  window.display();
  
  return click;
}

void WindowManager::fef(string view){
  // Opérations graphiques générales
  while (window.isOpen()) {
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
    setPlateau(view);
    
    Event event;
    while (window.pollEvent(event)) {
      if (event.type == Event::Closed || 
	  (event.type == Event::KeyPressed && event.key.code == Keyboard::Escape)
	  )
	window.close();
      if (event.type == Event::MouseButtonPressed 
	  && event.mouseButton.button == Mouse::Left 
	  && centralPane.getGlobalBounds().contains(mouseWorldPos)) {

	
	cout<< "avant " << scene_particuliere.size() <<endl;
	//setPlateau(view);
	cout<< "cliquer en x " << (trig_x*TILE_SIZE) << endl;
	cout<< "cliquer en y " << (trig_y*TILE_SIZE) << endl;
	
	cout<<  "apres " << scene_particuliere.size() <<endl;
    
	cout << "trigger " << trig_x << " " << trig_y << endl;
	
      }
    }
        	
    window.clear();
    window.setView(window.getDefaultView());

    // les affichages
    for (Drawable * x:scene_generale) window.draw(*x);
    for (Drawable * x:scene_particuliere) window.draw(*x);
    scene_particuliere.clear();
    window.display();
  }
  
};



//Fonctions qui permette de recupere des textures et de les initialisé

Texture* WindowManager::charToTexture(char c){
  switch (c) {
  case '0':  return &t_RED;
  case '1':  return &t_BLUE;
  case '2':  return &t_GREEN;
  case '3':  return &t_ORA;
  case '4':  return &t_PINK;
  case '5':  return &t_BRO;
  case '6':  return &t_YELLOW; 
    //case '&':  return &t_RED_V;
    case '&':  return &t_BLUE_V;
    //case '&':  return &t_GREEN_V;
    //case '&':  return &t_ORA_V;
    //case '&':  return &t_PINK_V;
    //case '&':  return &t_BRO_V;
    //case '&':  return &t_YELLOW_V;
  case '-':  return nullptr;
  case '*':  return &t_FOND;
  default:   return &t_GREEN_V; //TODO pour les op reflechire
  }
}

void WindowManager::initTexturesAndImages(){
  if(!textureInit){

    i_RED.create(TILE_SIZE, TILE_SIZE, sf::Color::Red);
    i_BLUE.create(TILE_SIZE, TILE_SIZE, sf::Color::Blue);
    i_GREEN.create(TILE_SIZE, TILE_SIZE, sf::Color::Green);
    i_YELLOW.create(TILE_SIZE, TILE_SIZE, sf::Color::Yellow);
    i_ORA.create(TILE_SIZE, TILE_SIZE, sf::Color(255, 165, 0));  
    i_PINK.create(TILE_SIZE, TILE_SIZE, sf::Color(255, 192, 203));
    i_BRO.create(TILE_SIZE, TILE_SIZE, sf::Color(139, 69, 19));
  
    i_FOND.create(TILE_SIZE, TILE_SIZE, sf::Color(142,142,142));
    i_TRANSPARENT.create(TILE_SIZE, TILE_SIZE, sf::Color::Transparent);
    
    i_RED_V.create(TILE_SIZE, TILE_SIZE, sf::Color(255, 0, 0, V_OPACITY)); // Rouge, 50% d'opacité
    i_BLUE_V.create(TILE_SIZE, TILE_SIZE, sf::Color(0, 0, 255, V_OPACITY)); // Bleu, 50% d'opacité
    i_GREEN_V.create(TILE_SIZE, TILE_SIZE, sf::Color(0, 255, 0, V_OPACITY)); // Vert, 50% d'opacité
    i_YELLOW_V.create(TILE_SIZE, TILE_SIZE, sf::Color(255, 255, 0, V_OPACITY)); // Jaune, 50% d'opacité
    i_ORA_V.create(TILE_SIZE, TILE_SIZE, sf::Color(255, 165, 0, V_OPACITY)); // Orange, 50% d'opacité
    i_PINK_V.create(TILE_SIZE, TILE_SIZE, sf::Color(255, 192, 203, V_OPACITY)); // Rose, 50% d'opacité
    i_BRO_V.create(TILE_SIZE, TILE_SIZE, sf::Color(139, 69, 19, V_OPACITY)); // Marron, 50% d'opacité
  

    // Chargement des textures à partir des images
    if (!t_RED.loadFromImage(i_RED)) {
      std::cerr << "Erreur lors du chargement de la texture RED" << std::endl;
      return;
    }
    if (!t_BLUE.loadFromImage(i_BLUE)) {
      std::cerr << "Erreur lors du chargement de la texture BLUE" << std::endl;
      return;
    }
    if (!t_GREEN.loadFromImage(i_GREEN)) {
      std::cerr << "Erreur lors du chargement de la texture GREEN" << std::endl;
      return;
    }
    if (!t_YELLOW.loadFromImage(i_YELLOW)) {
      std::cerr << "Erreur lors du chargement de la texture YELLOW" << std::endl;
      return;
    }
    if (!t_ORA.loadFromImage(i_ORA)) {
      std::cerr << "Erreur lors du chargement de la texture ORA" << std::endl;
      return;
    }
    if (!t_PINK.loadFromImage(i_PINK)) {
      std::cerr << "Erreur lors du chargement de la texture PINK" << std::endl;
      return;
    }
    if (!t_BRO.loadFromImage(i_BRO)) {
      std::cerr << "Erreur lors du chargement de la texture BRO" << std::endl;
      return;
    }
    if (!t_FOND.loadFromImage(i_FOND)) {
      std::cerr << "Erreur lors du chargement de la texture BLACK" << std::endl;
      return;
    }
    if (!t_TRANSPARENT.loadFromImage(i_TRANSPARENT)) {
      std::cerr << "Erreur lors du chargement de la texture TRANSPARENT" << std::endl;
      return;
    }

    // Chargement des textures semi-transparentes
    if (!t_RED_V.loadFromImage(i_RED_V)) {
      std::cerr << "Erreur lors du chargement de la texture RED_V" << std::endl;
      return;
    }
    if (!t_BLUE_V.loadFromImage(i_BLUE_V)) {
      std::cerr << "Erreur lors du chargement de la texture BLUE_V" << std::endl;
      return;
    }
    if (!t_GREEN_V.loadFromImage(i_GREEN_V)) {
      std::cerr << "Erreur lors du chargement de la texture GREEN_V" << std::endl;
      return;
    }
    if (!t_YELLOW_V.loadFromImage(i_YELLOW_V)) {
      std::cerr << "Erreur lors du chargement de la texture YELLOW_V" << std::endl;
      return;
    }
    if (!t_ORA_V.loadFromImage(i_ORA_V)) {
      std::cerr << "Erreur lors du chargement de la texture ORA_V" << std::endl;
      return;
    }
    if (!t_PINK_V.loadFromImage(i_PINK_V)) {
      std::cerr << "Erreur lors du chargement de la texture PINK_V" << std::endl;
      return;
    }
    if (!t_BRO_V.loadFromImage(i_BRO_V)) {
      std::cerr << "Erreur lors du chargement de la texture BRO_V" << std::endl;
      return;
    }
    textureInit = !textureInit;
  }
}

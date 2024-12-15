#include "./WindowManager.hpp"
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/VertexArray.hpp>



using namespace sf;
using namespace std;

unsigned int nbPix_x=MARGIN_LEFT+MARGIN_RIGHT+NB_COL*TILE_SIZE;
unsigned int nbPix_y=MARGIN_TOP+MARGIN_BOTTOM+NB_LIGNE*TILE_SIZE;


WindowManager::WindowManager()
    : scene_generale(), scene_particuliere(),
      centralPane(Vector2f(NB_COL * TILE_SIZE, NB_LIGNE * TILE_SIZE)) {}


void WindowManager::initCentralPane() {
  centralPane.setPosition(MARGIN_LEFT,MARGIN_TOP);
  centralPane.setFillColor(Color::White);
  VertexArray* trame=  new VertexArray(Lines,(NB_COL+1+NB_LIGNE+1)*2); 
  // pour les lignes horizontales
  int n=0;
  for (int i = 0; i <= NB_LIGNE; ++i){
    (*trame)[n++].position = Vector2f(MARGIN_LEFT, MARGIN_TOP + i * TILE_SIZE);
    (*trame)[n].color = Color::Black;
    (*trame)[n++].position = Vector2f(nbPix_x-MARGIN_RIGHT, MARGIN_TOP + i * TILE_SIZE);
  }
  // pour les verticales
  for (int i = 0; i <= NB_COL; ++i){
    (*trame)[n++].position = Vector2f(MARGIN_LEFT + i * TILE_SIZE, MARGIN_TOP );
    (*trame)[n].color = Color::Black;
    (*trame)[n++].position = Vector2f(MARGIN_LEFT + i * TILE_SIZE, nbPix_y-MARGIN_BOTTOM);
  }
  scene_generale.push_back(&centralPane);
  scene_generale.push_back(trame);
}

void WindowManager::setPlateau() {
  
}


void WindowManager::setUnblocked() {}

void WindowManager::setOperateur() {}

void WindowManager::setSoluce() {}

void WindowManager::setPiece() {}


void WindowManager::fef(){
  initCentralPane();
  
  

  
        // on place ici la définition d'une texture rouge, probablement qu'il y a mieux à faire (flightweight ? map ?)
  Image image;
    image.create(TILE_SIZE, TILE_SIZE, sf::Color::Red);
  Texture texture_rouge;
  if (!texture_rouge.loadFromImage(image)) {
    cerr << "Erreur lors du chargement de l'image" << endl;
    return;
  }
  // Opérations graphiques générales
  RenderWindow window{ VideoMode{nbPix_x,nbPix_y},"Piece Out" };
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
                
    Event event;
    while (window.pollEvent(event)) {
      if (event.type == Event::Closed || 
	  (event.type == Event::KeyPressed && event.key.code == Keyboard::Escape)
	  )
	window.close();
      if (event.type == Event::MouseButtonPressed 
	  && event.mouseButton.button == Mouse::Left 
	  && centralPane.getGlobalBounds().contains(mouseWorldPos)) {
			
	cout << "trigger " << trig_x << " " << trig_y << endl;
	// création d'un sprite pour afficher une case d'exemple
	Sprite* sprite=new Sprite;
	sprite -> setTexture(texture_rouge);
	sprite->setColor(Color::Yellow);
	Vector2u textureSize = texture_rouge.getSize();
	sprite->setScale(static_cast<float>(TILE_SIZE) / textureSize.x, 
			 static_cast<float>(TILE_SIZE) / textureSize.y);
	sprite->setPosition(centralPane.getPosition()+Vector2f(trig_x*TILE_SIZE,trig_y*TILE_SIZE)); 
	scene_particuliere.push_back(sprite);
      }
    }
        	
    window.clear();
    window.setView(window.getDefaultView());

    // les affichages
    for (Drawable * x:scene_generale) window.draw(*x);		
    for (Drawable * x:scene_particuliere) window.draw(*x);
		
    window.display();
  }
  // Remarquez que la destruction des objets n'est pas faites
  // et que dans ce code il ne suffit pas de détruire scene_generale et scene_particuliere car on y a ajouté des objets créés par new et d'autre déclarés dans un bloc... ce qui n'est pas malin.
};

#ifndef _TEXTUREFLWEIGHT
#define _TEXTUREFLWEIGHT

#include <SFML/Graphics.hpp>
#include <map>
#include <string>

#define PATH "src/gui/ressources/"
#define EXSTENSION ".png"

class TextureFlyweight {

private:
  std::map<std::string, sf::Texture> textures;
  
  TextureFlyweight() = default;

  void loadTextureFromFile(const std::string& key, const std::string& filePath);

  
public:
  static TextureFlyweight& getInstance();

  sf::Texture& getTexture(const std::string& filename);



};
#endif

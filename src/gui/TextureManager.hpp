#ifndef _TEXTUREMANAGER
#define _TEXTUREMANAGER

#include <SFML/Graphics.hpp>
#include <map>
#include <string>

class TextureManager {
private:
    std::map<std::string, sf::Texture> textures;
    /*map key:path avec path le chemin pour charger l'image correspondant a key*/
    std::map<std::string,std::string> load_path; 

public:
  TextureManager& getInstance();

  sf::Texture getTexture(const std::string& key);

  void loadTexture(const std::string& key, unsigned int width = 28, unsigned int height = 28);

  void loadTextureFromFile(const std::string& key, const std::string& filePath);
  void cleanAllLoadedTextures();
  
};

#endif

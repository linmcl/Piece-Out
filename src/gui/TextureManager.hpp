#ifndef _TEXTUREMANAGER
#define _TEXTUREMANAGER

#include <SFML/Graphics.hpp>
#include <map>
#include <string>

class TextureManager {
private:
    static std::map<std::string, sf::Texture*> textures;

public:
  static TextureManager& getInstance();

  static sf::Texture* getTexture(const std::string& key);

  static void loadTexture(const std::string& key, const sf::Color& color, unsigned int width = 28, unsigned int height = 28);

  static void loadTextureFromFile(const std::string& key, const std::string& filePath);
  static void cleanAllLoadedTextures();
  
};

#endif

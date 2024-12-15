#ifndef _TEXTUREMANAGER
#define _TEXTUREMANAGER

#include <SFML/Graphics.hpp>
#include <map>
#include <string>

class TextureManager {
private:
    std::map<std::string, sf::Texture*> textures;
    std::map<std::string, sf::Image> images;

public:
  static TextureManager& getInstance();

  sf::Texture* getTexture(const std::string& key);

  void loadTexture(const std::string& key, const sf::Color& color, unsigned int width = 28, unsigned int height = 28);

  void loadTextureFromFile(const std::string& key, const std::string& filePath);
};

#endif

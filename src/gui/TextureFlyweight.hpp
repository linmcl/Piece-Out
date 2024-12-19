#ifndef _TEXTUREFLYWEIGHT
#define _TEXTUREFLYWEIGHT

#include <SFML/Graphics.hpp>
#include <map>
#include <string>

#define TEXTURE_PATH "src/gui/resources/images/"
#define TEXTURE_EXTENSION ".png"

class TextureFlyweight
{

private:
  std::map<std::string, sf::Texture> textures;

  TextureFlyweight() = default;

  void loadTextureFromFile(const std::string &key, const std::string &filePath);

public:
  static TextureFlyweight &getInstance();

  sf::Texture &getTexture(const std::string &filename);
};
#endif

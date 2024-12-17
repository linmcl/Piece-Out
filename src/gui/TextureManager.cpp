#include "TextureManager.hpp"
#include "WindowManager.hpp"
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <string>

TextureManager &TextureManager::getInstance()
{
  static TextureManager instance; // Single instance created on first use
  return instance;
}

/* recupere la texture quoi qu'il arrive */
sf::Texture TextureManager::getTexture(const std::string &key)
{
  // Check if the texture exists in the map
  auto it = textures.find(key);
  if (it != textures.end())
  {
    return it->second; // Return pointer to the texture
  }
  else
  {
    loadTexture(key);
    auto it = textures.find(key);
    if (it != textures.end())
    {
      return it->second; // Return pointer to the texture
    }
    throw "Error Image Not Found\n";
  }
}

void TextureManager::loadTexture(const std::string &key, unsigned int width, unsigned int height)
{
  // Create a texture and load it from the given image

  // TODO
}

void TextureManager::loadTextureFromFile(const std::string &key, const std::string &filePath)
{
  // Create a texture and load it from the given file path
  sf::Texture texture;
  if (texture.loadFromFile(filePath))
  {
    textures[key] = texture; // Add the texture to the map
  }
}

void TextureManager::cleanAllLoadedTextures()
{
  //  for (std::pair<std::string, sf::Texture > t : textures)
  //{
  // delete t.second;
  // }
}

#include "TextureFlyweight.hpp"
#include "WindowManager.hpp"
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <iostream>
#include <ostream>
#include <string>

TextureFlyweight &TextureFlyweight::getInstance()
{
  static TextureFlyweight instance;
  return instance;
}

sf::Texture& TextureFlyweight::getTexture(const std::string& key) {
  // Check if the texture exists in the map
  auto it = TextureFlyweight::textures.find(key);
  if (it != textures.end()) {
    return it->second; // Return reference to the texture
  } else {
    //the texture what not find will try to load with an image
    loadTextureFromFile(key, TEXTURE_PATH + key + TEXTURE_EXTENSION);
    auto it = TextureFlyweight::textures.find(key);
    if (it != textures.end()) {
      return it->second; // Return reference to the texture
    }else {
      throw std::invalid_argument("Error loading the new texture");
    }
  }
}


void TextureFlyweight::loadTextureFromFile(const std::string& key, const std::string& filePath) {
  // Create a texture and load it from the given file path
  sf::Texture texture;
  if (texture.loadFromFile(filePath)) {
    textures[key] = std::move(texture); // Add the texture to the map
  }
}


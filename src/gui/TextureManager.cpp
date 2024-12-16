#include "TextureManager.hpp"
#include "WindowManager.hpp"
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <string>

std::map<std::string, sf::Texture*> TextureManager::textures;


TextureManager& TextureManager::getInstance() {
  static TextureManager instance; // Single instance created on first use
  return instance;
}

sf::Texture* TextureManager::getTexture(const std::string& key) {
  // Check if the texture exists in the map
  auto it = TextureManager::textures.find(key);
  if (it != textures.end()) {
    return it->second; // Return pointer to the texture
  }
  return nullptr; // Return null if the texture is not found
}

void TextureManager::loadTexture(const std::string& key, const sf::Color& color, unsigned int width, unsigned int height) {
  // Create a texture and load it from the given image
  sf::Image image;
  image.create(width, height, color);
  sf::Texture* texture = new sf::Texture;
  if (texture->loadFromImage(image)) {
    textures[key] = std::move(texture); // Add the texture to the map
  }
}

void TextureManager::loadTextureFromFile(const std::string& key, const std::string& filePath) {
  // Create a texture and load it from the given file path
  sf::Texture texture;
  if (texture.loadFromFile(filePath)) {
    textures[key] = std::move(&texture); // Add the texture to the map
  }
}

void TextureManager::cleanAllLoadedTextures(){
  for (std::pair<std::string, sf::Texture*> t: textures){
    delete t.second;
  }
}

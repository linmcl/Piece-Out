#include "FontFlyweight.hpp"

FontFlyweight &FontFlyweight::getInstance()
{
    static FontFlyweight instance;
    return instance;
}

sf::Font &FontFlyweight::getFont(const std::string &filename)
{
    if (textures.find(filename) == textures.end())
    {
        textures[filename] = sf::Font{};
        if (!textures[filename].loadFromFile(FONT_PATH+filename))
        {
	  throw std::invalid_argument("Erreur Font inexistante dans src/gui/ressources/fonts/");
        }
    }
    return textures[filename];
}

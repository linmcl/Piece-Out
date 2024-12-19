#include "FontFlyweight.hpp"

FontFlyweight &FontFlyweight::getInstance()
{
    static FontFlyweight instance;
    return instance;
}

sf::Font &FontFlyweight::getFont(const std::string &filepath)
{
    if (textures.find(filepath) == textures.end())
    {
        textures[filepath] = sf::Font{};
        if (!textures[filepath].loadFromFile(filepath))
        {
            throw "Erreur Font inexistante dans src/gui/ressources/fonts/";
        }
    }
    return textures[filepath];
}

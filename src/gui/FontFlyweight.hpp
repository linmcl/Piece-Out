#ifndef _FONTFLYWEIGHT
#define _FONTFLYWEIGHT

#include <SFML/Graphics.hpp>
#include <iostream>
class FontFlyweight
{
private:
    FontFlyweight() = default;
    std::map<std::string, sf::Font> textures;

public:
    static FontFlyweight &getInstance();

    sf::Font &getFont(const std::string &filepath);
};

#endif
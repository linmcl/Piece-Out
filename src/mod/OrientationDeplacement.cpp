#include "OrientationDeplacement.hpp"
#include <iostream>


std::string to_string_orientationDeplacement(OrientationDeplacement o ){
    switch (o)
    {
    case NORTH:
        return "NORTH";
        break;
    case SOUTH:
        return "SOUTH";
        break;
    case EAST:
        return "est";
        break;
    default:
        return "ouest";
        break;
    }
}
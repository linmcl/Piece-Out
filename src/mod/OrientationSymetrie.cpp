#include "OrientationSymetrie.hpp"
#include <iostream>


std::string to_string_orientationSymetrie(OrientationSymetrie e ){
    switch (e)
    {
    case VERTICAL:
        return "verticale";
        break;
    default:
        return "horizontale";
        break;
    }
} ; 

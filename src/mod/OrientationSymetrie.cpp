#include "OrientationSymetrie.hpp"
#include <iostream>


std::string to_string_orientationSymetrie(OrientationSymetrie e ){
    switch (e)
    {
    case VERTICALE:
        return "verticale";
        break;
    default:
        return "horizontale";
        break;
    }
} ; 

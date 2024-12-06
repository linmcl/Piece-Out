#include "OrientationRotation.hpp"
#include <iostream>


std::string to_string_orientationRotation(OrientationRotation o){
    switch (o)
    {
    case HORAIRE:
        return "horaire";
        break;
    
    default:
        return "antihoraire";
        break;
    }
}
#include "OrientationDeplacement.hpp"
#include <iostream>


std::string to_string_orientationDeplacement(OrientationDeplacement o ){
    switch (o)
    {
    case NORD:
        return "nord";
        break;
    case SUD:
        return "sud";
        break;
    case EST:
        return "est";
        break;
    default:
        return "ouest";
        break;
    }
}
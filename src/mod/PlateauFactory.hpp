#ifndef _PLATEAUFACTORY
#define _PLATEAUFACTORY
#include "Plateau.hpp"

class PlateauFactory
{
private:
    /* data */
public:

    static Plateau* createPlateau(int);

    static Plateau* createPlateau1();
    static Plateau* createPlateau2();

};


#endif
#ifndef _PLATEAUFACTORY
#define _PLATEAUFACTORY
#include "Plateau.hpp"

class PlateauFactory
{
private:
    /* data */
public:
    static Plateau *createPlateau(const int);

private:
    static Plateau *createPlateau1();
    static Plateau *createPlateau2();
    static Plateau *createPlateau3();
    static Plateau* createPlateau4();
    static Plateau* createPlateau5();
    static Plateau* createPlateau6();
};

#endif

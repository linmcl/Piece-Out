#ifndef _JEU
#define _JEU 
#include "Plateau.hpp"
#include "Coordonnee.hpp"


class Jeu
{
private:
    Plateau& board;
    std::vector<std::vector<Piece*>>  history;  

public:

/* fonctions d'initialisation */
    Jeu(Plateau&);
    ~Jeu();     

    bool trigger(const Coordonnee&) ; 

};



#endif



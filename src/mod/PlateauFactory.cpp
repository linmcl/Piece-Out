
#include "PlateauFactory.hpp"
#include "PlateauBuilder.hpp"
#include "PieceBuilder.hpp"
#include <iostream>



Plateau* PlateauFactory::createPlateau(int id){
    switch (id)
    {
    case 1 :
        return createPlateau1();
        break;
    default:
    return nullptr;
        break;
    }
};

Plateau* PlateauFactory::createPlateau1(){

    PlateauBuilder bb{} ; 
    bb.setUnblockAllFalse()
    .setRowUnblocked({0,11},true)
    .setUnblocked({19,11},false)
    .setUnblocked({22,11},false);

    PieceBuilder pb{};
    pb.addOperateurDeplacement(EST,{2,10})
    .addOperateurDeplacement(OUEST,{0,10});
    
    Piece *p1{pb.build()};

    Piece* p1sol{p1->clone()};
    p1sol->trigger({2,10});
    p1sol->trigger({5,10});
    p1sol->trigger({8,10});
    p1sol->trigger({11,10});
    p1sol->trigger({14,10});

    bb.addPiece(p1);
    bb.addSoluce(p1sol);
    Plateau *res{bb.build()};

    return res;
}


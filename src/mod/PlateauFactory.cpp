
#include "PlateauFactory.hpp"
#include "PlateauBuilder.hpp"
#include "PieceBuilder.hpp"
#include <iostream>

Plateau *PlateauFactory::createPlateau(int id)
{
    switch (id)
    {
    case 1:
        return createPlateau1();
        break;
    case 2:
        return createPlateau2();
    default:
        return nullptr;
        break;
    }
};

Plateau *PlateauFactory::createPlateau1()
{

    PlateauBuilder bb{};
    bb.setUnblockAllFalse()
        .setRowUnblocked({0, 11}, true)
        .setUnblocked({19, 11}, false)
        .setUnblocked({22, 11}, false);

    PieceBuilder pb{};
    pb.addOperateurDeplacement(EST, {2, 10})
        .addOperateurDeplacement(OUEST, {0, 10});

    Piece *p1{pb.build()};

    Piece *p1sol{p1->clone()};
    p1sol->trigger({2, 10});
    p1sol->trigger({5, 10});
    p1sol->trigger({8, 10});
    p1sol->trigger({11, 10});
    p1sol->trigger({14, 10});

    bb.addPiece(p1);
    bb.addSoluce(p1sol);
    Plateau *res{bb.build()};

    return res;
}

Plateau *PlateauFactory::createPlateau2()
{
    PlateauBuilder bb{};
    bb.setUnblockAllFalse()
        .setUnblocked({1, 13}, true)
        .setUnblocked({4, 13}, true)
        .setUnblocked({7, 13}, true)
        .setUnblocked({10, 13}, true)
        .setUnblocked({13, 13}, true)
        .setUnblocked({7, 10}, true)
        .setUnblocked({10, 10}, true)
        .setUnblocked({13, 10}, true)
        .setUnblocked({7, 7}, true)
        .setUnblocked({10, 7}, true)
        .setUnblocked({13, 7}, true)
        .setUnblocked({10, 4}, true)
        .setUnblocked({10, 1}, true);

    PieceBuilder pb{};
    pb.addOperateurDeplacement(EST, {2, 13})
        .addOperateurDeplacement(OUEST, {0, 13})
        .addOperateurDeplacement(NORD,{1,12})
        .addOperateurDeplacement(SUD,{1,14})
        .setCouleurs(ROUGE);
    Piece *p1{pb.build()};

    PieceBuilder pb2{};
    pb2.addBlock({7,10})
    .addBlock({10,10})
    .addBlock({13,10})
    .addBlock({13,7})
    .addOperateurRotation(ANTIHORAIRE,{10,10})
    .setCouleurs(ROSE);
    Piece* p2{pb2.build()};

    Piece * p1sol(p1->clone());
    p1sol->trigger({2,13});
    p1sol->trigger({5,13});
    p1sol->trigger({8,13});
    p1sol->trigger({10,12});
    p1sol->trigger({10,9});
    p1sol->trigger({10,6});
    p1sol->trigger({10,3});


    bb.addPiece(p1);
    bb.addPiece(p2);
    bb.addSoluce(p1sol);
    Plateau *res{bb.build()};

    return res;
}
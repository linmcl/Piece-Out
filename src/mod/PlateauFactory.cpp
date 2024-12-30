
#include "PlateauFactory.hpp"
#include "Couleurs.hpp"
#include "OrientationDeplacement.hpp"
#include "OrientationRotation.hpp"
#include "OrientationSymetrie.hpp"
#include "Piece.hpp"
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
    case 3:
        return createPlateau3();
    case 4:
        return createPlateau4();
    case 5 :
      return createPlateau5();
    case 6 :
      return createPlateau6();
    default:
      throw std::invalid_argument("Invalid ID of board");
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
        .addOperateurDeplacement(OUEST, {0, 10})
        .setCouleur(ROUGE);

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
        .addOperateurDeplacement(NORD, {1, 12})
        .addOperateurDeplacement(SUD, {1, 14})
        .setCouleur(ROUGE);
    Piece *p1{pb.build()};

    PieceBuilder pb2{};
    pb2.addBlock({7, 10})
        .addBlock({10, 10})
        .addBlock({13, 10})
        .addBlock({13, 7})
        .addOperateurRotation(ANTIHORAIRE, {10, 10})
        .setCouleur(ROSE);
    Piece *p2{pb2.build()};

    Piece *p1sol(p1->clone());
    p1sol->trigger({2, 13});
    p1sol->trigger({5, 13});
    p1sol->trigger({8, 13});
    p1sol->trigger({10, 12});
    p1sol->trigger({10, 9});
    p1sol->trigger({10, 6});
    p1sol->trigger({10, 3});

    bb.addPiece(p1);
    bb.addPiece(p2);
    bb.addSoluce(p1sol);
    Plateau *res{bb.build()};

    return res;
}

Plateau *PlateauFactory::createPlateau3()
{
    PlateauBuilder bb{};
    bb.setUnblockAllFalse()
        .setColUnblocked({10, 0}, true)
        .setUnblocked({7, 7}, true)
        .setUnblocked({13, 7}, true)
        .setUnblocked({7, 10}, true)
        .setUnblocked({13, 10}, true)
        .setUnblocked({13, 13}, true);

    PieceBuilder pb1{};
    pb1.addOperateurDeplacement(OUEST, {9, 19})
        .addOperateurDeplacement(EST, {11, 19})
        .addOperateurDeplacement(SUD, {10, 20})
        .addOperateurDeplacement(NORD, {10, 18})
        .setCouleur(ROSE);
    Piece *p1{pb1.build()};

    PieceBuilder pb2{};
    pb2.addOperateurRotation(ANTIHORAIRE, {10, 10})
        .addOperateurDeplacement(OUEST, {7, 10})
        .addOperateurDeplacement(EST, {13, 10})
        .addBlock({13, 7})
        .setCouleur(VERT);
    Piece *p2{pb2.build()};

    Piece *p1sol{p1->clone()};
    p1sol->trigger({10, 18});
    p1sol->trigger({10, 15});
    p1sol->trigger({10, 12});
    p1sol->trigger({10, 9});
    p1sol->trigger({10, 6});
    p1sol->trigger({10, 3});

    bb.addPiece(p1)
        .addPiece(p2)
        .addSoluce(p1sol);
    Plateau *res{bb.build()};
    return res;
}

Plateau *PlateauFactory::createPlateau4()
{

    PlateauBuilder bb{};
    bb.setUnblockAllFalse()
        .setUnblocked({{4, 1}, {10, 1}, {13, 1}}, true)
        .setUnblocked({{1, 4}, {4, 4}, {7, 4}, {10, 4}, {13, 4}, {16, 4}}, true)
        .setUnblocked({{1, 7}, {4, 7}, {10, 7}, {13, 7}, {16, 7}}, true)
        .setUnblocked({{1, 10}, {4, 10}, {7, 10}, {10, 10}, {13, 10}, {16, 10}}, true)
        .setUnblocked({{1, 13}, {4, 13}, {7, 13}, {10, 13}, {13, 13}, {16, 13}}, true)
        .setUnblocked({{4, 16}, {7, 16}, {10, 16}, {13, 16}, {16, 16}}, true)
        .setUnblocked({{1, 19}, {4, 19}, {7, 19}, {10, 19}}, true);

    PieceBuilder pb1{};
    pb1.addOperateurDeplacement(NORD, {13, 4})
        .addOperateurDeplacement(SUD, {13, 10})
        .addOperateurRotation(ANTIHORAIRE, {13, 7})
        .addBlock({4, 4})
        .setCouleur(ROUGE);
    Piece *p1{pb1.build()};

    PieceBuilder pb2{};
    pb2.addBlock({4, 13})

        .addOperateurDeplacement(NORD, {7, 10})
        .addOperateurDeplacement(SUD, {7, 16})
        .addOperateurRotation(HORAIRE, {7, 13})
        .setCouleur(VERT);
    Piece *p2{pb2.build()};

    PieceBuilder pb3{};
    pb3.addBlock({13, 16})
        .addBlock({16, 16})
        .addOperateurSymetrie(HORIZONTALE, {16, 13})
        .addBlock({16, 10})
        .setCouleur(BLEU);
    Piece *p3{pb3.build()};

    Piece *p1sol{p1->clone()};
    p1sol->trigger({13, 7});
    p1sol->trigger({10, 7});
    p1sol->trigger({10, 7});
    p1sol->trigger({10, 7});
    p1sol->trigger({10, 7});

    bb.addPiece(p1);
    bb.addPiece(p2);
    bb.addPiece(p3);
    bb.addSoluce(p1sol);
    Plateau *res{bb.build()};
    return res;
}


Plateau *PlateauFactory::createPlateau5()
{
  
   PlateauBuilder bb{};
   bb.setUnblockAllFalse()
       .setColUnblocked({9, 5}, true)
       .setColUnblocked({12, 5}, true)
       .setColUnblocked({6, 5}, true)
       .setRowUnblocked({3, 14}, true)
       .setRowUnblocked({3, 11}, true)
       .setRowUnblocked({3, 15}, false)
       .setRowUnblocked({3, 18}, false)
       .setRowUnblocked({3, 21}, false)
     .setUnblocked({1, 10}, false)
     .setUnblocked({1, 12}, false)
       .setUnblocked({22, 11}, false)
       .setUnblocked({8, 0}, false)
     .setUnblocked({25, 11}, false)
     .setUnblocked({19, 11}, false)
     .setUnblocked({16, 11}, false)
     .setUnblocked({22, 14}, false)
     .setUnblocked({25, 14}, false)
     .setUnblocked({19, 14}, false)
     .setUnblocked({16, 14}, false);
   
    PieceBuilder pb{};
    pb.addOperateurDeplacement(SUD, {13, 14})
      .addOperateurDeplacement(NORD, {13, 12})
        .setCouleur(ROUGE);

    PieceBuilder pb2{};
    pb2.addOperateurDeplacement(OUEST, {9, 10})
      .addOperateurDeplacement(EST, {14, 10})
      .addBlock({13, 7}).addBlock({10,13})
        .setCouleur(BLEU);

    PieceBuilder pb3{};
    pb3.addBlock({10,7}).addBlock({13,4}).addBlock({10,1})
      .addOperateurRotation(ANTIHORAIRE, {10,4}).setCouleur(VERT);

    Piece *p1{pb.build()};
    Piece *p2{pb2.build()};
    Piece *p3{pb3.build()};
    
    Piece *p1sol{p1->clone()};
    p1sol->trigger({13, 12});
    p1sol->trigger({13, 9});
    p1sol->trigger({13, 6});
    p1sol->trigger({13, 3});
    
    bb.addPiece(p1);
    bb.addPiece(p2);
    bb.addPiece(p3);
    bb.addSoluce(p1sol);
    Plateau *res{bb.build()};

    return res;
}

Plateau *PlateauFactory::createPlateau6()
{
  
   PlateauBuilder bb{};
   bb.setUnblockAllFalse()
       .setUnblocked({22, 10}, true)
       .setUnblocked({19, 10}, true)
       .setUnblocked({16, 10}, true)
     
       .setUnblocked({10, 10}, true)
       .setUnblocked({13, 10 }, true)
     
       .setUnblocked({13, 7}, true)
       .setUnblocked({13, 13}, true)
       .setUnblocked({13, 19}, true)

     
       .setUnblocked({10, 16}, true)
       .setUnblocked({16, 16}, true)
     .setUnblocked({13, 16}, true)
     ;
   
    PieceBuilder pb{};
    pb.addOperateurSymetrie(HORIZONTALE,{22,10}).
      addOperateurRotation(ANTIHORAIRE, {19, 10})
      .addOperateurSymetrie(VERTICALE, {16,10})
      .setCouleur(VERT);

    Piece *p1{pb.build()};
    
    Piece *p1sol{p1->clone()};
    p1sol->trigger({16, 10});
    p1sol->trigger({13, 10});
    p1sol->trigger({13, 13});
    p1sol->trigger({13, 16});
    p1sol->trigger({10, 22});
    
    bb.addPiece(p1);
    bb.addSoluce(p1sol);
    Plateau *res{bb.build()};

    return res;
}

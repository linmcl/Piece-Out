
#include "BoardFactory.hpp"
#include "Color.hpp"
#include "OrientationDeplacement.hpp"
#include "OrientationRotation.hpp"
#include "OrientationSymetrie.hpp"
#include "Piece.hpp"
#include "BoardBuilder.hpp"
#include "PieceBuilder.hpp"
#include <iostream>

Board *BoardFactory::createBoard(int id)
{
    switch (id)
    {
    case 1:
        return createBoard1();
        break;
    case 2:
        return createBoard2();
    case 3:
        return createBoard3();
    case 4:
        return createBoard4();
    case 5 :
      return createBoard5();
    case 6 :
      return createBoard6();
    default:
      throw std::invalid_argument("Invalid ID of board");
      break;
    }
};

Board *BoardFactory::createBoard1()
{

    BoardBuilder bb{};
    bb.setUnblockAllFalse()
        .setRowUnblocked({0, 11}, true)
        .setUnblocked({19, 11}, false)
        .setUnblocked({22, 11}, false);

    PieceBuilder pb{};
    pb.addOperateurDeplacement(EAST, {2, 10})
        .addOperateurDeplacement(WEST, {0, 10})
        .setColor(RED);

    Piece *p1{pb.build()};

    Piece *p1sol{p1->clone()};
    p1sol->trigger({2, 10});
    p1sol->trigger({5, 10});
    p1sol->trigger({8, 10});
    p1sol->trigger({11, 10});
    p1sol->trigger({14, 10});

    bb.addPiece(p1);
    bb.addSoluce(p1sol);
    Board *res{bb.build()};

    return res;
}

Board *BoardFactory::createBoard2()
{
    BoardBuilder bb{};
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
    pb.addOperateurDeplacement(EAST, {2, 13})
        .addOperateurDeplacement(WEST, {0, 13})
        .addOperateurDeplacement(NORTH, {1, 12})
        .addOperateurDeplacement(SOUTH, {1, 14})
        .setColor(RED);
    Piece *p1{pb.build()};

    PieceBuilder pb2{};
    pb2.addBlock({7, 10})
        .addBlock({10, 10})
        .addBlock({13, 10})
        .addBlock({13, 7})
        .addOperateurRotation(ANTIHORAIRE, {10, 10})
        .setColor(PINK);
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
    Board *res{bb.build()};

    return res;
}

Board *BoardFactory::createBoard3()
{
    BoardBuilder bb{};
    bb.setUnblockAllFalse()
        .setColUnblocked({10, 0}, true)
        .setUnblocked({7, 7}, true)
        .setUnblocked({13, 7}, true)
        .setUnblocked({7, 10}, true)
        .setUnblocked({13, 10}, true)
        .setUnblocked({13, 13}, true);

    PieceBuilder pb1{};
    pb1.addOperateurDeplacement(WEST, {9, 19})
        .addOperateurDeplacement(EAST, {11, 19})
        .addOperateurDeplacement(SOUTH, {10, 20})
        .addOperateurDeplacement(NORTH, {10, 18})
        .setColor(PINK);
    Piece *p1{pb1.build()};

    PieceBuilder pb2{};
    pb2.addOperateurRotation(ANTIHORAIRE, {10, 10})
        .addOperateurDeplacement(WEST, {7, 10})
        .addOperateurDeplacement(EAST, {13, 10})
        .addBlock({13, 7})
        .setColor(GREEN);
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
    Board *res{bb.build()};
    return res;
}

Board *BoardFactory::createBoard4()
{

    BoardBuilder bb{};
    bb.setUnblockAllFalse()
        .setUnblocked({{4, 1}, {10, 1}, {13, 1}}, true)
        .setUnblocked({{1, 4}, {4, 4}, {7, 4}, {10, 4}, {13, 4}, {16, 4}}, true)
        .setUnblocked({{1, 7}, {4, 7}, {10, 7}, {13, 7}, {16, 7}}, true)
        .setUnblocked({{1, 10}, {4, 10}, {7, 10}, {10, 10}, {13, 10}, {16, 10}}, true)
        .setUnblocked({{1, 13}, {4, 13}, {7, 13}, {10, 13}, {13, 13}, {16, 13}}, true)
        .setUnblocked({{4, 16}, {7, 16}, {10, 16}, {13, 16}, {16, 16}}, true)
        .setUnblocked({{1, 19}, {4, 19}, {7, 19}, {10, 19}}, true);

    PieceBuilder pb1{};
    pb1.addOperateurDeplacement(NORTH, {13, 4})
        .addOperateurDeplacement(SOUTH, {13, 10})
        .addOperateurRotation(ANTIHORAIRE, {13, 7})
        .addBlock({4, 4})
        .setColor(RED);
    Piece *p1{pb1.build()};

    PieceBuilder pb2{};
    pb2.addBlock({4, 13})

        .addOperateurDeplacement(NORTH, {7, 10})
        .addOperateurDeplacement(SOUTH, {7, 16})
        .addOperateurRotation(HORAIRE, {7, 13})
        .setColor(GREEN);
    Piece *p2{pb2.build()};

    PieceBuilder pb3{};
    pb3.addBlock({13, 16})
        .addBlock({16, 16})
        .addOperateurSymetrie(HORIZONTAL, {16, 13})
        .addBlock({16, 10})
        .setColor(BLUE);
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
    Board *res{bb.build()};
    return res;
}


Board *BoardFactory::createBoard5()
{
  
   BoardBuilder bb{};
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
    pb.addOperateurDeplacement(SOUTH, {13, 14})
      .addOperateurDeplacement(NORTH, {13, 12})
        .setColor(RED);

    PieceBuilder pb2{};
    pb2.addOperateurDeplacement(WEST, {9, 10})
      .addOperateurDeplacement(EAST, {14, 10})
      .addBlock({13, 7}).addBlock({10,13})
        .setColor(BLUE);

    PieceBuilder pb3{};
    pb3.addBlock({10,7}).addBlock({13,4}).addBlock({10,1})
      .addOperateurRotation(ANTIHORAIRE, {10,4}).setColor(GREEN);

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
    Board *res{bb.build()};

    return res;
}

Board *BoardFactory::createBoard6()
{
  
   BoardBuilder bb{};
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
    pb.addOperateurSymetrie(HORIZONTAL,{22,10}).
      addOperateurRotation(ANTIHORAIRE, {19, 10})
      .addOperateurSymetrie(VERTICAL, {16,10})
      .setColor(GREEN);

    Piece *p1{pb.build()};
    
    Piece *p1sol{p1->clone()};
    p1sol->trigger({16, 10});
    p1sol->trigger({13, 10});
    p1sol->trigger({13, 13});
    p1sol->trigger({13, 16});
    p1sol->trigger({10, 22});
    
    bb.addPiece(p1);
    bb.addSoluce(p1sol);
    Board *res{bb.build()};

    return res;
}

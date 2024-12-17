#include <iostream>
#include "../src/mod/Plateau.hpp"
#include "../src/mod/PieceBuilder.hpp"
#include "../src/mod/PlateauBuilder.hpp"

#define TEST_PLATEAUBUILDER 1

class testPlateauBuilder
{
public:
    static int testBuild()
    {
        bool b{true};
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
        Plateau *board{bb.build()};

        b = b && !board->is_win();
        b = b && board->trigger({2, 10});
        b = b && board->trigger({5, 10});
        b = b && board->trigger({8, 10});
        b = b && board->trigger({11, 10});
        b = b && board->trigger({14, 10});

        b = b && board->is_win();

        Plateau *b_copy = new Plateau{*board};
        b = b && b_copy->undo();
        b = b && b_copy->undo();
        std::cout << *b_copy << std::endl;

        delete b_copy;
        delete board;
        return b;
    }

    static int testAllPlateauBuilder()
    {
        int res = 0;
        std::cout << "testing : testBuild";
        if (testBuild())
        {
            std::cout << " Passed" << std::endl;
            res += 1;
        }
        else
        {
            std::cout << " Failed" << std::endl;
        }
        return res;
    }
};
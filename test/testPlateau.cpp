#include <iostream>
#include "../src/mod/Plateau.hpp"
#include "../src/mod/PieceBuilder.hpp"

#define TEST_PLATEAU 8

class testPlateau
{
public:
    static int testAddUnblock()
    {

        std::array<std::array<bool, 24>, 24> arr{};
        Plateau::setUnblocked(arr, {2, 3}, true);
        Plateau::setUnblocked(arr, {4, 0}, true);

        bool b{true};
        std::vector<Coordonnee> block{{-1, -1}, {0, -1}, {1, -1}, {-1, 0}, {0, 0}, {1, 0}, {-1, 1}, {0, 1}, {1, 1}};
        for (unsigned i = 0; i < block.size(); i++)
        {
            b = b && arr[4 + block[i].getX()][1 + block[i].getY()];
            b = b && arr[1 + block[i].getX()][4 + block[i].getY()];
        }
        return b;
    }

    static int testAddPiece()
    {

        PieceBuilder pb{};
        pb.addBlock({1, 1}).addBlock({4, 1});
        pb.setCouleur(VERT);
        pb.addOperateurDeplacement(EST, {2, 1});
        pb.addOperateurDeplacement(NORD, {1, 0});
        pb.addOperateurRotation(ANTIHORAIRE, {4, 1});
        Piece *tetris_2{pb.build()};

        std::array<std::array<bool, 24>, 24> arr{};

        Plateau::setUnblocked(arr, {2, 3}, true);
        Plateau::setUnblocked(arr, {4, 0}, true);
        Plateau::setUnblocked(arr, {0, 0}, true);
        Plateau::setUnblocked(arr, {6, 1}, true);
        Plateau::setUnblocked(arr, {6, 4}, true);
        Plateau::setUnblocked(arr, {11, 11}, true);
        Plateau::setUnblocked(arr, {14, 11}, true);
        Plateau::setUnblocked(arr, {8, 11}, true);
        Plateau::setUnblocked(arr, {9, 3}, true);
        Plateau::setUnblocked(arr, {9, 6}, true);

        Plateau *board = new Plateau{arr};

        board->addPiece(tetris_2);
        bool b{board->addPiece(tetris_2)};

        delete board;
        return b == false;
    }

    static int testGetMapsFromPieces()
    {

        PieceBuilder pb{};
        pb.addBlock({1, 1}).addBlock({4, 1});
        pb.setCouleur(VERT);
        pb.addOperateurDeplacement(EST, {2, 1});
        pb.addOperateurDeplacement(NORD, {1, 0});
        pb.addOperateurRotation(ANTIHORAIRE, {4, 1});
        Piece *tetris_2{pb.build()};
        std::vector<Piece *> vect{tetris_2};
        std::pair<std::string, std::string> m{Plateau::get_maps_from_pieces(vect)};
        bool b{true};
    
        b = b && (m.first[0] == '2');
        b = b && (m.second[1] == 'n');
        delete tetris_2;
        return b;
    }

    static int testPlateauTrigger()
    {

        PieceConcrete *tetris_square = new PieceConcrete({{9, 9}, {10, 9}, {11, 9}, {9, 10}, {10, 10}, {11, 10}, {9, 11}, {10, 11}, {11, 11}});
        tetris_square->setCouleur(ROSE);
        Piece *psquare = new OperateurDeplacement(tetris_square, {10, 9}, NORD);
        Piece *psquare1 = new OperateurDeplacement(psquare, {9, 10}, OUEST);
        Piece *psquare2 = new OperateurDeplacement(psquare1, {11, 10}, EST);
        // Piece *psquare3 = new OperateurDeplacement(psquare2,{10,11},SUD);
        Piece *psquare4 = new OperateurSymetrie(psquare2, {10, 10}, HORIZONTALE);

        PieceBuilder pb{};
        pb.addBlock({1, 1}).addBlock({4, 1});
        pb.setCouleur(VERT);
        pb.addOperateurDeplacement(EST, {2, 1});
        pb.addOperateurDeplacement(NORD, {1, 0});
        pb.addOperateurRotation(ANTIHORAIRE, {4, 1});
        Piece *tetris_2{pb.build()};

        std::array<std::array<bool, 24>, 24> arr{};

        Plateau::setUnblocked(arr, {2, 3}, true);
        Plateau::setUnblocked(arr, {4, 0}, true);
        Plateau::setUnblocked(arr, {0, 0}, true);
        Plateau::setUnblocked(arr, {6, 1}, true);
        Plateau::setUnblocked(arr, {6, 4}, true);
        Plateau::setUnblocked(arr, {11, 11}, true);
        Plateau::setUnblocked(arr, {14, 11}, true);
        Plateau::setUnblocked(arr, {8, 11}, true);
        Plateau::setUnblocked(arr, {9, 3}, true);
        Plateau::setUnblocked(arr, {9, 6}, true);
        Plateau *board = new Plateau{arr};
        Plateau *board2 = new Plateau{*board};
        board2->addPiece(psquare4);
        board2->addPiece(tetris_2);

        bool b{true};
        b = b && board2->trigger({11, 10});
        b = b && board2->trigger({12, 10});
        b = b && board2->trigger({10, 9});
        b = b && board2->trigger({10, 7});
        b = b && board2->trigger({2, 1});
        b = b && board2->trigger({7, 1});
        b = b && !board2->trigger({6, 4});

        delete board2;
        delete board;

        return b;
    }

    static int testisWin()
    {

        PieceConcrete *tetris_square = new PieceConcrete({{9, 9}, {10, 9}, {11, 9}, {9, 10}, {10, 10}, {11, 10}, {9, 11}, {10, 11}, {11, 11}});
        tetris_square->setCouleur(ROSE);
        Piece *psquare = new OperateurDeplacement(tetris_square, {10, 9}, NORD);
        Piece *psquare1 = new OperateurDeplacement(psquare, {9, 10}, OUEST);
        Piece *psquare2 = new OperateurDeplacement(psquare1, {11, 10}, EST);
        // Piece *psquare3 = new OperateurDeplacement(psquare2,{10,11},SUD);
        Piece *psquare4 = new OperateurSymetrie(psquare2, {10, 10}, HORIZONTALE);

        PieceBuilder pb{};
        pb.addBlock({1, 1}).addBlock({4, 1});
        pb.setCouleur(VERT);
        pb.addOperateurDeplacement(EST, {2, 1});
        pb.addOperateurDeplacement(NORD, {1, 0});
        pb.addOperateurRotation(ANTIHORAIRE, {4, 1});
        Piece *tetris_2{pb.build()};

        std::array<std::array<bool, 24>, 24> arr{};

        Plateau::setUnblocked(arr, {2, 3}, true);
        Plateau::setUnblocked(arr, {4, 0}, true);
        Plateau::setUnblocked(arr, {0, 0}, true);
        Plateau::setUnblocked(arr, {6, 1}, true);
        Plateau::setUnblocked(arr, {6, 4}, true);
        Plateau::setUnblocked(arr, {11, 11}, true);
        Plateau::setUnblocked(arr, {14, 11}, true);
        Plateau::setUnblocked(arr, {8, 11}, true);
        Plateau::setUnblocked(arr, {9, 3}, true);
        Plateau::setUnblocked(arr, {9, 6}, true);

        Plateau *board = new Plateau{arr};

        Piece *psol{tetris_2->clone()};
        psol->trigger({2, 1});
        psol->trigger({7, 1});
        std::vector<Piece *> sol{psol};

        Plateau *board2 = new Plateau{*board};
        board2->addPiece(psquare4);
        board2->addPiece(tetris_2);

        board2->setSoluce(sol);
        bool b{true};
        board2->trigger({11, 10});
        board2->trigger({12, 10});

        board2->trigger({10, 9});
        board2->trigger({10, 7});
        b = b && !board2->is_win();

        board2->trigger({2, 1});

        board2->trigger({7, 1});
        b = b && board2->is_win();

        delete board2;
        delete board;

        return b;
    }
    static int testisWin2()
    {

        std::array<std::array<bool, Plateau::ROW_SIZE>, Plateau::COL_SIZE> unblocked{};
        for (std::array<bool, Plateau::ROW_SIZE> &row : unblocked)
        {
            row.fill(true);
        }
        Plateau p{unblocked};

        PieceBuilder pb{};
        pb.addBlock({1, 1}).addBlock({4, 1}).addBlock({7, 1}).addBlock({4, 4});
        pb.setCouleur(VERT);
        pb.addOperateurDeplacement(OUEST, {0, 1});
        pb.addOperateurDeplacement(SUD, {4, 5});
        pb.addOperateurSymetrie(HORIZONTALE, {4, 1});
        pb.addOperateurDeplacement(EST, {8, 1});
        Piece *t1{pb.build()};
        PieceBuilder pb2{};
        pb2.addBlock({10, 10});
        pb2.setCouleur(ROUGE);
        pb2.addOperateurDeplacement(EST, {11, 10});
        Piece *t2{pb2.build()};
        p.addPiece(t1);
        p.addPiece(t2);
        Piece *solt1{t1->clone()};
        solt1->trigger({4, 5});
        solt1->trigger({4, 4});
        Piece *solt2{t2->clone()};
        solt2->trigger({11, 10});
        std::vector<Piece *> sol{solt1, solt2};
        p.setSoluce(sol);
        bool b{true};

        b = b && !p.is_win();
        p.trigger({4, 5});
        p.trigger({4, 4});
        b = b && !p.is_win();

        p.trigger({11, 10});
        b = b && p.is_win();

        return b;
    }

    static int testUndo()
    {

        PieceBuilder pb{};
        pb.addBlock({1, 1}).addBlock({4, 1});
        pb.setCouleur(VERT);
        pb.addOperateurDeplacement(EST, {2, 1});
        pb.addOperateurDeplacement(NORD, {1, 0});
        pb.addOperateurRotation(ANTIHORAIRE, {4, 1});
        Piece *tetris_2{pb.build()};

        std::array<std::array<bool, 24>, 24> arr{};

        Plateau::setUnblocked(arr, {2, 3}, true);
        Plateau::setUnblocked(arr, {4, 0}, true);
        Plateau::setUnblocked(arr, {0, 0}, true);
        Plateau::setUnblocked(arr, {6, 1}, true);
        Plateau::setUnblocked(arr, {6, 4}, true);
        Plateau::setUnblocked(arr, {11, 11}, true);
        Plateau::setUnblocked(arr, {14, 11}, true);
        Plateau::setUnblocked(arr, {8, 11}, true);
        Plateau::setUnblocked(arr, {9, 3}, true);
        Plateau::setUnblocked(arr, {9, 6}, true);

        Plateau *board = new Plateau{arr};

        // Plateau *board2 = new Plateau{*board};
        board->addPiece(tetris_2);

        std::string str_init_board{board->to_string_map()};

        bool b{true};

        board->trigger({2, 1});
        board->undo();

        b = b && (str_init_board == board->to_string_map());

        delete board;
        return b;
    }

    static int testCopiePlateau()
    {

        PieceBuilder pb{};
        pb.addBlock({1, 1}).addBlock({4, 1});
        pb.setCouleur(VERT);
        pb.addOperateurDeplacement(EST, {2, 1});
        pb.addOperateurDeplacement(NORD, {1, 0});
        pb.addOperateurRotation(ANTIHORAIRE, {4, 1});
        Piece *tetris_2{pb.build()};

        std::array<std::array<bool, 24>, 24> arr{};

        Plateau::setUnblocked(arr, {2, 3}, true);
        Plateau::setUnblocked(arr, {4, 0}, true);
        Plateau::setUnblocked(arr, {0, 0}, true);
        Plateau::setUnblocked(arr, {6, 1}, true);
        Plateau::setUnblocked(arr, {6, 4}, true);
        Plateau::setUnblocked(arr, {11, 11}, true);
        Plateau::setUnblocked(arr, {14, 11}, true);
        Plateau::setUnblocked(arr, {8, 11}, true);
        Plateau::setUnblocked(arr, {9, 3}, true);
        Plateau::setUnblocked(arr, {9, 6}, true);

        Plateau *board = new Plateau{arr};

        Plateau *board2 = new Plateau{*board};
        board2->addPiece(tetris_2);

        bool b{true};

        b = b && (board2->to_string_map() != board->to_string_map());
        board2->trigger({2, 1});

        Plateau *board3 = new Plateau(*board2);
        b = b && board3->undo();

        delete board3;
        delete board;
        delete board2;
        return b;
    }

    static int testAllPlateau()
    {
        int res = 0;
        std::cout << "testing : testAddUnblock";
        if (testAddUnblock())
        {
            std::cout << " Passed" << std::endl;
            res += 1;
        }
        else
        {
            std::cout << " Failed" << std::endl;
        }
        std::cout << "testing : testAddPiece";
        if (testAddPiece())
        {
            std::cout << " Passed" << std::endl;
            res += 1;
        }
        else
        {
            std::cout << " Failed" << std::endl;
        }
        std::cout << "testing : testGetMapsFromPieces";
        if (testGetMapsFromPieces())
        {
            std::cout << " Passed" << std::endl;
            res += 1;
        }
        else
        {
            std::cout << " Failed" << std::endl;
        }
        std::cout << "testing : testtrigger";
        if (testPlateauTrigger())
        {
            std::cout << " Passed" << std::endl;
            res += 1;
        }
        else
        {
            std::cout << " Failed" << std::endl;
        }
        std::cout << "testing : testUndo";
        if (testUndo())
        {
            std::cout << " Passed" << std::endl;
            res += 1;
        }
        else
        {
            std::cout << " Failed" << std::endl;
        }
        std::cout << "testing : testisWin";
        if (testisWin())
        {
            std::cout << " Passed" << std::endl;
            res += 1;
        }
        else
        {
            std::cout << " Failed" << std::endl;
        }
        std::cout << "testing : testisWin2";
        if (testisWin2())
        {
            std::cout << " Passed" << std::endl;
            res += 1;
        }
        else
        {
            std::cout << " Failed" << std::endl;
        }
        std::cout << "testing : testCopiePlateau";
        if (testCopiePlateau())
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

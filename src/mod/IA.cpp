#include "IA.hpp"
#include "PlateauNode.hpp"

IA::IA() : database{}, tmp_data{} {};

IA &IA::getInstance()
{
    static IA instance;
    return instance;
}

std::vector<Coordonnee> IA::query_solution(const Plateau &board)
{
    if (database.find(board) == database.end())
    {
        database[board] = PlateauNode::DijkstraSoluce(board, -1, true).second;
        std::cout << board ;
        std::cout << " "<<database[board].size();
    }
    return database[board];
}

void IA::load_solution(const Plateau &board,const std::vector<Coordonnee>& soluce)
{
    if (database.find(board) == database.end())
    {
        database[board] = std::vector<Coordonnee> {soluce};
    }
}

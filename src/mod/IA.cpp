#include "IA.hpp"
#include "PlateauNode.hpp"

IA::IA() : database{}, tmp_data{} {};

IA &IA::getInstance()
{
    static IA instance;
    return instance;
}

std::vector<Coordonnee> IA::query_solution(Plateau& board)
{
    if (database.find(board) == database.end())
    {
        database[board] = PlateauNode::DijkstraSoluce(board,-1,true).second;
    }
    return database[board];
}
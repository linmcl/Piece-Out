#include "IA.hpp"
#include "BoardNode.hpp"

IA::IA() : database{} {};

IA &IA::getInstance()
{
    static IA instance;
    return instance;
}

std::vector<Coordinate> IA::query_solution(const Board &board)
{
    if (database.find(board) == database.end())
    {
        database[board] = BoardNode::DijkstraSoluce(board, -1, true).second;
    }
    return database[board];
}

void IA::load_solution(const Board &board, const std::vector<Coordinate> &soluce)
{
    if (database.find(board) == database.end())
    {
        database[board] = std::vector<Coordinate>{soluce};
    }
}


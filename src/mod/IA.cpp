#include "IA.hpp"

IA::IA() : database{}, tmp_data{} {};

IA &IA::getInstance()
{
    static IA instance;
    return instance;
}

std::pair<bool, std::vector<Coordonnee>> IA::query_solution(const int board_id, Plateau board)
{
    if (database.find(board_id) == database.end())
    {
        //TODO chercher la solution
    }
    else
    {
        //sinon retourner la solution si elle existe 
    }
}
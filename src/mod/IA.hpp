#ifndef _IA 
#define _IA
#include <iostream>
#include "Coordinate.hpp"
#include "Board.hpp"
#include <vector>
#include <map>

class IA
{
private:
    std::map<Board,std::vector<Coordinate>> database; 
public:

    static IA& getInstance();
    std::vector<Coordinate> query_solution(const Board& board);
    void load_solution(const Board& board,const std::vector<Coordinate>& soluce);
private :
    IA();
    IA(const IA&)= delete ;
};
#endif
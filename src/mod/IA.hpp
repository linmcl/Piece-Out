#ifndef _IA 
#define _IA
#include <iostream>
#include "Coordonnee.hpp"
#include "Plateau.hpp"
#include <vector>
#include <map>

class IA
{
private:
    std::map<int,std::vector<Coordonnee>> database; 
    std::vector<Coordonnee> tmp_data; 
public:
    ~IA();

private :
    IA();
    IA(const IA&)= delete ;
    static IA& getInstance();
    std::pair<bool,std::vector<Coordonnee>> query_solution(const int board_id,Plateau board);
};
#endif
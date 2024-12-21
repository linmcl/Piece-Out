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
    std::map<Plateau,std::vector<Coordonnee>> database; 
    std::vector<Coordonnee> tmp_data; 
public:

    static IA& getInstance();
    std::vector<Coordonnee> query_solution(const Plateau& board);
    void load_solution(const Plateau& board,const std::vector<Coordonnee>& soluce);
    void clear_tmp_data();
private :
    IA();
    IA(const IA&)= delete ;
};
#endif
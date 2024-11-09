#include <iostream>
#include "PieceConcrete.hpp"
#include "OperateurDeplacement.hpp"

using namespace std ; 

int main(int argc, char const *argv[])
{
    vector<pair<int, int>> coords { {0, 0}, {0, 1}, {0, 2}, {1, 2}};     
	PieceConcrete tetris_L(coords);
	Piece *p = new OperateurDeplacement {tetris_L,{0,0},EST};
	p->trigger(make_pair(0,0));
	std::cout << std::endl; 
    p->trigger(make_pair(1,0));
    return 0;
}

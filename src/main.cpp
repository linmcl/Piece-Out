#include <iostream>
#include "mod/PieceConcrete.hpp"
#include "mod/OperateurDeplacement.hpp"
#include "mod/Coordonnee.hpp"

using namespace std ; 

int main(int argc, char const *argv[])
{
  /*vector<pair<int, int>> coords { {0, 0}, {0, 1}, {0, 2}, {1, 2}};     
	PieceConcrete tetris_L(coords);
	Piece *p = new OperateurDeplacement {tetris_L,{0,0},EST};
	p->trigger(make_pair(0,0));
	std::cout << std::endl; 
	p->trigger(make_pair(1,0));*/
  Coordonnee a{0, 0};
  cout << a<<endl;
  Coordonnee b{0, 1};
  cout << b<<endl;
  Coordonnee c{1,0};
  cout << (a == c) <<endl;
  Coordonnee d{0,0};
  cout << (a == d)<<endl;
  Coordonnee e = b + b;
  cout << e <<endl;
  Coordonnee f = e - c;
  cout << f <<endl;
  a.plus(1, 24);
  cout << a <<endl;
  a.moins(3, 20);
  cout << a <<endl;
  a+=b;
  cout << a <<endl;
  a-=b;
  cout << a <<endl;
  Coordonnee g = a * e;
  cout << g <<endl;
  
  return 0;
}

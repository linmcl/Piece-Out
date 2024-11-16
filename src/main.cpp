#include <iostream>
#include "mod/PieceConcrete.hpp"
#include "mod/OperateurDeplacement.hpp"
#include "mod/Coordonnee.hpp"
#include "mod/OperateurRotation.hpp"

using namespace std ; 

int main(int argc, char const *argv[])
{
  PieceConcrete * tetris_L = new PieceConcrete({{0, 0}, {0, 1}, {0, 2}, {1, 2}}) ;
  Piece *p = new OperateurDeplacement{tetris_L,{tetris_L->getCoordinates()[0]},0,EST};
  Piece *p1 = new OperateurDeplacement(p,{tetris_L->getCoordinates()[0]},0,SUD);
  Piece *p2 = new OperateurRotation(p1,{tetris_L->getCoordinates()[3]},3,ANTIHORAIRE);
  std::cout << *p2 << std::endl;
  std::cout << "p2 trigger 0,0 SUD"<<std::endl;
  p2->trigger({0,0},SUD);
  std::cout << *p2 << std::endl;
  std::cout << std::endl; 
  std::cout << "p2 trigger 0,1 EST"<<std::endl;
  p2->trigger({0,1},EST);
  std::cout<<*p2<<std::endl;
  std::cout << "p2 trigger 0,0 ANTIHORAIRE -> ne doit rien changer"<<std::endl;
  p2->trigger({0,0},ANTIHORAIRE);
  std::cout << *p2 << std::endl;
 


 // Piece* p2_clone = p2->clone(); 
 // p2_clone->trigger({1,0});
 // std::cout << "p2 :" << std::endl ;
 // Coordonnee::pp_coordinates(p2->getCoordinates());
  //std::cout << "p2_clone :" << std::endl ;
 // Coordonnee::pp_coordinates(p2_clone->getCoordinates());


/*
  cout << "p1.trigger({1,2})" << endl ; 
  p1->trigger({1,2});
  cout << p->getCoordinates()[0] << std::endl; 
  cout << "p : " <<((PieceOperateur*)p)->position << std::endl; 
  cout << p->getCoordinates()[1] << std::endl; 
  cout << "p1 : "<< dynamic_cast<PieceOperateur*>(p1)->getPosition() << std::endl<< std::endl; 
  cout << "p2 : " <<((PieceOperateur*)p2)->position << std::endl<<std::endl; 


  cout << "P2.trigger()";
  p2->trigger({2,3});
  cout << p->getCoordinates()[0] << std::endl; s
  cout << "p : " <<((PieceOperateur*)p)->position << std::endl; 
  cout << p->getCoordinates()[1] << std::endl; 

  cout << "p1 : "<< dynamic_cast<PieceOperateur*>(p1)->getPosition() << std::endl<< std::endl; 
  cout << "p2 : " <<((PieceOperateur*)p2)->position << std::endl; 

  delete p2;
  delete p2_clone;
  */

  /*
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
  */
  return 0;
}

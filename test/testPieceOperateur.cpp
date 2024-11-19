#include <iostream>
#include "../src/mod/Piece.hpp"
#include "../src/mod/PieceOperateur.hpp"
#include "../src/mod/OperateurDeplacement.hpp"
#include "../src/mod/OperateurRotation.hpp"
#include "../src/mod/PieceConcrete.hpp"

#define TEST_PIECEOPERATEUR 2

using namespace std;

int testConstructorPieceOperateur(){
    //With
    PieceConcrete * tetris_L = new PieceConcrete({{0, 0}, {0, 1}, {0, 2}, {1, 2}}) ;
    Piece *p = new OperateurDeplacement{tetris_L,{tetris_L->getCoordinates()[0]},0,EST};
    Piece *p1 = new OperateurDeplacement(p,{tetris_L->getCoordinates()[2]},2,SUD);
    bool b =  &tetris_L->getCoordinates()[0] != &((PieceOperateur*)p)->getPosition() && &tetris_L->getCoordinates()[2] != &((PieceOperateur*)p1)->getPosition();
    b = b && tetris_L->getCoordinates()[0] == ((PieceOperateur*)p)->getPosition() && tetris_L->getCoordinates()[2] == ((PieceOperateur*)p1)->getPosition();

    delete p1;    
    return b  ;
}

int testTrigger(){
    bool b =1;
    PieceConcrete * tetris_L = new PieceConcrete({{0, 0}, {0, 1}, {0, 2}, {1, 2}}) ;
    Piece *p = new OperateurDeplacement{tetris_L,{tetris_L->getCoordinates()[0]},0,EST};
    Piece *p1 = new OperateurDeplacement(p,{tetris_L->getCoordinates()[1]},1,SUD);
    Piece *p2 = new OperateurRotation(p1,{tetris_L->getCoordinates()[3]},3,ANTIHORAIRE);
  
    p2->trigger({0,1});
    std::cout << *p2 << std::endl;
    const vector<Coordonnee>& c1 = p2->getCoordinates();
    b = b && c1[0]==Coordonnee{0,1};
    b = b && c1[1]==Coordonnee{0,2};
    b = b && c1[2]==Coordonnee{0,3};
    b = b && c1[3]==Coordonnee{1,3};

    p2->trigger({0,1});
    std::cout<<*p2 << std::endl;
    b = b && c1[0]==Coordonnee{1,1};
    b = b && c1[1]==Coordonnee{1,2};
    b = b && c1[2]==Coordonnee{1,3};
    b = b && c1[3]==Coordonnee{2,3};
   
    p2->trigger({2,3});
    std::cout << *p2<< std::endl;
    b = b && c1[0]==Coordonnee{0,4};
    b = b && c1[1]==Coordonnee{1,4};
    b = b && c1[2]==Coordonnee{2,4};
    b = b && c1[3]==Coordonnee{2,3};

    delete p2; 
    return b ; 
}

int testAllPieceOperateur(){
    int res =0; 
    cout << "testing : testGetCoordinates";
    if(testConstructorPieceOperateur()){
        cout << " Passed"<<endl;
        res+=1;
    }else {
        cout << " Failed"<<endl;
    }
    cout << "testing : testTrigger";
    if(testTrigger()){
        cout << " Passed"<<endl;
        res+=1;
    }else {
        cout << " Failed"<<endl;
    }
    return res; 
}
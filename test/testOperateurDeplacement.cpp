#include <iostream>
#include "../src/mod/Piece.hpp"
#include "../src/mod/PieceOperateur.hpp"
#include "../src/mod/OperateurDeplacement.hpp"
#include "../src/mod/OperateurRotation.hpp"
#include "../src/mod/PieceConcrete.hpp"
#include "../src/mod/Coordonnee.hpp"

#define TEST_OPERATEURDEPLACEMENT 2

using namespace std;

int testtriggerDeplacement1(){
    //With
    PieceConcrete * tetris_L = new PieceConcrete({{0, 0}, {0, 1}, {0, 2}, {1, 2}}) ;
    Piece *p = new OperateurDeplacement{*tetris_L,tetris_L->coordinates[0],EST};
    Piece *p1 = new OperateurDeplacement(*tetris_L,tetris_L->coordinates[2],SUD);
    Piece *p2 = new OperateurRotation(*tetris_L,tetris_L->coordinates[3],ANTIHORAIRE);
    p1->trigger({-1,0});

    //When
    vector<Coordonnee> positions = tetris_L->getCoordinates(); 
    bool a =  positions[0]== Coordonnee{0,0} ; 
    bool b =  positions[1]== Coordonnee{0,1} ;
    bool c =  positions[2]== Coordonnee{0,2} ;
    bool d = positions[3]== Coordonnee{1,2} ;   

    delete p;
    delete p1;
    delete p2;
    delete tetris_L; 

    return a && b && c && d ;

}

int testtriggerDeplacement2(){
    //With
    PieceConcrete * tetris_L = new PieceConcrete({{0, 0}, {0, 1}, {0, 2}, {1, 2}}) ;
    Piece *p = new OperateurDeplacement{*tetris_L,tetris_L->coordinates[0],EST};
    Piece *p1 = new OperateurDeplacement(*tetris_L,tetris_L->coordinates[2],SUD);
    Piece *p2 = new OperateurRotation(*tetris_L,tetris_L->coordinates[3],HORAIRE);
    p1->trigger({0,2});

    //When
    vector<Coordonnee> positions = tetris_L->getCoordinates(); 
    bool a =  positions[0]== Coordonnee{0,1} ; 
    bool b =  positions[1]== Coordonnee{0,2} ;
    bool c =  positions[2]== Coordonnee{0,3} ;
    bool d = positions[3]== Coordonnee{1,3} ;   

    delete p;
    delete p1;
    delete p2;
    delete tetris_L; 

    return a && b && c && d ;

}



int testAllOperateurDeplacement(){
    int res =0; 
    cout << "testing : testtrigger1";
    if(testtriggerDeplacement1()){
        cout << " Passed"<<endl;
        res+=1;
    }else {
        cout << " Failed"<<endl;
    }
    cout << "testing : testtrigger2";
    if(testtriggerDeplacement2()){
        cout << " Passed"<<endl;
        res+=1;
    }else {
        cout << " Failed"<<endl;
    }
    return res; 
}
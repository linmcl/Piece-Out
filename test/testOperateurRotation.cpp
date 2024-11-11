#include <iostream>
#include "../src/mod/Piece.hpp"
#include "../src/mod/PieceOperateur.hpp"
#include "../src/mod/OperateurDeplacement.hpp"
#include "../src/mod/OperateurRotation.hpp"
#include "../src/mod/PieceConcrete.hpp"
#include "../src/mod/Coordonnee.hpp"

#define TEST_OPERATEURROTATION 2

using namespace std;

int testtriggerRotation1(){
    //With
    PieceConcrete * tetris_L = new PieceConcrete({{0, 0}, {0, 1}, {0, 2}, {1, 2}}) ;
    Piece *p = new OperateurDeplacement{*tetris_L,tetris_L->coordinates[0],EST};
    Piece *p1 = new OperateurDeplacement(*tetris_L,tetris_L->coordinates[2],SUD);
    Piece *p2 = new OperateurRotation(*tetris_L,tetris_L->coordinates[3],ANTIHORAIRE);
    p2->trigger({-1,0});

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

int testtriggerRotation2(){
    //With
    PieceConcrete * tetris_L = new PieceConcrete({{0, 0}, {0, 1}, {0, 2}, {1, 2}}) ;
    Piece *p = new OperateurDeplacement{*tetris_L,tetris_L->coordinates[0],EST};
    Piece *p1 = new OperateurDeplacement(*tetris_L,tetris_L->coordinates[2],SUD);
    Piece *p2 = new OperateurRotation(*tetris_L,tetris_L->coordinates[3],HORAIRE);
    p2->trigger({1,2});

    //When
    vector<Coordonnee> positions = tetris_L->getCoordinates(); 
    bool a =  positions[0]== Coordonnee{3,1} ; 
    bool b =  positions[1]== Coordonnee{2,1} ;
    bool c =  positions[2]== Coordonnee{1,1} ;
    bool d = positions[3]== Coordonnee{1,2} ;   

    delete p;
    delete p1;
    delete p2;
    delete tetris_L; 

    return a && b && c && d ;

}



int testAllOperateurRotation(){
    int res =0; 
    cout << "testing : testtrigger1";
    if(testtriggerRotation1()){
        cout << " Passed"<<endl;
        res+=1;
    }else {
        cout << " Failed"<<endl;
    }
    cout << "testing : testtrigger2";
    if(testtriggerRotation2()){
        cout << " Passed"<<endl;
        res+=1;
    }else {
        cout << " Failed"<<endl;
    }
    return res; 
}
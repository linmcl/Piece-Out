#include <iostream>
#include "../src/mod/Piece.hpp"
#include "../src/mod/PieceOperateur.hpp"
#include "../src/mod/OperateurDeplacement.hpp"
#include "../src/mod/OperateurRotation.hpp"
#include "../src/mod/PieceConcrete.hpp"
#include "../src/mod/Coordonnee.hpp"

#define TEST_OPERATEURDEPLACEMENT 3

using namespace std;

int testtriggerDeplacement1(){
    //With
    PieceConcrete * tetris_L = new PieceConcrete({{0, 0}, {0, 1}, {0, 2}, {1, 2}}) ;
    Piece *p = new OperateurDeplacement{tetris_L,tetris_L->getCoordinates()[0],0,EST};
    Piece *p1 = new OperateurDeplacement(p,tetris_L->getCoordinates()[2],2,SUD);
    Piece *p2 = new OperateurRotation(p1,tetris_L->getCoordinates()[3],3,ANTIHORAIRE);
    p2->trigger({-1,0},SUD);

    //When
    vector<Coordonnee> positions = tetris_L->getCoordinates(); 
    bool a =  positions[0]== Coordonnee{0,0} &&positions[0] == ((PieceOperateur*)p)->getPosition();; 
    bool b =  positions[1]== Coordonnee{0,1} ;
    bool c =  positions[2]== Coordonnee{0,2} && positions[2] == ((PieceOperateur*)p1)->getPosition();;
    bool d = positions[3]== Coordonnee{1,2} && positions[3] == ((PieceOperateur*)p2)->getPosition();;   

    delete p2; 

    return a && b && c && d ;

}

int testtriggerDeplacement2(){
    //With
    PieceConcrete * tetris_L = new PieceConcrete({{0, 0}, {0, 1}, {0, 2}, {1, 2}}) ;
    Piece *p = new OperateurDeplacement{tetris_L,tetris_L->getCoordinates()[0],0,EST};
    Piece *p1 = new OperateurDeplacement(p,tetris_L->getCoordinates()[2],2,SUD);
    Piece *p2 = new OperateurRotation(p1,tetris_L->getCoordinates()[3],3,HORAIRE);
    p2->trigger({0,2},SUD);

    //When
    vector<Coordonnee> positions = tetris_L->getCoordinates(); 
    bool a =  positions[0]== Coordonnee{0,1} && positions[0]== ((PieceOperateur*)p)->getPosition() ; 
    bool b =  positions[1]== Coordonnee{0,2} ;
    bool c =  positions[2]== Coordonnee{0,3} && positions[2] == ((PieceOperateur*)p1)->getPosition();
    bool d = positions[3]== Coordonnee{1,3}  && positions[3] == ((PieceOperateur*)p2)->getPosition();    
  
    delete p2; 

    return a && b && c && d ;

}
int testCopieOperateurDeplacement(){
    PieceConcrete * tetris_L = new PieceConcrete({{0, 0}, {0, 1}, {0, 2}, {1, 2}}) ;
    Piece *p = new OperateurDeplacement{tetris_L,tetris_L->getCoordinates()[0],0,EST};
    Piece *p1 = new OperateurDeplacement(p,tetris_L->getCoordinates()[2],2,SUD);
    Piece *p2 = new OperateurRotation(p1,tetris_L->getCoordinates()[3],3,HORAIRE);
    Piece* p2_copy = p2->clone();
    p2->trigger({0,2},SUD);
    vector<Coordonnee> positions = p2->getCoordinates(); 
    bool a =  positions[0]== Coordonnee{0,1} ; 
    bool b =  positions[1]== Coordonnee{0,2} ;
    bool c =  positions[2]== Coordonnee{0,3} ;
    bool d = positions[3]== Coordonnee{1,3}  ;  

    vector<Coordonnee> positions_copy = p2_copy->getCoordinates(); 
    bool a2 =  positions_copy[0]== Coordonnee{0,0} ; 
    bool b2 =  positions_copy[1]== Coordonnee{0,1} ;
    bool c2 =  positions_copy[2]== Coordonnee{0,2} ;
    bool d2 = positions_copy[3]== Coordonnee{1,2}  ;  

    delete p2_copy;
    delete p2;
    return a&&b&&c&&d && a2&&b2&&c2&&d2 ; 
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
    cout << "testing : testcopieoperateurdeplacement";
    if(testCopieOperateurDeplacement()){
        cout << " Passed"<<endl;
        res+=1;
    }else {
        cout << " Failed"<<endl;
    }
    return res; 
}
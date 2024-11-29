#ifndef _PLATEAU
#define _PLATEAU

#include "Plateau.hpp"
#include "PieceOperateur.hpp"
#include "Piece.hpp"
#include <iostream>
#include <vector>
#include <set>
#include <array>

class Plateau
{
private:
    const static int ROW_SIZE=24;
    const static int COL_SIZE=24;
    std::vector<Piece*> pieces;
    std::array<std::array<Piece*,ROW_SIZE>,COL_SIZE> map;
    std::array<std::array<std::string,ROW_SIZE>,COL_SIZE> mapOperateur ;  
    const std::array<std::array<bool,ROW_SIZE>,COL_SIZE> unblocked;
   // std::vector<std::vector<Piece*>>  history;  
public:
    Plateau(std::array<std::array<bool,ROW_SIZE>,COL_SIZE> blocked);
    Plateau(const Plateau& p);
    ~Plateau();

    /*modifie unblocked en mettant à jours les coordonée ou c appartient , ne fait rien si impossible */
    static bool addUnblock(std::array<std::array<bool,ROW_SIZE>,COL_SIZE>& unblocked,const Coordonnee& c );
    /* renvoie true si le plateau contient deja une piece de meme reference que p */
    bool containPiece(const Piece* const p)const;
    /*ajoute la piece a pieces et modifie map en conséquence si elle est ajouté*/
    bool addPiece(Piece*);
    /* renvoie true si l'ensemble de coordonée de vector verifie les dimension COL_SIZE , ROW_SIZE et peut rentrer dans map et unblocked */
    bool featInBoard(const std::vector<Coordonnee> )const;
    /*applique l'action au plateau selon la coordonée et met a jours history si il y a eu un changement d'etat*/
    bool trigger(const Coordonnee&,std::vector<std::vector<Piece*>>& history );
    /* renvoie true si pieces ne contient que des pointeurs valide ,qui ne se superpoe pas et qui rentre dans unblocked */
    bool is_valid_set_of_pieces(const std::vector<Piece*>& pieces)const;
    /*met a jour la map en fonctions de pieces (supposé juste) */
    bool majAllMap(); 
    /*met a jour la map qui correspond a Piece& (supposé juste) */
    bool majMapFromPiece(Piece&,std::vector<Coordonnee>&); 
    /*met a jour la mapOperateur en fonctions de pieces (supposé juste) */
    bool majAllMapOperator(); 
    /* convertie en char */
    static std::string to_string_mapOperator_value(std::string);
    friend std::ostream& operator<<(std::ostream& out , const Plateau& b );
};


#endif

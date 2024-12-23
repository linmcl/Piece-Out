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
public:
    const static int ROW_SIZE = 24;
    const static int COL_SIZE = 24;

private:
    std::vector<Piece *> pieces;
    std::array<std::array<Piece *, ROW_SIZE>, COL_SIZE> map;
    std::array<std::array<std::string, ROW_SIZE>, COL_SIZE> mapconcrete;
    std::array<std::array<std::string, ROW_SIZE>, COL_SIZE> mapoperateur;
    std::array<std::array<std::string, ROW_SIZE>, COL_SIZE> mapsoluce;

    const std::array<std::array<bool, ROW_SIZE>, COL_SIZE> unblocked;
    std::vector<Piece *> soluce;
    std::vector<std::vector<Piece *>> history;

public:
    ~Plateau();
    Plateau(const Plateau &);

    /* renvoie true si toute les Piece* de soluce possède un equivalent dans pieces*/
    bool is_win() const;
    /*applique l'action au plateau selon la coordonée et met a jours history si il y a eu un changement d'etat*/
    bool trigger(const Coordonnee &);
    /* renvoi true et remet le plateau precedent si celui existe dans history sinon fait rien et renvoi false*/
    bool undo();
    bool historyIsEmpty()const; 
    std::array<std::array<std::string, ROW_SIZE>, COL_SIZE> get_map_concrete() const;
    std::array<std::array<std::string, ROW_SIZE>, COL_SIZE> get_map_soluce() const;
    std::array<std::array<std::string, ROW_SIZE>, COL_SIZE> get_map_operateur() const;
    std::array<std::array<bool, ROW_SIZE>, COL_SIZE> get_unblocked() const;
    /* renvoie un string de map */
    std::string to_string_map() const;
    /* renvoie un string de mapOperator */
    std::string to_string_mapOperator() const;

    bool operator==(const Plateau &) const;
    bool operator<(const Plateau &) const;

private:
    Plateau(std::array<std::array<bool, ROW_SIZE>, COL_SIZE> blocked);

    /*modifie unblocked en mettant à jours les coordonée ou c appartient , ne fait rien si impossible */
    static bool setUnblocked(std::array<std::array<bool, ROW_SIZE>, COL_SIZE> &unblocked, const Coordonnee &c,const bool value);

    /*ajoute la piece a soluce et vefifie que celle ci est correcte */
    bool addSoluce(Piece *);

    /*remplace la solution du plateau avec [s] si elle est une solution correcte */
    bool setSoluce(const std::vector<Piece *> s);

    /* remplace la solution du plateau avec une solution crée a partir des pieces du plateau et [skey] */
    bool setSoluce(const std::vector<Coordonnee> skey);

    /* renvoie true si le plateau contient deja une piece de meme reference que p */
    bool containPiece(const Piece *const p) const;

    /*ajoute la piece a pieces et modifie map en conséquence si elle est ajouté*/
    bool addPiece(Piece *);

    /* renvoie true si l'ensemble de coordonée de vector verifie les dimension COL_SIZE , ROW_SIZE et peut rentrer dans map et unblocked */
    bool addPiecesfeatInBoard(const std::vector<Coordonnee>) const;

    /*renvoie true si les coords de piece rentre bien dans unblocked et verifie les dimension COL_SIZE et ROW_SIZE*/
    bool addSoluceFeatInBoard(const std::vector<Coordonnee>) const;

    /* renvoie true si pieces ne contient que des pointeurs valide ,qui ne se superpoe pas et qui rentre dans unblocked */
    bool is_valid_set_of_pieces(const std::vector<Piece *> &pieces) const;

    /*met a jour la map qui correspond a Piece& (supposé juste) */
    bool majMapFromPiece(Piece &, const std::vector<Coordonnee> &);
    /*met a jour la map en fonctions de pieces (supposé juste) */
    bool majAllMap();

    /*met a jour la mapconcrete qui correspond a Piece& (supposé juste) */
    bool majMapConcreteFromPiece(const Piece &, const std::vector<Coordonnee> &);
    /* met a jour la map en fonctions de pieces (supposé juste) */
    bool majAllMapConcrete();
    /*met a jour la mapOperator qui correspond a Piece& (supposé juste)*/
    bool majMapOperatorFromPiece( Piece &, const std::vector<Coordonnee> &);
    /*met a jour la mapOperateur en fonctions de pieces (supposé juste) */
    bool majAllMapOperator();

    bool majMapSoluceFromPiece(const Piece &, const std::vector<Coordonnee> &);

    /* efface complement les données de map a nullptr */
    bool clearMap();
    /* efface complement les données de mapOperator a \0 */
    bool clearMapOperator();
    /* efface complement les données de mapConcrete à \0 */
    bool clearMapConcrete();

    /* renvoie true si l'ensemble des pieces1 est equivalent a l'ensemble de pieces2 (equivalent == possède les meme pieces concrete avec permutation pres de leurs coords) */
    static bool are_pieces_equivalent(const std::vector<Piece *>& pieces1,const  std::vector<Piece *>& piece2);
    /* renvoie true si l'ensemble des pieces1 est egaux a l'ensemble de pieces2 (egale == possède les meme pieces concrete avec permutation pres et les meme operateur au meme coordonée)*/
    static bool are_pieces_equals(const std::vector<Piece *>& pieces1,const std::vector<Piece *>& piece2);

    /* convertie le string m (supposé un operator) en char correspondant */
    static std::string to_char_mapOperator_value(const std::string m);
    /* convertie le string m (supposé un id de piece) en string correpondont (char de type string) */
    static std::string to_char_mapSoluce_value(const std::string m);

    /* convertie pieces en un string correspondant a sa mapOperateur */
    static std::string get_mapOperator_from_pieces(const std::vector<Piece *>& pieces);
    /* convertie pieces en un string correspondant a sa map*/
    static std::string get_map_from_pieces(const std::vector<Piece *>& pieces);
    /* return une pair de string contenant le string map et mapOperateur de pieces */
    static std::pair<std::string, std::string> get_maps_from_pieces(std::vector<Piece *> pieces);

    friend std::ostream &operator<<(std::ostream &out, const Plateau &b);
    Plateau &operator=(const Plateau &) = delete;

    friend class PlateauNode;
    friend class PlateauBuilder;

    friend class testPlateau;
};
/*return true if pieces1 is equivalently include in pieces2 */
bool is_equivalently_include(std::vector<Piece *> pieces1, std::vector<Piece *> pieces2);
/* return true if psol have an equivalent in pieces*/
bool has_an_equivalent_in(const Piece &psol, std::vector<Piece *> &pieces);
/* clones profond du vecteur de Pieces*  */
std::vector<Piece *> clone_pieces(std::vector<Piece *> pieces);
/* delete proprement un vecteur de Pieces* */
void delete_pieces(std::vector<Piece *> &pieces);

#endif

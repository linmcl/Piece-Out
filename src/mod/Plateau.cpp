#include "Plateau.hpp"
#include <iostream>
#include <utility>
#include <vector>
#include <array>

/* fonction d'initialisation */

Plateau::Plateau(std::array<std::array<bool, ROW_SIZE>, COL_SIZE> unblocked) : map{}, mapOperateur{}, unblocked{unblocked}, soluce{} {
                                                                               };

Plateau::Plateau(const Plateau &other) : pieces{}, map{}, mapOperateur{other.mapOperateur}, unblocked{other.unblocked}
{
    pieces.reserve(other.pieces.size());
    // copie profonde de pieces
    for (Piece *p : other.pieces)
    {
        Piece *tmp = p->clone();
        // copie profonde de map
        addPiece(tmp);
    }
}

Plateau::~Plateau()
{
    delete_pieces(pieces);
    delete_pieces(soluce);

    // std::cout<<"Destructeur Plateau"<<std::endl;
}

/* fonctions */

bool Plateau::addPiece(Piece *p)
{
    if (p == nullptr){
        std::cout << "null"<<std::endl;
        return false;
    }
    if (containPiece(p)){
        std::cout << "contain"<<std::endl;
         return false;
    }
    const std::vector<Coordonnee> coords = p->getCoordinates();
    if (!featInBoard(coords)){
        std::cout << "feat"<< std::endl;
        return false;
    }
    pieces.emplace_back(p);

    for (const Coordonnee &c : coords)
    {
        map[c.getX()][c.getY()] = p;
        std::vector<std::pair<Coordonnee, std::string>> vect_ope{};
        PieceOperateur *ptr = dynamic_cast<PieceOperateur*>(map[c.getX()][c.getY()]);
        if (ptr != nullptr)
        {
            ptr->get_all_operator(vect_ope);
            for (std::pair<Coordonnee, std::string> &p : vect_ope)
            {
                mapOperateur[p.first.getX()][p.first.getY()] = p.second;
            }
        }
    }
    std::cout << "end"<< std::endl;

    return true;
}

bool Plateau::setSoluce(std::vector<Piece *> s)
{
    for (int i = 0; i < s.size(); i++)
    {
        soluce.emplace_back(s[i]);
    }
    s.clear();
    return true;
}

bool Plateau::setSoluce(const std::vector<Coordonnee> skey)
{
    Plateau p_tmp{*this};
    std::vector<std::vector<Piece *>> tmp_history{};
    for (const Coordonnee &c : skey)
    {
        p_tmp.trigger(c, tmp_history);
    }
    // copie profonde de la copie
    std::vector<Piece *> soluce{};
    soluce.reserve(pieces.size());
    for (int i = 0; i < pieces.size(); i++)
    {
        soluce[i] = p_tmp.pieces[i];
    }
    // delete de tmp_history
    for (unsigned i = 0; i < tmp_history.size(); i++)
    {
        for (unsigned j = 0; j < tmp_history[i].size(); j++)
        {
            delete tmp_history[i][j];
        }
    }
    tmp_history.clear();
    setSoluce(soluce);
    return true;
}

bool Plateau::soluceFeatInBoard(std::vector<Piece*>s)const{
return true; 
}

bool Plateau::featInBoard(const std::vector<Coordonnee> coords) const
{
    for (const Coordonnee &c : coords)
    {
        if (c.getX() < 0 || c.getX() > ROW_SIZE || c.getY() < 0 || c.getY() > COL_SIZE){
            std::cout << "cord"<<std::endl;
            return false;
        }
        if (map[c.getX()][c.getY()]){
            std::cout << "map"<< std::endl;
            return false;
        }
        if (unblocked[c.getX()][c.getY()] == false){
            std::cout << "unblocked"<< std::endl;
            return false;
        }
    }
    return true;
}

bool Plateau::containPiece(const Piece *const p) const
{
    for (const Piece *const pcs : pieces)
    {
        if (p != nullptr && pcs != nullptr)
        {
            if ((*p) == (*pcs))
                return true;
        }
    }
    return false;
}

bool Plateau::is_valid_set_of_pieces(const std::vector<Piece *> &pieces) const
{
    std::array<std::array<bool, ROW_SIZE>, COL_SIZE> newmap{};
    for (unsigned i = 0; i < pieces.size(); i++)
    {
        if (pieces[i] == nullptr)
            return false;
        std::vector<Coordonnee> coords{pieces[i]->getCoordinates()};
        for (const Coordonnee &c : coords)
        {
            //   std::cout<<c<<std::endl;
            if (unblocked[c.getX()][c.getY()] == false)
                return false;
            if (newmap[c.getX()][c.getY()] == true)
                return false;
            newmap[c.getX()][c.getY()] = true;
        }
    }
    return true;
}

bool Plateau::addUnblock(std::array<std::array<bool, ROW_SIZE>, COL_SIZE> &blocked, const Coordonnee &c)
{
    Coordonnee newc{c.getX() / 3 * 3 + 1, c.getY() / 3 * 3 + 1};
    for (int i = -1; i < 2; i++)
    {
        for (int j = -1; j < 2; j++)
        {
            if (newc.getX() + i < 0 || newc.getX() + i > ROW_SIZE)
            {
                return false;
            }
            if (newc.getY() + j < 0 || newc.getY() + j > COL_SIZE)
            {
                return false;
            }
            if (blocked[newc.getX() + i][newc.getY() + j] == true)
            {
                return false;
            }
        }
    }
    for (int i = -1; i < 2; i++)
    {
        for (int j = -1; j < 2; j++)
        {
            blocked[newc.getX() + i][newc.getY() + j] = true;
        }
    }
    return true;
}

bool Plateau::trigger(const Coordonnee &c, std::vector<std::vector<Piece *>> &history)
{
    Piece *p_ptr = map[c.getX()][c.getY()];
    if (p_ptr == nullptr)
        return false;

    // copie profonde de pieces a mettre dans history
    std::vector<Piece *> ptmp{clone_pieces(pieces)};
   
    std::vector<Coordonnee> previous_coords{p_ptr->getCoordinates()};
    // trigger de la piece à la position c
    if (p_ptr->trigger(c))
    {
        if (is_valid_set_of_pieces(pieces))
        {
            majMapFromPiece(*p_ptr, previous_coords);
            majAllMapOperator();
            history.push_back(ptmp);
            return true;
        }
        else
        {
            delete_pieces(pieces);
            pieces.reserve(ptmp.size());
            for (int i = 0; i < ptmp.size(); i++)
            {
                pieces.emplace_back(ptmp[i]);
            }
            majAllMap();
            std::cout <<"echec"<< std::endl;
            return false;
        }
    }
    // suppression de ptmp car n'est pas ajouté dans history et trigger a echoué
    delete_pieces(ptmp);
    std::cout << "trigger failed" << std::endl;
    return false;
}

bool Plateau::majAllMap()
{
    for (std::array<Piece *, COL_SIZE> &row : map)
    {
        row.fill(nullptr);
    }
    for (Piece *p : pieces)
    {
        const std::vector<Coordonnee> coords = p->getCoordinates();
        for (const Coordonnee &c : coords)
        {
            map[c.getX()][c.getY()] = p;
        }
    }
    return true;
}

bool Plateau::majMapFromPiece(Piece &p, std::vector<Coordonnee> &deleteCoords)
{
    for (Coordonnee &c : deleteCoords)
    {
        map[c.getX()][c.getY()] = nullptr;
    }
    for (const Coordonnee &c : p.getCoordinates())
    {
        map[c.getX()][c.getY()] = &p;
    }
    return true;
}

bool Plateau::majAllMapOperator()
{
    for (std::array<std::string, COL_SIZE> &row : mapOperateur)
    {
        row.fill("\0");
    }
    for (Piece *p : pieces)
    {
        PieceOperateur *ptr = dynamic_cast<PieceOperateur *>(p);
        std::vector<std::pair<Coordonnee, std::string>> vect_ope{};
        if (ptr != nullptr)
        {
            ptr->get_all_operator(vect_ope);
            for (std::pair<Coordonnee, std::string> &p : vect_ope)
            {
                mapOperateur[p.first.getX()][p.first.getY()] = p.second;
            }
        }
    }

    return true;
}

std::string Plateau::to_string_mapOperator_value(std::string m)
{
    if (m == "verticale")
    {
        return "v";
    }
    if (m == "horizontale")
    {
        return "h";
    }
    if (m == "horaire")
    {
        return "d";
    }
    if (m == "antihoraire")
    {
        return "a";
    }
    if (m == "nord")
    {
        return "n";
    }
    if (m == "sud")
    {
        return "s";
    }
    if (m == "est")
    {
        return "e";
    }
    if(m == "ouest"){
        return "o";
    }
    else{
        return "-";
    }
}

std::string Plateau::get_mapOperator_from_pieces(std::vector<Piece *> pieces)
{
    // copie profonde de pieces
    std::vector<Piece *> pieces_copy{clone_pieces(pieces)};
   

    std::array<std::array<bool, ROW_SIZE>, COL_SIZE> unblocked{};
    for (std::array<bool, ROW_SIZE> &row : unblocked)
    {
        row.fill(true);
    }
    Plateau tmp_p{unblocked};
    for (Piece *piece : pieces_copy)
    {
        tmp_p.addPiece(piece);
    }
    std::string map{tmp_p.to_string_mapOperator()};
    return map;
}

std::string Plateau::get_map_from_pieces(std::vector<Piece *> pieces)
{
    // copie profonde de pieces
    std::vector<Piece *> pieces_copy{clone_pieces(pieces)};


    std::array<std::array<bool, ROW_SIZE>, COL_SIZE> unblocked{};
    for (std::array<bool, ROW_SIZE>& row : unblocked)
    {
        row.fill(true);
    }
    Plateau tmp_p{unblocked};
    for (Piece *piece : pieces_copy)
    {
        if(!tmp_p.addPiece(piece)) std::cout << "echec d'ajout" << std::endl;
    }
    std::string map{tmp_p.to_string_map()};
    return map;
}

std::pair<std::string, std::string> Plateau::get_maps_from_pieces(std::vector<Piece *> pieces)
{
    // copie profonde de pieces
    std::vector<Piece *> pieces_copy{clone_pieces(pieces)};

    std::array<std::array<bool, ROW_SIZE>, COL_SIZE> unblocked{};
    for (std::array<bool, ROW_SIZE>& row : unblocked)
    {
        row.fill(true);
    }
    Plateau tmp_p{unblocked};
    for (Piece *piece : pieces_copy)
    {
        tmp_p.addPiece(piece);
    }
    std::string map{tmp_p.to_string_map()};
    std::string mapOperateur{tmp_p.to_string_mapOperator()};

    return std::make_pair(map, mapOperateur);
}
std::string Plateau::to_string_map() const
{
    std::string res{};
    for (int j = 0; j < COL_SIZE; j++)
    {
        for (int i = 0; i < ROW_SIZE; i++)
        {
            if (map[i][j])
            {
                res += std::to_string(int(map[i][j]->getCouleur()));
            }
            else
            {
                res += "-";
            }
        }
        res += '\n';
    }
    return res;
};
std::string Plateau::to_string_mapOperator() const
{
    std::string res{};
    for (int j = 0; j < COL_SIZE; j++)
    {
        for (int i = 0; i < ROW_SIZE; i++)
        {
            if (map[i][j])
            {
                res += Plateau::to_string_mapOperator_value(mapOperateur[i][j]);
            }
            else
            {
                res += "-";
            }
        }
        res += '\n';
    }
    return res;
};

std::vector<Piece *> clone_pieces(std::vector<Piece *> pieces)
{
    std::vector<Piece *> pieces_copy{};
    pieces_copy.reserve(pieces.size());
    for (Piece *p : pieces)
    {
        pieces_copy.emplace_back(p->clone());
    }
    return pieces_copy;
}

void delete_pieces(std::vector<Piece *> &pieces)
{
    std::cout << pieces.size() << std::endl;
    for (unsigned i = 0; i < pieces.size(); i++)
    {
        delete pieces[i];
    }
    pieces.clear();
}

bool Plateau::are_pieces_equals(std::vector<Piece *> pieces1, std::vector<Piece *> pieces2)
{
    std::pair<std::string, std::string> p1{get_maps_from_pieces(pieces1)};
    std::pair<std::string, std::string> p2{get_maps_from_pieces(pieces1)};
    return p1.first == p2.first;
}

bool Plateau::are_pieces_equivalent(std::vector<Piece *> pieces1, std::vector<Piece *> pieces2)
{
    const std::string p1{get_map_from_pieces(pieces1)};
    const std::string p2{get_map_from_pieces(pieces2)};
    return p1 == p2;
}

bool has_an_equivalent_in(const Piece &psol, const std::vector<Piece *> &pieces)
{
    for (const Piece *p : pieces)
    {
        if (p->getCouleur() == psol.getCouleur())
        {
            if (p->is_equivalent(psol))
                return true;
        }
    }
    return false;
}
bool is_equivalently_include(const std::vector<Piece *> pieces1, const std::vector<Piece *> pieces2)
{
    for (const Piece *psol : pieces1)
    {
        if (!has_an_equivalent_in(*psol, pieces2))
        {
            return false;
        };
    }
    return true;
}

bool Plateau::is_win() const
{
    return is_equivalently_include(soluce, pieces);
}


std::ostream &operator<<(std::ostream &out, const Plateau &b)
{
    std::string res{};
    for (int j = 0; j < b.COL_SIZE; j++)
    {
        for (int i = 0; i < b.ROW_SIZE; i++)
        {
            if (b.unblocked[i][j] == false)
            {
                res += "*";
            }
            else if (b.mapOperateur[i][j] != "\0")
            {
                res += Plateau::to_string_mapOperator_value(b.mapOperateur[i][j]);
            }
            else if (b.map[i][j])
            {

                res += std::to_string(int(b.map[i][j]->getCouleur()));
            }
            else
            {
                res += "-";
            }
        }
        res += '\n';
    }
    out << res;
    return out;
}

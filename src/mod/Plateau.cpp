#include "Plateau.hpp"
#include <iostream>
#include <utility>
#include <vector>
#include <array>

/* fonction d'initialisation */

Plateau::Plateau(std::array<std::array<bool, ROW_SIZE>, COL_SIZE> unblocked) : map{}, mapconcrete{}, mapoperateur{}, unblocked{unblocked}, soluce{}, history{}
{
    for (int i = 0; i < ROW_SIZE; i++)
    {
        for (int j = 0; j < COL_SIZE; j++)
        {
            mapoperateur[i][j] = "\0";
            mapsoluce[i][j] = "\0";
            mapconcrete[i][j] = "\0";
        }
    }
};

Plateau::Plateau(const Plateau &other) : pieces{}, map{}, mapconcrete{other.mapconcrete}, mapoperateur{other.mapoperateur}, unblocked{other.unblocked}, soluce{}
{
    pieces.reserve(other.pieces.size());
    // copie profonde de pieces
    for (Piece *p : other.pieces)
    {
        Piece *tmp = p->clone();
        // copie profonde de map
        addPiece(tmp);
    }

    soluce.reserve(other.soluce.size());
    for (Piece *p : other.soluce)
    {
        Piece *tmp = p->clone();
        addSoluce(tmp);
    }

    history.reserve(other.history.size());
    for (unsigned i = 0; i < other.history.size(); i++)
    {
        std::vector<Piece *> tmp = clone_pieces(other.history[i]);
        history.push_back(tmp);
    }
}

Plateau::~Plateau()
{
    delete_pieces(pieces);
    delete_pieces(soluce);
    for (unsigned i = 0; i < history.size(); i++)
    {
        for (unsigned j = 0; j < history[i].size(); j++)
        {
            delete history[i][j];
        }
    }
    history.clear();
}

/*getter*/

std::array<std::array<std::string, Plateau::ROW_SIZE>, Plateau::COL_SIZE> Plateau::get_map_concrete() const
{
    return mapconcrete;
}

std::array<std::array<std::string, Plateau::ROW_SIZE>, Plateau::COL_SIZE> Plateau::get_map_soluce() const
{
    return mapsoluce;
}

std::array<std::array<std::string, Plateau::ROW_SIZE>, Plateau::COL_SIZE> Plateau::get_map_operateur() const
{
    return mapoperateur;
}
std::array<std::array<bool, Plateau::ROW_SIZE>, Plateau::COL_SIZE> Plateau::get_unblocked() const
{
    return unblocked;
}

/* fonctions */

bool Plateau::addPiece(Piece *p)
{
    if (p == nullptr)
    {
        return false;
    }
    if (containPiece(p))
    {
        return false;
    }
    const std::vector<Coordonnee> coords = p->getCoordinates();
    if (!addPiecesfeatInBoard(coords))
    {
        return false;
    }
    pieces.emplace_back(p);
    majMapFromPiece(*p, {});
    majMapOperatorFromPiece(*p, {});
    majMapConcreteFromPiece(*p, {});

    return true;
}

bool Plateau::addSoluce(Piece *p)
{
    if (p == nullptr)
    {
        return false;
    }
    const std::vector<Coordonnee> coords = p->getCoordinates();
    if (!addSoluceFeatInBoard(coords))
    {
        std::cout << "errreerur soluce " << std::endl;
        return false;
    }
    soluce.emplace_back(p);
    majMapSoluceFromPiece(*p, {});
    return true;
}

bool Plateau::setSoluce(std::vector<Piece *> s)
{
    for (unsigned i = 0; i < s.size(); i++)
    {
        addSoluce(s[i]);
    }
    s.clear();
    return true;
}

bool Plateau::setSoluce(const std::vector<Coordonnee> skey)
{
    Plateau p_tmp{*this};
    for (const Coordonnee &c : skey)
    {
        p_tmp.trigger(c);
    }
    // copie profonde de la copie
    std::vector<Piece *> soluce{p_tmp.pieces};
    setSoluce(soluce);
    return true;
}

bool Plateau::addSoluceFeatInBoard(const std::vector<Coordonnee> coords) const
{

    for (const Coordonnee &c : coords)
    {
        if (c.getX() < 0 || c.getX() >= ROW_SIZE || c.getY() < 0 || c.getY() >= COL_SIZE)
        {
            return false;
        }
        if (mapsoluce[c.getX()][c.getY()] != "\0")
        {
            return false;
        }
        if (unblocked[c.getX()][c.getY()] == false)
        {
            return false;
        }
    }
    return true;
};

bool Plateau::addPiecesfeatInBoard(const std::vector<Coordonnee> coords) const
{
    for (const Coordonnee &c : coords)
    {
        if (c.getX() < 0 || c.getX() >= ROW_SIZE || c.getY() < 0 || c.getY() >= COL_SIZE)
        {
            return false;
        }
        if (map[c.getX()][c.getY()])
        {
            return false;
        }
        if (unblocked[c.getX()][c.getY()] == false)
        {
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
            if (c.getX() < 0 || c.getX() >= ROW_SIZE || c.getY() < 0 || c.getY() >= COL_SIZE)
            {
                return false;
            }
            if (unblocked[c.getX()][c.getY()] == false)
                return false;
            if (newmap[c.getX()][c.getY()] == true)
                return false;
            newmap[c.getX()][c.getY()] = true;
        }
    }
    return true;
}

bool Plateau::setUnblocked(std::array<std::array<bool, ROW_SIZE>, COL_SIZE> &unblocked, const Coordonnee &c, bool value)
{
    Coordonnee newc{c.getX() / 3 * 3 + 1, c.getY() / 3 * 3 + 1};
    for (int i = -1; i < 2; i++)
    {
        for (int j = -1; j < 2; j++)
        {
            if (newc.getX() + i < 0 || newc.getX() + i >= ROW_SIZE)
            {
                return false;
            }
            if (newc.getY() + j < 0 || newc.getY() + j >= COL_SIZE)
            {
                return false;
            }
        }
    }
    for (int i = -1; i < 2; i++)
    {
        for (int j = -1; j < 2; j++)
        {
            unblocked[newc.getX() + i][newc.getY() + j] = value;
        }
    }
    return true;
}

bool Plateau::trigger(const Coordonnee &c)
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
            majMapOperatorFromPiece(*p_ptr, previous_coords);
            majMapConcreteFromPiece(*p_ptr, previous_coords);
            history.push_back(ptmp);
            return true;
        }
        else
        {
            delete_pieces(pieces);
            pieces.reserve(ptmp.size());
            for (unsigned i = 0; i < ptmp.size(); i++)
            {
                pieces.emplace_back(ptmp[i]);
            }
            majAllMap();
            return false;
        }
    }
    // suppression de ptmp car n'est pas ajouté dans history et trigger a echoué
    delete_pieces(ptmp);
    return false;
}

bool Plateau::undo()
{
    if (history.empty())
    {
        return false;
    }
    std::vector<Piece *> restored{history.back()};
    history.pop_back();
    delete_pieces(pieces);
    clearMap();
    clearMapOperator();
    clearMapConcrete();
    for (Piece *p : restored)
    {
        addPiece(p);
    }

    return true;
}
bool Plateau::historyIsEmpty() const{
    return history.empty();
}
bool Plateau::is_win() const
{
    return is_equivalently_include(soluce, pieces);
}

bool Plateau::majAllMap()
{
    clearMap();
    for (Piece *p : pieces)
    {
        majMapFromPiece(*p, {});
    }
    return true;
}
bool Plateau::majMapFromPiece(Piece &p, const std::vector<Coordonnee> &deleteCoords)
{
    for (const Coordonnee &c : deleteCoords)
    {
        map[c.getX()][c.getY()] = nullptr;
    }
    for (const Coordonnee &c : p.getCoordinates())
    {
        map[c.getX()][c.getY()] = &p;
    }
    return true;
}

bool Plateau::majAllMapConcrete()
{
    clearMapConcrete();
    for (Piece *p : pieces)
    {
        majMapConcreteFromPiece(*p, {});
    }
    return true;
}
bool Plateau::majMapConcreteFromPiece(Piece &p, const std::vector<Coordonnee> &deleteCoords)
{
    for (const Coordonnee &c : deleteCoords)
    {
        mapconcrete[c.getX()][c.getY()] = "\0";
    }
    std::string nval{std::to_string((int)p.getCouleur())};
    for (const Coordonnee &c : p.getCoordinates())
    {
        mapconcrete[c.getX()][c.getY()] = nval;
    }
    return true;
}

bool Plateau::majMapOperatorFromPiece(Piece &p, const std::vector<Coordonnee> &deleteCoords)
{
    for (const Coordonnee &c : deleteCoords)
    {
        mapoperateur[c.getX()][c.getY()] = "\0";
    }
    PieceOperateur *ptr = dynamic_cast<PieceOperateur *>(&p);
    std::vector<std::pair<Coordonnee, std::string>> vect_ope{};
    if (ptr != nullptr)
    {
        ptr->get_all_operator(vect_ope);
        for (std::pair<Coordonnee, std::string> &p : vect_ope)
        {
            mapoperateur[p.first.getX()][p.first.getY()] = to_char_mapOperator_value(p.second);
        }
    }
    return true;
}
bool Plateau::majAllMapOperator()
{
    clearMapOperator();
    for (Piece *p : pieces)
    {
        majMapOperatorFromPiece(*p, {});
    }
    return true;
}

bool Plateau::majMapSoluceFromPiece(Piece &p, const std::vector<Coordonnee> &deleteCoords)
{
    for (const Coordonnee &c : deleteCoords)
    {
        mapsoluce[c.getX()][c.getY()] = "\0";
    }
    std::string nval{to_char_mapSoluce_value(std::to_string((int)p.getCouleur()))};
    for (const Coordonnee &c : p.getCoordinates())
    {
        mapsoluce[c.getX()][c.getY()] = nval;
    }
    return true;
}

bool Plateau::clearMap()
{
    for (std::array<Piece *, COL_SIZE> &row : map)
    {
        row.fill(nullptr);
    }
    return true;
}
bool Plateau::clearMapConcrete()
{
    for (std::array<std::string, COL_SIZE> &row : mapconcrete)
    {
        row.fill("\0");
    }
    return true;
}
bool Plateau::clearMapOperator()
{
    for (std::array<std::string, COL_SIZE> &row : mapoperateur)
    {
        row.fill("\0");
    }
    return true;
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
    for (std::array<bool, ROW_SIZE> &row : unblocked)
    {
        row.fill(true);
    }
    Plateau tmp_p{unblocked};
    for (Piece *piece : pieces_copy)
    {
        if (!tmp_p.addPiece(piece))
            std::cout << "echec d'ajout" << std::endl; // bizarre si ca affiche et cela remettrait toute mon existence en question
    }
    std::string map{tmp_p.to_string_map()};
    return map;
}
std::pair<std::string, std::string> Plateau::get_maps_from_pieces(std::vector<Piece *> pieces)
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
            if (mapoperateur[i][j] != "\0")
            {
                res += mapoperateur[i][j];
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
std::string Plateau::to_char_mapOperator_value(std::string m)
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
    if (m == "ouest")
    {
        return "o";
    }
    else
    {
        return "-";
    }
}

std::string Plateau::to_char_mapSoluce_value(std::string c)
{
    if (c == "0")
        return "r";
    if (c == "1")
        return "b";
    if (c == "2")
        return "g";
    if (c == "3")
        return "f";
    if (c == "4")
        return "p";
    if (c == "5")
        return "m";
    if (c == "6")
        return "y";
    return "?";
}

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
    for (unsigned i = 0; i < pieces.size(); i++)
    {
        if (pieces[i] != nullptr)
            delete pieces[i];
    }
    pieces.clear();
}

bool Plateau::are_pieces_equals(std::vector<Piece *> pieces1, std::vector<Piece *> pieces2)
{
    std::pair<std::string, std::string> p1{get_maps_from_pieces(pieces1)};
    std::pair<std::string, std::string> p2{get_maps_from_pieces(pieces2)};
    return (p1.first == p2.first) && (p1.second == p2.second);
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
            else if (b.mapoperateur[i][j] != "\0")
            {
                res += b.mapoperateur[i][j];
            }
            else if (b.mapconcrete[i][j] != "\0")
            {

                res += b.mapconcrete[i][j];
            }
            else if (b.mapsoluce[i][j] != "\0")
            {
                res += b.mapsoluce[i][j];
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
bool Plateau::operator==(const Plateau &p) const
{
    return are_pieces_equals(this->pieces, p.pieces) && p.unblocked == unblocked;
};

bool Plateau::operator<(const Plateau &p) const
{
    std::pair<std::string, std::string> maps1{get_maps_from_pieces(pieces)};
    std::pair<std::string, std::string> maps2{get_maps_from_pieces(p.pieces)};
    return std::make_pair(maps1, unblocked) < std::make_pair(maps2, p.unblocked);
};

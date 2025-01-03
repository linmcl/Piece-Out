#include "Board.hpp"
#include <iostream>
#include <utility>
#include <vector>
#include <array>

/* fonction d'initialisation */

Board::Board(std::array<std::array<bool, ROW_SIZE>, COL_SIZE> unblocked) : map{}, mapconcrete{}, mapoperateur{}, unblocked{unblocked}, soluce{}, history{}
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

Board::Board(const Board &other) : pieces{}, map{}, mapconcrete{other.mapconcrete}, mapoperateur{other.mapoperateur}, unblocked{other.unblocked}, soluce{}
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

Board::~Board()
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

std::array<std::array<std::string, Board::ROW_SIZE>, Board::COL_SIZE> Board::get_map_concrete() const
{
    return mapconcrete;
}

std::array<std::array<std::string, Board::ROW_SIZE>, Board::COL_SIZE> Board::get_map_soluce() const
{
    return mapsoluce;
}

std::array<std::array<std::string, Board::ROW_SIZE>, Board::COL_SIZE> Board::get_map_operateur() const
{
    return mapoperateur;
}
std::array<std::array<bool, Board::ROW_SIZE>, Board::COL_SIZE> Board::get_unblocked() const
{
    return unblocked;
}

/* fonctions */

bool Board::addPiece(Piece *p)
{
    if (p == nullptr)
    {
        return false;
    }
    if (containPiece(p))
    {
        return false;
    }
    const std::vector<Coordinate> coords = p->getCoordinates();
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

bool Board::addSoluce(Piece *p)
{
    if (p == nullptr)
    {
        return false;
    }
    const std::vector<Coordinate> coords = p->getCoordinates();
    if (!addSoluceFeatInBoard(coords))
    {
        return false;
    }
    soluce.emplace_back(p);
    majMapSoluceFromPiece(*p, {});
    return true;
}

bool Board::setSoluce(std::vector<Piece *> s)
{
    for (unsigned i = 0; i < s.size(); i++)
    {
        addSoluce(s[i]);
    }
    s.clear();
    return true;
}

bool Board::setSoluce(const std::vector<Coordinate> skey)
{
    Board p_tmp{*this};
    for (const Coordinate &c : skey)
    {
        p_tmp.trigger(c);
    }
    // copie profonde de la copie
    std::vector<Piece *> soluce{p_tmp.pieces};
    setSoluce(soluce);
    return true;
}

bool Board::addSoluceFeatInBoard(const std::vector<Coordinate> coords) const
{

    for (const Coordinate &c : coords)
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

bool Board::addPiecesfeatInBoard(const std::vector<Coordinate> coords) const
{
    for (const Coordinate &c : coords)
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

bool Board::containPiece(const Piece *const p) const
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

bool Board::is_valid_set_of_pieces(const std::vector<Piece *> &pieces) const
{
    std::array<std::array<bool, ROW_SIZE>, COL_SIZE> newmap{};
    for (unsigned i = 0; i < pieces.size(); i++)
    {
        if (pieces[i] == nullptr)
            return false;
        std::vector<Coordinate> coords{pieces[i]->getCoordinates()};
        for (const Coordinate &c : coords)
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

bool Board::setUnblocked(std::array<std::array<bool, ROW_SIZE>, COL_SIZE> &unblocked, const Coordinate &c, bool value)
{
    Coordinate newc{c.getX() / 3 * 3 + 1, c.getY() / 3 * 3 + 1};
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

bool Board::trigger(const Coordinate &c)
{
    Piece *p_ptr = map[c.getX()][c.getY()];
    if (p_ptr == nullptr)
        return false;

    // copie profonde de pieces a mettre dans history
    std::vector<Piece *> ptmp{clone_pieces(pieces)};

    std::vector<Coordinate> previous_coords{p_ptr->getCoordinates()};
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

bool Board::undo()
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
bool Board::historyIsEmpty() const{
    return history.empty();
}
bool Board::is_win() const
{
    return is_equivalently_include(soluce, pieces);
}

bool Board::majAllMap()
{
    clearMap();
    for (Piece *p : pieces)
    {
        majMapFromPiece(*p, {});
    }
    return true;
}
bool Board::majMapFromPiece(Piece &p, const std::vector<Coordinate> &deleteCoords)
{
    for (const Coordinate &c : deleteCoords)
    {
        map[c.getX()][c.getY()] = nullptr;
    }
    for (const Coordinate &c : p.getCoordinates())
    {
        map[c.getX()][c.getY()] = &p;
    }
    return true;
}

bool Board::majAllMapConcrete()
{
    clearMapConcrete();
    for (Piece *p : pieces)
    {
        majMapConcreteFromPiece(*p, {});
    }
    return true;
}
bool Board::majMapConcreteFromPiece(const Piece &p, const std::vector<Coordinate> &deleteCoords)
{
    for (const Coordinate &c : deleteCoords)
    {
        mapconcrete[c.getX()][c.getY()] = "\0";
    }
    std::string nval{std::to_string((int)p.getColor())};
    for (const Coordinate &c : p.getCoordinates())
    {
        mapconcrete[c.getX()][c.getY()] = nval;
    }
    return true;
}

bool Board::majMapOperatorFromPiece(Piece &p, const std::vector<Coordinate> &deleteCoords)
{
    for (const Coordinate &c : deleteCoords)
    {
        mapoperateur[c.getX()][c.getY()] = "\0";
    }
    PieceOperateur *ptr = dynamic_cast<PieceOperateur *>(&p);
    std::vector<std::pair<Coordinate, std::string>> vect_ope{};
    if (ptr != nullptr)
    {
        ptr->get_all_operator(vect_ope);
        for (std::pair<Coordinate, std::string> &p : vect_ope)
        {
            mapoperateur[p.first.getX()][p.first.getY()] = to_char_mapOperator_value(p.second);
        }
    }
    return true;
}
bool Board::majAllMapOperator()
{
    clearMapOperator();
    for (Piece *p : pieces)
    {
        majMapOperatorFromPiece(*p, {});
    }
    return true;
}

bool Board::majMapSoluceFromPiece(const Piece &p, const std::vector<Coordinate> &deleteCoords)
{
    for (const Coordinate &c : deleteCoords)
    {
        mapsoluce[c.getX()][c.getY()] = "\0";
    }
    std::string nval{to_char_mapSoluce_value(std::to_string((int)p.getColor()))};
    for (const Coordinate &c : p.getCoordinates())
    {
        mapsoluce[c.getX()][c.getY()] = nval;
    }
    return true;
}

bool Board::clearMap()
{
    for (std::array<Piece *, COL_SIZE> &row : map)
    {
        row.fill(nullptr);
    }
    return true;
}
bool Board::clearMapConcrete()
{
    for (std::array<std::string, COL_SIZE> &row : mapconcrete)
    {
        row.fill("\0");
    }
    return true;
}
bool Board::clearMapOperator()
{
    for (std::array<std::string, COL_SIZE> &row : mapoperateur)
    {
        row.fill("\0");
    }
    return true;
}

std::string Board::get_mapOperator_from_pieces(const std::vector<Piece *>& pieces)
{
    // copie profonde de pieces
    std::vector<Piece *> pieces_copy{clone_pieces(pieces)};

    std::array<std::array<bool, ROW_SIZE>, COL_SIZE> unblocked{};
    for (std::array<bool, ROW_SIZE> &row : unblocked)
    {
        row.fill(true);
    }
    Board tmp_p{unblocked};
    for (Piece *piece : pieces_copy)
    {
        tmp_p.addPiece(piece);
    }
    std::string map{tmp_p.to_string_mapOperator()};
    return map;
}
std::string Board::get_map_from_pieces(const std::vector<Piece *>& pieces)
{
    // copie profonde de pieces
    std::vector<Piece *> pieces_copy{clone_pieces(pieces)};

    std::array<std::array<bool, ROW_SIZE>, COL_SIZE> unblocked{};
    for (std::array<bool, ROW_SIZE> &row : unblocked)
    {
        row.fill(true);
    }
    Board tmp_p{unblocked};
    for (Piece *piece : pieces_copy)
    {
        if (!tmp_p.addPiece(piece))
            std::cout << "echec d'ajout" << std::endl; // bizarre si affiche, cela remettrait toute mon existence en question
    }
    std::string map{tmp_p.to_string_map()};
    return map;
}
std::pair<std::string, std::string> Board::get_maps_from_pieces(std::vector<Piece *> pieces)
{
    // copie profonde de pieces
    std::vector<Piece *> pieces_copy{clone_pieces(pieces)};

    std::array<std::array<bool, ROW_SIZE>, COL_SIZE> unblocked{};
    for (std::array<bool, ROW_SIZE> &row : unblocked)
    {
        row.fill(true);
    }
    Board tmp_p{unblocked};
    for (Piece *piece : pieces_copy)
    {
        tmp_p.addPiece(piece);
    }
    std::string map{tmp_p.to_string_map()};
    std::string mapOperateur{tmp_p.to_string_mapOperator()};

    return std::make_pair(map, mapOperateur);
}

std::string Board::to_string_map() const
{
    std::string res{};
    for (int j = 0; j < COL_SIZE; j++)
    {
        for (int i = 0; i < ROW_SIZE; i++)
        {
            if (map[i][j])
            {
                res += std::to_string(int(map[i][j]->getColor()));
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
std::string Board::to_string_mapOperator() const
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
std::string Board::to_char_mapOperator_value(std::string m)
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
    if (m == "NORTH")
    {
        return "n";
    }
    if (m == "SOUTH")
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

std::string Board::to_char_mapSoluce_value(std::string c)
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

bool Board::are_pieces_equals(const std::vector<Piece *>& pieces1,const  std::vector<Piece *>& pieces2)
{
    std::pair<std::string, std::string> p1{get_maps_from_pieces(pieces1)};
    std::pair<std::string, std::string> p2{get_maps_from_pieces(pieces2)};
    return (p1.first == p2.first) && (p1.second == p2.second);
}

bool Board::are_pieces_equivalent(const std::vector<Piece *>& pieces1,const std::vector<Piece *>& pieces2)
{
    const std::string p1{get_map_from_pieces(pieces1)};
    const std::string p2{get_map_from_pieces(pieces2)};
    return p1 == p2;
}

bool has_an_equivalent_in(const Piece &psol, const std::vector<Piece *> &pieces)
{
    for (const Piece *p : pieces)
    {
        if (p->getColor() == psol.getColor())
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

std::ostream &operator<<(std::ostream &out, const Board &b)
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
bool Board::operator==(const Board &p) const
{
    return are_pieces_equals(this->pieces, p.pieces) && p.unblocked == unblocked;
};

bool Board::operator<(const Board &p) const
{
    std::pair<std::string, std::string> maps1{get_maps_from_pieces(pieces)};
    std::pair<std::string, std::string> maps2{get_maps_from_pieces(p.pieces)};
    return std::make_pair(maps1, unblocked) < std::make_pair(maps2, p.unblocked);
};

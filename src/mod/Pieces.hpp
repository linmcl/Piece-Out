#ifndef _PIECES
#define _PIECES

#include <iostream>
#include "Piece.hpp"

class Pieces
{
private:
    std::vector<Piece*> pieces;
public:
    Pieces();
    ~Pieces();
    void emplace_back(Piece*);
    void reserve(unsigned);
    unsigned size()const;
    void clear();
    bool is_equivalently_include(const Pieces&);
    bool has_an_equivalent_in(const Piece&);
    Pieces clone(); 
};

#endif 
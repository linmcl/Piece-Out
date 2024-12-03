#include "Pieces.hpp"
#include <iostream>


Pieces::Pieces():pieces{}{
}

Pieces::~Pieces(){
    for (unsigned i = 0; i < pieces.size(); i++)
    {
        if (pieces[i] != nullptr)
            delete pieces[i];
    }
    pieces.clear();
}

void Pieces::emplace_back(Piece* p ){
    pieces.emplace_back(p);
}

void Pieces::reserve(unsigned i){
    pieces.reserve(i);
}

unsigned Pieces::size()const{
    return pieces.size();
}

void Pieces::clear(){
    pieces.clear();
}

bool Pieces::is_equivalently_include(const Pieces& pieces2){

 for (const Piece *psol : pieces)
    {
        if (!has_an_equivalent_in(*psol))
        {
            return false;
        };
    }
    return true;
    
}
    
bool Pieces::has_an_equivalent_in(const Piece& psol){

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

Pieces Pieces::clone(){

    Pieces pieces_copy{};
    pieces_copy.reserve(pieces.size());
    for (Piece *p : pieces)
    {
        pieces_copy.emplace_back(p->clone());
    }
    return pieces_copy;
}
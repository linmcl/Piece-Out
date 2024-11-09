
#include "PieceOperateur.hpp"
#include "Piece.hpp"
#include <iostream>

class Plateau
{
private:
    
public:
    Plateau(/* args */);
    ~Plateau();
    bool trigger(PieceOperateur& );
    void update(std::vector<std::pair<std::pair<int,int>,Piece&>>);

};

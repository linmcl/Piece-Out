#ifndef _PIECECONCRETE
#define _PIECECONCRETE

#include <iostream>
#include "Piece.hpp"

class PieceConcrete : public Piece {
	public :
	std::vector<std::pair<int, int>> coordinates;

	PieceConcrete(const std::vector<std::pair<int, int>>& coords);
	const std::vector<std::pair<int, int>>& getCoordinates() const;
	void trigger(const std::pair<int,int> & coord, Piece &origin);
	void accept(const PieceOperateur & v);
    
};

#endif
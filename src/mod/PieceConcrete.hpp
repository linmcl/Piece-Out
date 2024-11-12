#ifndef _PIECECONCRETE
#define _PIECECONCRETE

#include <iostream>
#include "Piece.hpp"

class PieceConcrete : public Piece {
public:
	std::vector<Coordonnee> coordinates;
	std::vector<PieceOperateur*> operators;
public:

	PieceConcrete(std::initializer_list<Coordonnee> liste);
	~PieceConcrete();

	const std::vector<Coordonnee>& getCoordinates() const;
	void trigger(const Coordonnee& coord, Piece &origin);
	void accept(const PieceOperateur & v);
	void addOperators(PieceOperateur* ops);
};

#endif
#ifndef _PIECECONCRETE
#define _PIECECONCRETE

#include <iostream>
#include "Piece.hpp"

class PieceConcrete : public Piece {
private:
	std::vector<Coordonnee> coordinates;
public:

	/* fonctions Initialisation Destructeur */

	PieceConcrete(std::initializer_list<Coordonnee> liste);
	~PieceConcrete();

	/* fonctions */

	const std::vector<Coordonnee>& getCoordinates() const;
	void trigger(const Coordonnee& coord, Piece &origin);
	void accept(const PieceOperateur & v);


	/* friends */
	friend class PieceOperateur; 
};

#endif
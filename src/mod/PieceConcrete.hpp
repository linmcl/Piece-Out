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
	PieceConcrete(const PieceConcrete&);

	/* fonctions */

	const std::vector<Coordonnee>& getCoordinates() const;
	void trigger(const Coordonnee& coord, Piece &origin);
	void accept(const PieceOperateur & v);
	Piece* clone() const ; 

	static void pp_coordinates(const std::vector<Coordonnee>&); 


	/* friends */
	friend class PieceOperateur; 
};

#endif
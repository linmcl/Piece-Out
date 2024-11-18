#ifndef _PIECECONCRETE
#define _PIECECONCRETE

#include <iostream>
#include "OrientationSymetrie.hpp"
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
	/*obsolete*/
	void trigger(const Coordonnee& coord, Piece &origin);
	void accept(const PieceOperateur & v);

	virtual void trigger(const Coordonnee& coord, OrientationDeplacement o, Piece& origin);
	virtual void trigger(const Coordonnee& coord, OrientationRotation, Piece& origin);
	virtual void trigger(const Coordonnee& coord, OrientationSymetrie, Piece& origin);

	std::string to_string()const; 

	virtual Piece* clone() const;

	/* friends */
	friend class PieceOperateur; 
};

#endif

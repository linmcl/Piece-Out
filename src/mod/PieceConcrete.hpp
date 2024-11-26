#ifndef _PIECECONCRETE
#define _PIECECONCRETE

#include <initializer_list>
#include <iostream>
#include <vector>
#include "Coordonnee.hpp"
#include "OrientationSymetrie.hpp"
#include "Piece.hpp"

class PieceConcrete : public Piece {
private:
	std::vector<Coordonnee> coordinates;
public:

	/* fonctions Initialisation Destructeur */

	PieceConcrete(std::initializer_list<Coordonnee> liste);
        PieceConcrete();
        ~PieceConcrete();
	PieceConcrete(const PieceConcrete&);

	/* fonctions */

        const std::vector<Coordonnee>& getCoordinates() const;
        void addCoord(Coordonnee coord);
        void addCoords(std::initializer_list<Coordonnee> liste);
        /*obsolete*/
	void trigger(const Coordonnee& coord, Piece &origin);
	void accept(const PieceOperateur & v);

	

	std::string to_string()const; 

	virtual Piece* clone() const;

	/* friends */
	friend class PieceOperateur; 
};

#endif

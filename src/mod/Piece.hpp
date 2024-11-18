#ifndef _PIECE
#define _PIECE

#include <utility>
#include <vector>
#include "Coordonnee.hpp"
#include "OrientationDeplacement.hpp"
#include "OrientationRotation.hpp"
#include "OrientationSymetrie.hpp"

class PieceOperateur;

class Piece {
public :
	/* fonctions Initialisation Destructeur */

	Piece() = default ; 
	virtual ~Piece();

	/* fonctions */

	virtual const std::vector<Coordonnee>& getCoordinates() const =0 ;

	/*OBSOLETE*/
	virtual void trigger(const Coordonnee& coord , Piece &origin)=0;
	/*OBSOLETE*/
	void trigger(const Coordonnee & coord);

	void trigger(const Coordonnee & coord, OrientationDeplacement);
	void trigger(const Coordonnee& coord, OrientationRotation);
	void trigger(const Coordonnee& coord, OrientationSymetrie);

	/* if *this correspond to the relativePos and Orientation then accept it else move to the source */
	virtual void trigger(const Coordonnee& coord,OrientationDeplacement,Piece& origin) = 0;
	virtual void trigger(const Coordonnee& coord,OrientationRotation,Piece& origin) = 0;
        virtual void trigger(const Coordonnee& coord,OrientationSymetrie,Piece& origin) = 0;

	virtual void accept(const PieceOperateur &v)=0;

	virtual Piece* clone() const =0; 
	virtual std::string to_string()const =0;

	friend std::ostream& operator<<(std::ostream& out ,const Piece&);

};



#endif 

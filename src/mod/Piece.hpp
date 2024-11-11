#ifndef _PIECE
#define _PIECE

#include <utility>
#include <vector>
#include "Coordonnee.hpp"

class PieceOperateur;
class Piece {
	public :
	virtual ~Piece();


	virtual void trigger(const Coordonnee& coord , Piece &origin)=0;
	void trigger(const Coordonnee & coord );
	virtual const std::vector<Coordonnee>& getCoordinates() const =0 ;
	virtual void accept(const PieceOperateur &v)=0;
};

#endif 
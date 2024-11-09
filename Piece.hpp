#ifndef _PIECE
#define _PIECE

#include <utility>
#include <vector>

class PieceOperateur;
class Piece {
	public :
	virtual void trigger(const std::pair<int,int> & coord , Piece &origin)=0;
	void trigger(const std::pair<int,int> & coord );
	virtual const std::vector<std::pair<int, int>>& getCoordinates() const =0 ;
	virtual void accept(const PieceOperateur &v)=0;
};

#endif 
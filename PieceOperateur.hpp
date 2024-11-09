#ifndef _PIECEOPERATEUR
#define _PIECEOPERATEUR


#include "Piece.hpp"
#include <iostream>

class OperateurDeplacement;
class OperateurRotation;
class OperateurSymetrie;
class PieceConcrete;
class PieceOperateur : public Piece {
	public:
	Piece & source;
	std::pair<int, int> position;

	PieceOperateur(Piece & source, const std::pair<int,int> & position);

	const std::vector<std::pair<int, int>>& getCoordinates() const ;
	void trigger(const std::pair<int,int> & relativePos, Piece &origin);
	virtual void mapPosition(std::pair<int, int> &) const =0; 
	virtual void visit(PieceConcrete &p) const;
	
	virtual void visit(OperateurDeplacement &) const =0;
	virtual void visit(OperateurRotation &) const =0;
	virtual void visit(OperateurSymetrie &) const =0;

	virtual void accept(const PieceOperateur &v)=0;
};

#endif
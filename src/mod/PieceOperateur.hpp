#ifndef _PIECEOPERATEUR
#define _PIECEOPERATEUR


#include "Piece.hpp"
#include "PieceConcrete.hpp"
#include <iostream>

class OperateurDeplacement;
class OperateurRotation;
class OperateurSymetrie;
class PieceConcrete;
class PieceOperateur : public Piece {
	public:
	PieceConcrete& source;
	Coordonnee& position;
	int idxposition;

	PieceOperateur( PieceConcrete & source,Coordonnee & position,int idxpos);
	~PieceOperateur();


	const std::vector<Coordonnee>& getCoordinates() const ;
	const Coordonnee& getPosition() const;

	void trigger(const Coordonnee & relativePos, Piece &origin);
	virtual void mapPosition(Coordonnee &) const =0; 
	
	virtual void visit(PieceConcrete &p) const;
	
	virtual void visit(OperateurDeplacement &) const =0;
	virtual void visit(OperateurRotation &) const =0;
	virtual void visit(OperateurSymetrie &) const =0;

	virtual void accept(const PieceOperateur &v)=0;
};

#endif
#ifndef _OPERATEURDEPLACEMENT
#define _OPERATEURDEPLACEMENT

#include <iostream>
#include "PieceOperateur.hpp"

enum OrientationDeplacement {NORD, SUD, EST, OUEST};


class OperateurDeplacement : public PieceOperateur
{
	private : 
	OrientationDeplacement sens;

	public:
	OperateurDeplacement(PieceConcrete & source, Coordonnee & position,int idxpos, OrientationDeplacement sens);
	virtual void accept(const PieceOperateur &v) ;
	virtual void visit(OperateurDeplacement &x) const ;
	virtual void visit(OperateurRotation &x) const;
	virtual void visit(OperateurSymetrie &x) const;
	
	virtual void mapPosition( Coordonnee & pos) const;
};

#endif
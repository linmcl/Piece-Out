#ifndef _OPERATEURDEPLACEMENT
#define _OPERATEURDEPLACEMENT

#include <iostream>
#include "PieceOperateur.hpp"

enum OrientationDeplacement {NORD, SUD, EST, OUEST};


class OperateurDeplacement : public PieceOperateur
{
	public:
	OrientationDeplacement sens;
	OperateurDeplacement(Piece & source, const std::pair<int,int> & position, OrientationDeplacement sens);
	virtual void accept(const PieceOperateur &v) ;
	virtual void visit(OperateurDeplacement &x) const ;
	virtual void visit(OperateurRotation &x) const;
	virtual void visit(OperateurSymetrie &x) const;
	
	virtual void mapPosition( std::pair<int, int> & pos) const;
};

#endif
#ifndef _OPERATEURROTATION
#define _OPERATEURROTATION

#include <iostream>
#include "PieceOperateur.hpp"

enum OrientationRotation {HORAIRE,ANTIHORAIRE};

class OperateurRotation : public PieceOperateur
{
private:
	OrientationRotation sens;

public:
	OperateurRotation(PieceConcrete & source, Coordonnee & position,int idxpos, OrientationRotation sens);
	virtual void accept(const PieceOperateur &v) ;
	virtual void visit(OperateurDeplacement &x) const ;
	virtual void visit(OperateurRotation &x) const;
	virtual void visit(OperateurSymetrie &x) const;
	
	virtual void mapPosition( Coordonnee & pos) const;
};

#endif
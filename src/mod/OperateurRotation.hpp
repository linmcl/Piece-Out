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
	/* fonctions Initialisation Destructeur */
	OperateurRotation(Piece * source, Coordonnee position,int idxpos, OrientationRotation sens);
	~OperateurRotation() =default;
	OperateurRotation(const OperateurRotation&);

	/* fonctions */
	virtual void accept(const PieceOperateur &v);
	virtual void visit(OperateurDeplacement &x) const;
	virtual void visit(OperateurRotation &x) const;
	virtual void visit(OperateurSymetrie &x) const;
	
	virtual void mapPosition( Coordonnee & pos) const; 
	virtual Piece* clone() const; 


	/* friends */
	friend class OperateurDeplacement; // a changer 
	friend class OperateurSymetrie;
};

#endif
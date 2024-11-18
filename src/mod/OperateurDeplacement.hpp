#ifndef _OPERATEURDEPLACEMENT
#define _OPERATEURDEPLACEMENT

#include <iostream>
#include "OrientationSymetrie.hpp"
#include "PieceOperateur.hpp"
#include "OrientationDeplacement.hpp"


class OperateurDeplacement : public PieceOperateur
{
private : 
	OrientationDeplacement sens;

public:
	/* fonctions Initialisation Destructeur */
	OperateurDeplacement(Piece* source, Coordonnee position,int idxpos, OrientationDeplacement sens);
	~OperateurDeplacement() =default;
	OperateurDeplacement(const OperateurDeplacement& );

	/* fonctions*/

	virtual void visit(OperateurDeplacement &x) const;
	virtual void visit(OperateurRotation &x) const;
	virtual void visit(OperateurSymetrie &x) const;
	virtual void accept(const PieceOperateur &v);
	virtual void mapPosition( Coordonnee & pos) const;

	virtual bool isRotation(OrientationRotation)const ;
	virtual bool isDeplacement(OrientationDeplacement)const;
        virtual bool isSymetrie(OrientationSymetrie) const;


	virtual Piece* clone()const;
	/* friends */

	friend class OperateurRotation; //a changer
	friend class OperateurSymetrie;
};

#endif

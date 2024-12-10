#ifndef _OPERATEURROTATION
#define _OPERATEURROTATION

#include <iostream>
#include "PieceOperateur.hpp"
#include "OrientationRotation.hpp"



class OperateurRotation : public PieceOperateur
{
private:
	OrientationRotation sens;

public:
	/* fonctions Initialisation Destructeur */
	OperateurRotation(Piece * source, Coordonnee position, OrientationRotation sens);
    ~OperateurRotation() =default;
	OperateurRotation(const OperateurRotation&);

	/* fonctions */
	virtual void accept(const PieceOperateur &v);

	virtual void mapPosition( Coordonnee & pos) const; 
	void mapOperateur(OperateurDeplacement&) const;
	void mapOperateur(OperateurRotation&)const ; 
	void mapOperateur(OperateurSymetrie&)const ; 	

	virtual void visit(OperateurDeplacement&)const;
	virtual void visit(OperateurRotation&)const;
	virtual void visit(OperateurSymetrie&)const;

	virtual Piece* clone() const; 

	virtual std::string to_string_operator()const;
	
	OperateurDeplacement& operator=(const OperateurDeplacement& ) = delete ; 	
	/*friend*/
	friend class OperateurDeplacement;
	friend class OperateurSymetrie;

};

#endif

#ifndef _OPERATEURDEPLACEMENT
#define _OPERATEURDEPLACEMENT

#include <iostream>
#include "OrientationSymetrie.hpp"
#include "PieceOperateur.hpp"
#include "OrientationDeplacement.hpp"

class OperateurDeplacement : public PieceOperateur
{
private:
	OrientationDeplacement sens;

public:
	~OperateurDeplacement() = default;

	virtual std::string to_string_operator() const;

	virtual Piece *clone() const;

private:
	/* fonctions Initialisation Destructeur */
	OperateurDeplacement(Piece *source, Coordonnee position, OrientationDeplacement sens);
	OperateurDeplacement(const OperateurDeplacement &);
	/* fonctions*/

	virtual void accept(const PieceOperateur &v);
	virtual void mapPosition(Coordonnee &pos) const;
	void mapOperateur(OperateurDeplacement &) const;
	void mapOperateur(OperateurRotation &) const;
	void mapOperateur(OperateurSymetrie &) const;

	virtual void visit(OperateurDeplacement &) const;
	virtual void visit(OperateurRotation &) const;
	virtual void visit(OperateurSymetrie &) const;

	OperateurDeplacement &operator=(OperateurDeplacement &) = delete;

	/*friend*/
	friend class OperateurRotation;
	friend class OperateurSymetrie;
	friend class PieceBuilder;

	friend class testPieceOperateur;
	friend class testPlateau;
};

#endif

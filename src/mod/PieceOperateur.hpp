#ifndef _PIECEOPERATEUR
#define _PIECEOPERATEUR

#include "OrientationSymetrie.hpp"
#include "Piece.hpp"
#include "PieceConcrete.hpp"
#include "Coordonnee.hpp"
#include <iostream>


class OperateurDeplacement;
class OperateurRotation;
class OperateurSymetrie;
class PieceConcrete;
class PieceOperateur : public Piece {
protected:
	Piece* source;
	Coordonnee position;

public : 
	/* Constructor Destructor Copy */
	~PieceOperateur();	

	void get_all_operator(std::vector<std::pair<Coordonnee,std::string>>&)const ; 
	virtual const std::vector<Coordonnee>& getCoordinates() const ;
	virtual Couleur getCouleur()const;
	const Coordonnee& getPosition() const;

    virtual bool is_equivalent(const Piece& p)const;

	virtual std::string to_string_concrete()const;
	virtual std::string to_string_operator() const =0 ; 

private : 
	PieceOperateur( Piece * source,Coordonnee position);
	PieceOperateur(const PieceOperateur&);

	/* if this *this correspond to the relativePos then accept it else move to the source */
	bool trigger(const Coordonnee & relativePos, Piece &origin);

	/*apply an action on Coordonnee */
	virtual void mapPosition(Coordonnee &) const =0; 

	virtual void mapOperateur(OperateurDeplacement &) const = 0;
	virtual void mapOperateur(OperateurRotation &) const = 0;
	virtual void mapOperateur(OperateurSymetrie &) const = 0 ;


	virtual void visit(PieceConcrete &p) const;
	virtual void visit(OperateurDeplacement&)const=0;
	virtual void visit(OperateurRotation&)const=0;
	virtual void visit(OperateurSymetrie&)const=0;

	PieceOperateur& operator=(const PieceOperateur&) = delete;

	friend class OperateurDeplacement;
	friend class OperateurSymetrie;
	friend class OperateurRotation;
	friend class PieceConcrete; 
};

#endif

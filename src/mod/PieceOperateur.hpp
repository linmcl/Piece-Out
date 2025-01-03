#ifndef _PIECEOPERATEUR
#define _PIECEOPERATEUR

#include "OrientationSymetrie.hpp"
#include "Piece.hpp"
#include "PieceConcrete.hpp"
#include "Coordinate.hpp"
#include <iostream>


class OperateurDeplacement;
class OperateurRotation;
class OperateurSymetrie;
class PieceConcrete;
class PieceOperateur : public Piece {
protected:
	Piece* source;
	Coordinate position;

public : 
	/* Constructor Destructor Copy */
	~PieceOperateur();	

	void get_all_operator(std::vector<std::pair<Coordinate,std::string>>&)const ; 
	virtual const std::vector<Coordinate>& getCoordinates() const ;
	virtual Color getColor()const;
	const Coordinate& getPosition() const;

    virtual bool is_equivalent(const Piece& p)const;

	virtual std::string to_string_concrete()const;
	virtual std::string to_string_operator() const =0 ; 

private : 
	PieceOperateur( Piece * source,Coordinate position);
	PieceOperateur(const PieceOperateur&);

	/* if this *this correspond to the relativePos then accept it else move to the source */
	bool trigger(const Coordinate & relativePos, Piece &origin);

	/*apply an action on Coordinate */
	virtual void mapPosition(Coordinate &) const =0; 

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

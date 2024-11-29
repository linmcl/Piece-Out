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
	const int idxposition ; // a voir si on garde l'indice dans le tableau ou si 

public : 
	/* Constructor Destructor Copy */
	PieceOperateur( Piece * source,Coordonnee position,int idxpos);
  	PieceOperateur( Coordonnee position,int idxpos);
~PieceOperateur();	
	PieceOperateur(const PieceOperateur&);

	/* Getter Setter */
	const Coordonnee& getPosition() const;
	const int getidxPosition() const;
        const void setSource( Piece* piece);

	/* fonctions*/

	virtual const std::vector<Coordonnee>& getCoordinates() const ;
	
	/* if this *this correspond to the relativePos then accept it else move to the source */
	bool trigger(const Coordonnee & relativePos, Piece &origin);

	/*apply an action on Coordonnee */
	virtual void mapPosition(Coordonnee &) const =0; 
	
	virtual void visit(PieceConcrete &p) const;

	virtual void visit(OperateurDeplacement&)const=0;
	virtual void visit(OperateurRotation&)const=0;
	virtual void visit(OperateurSymetrie&)const=0;

	virtual std::string to_string_concrete()const;
	virtual std::string to_string_operator() const =0 ; 
	void get_all_operator(std::vector<std::pair<Coordonnee,std::string>>&)const ; 



};

#endif

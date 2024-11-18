#ifndef _PIECEOPERATEUR
#define _PIECEOPERATEUR


#include "OrientationSymetrie.hpp"
#include "Piece.hpp"
#include "PieceConcrete.hpp"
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
	~PieceOperateur();	
	PieceOperateur(const PieceOperateur&);

	/* Getter Setter */
	const Coordonnee& getPosition() const;
	const int getidxPosition() const ;

	/* fonctions*/

	virtual const std::vector<Coordonnee>& getCoordinates() const ;
	
	/* if this *this correspond to the relativePos then accept it else move to the source */
	/*OBSOLETE*/
	void trigger(const Coordonnee & relativePos, Piece &origin);

	/*apply an action on Coordonnee */
	virtual void mapPosition(Coordonnee &) const =0; 
	
	virtual void visit(PieceConcrete &p) const;
	virtual void visit(OperateurDeplacement &) const =0;
	virtual void visit(OperateurRotation &) const =0;
	virtual void visit(OperateurSymetrie &) const =0;
	
	virtual void accept(const PieceOperateur &v)=0;

	/* if *this correspond to the relativePos and Orientation then accept it else move to the source */
	virtual void trigger(const Coordonnee& relativePos, OrientationDeplacement o, Piece& origin);
	virtual void trigger(const Coordonnee& relativePos, OrientationRotation o, Piece& origin);

        virtual void trigger(const Coordonnee& relativePos, OrientationSymetrie o, Piece& origin);

  
	/*return true if *this have the same OrientationDeplacement (if it have one) false else */
	virtual bool isDeplacement(OrientationDeplacement)const  =0;
	/*return true if *this have the same OrientationRotation (if it have one) false else */
	virtual bool isRotation(OrientationRotation)const  = 0; 
        /*return true if *this have the same OperateurSymetrie (if it have one) false else*/
        virtual bool isSymetrie(OrientationSymetrie)const  = 0; 

	virtual std::string to_string()const;

};

#endif

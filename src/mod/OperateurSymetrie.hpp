#ifndef _OPERATEURSYMETRIE
#define _OPERATEURSYMETRIE

#include "PieceConcrete.hpp"
#include "PieceOperateur.hpp"
#include <iostream>
#include "OrientationSymetrie.hpp"

class OperateurSymetrie : public PieceOperateur {

private:
  OrientationSymetrie sens;
  
public:
  /* fonctions Initialisation Destructeur */
  OperateurSymetrie(Piece * source, Coordonnee position, OrientationSymetrie sens);
  ~OperateurSymetrie() =default;
  OperateurSymetrie(const OperateurSymetrie&);
  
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

  virtual std::string to_string_operator() const;
  OperateurSymetrie& operator=(const OperateurSymetrie&)= delete ; 

  /*friend*/
  friend class OperateurDeplacement;
  friend class OperateurRotation;
  
};

#endif

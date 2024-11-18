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
  OperateurSymetrie(Piece * source, Coordonnee position,int idxpos, OrientationSymetrie sens);
  ~OperateurSymetrie() =default;
  OperateurSymetrie(const OperateurSymetrie&);
  
  /* fonctions */
  virtual void accept(const PieceOperateur &v);
  virtual void visit(OperateurDeplacement &x) const;
  virtual void visit(OperateurRotation &x) const;
  virtual void visit(OperateurSymetrie &x) const;

  virtual void mapPosition( Coordonnee & pos) const; 

  virtual bool isRotation(OrientationRotation)const ;
  virtual bool isDeplacement(OrientationDeplacement)const; 
  virtual bool isSymetrie(OrientationSymetrie)const; 

  virtual Piece* clone() const; 

  /* friends */
  friend class OperateurDeplacement; // a changer 
  friend class OperateurRotation;
  
};

#endif

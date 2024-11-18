#ifndef _OPERATEURSYMETRIE
#define _OPERATEURSYMETRIE

#include "PieceConcrete.hpp"
#include "PieceOperateur.hpp"
#include <iostream>

enum OrientationSymetrie {VERTICALE, HORIZONTALE};

class OperateurSymetrie : public PieceOperateur {

private:
  OrientationSymetrie sens;
public:
  OperateurSymetrie(PieceConcrete & source, Coordonnee & position, int idxpos, OrientationSymetrie sens);
  virtual void accept(const PieceOperateur &v) ;
  virtual void visit(OperateurDeplacement &x) const ;
  virtual void visit(OperateurRotation &x) const;
  virtual void visit(OperateurSymetrie &x) const;
  
  virtual void mapPosition( Coordonnee & pos) const;
};

#endif

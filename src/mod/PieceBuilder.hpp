//Dans cette classe il y a les fonction basique pour creer et ajouter a des pieces des bon de piece qu'ils soit operateur ou concrete
#ifndef _PIECEBUILDER
#define _PIECEBUILDER

#include "Coordonnee.hpp"
#include "Couleurs.hpp"
#include "OperateurDeplacement.hpp"
#include "OperateurRotation.hpp"
#include "OperateurSymetrie.hpp"
#include "OrientationDeplacement.hpp"
#include "OrientationRotation.hpp"
#include "OrientationSymetrie.hpp"
#include "Piece.hpp"
#include "PieceConcrete.hpp"
#include <vector>

class PieceBuilder{
private:
  std::vector<Coordonnee> listeCoord;
  std::vector<Coordonnee> listeCoordOp;
  std::vector<Coordonnee> listeCentre;
  Piece* lastSource;
  PieceConcrete* pieceConcrete;
  bool _addBlock(Coordonnee pos);
  
public:

  PieceBuilder ();
  //Destructeur
  ~PieceBuilder();
  PieceBuilder(const PieceBuilder& ) = delete ; 

  //Getteurs
  const std::vector<Coordonnee> getListeCoord();
  const std::vector<Coordonnee> getListeCoordOp();
  const std::vector<Coordonnee> getListeCentre();
  const Piece* getLastSource();
  const PieceConcrete* getPieceConcrete();

  //Function to add "Blocks" to the shape
  PieceBuilder& addOperateurDeplacement(const OrientationDeplacement&,const Coordonnee& pos);
  PieceBuilder& addOperateurSymetrie(const OrientationSymetrie&,const Coordonnee& pos);
  PieceBuilder& addOperateurRotation(const OrientationRotation&,const Coordonnee& pos);
  PieceBuilder& addBlock(const Coordonnee& pos);
  PieceBuilder& setCouleur(const Couleur col);
  
  //Function To build the shape
  Piece* build();
  
};

#endif

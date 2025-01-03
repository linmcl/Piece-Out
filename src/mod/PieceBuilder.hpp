//Dans cette classe il y a les fonction basique pour creer et ajouter a des pieces des bon de piece qu'ils soit operateur ou concrete
#ifndef _PIECEBUILDER
#define _PIECEBUILDER

#include "Coordinate.hpp"
#include "Color.hpp"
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
  std::vector<Coordinate> listeCoord;
  std::vector<Coordinate> listeCoordOp;
  std::vector<Coordinate> listeCentre;
  Piece* lastSource;
  PieceConcrete* pieceConcrete;
  bool _addBlock(Coordinate pos);
  
public:

  PieceBuilder ();
  //Destructeur
  ~PieceBuilder();
  PieceBuilder(const PieceBuilder& ) = delete ; 

  //Getteurs
  const std::vector<Coordinate> getListeCoord();
  const std::vector<Coordinate> getListeCoordOp();
  const std::vector<Coordinate> getListeCentre();
  const Piece* getLastSource();
  const PieceConcrete* getPieceConcrete();

  //Function to add "Blocks" to the shape
  PieceBuilder& addOperateurDeplacement(const OrientationDeplacement&,const Coordinate& pos);
  PieceBuilder& addOperateurSymetrie(const OrientationSymetrie&,const Coordinate& pos);
  PieceBuilder& addOperateurRotation(const OrientationRotation&,const Coordinate& pos);
  PieceBuilder& addBlock(const Coordinate& pos);
  PieceBuilder& setColor(const Color col);
  
  //Function To build the shape
  Piece* build();
  
};

#endif

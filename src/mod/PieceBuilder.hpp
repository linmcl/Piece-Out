//Dans cette classe il y a les fonction basique pour creer et ajouter a des pieces des bon de piece qu'ils soit operateur ou concrete
#ifndef _PIECEBUILDER
#define _PIECEBUILDER

#include "Coordonnee.hpp"
#include "OperateurDeplacement.hpp"
#include "OperateurRotation.hpp"
#include "OperateurSymetrie.hpp"
#include "OrientationDeplacement.hpp"
#include "OrientationRotation.hpp"
#include "OrientationSymetrie.hpp"
#include "Piece.hpp"
#include "PieceConcrete.hpp"
#include <vector>
class Piece;
enum typeOp { SYMETRIE, DEPLACEMENT, ROTATION };

class PieceBuilder{
private:
  std::vector<Coordonnee> listeCoord;
  std::vector<Coordonnee> listeCoordOp;
  std::vector<Coordonnee> listeCentre;
  Piece* lastSource;
  PieceConcrete* pieceConcrete;
public:

  PieceBuilder (int size);

  //Function to add "Blocks" to the shape
  PieceBuilder* addOperateurDeplacement(OrientationDeplacement, int idX, Coordonnee pos);
  PieceBuilder* addOperateurSymetrie(OrientationSymetrie, int idX, Coordonnee pos);
  PieceBuilder* addOperateurRotation(OrientationRotation, int idX, Coordonnee pos);
  PieceBuilder* addCoord(Coordonnee pos);
  PieceBuilder* addBlock(Coordonnee pos);

  //Function To build the shape
  Piece* build();
  
};

#endif

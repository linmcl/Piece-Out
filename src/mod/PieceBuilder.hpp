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

  //Getteurs
  std::vector<Coordonnee> getListeCoord();
  std::vector<Coordonnee> getListeCoordOp();
  std::vector<Coordonnee> getListeCentre();
  Piece* getLastSource();
  PieceConcrete* getPieceConcrete();

  //Function to add "Blocks" to the shape
  PieceBuilder& addOperateurDeplacement(OrientationDeplacement, int idX, Coordonnee pos);
  PieceBuilder& addOperateurSymetrie(OrientationSymetrie, int idX, Coordonnee pos);
  PieceBuilder& addOperateurRotation(OrientationRotation, int idX, Coordonnee pos);
  PieceBuilder& addCoord(Coordonnee pos);
  PieceBuilder& addBlock(Coordonnee pos);
  PieceBuilder& setCouleurs(Couleur col);
  
  //Function To build the shape
  Piece* build();

  //Destructeur
  ~PieceBuilder();
  
};

#endif

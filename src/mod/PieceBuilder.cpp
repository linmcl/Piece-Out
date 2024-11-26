#include "PieceBuilder.hpp"
#include "Coordonnee.hpp"
#include "OrientationDeplacement.hpp"
#include "OrientationRotation.hpp"
#include "OrientationSymetrie.hpp"
#include "PieceConcrete.hpp"
#include "PieceOperateur.hpp"
#include <iostream> 
#include <algorithm> 
#include <vector>

PieceBuilder::PieceBuilder(int size): listeCoord(), listeCoordOp(), lastSource(nullptr), pieceConcrete(nullptr) {}

PieceBuilder* PieceBuilder::addOperateurDeplacement(OrientationDeplacement orDep, int idX, Coordonnee pos){
  //On a pas encore ajouter "Block" dans la Piece
  if(pieceConcrete == nullptr){
    pieceConcrete = new PieceConcrete();
    lastSource = pieceConcrete;
  } else {
    //On est techniquement dans un cas impossible
    if(lastSource == nullptr){
      std::cerr<<"Cas non possible" <<std::endl;
      return nullptr;
    }
    //On verifie qu'un operateur n'est pas deja mis a cette pos
    auto it = std::find(listeCoordOp.begin(), listeCoordOp.end(), pos);
    if(it == listeCoordOp.end()){
      std::cerr<<"Erreur mise a une pos deja occuper"<<std::endl;
      return nullptr;
    } else {
      //On verifie qu'il y a un "Block" a cette pos si non on l'ajoute
      auto it = std::find(listeCoord.begin(), listeCoord.end(), pos);
      if(it == listeCoord.end()){
	//On ajoute un "block"
        int xPos = pos.getX() % 3 == 1 ? pos.getX() : pos.getX()/3 * 3 +1 ;
	int yPos = pos.getY() % 3 == 1 ? pos.getY() : pos.getY()/3 * 3 +1;
	this ->addBlock(Coordonnee(xPos, yPos));
      }
      //On peux l'ajouter on met donc dans les listes
      
    }
  }
  return this;
}



PieceBuilder* PieceBuilder::addOperateurSymetrie(OrientationSymetrie opSym, int idX, Coordonnee pos){
  if(pos.getX()%3 == 1 && pos.getY()%3 == 1){
    //On a pas encore ajouter "Block" dans la Piece
    if(pieceConcrete == nullptr){
      pieceConcrete = new PieceConcrete();
      lastSource = pieceConcrete;
    } else {
      //On est techniquement dans un cas impossible
      if(lastSource == nullptr){
	std::cerr<<"Cas non possible" <<std::endl;
	return nullptr;
      }
      //On verifie qu'un operateur n'est pas deja mis a cette pos
      auto it = std::find(listeCoordOp.begin(), listeCoordOp.end(), pos);
      if(it == listeCoordOp.end()){
	std::cerr<<"Erreur mise a une pos deja occuper"<<std::endl;
	return nullptr;
      } else {
	//On verifie qu'il y a un "Block" a cette pos si non on l'ajoute
	auto it = std::find(listeCoord.begin(), listeCoord.end(), pos);
	if(it == listeCoord.end()){
	  //On ajoute un "block"
	  this->addBlock(pos);
	}
	//On peux l'ajouter on met donc dans les listes
	Piece* p = new OperateurSymetrie(lastSource, pos, idX, opSym);
	lastSource = p;
      }
    }
    return this;
  } else {
    std::cerr<<"Operateur Symetrie n'est pas au centre on ne peux pas l'ajouter"<<std::endl;
    return nullptr;
  }
}


PieceBuilder* PieceBuilder::addOperateurRotation(OrientationRotation opRot, int idX, Coordonnee pos){
  if(pos.getX()%3 == 1 && pos.getY()%3 == 1){
    //On a pas encore ajouter "Block" dans la Piece
    if(pieceConcrete == nullptr){
      pieceConcrete = new PieceConcrete();
      lastSource = pieceConcrete;
    } else {
      //On est techniquement dans un cas impossible
      if(lastSource == nullptr){
	std::cerr<<"Cas non possible" <<std::endl;
	return nullptr;
      }
      //On verifie qu'un operateur n'est pas deja mis a cette pos
      auto it = std::find(listeCoordOp.begin(), listeCoordOp.end(), pos);
      if(it == listeCoordOp.end()){
	std::cerr<<"Erreur mise a une pos deja occuper"<<std::endl;
	return nullptr;
      } else {
	//On verifie qu'il y a un "Block" a cette pos si non on l'ajoute
	auto it = std::find(listeCoord.begin(), listeCoord.end(), pos);
	if(it == listeCoord.end()){
	  //On ajoute un "block"
	  this->addBlock(pos);
	}
	//On peux l'ajouter on met donc dans les listes
	Piece* p = new OperateurRotation(lastSource, pos, idX, opRot);
	lastSource = p;
      }
    }
    return this;
  } else {
    std::cerr<<"Operateur Rotation n'est pas au centre on ne peux pas l'ajouter"<<std::endl;
    return nullptr;
  }
}

bool isAGoodNewBlock(std::vector<Coordonnee> listeCentre, Coordonnee pos){
  //Verifie si c'est pas un block qui existe pas deja et si c'est le voisin dun block qui existe
  for(Coordonnee c : listeCentre){
    if (c == pos) {
      return false;
    }
    Coordonnee north = pos; north.plus(2, 0);
    Coordonnee east = pos; east.plus(0, 2);
    Coordonnee west = pos; west.moins(0, 2);
    Coordonnee south = pos; south.moins(2, 0);
    if(north == c ||
       east == c ||
       west == c ||
       south == c){
      return true;
    }
  }
  return false;
}

PieceBuilder* PieceBuilder::addBlock(Coordonnee pos){
  //on verifie que pos soit le centre d'un "block"
  if(pos.getX()%3 == 1 && pos.getY()%3 == 1){
    //On verifie qu'il y a un "Block" sur l'un des coter de cette pos
    if (!isAGoodNewBlock(listeCentre, pos)){
      std::cerr<<"Addblock err pos n'est pas le voisin d'un block existantx"<<std::endl;
      return nullptr;
    }
    if(pieceConcrete == nullptr){
      pieceConcrete = new PieceConcrete();
      lastSource = pieceConcrete;
    }
    Coordonnee p0 = pos; p0.moins(1, 1);
    Coordonnee p1 = pos; p1.moins(1, 0);
    Coordonnee p2 = pos; p2.moins(1, -1);
    Coordonnee p3 = pos; p3.moins(0, 1);
    Coordonnee p5 = pos; p5.plus(0, 1);
    Coordonnee p6 = pos; p6.plus(1, -1);
    Coordonnee p7 = pos; p7.plus(1, 0);
    Coordonnee p8 = pos; p8.plus(1, 1);
    pieceConcrete->addCoords({p0, p1, p2, p3, pos, p5, p6, p7, p8});
    return this;
  } else {
    std::cerr<<"Addblock err pos n'xest pas au centre"<<std::endl;
    return nullptr;
  }
}

Piece * PieceBuilder::build(){
  return this->pieceConcrete;
}

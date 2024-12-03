#include "PieceBuilder.hpp"
#include "Coordonnee.hpp"
#include "OperateurDeplacement.hpp"
#include "OperateurRotation.hpp"
#include "Piece.hpp"
#include <initializer_list>
#include <iostream> 
#include <algorithm> 
#include <vector>

PieceBuilder::PieceBuilder(): listeCoord{}, listeCoordOp{}, lastSource(nullptr), pieceConcrete(nullptr) {}

PieceBuilder& PieceBuilder::addOperateurDeplacement(OrientationDeplacement orDep, int idX, Coordonnee pos){
  //On a pas encore ajouter "Block" dans la Piece
  if(pieceConcrete == nullptr){
    pieceConcrete = new PieceConcrete();
    lastSource = pieceConcrete;
  } else {
    //On est techniquement dans un cas impossible
    if(lastSource == nullptr){
      //std::cerr<<"Cas non possible" <<std::endl;
      return *this;
    }
  }
  //On verifie qu'un operateur n'est pas deja mis a cette pos
  auto it = std::find(listeCoordOp.begin(), listeCoordOp.end(), pos);
  if(it == listeCoordOp.end()){
    //On verifie qu'il y a un "Block" a cette pos si non on l'ajoute
    auto it = std::find(listeCoord.begin(), listeCoord.end(), pos);
    if(it == listeCoord.end()){
      //On ajoute un "block"
      int xPos = pos.getX() % 3 == 1 ? pos.getX() : pos.getX()/3 * 3 +1 ;
      int yPos = pos.getY() % 3 == 1 ? pos.getY() : pos.getY()/3 * 3 +1;
      if(!this->_addBlock(Coordonnee(xPos, yPos))){
	//std::cerr<<"Erreur le block n'a pas étéajouter"<<std::endl;
	return *this;
      }
    }
    //On peux l'ajouter on met donc dans les listes
    Piece* p = new OperateurDeplacement(lastSource, pos, idX, orDep);
    lastSource = p;
    listeCoordOp.push_back(pos);
  } else {
    //std::cerr<<"Erreur mise a une pos deja occuper"<<std::endl;
  }
  return *this;
}



PieceBuilder& PieceBuilder::addOperateurSymetrie(OrientationSymetrie opSym, int idX, Coordonnee pos){
  if(pos.getX()%3 == 1 && pos.getY()%3 == 1){
    //On a pas encore ajouter "Block" dans la Piece
    if(pieceConcrete == nullptr){
      pieceConcrete = new PieceConcrete();
      lastSource = pieceConcrete;
    } else {
      //On est techniquement dans un cas impossible
      if(lastSource == nullptr){
	//std::cerr<<"Cas non possible" <<std::endl;
	return *this;
      }
    }
    //On verifie qu'un operateur n'est pas deja mis a cette pos
    auto it = std::find(listeCoordOp.begin(), listeCoordOp.end(), pos);
    if(it == listeCoordOp.end()){
      //On verifie qu'il y a un "Block" a cette pos si non on l'ajoute
      auto it = std::find(listeCoord.begin(), listeCoord.end(), pos);
      if(it == listeCoord.end()){
	//On ajoute un "block"
	if(!this->_addBlock(pos)){
	  //std::cerr<<"Erreur le block n'a pas étéajouter"<<std::endl;
	  return *this;
	}
      }
      //On peux l'ajouter on met donc dans les listes
      Piece* p = new OperateurSymetrie(lastSource, pos, idX, opSym);
      lastSource = p;
      listeCoordOp.push_back(pos);
    } else {
      //std::cerr<<"Erreur mise a une pos deja occuper"<<std::endl;
    }
  } else {
    //std::cerr<<"Operateur Symetrie n'est pas au centre on ne peux pas l'ajouter"<<std::endl;
  }
  return *this;
}


PieceBuilder& PieceBuilder::addOperateurRotation(OrientationRotation opRot, int idX, Coordonnee pos){
  
  if(pos.getX()%3 == 1 && pos.getY()%3 == 1){
    //On a pas encore ajouter "Block" dans la Piece
    if(pieceConcrete == nullptr){
      pieceConcrete = new PieceConcrete();
      lastSource = pieceConcrete;
    } else {
      //On est techniquement dans un cas impossible
      if(lastSource == nullptr){
	//std::cerr<<"Cas non possible" <<std::endl;
	return *this;
      }
    }
    //On verifie qu'un operateur n'est pas deja mis a cette pos
    auto it = std::find(listeCoordOp.begin(), listeCoordOp.end(), pos);
    if(it == listeCoordOp.end()){
      //On verifie qu'il y a un "Block" a cette pos si non on l'ajoute
      auto it = std::find(listeCoord.begin(), listeCoord.end(), pos);
      if(it == listeCoord.end()){
	//On ajoute un "block"
	if(!this->_addBlock(pos)){
	  //std::cerr<<"Erreur le block n'a pas étéajouter"<<std::endl;
	  return *this;
	}
	
      }
      //On peux l'ajouter on met donc dans les listes
      Piece* p = new OperateurRotation(lastSource, pos, idX, opRot);
      lastSource = p;
      listeCoordOp.push_back(pos);
    } else {
      //std::cerr<<"Erreur mise a une pos deja occuper"<<std::endl;
    }
  } else {
    //std::cerr<<"Operateur Rotation n'est pas au centre on ne peux pas l'ajouter"<<std::endl;
  }
  return *this;
}

bool isAGoodNewBlock(std::vector<Coordonnee> listeCentre, Coordonnee pos){
  //Verifie si c'est pas un block qui existe pas deja et si c'est le voisin dun block qui existe
  Coordonnee north = pos; north.plus(0, 3);
  Coordonnee east = pos; east.plus(3, 0);
  Coordonnee west = pos; west.moins(0, 3);
  Coordonnee south = pos; south.moins(3, 0);
  for(Coordonnee c : listeCentre){
    if (c == pos) {
      return false;
    }
    if(north == c ||
       east == c ||
       west == c ||
       south == c){
      return true;
    }
  }
  return false;
}

PieceBuilder& PieceBuilder::addBlock(Coordonnee pos){
  //on verifie que pos soit le centre d'un "block"
  if(pos.getX()%3 == 1 && pos.getY()%3 == 1){
    //On verifie qu'il y a un "Block" sur l'un des coter de cette pos
    if (!isAGoodNewBlock(listeCentre, pos) && listeCentre.size() != 0){
      //std::cerr<<"Addblock err pos n'est pas le voisin d'un block existantx"<<std::endl;
      return *this;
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
    std::initializer_list<Coordonnee> l {p0, p1, p2, p3, pos, p5, p6, p7, p8}; 
    pieceConcrete->addCoords(l);
    for (Coordonnee c : l){
      listeCoord.push_back(c);
    }
    listeCentre.push_back(pos);
  } else {
    //std::cerr<<"Addblock err pos n'xest pas au centre"<<std::endl;
  }
  return *this;
}

bool PieceBuilder::_addBlock(Coordonnee pos){
   //on verifie que pos soit le centre d'un "block"
  if(pos.getX()%3 == 1 && pos.getY()%3 == 1){
    //On verifie qu'il y a un "Block" sur l'un des coter de cette pos
    if (!isAGoodNewBlock(listeCentre, pos) && listeCentre.size() != 0){
      //std::cerr<<"Addblock err pos n'est pas le voisin d'un block existantx"<<std::endl;
      return false;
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
    std::initializer_list<Coordonnee> l {p0, p1, p2, p3, pos, p5, p6, p7, p8}; 
    pieceConcrete->addCoords(l);
    for (Coordonnee c : l){
      listeCoord.push_back(c);
    }
    listeCentre.push_back(pos);
  } else {
    //std::cerr<<"Addblock err pos n'xest pas au centre"<<std::endl;
    return false;
  }
  return true;
}

PieceBuilder& PieceBuilder::setCouleurs(Couleur col){
  if(pieceConcrete == nullptr){
    pieceConcrete = new PieceConcrete();
    lastSource = pieceConcrete;
  }
  pieceConcrete -> setCouleur(col);

  return *this;
}

Piece * PieceBuilder::build(){
  return lastSource;
}

PieceBuilder::~PieceBuilder(){
  std::cout<<"Destructeur PieceBuilder"<<std::endl;
}

//getteurs

std::vector<Coordonnee> PieceBuilder::getListeCentre(){
  return listeCentre;
}

std::vector<Coordonnee> PieceBuilder::getListeCoord(){
  return listeCoord;
}

std::vector<Coordonnee> PieceBuilder::getListeCoordOp(){
   return listeCoordOp;
}

Piece* PieceBuilder::getLastSource(){
  return lastSource;
}

PieceConcrete* PieceBuilder::getPieceConcrete(){
  return pieceConcrete;
}


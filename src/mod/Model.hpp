#ifndef _MODEL
#define _MODEL

#include "Plateau.hpp"
#include "PlateauFactory.hpp"
#include "Coordonnee.hpp"

class Model{
private:
  Plateau* plateau;

public:
  Model(int i);
  Model();
  Plateau* getPlateau();
  void useFactory(int i);
  void triggerBoard(const Coordonnee& c);
  std::array<std::array<Piece *, Plateau::ROW_SIZE>, Plateau::COL_SIZE> getMap();
  std::array<std::array<std::string, Plateau::ROW_SIZE>, Plateau::COL_SIZE> getMapOperateur();
  std::array<std::array<std::string, Plateau::ROW_SIZE>, Plateau::COL_SIZE> getMapsoluce();
  std::array<std::array<bool, Plateau::ROW_SIZE>, Plateau::COL_SIZE> getUnblocked();
  
  
};

#endif

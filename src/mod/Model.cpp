#include "Model.hpp"
#include "Plateau.hpp"
#include "PlateauFactory.hpp"

using namespace std ;

Model::Model() : plateau() {}

Model::Model(int i) : plateau(PlateauFactory::createPlateau(i)) {}

Plateau *Model::getPlateau() { return plateau; }

void Model::useFactory(int i) { plateau = PlateauFactory::createPlateau(i); }

void Model::triggerBoard(const Coordonnee &c) { plateau->trigger(c); }

array<array<Piece *, Plateau::ROW_SIZE>, Plateau::COL_SIZE> Model::getMap(){
  return plateau -> getMap();
}

array<array<string, Plateau::ROW_SIZE>, Plateau::COL_SIZE> Model::getMapOperateur(){
  return plateau -> getMapOperateur();
}

array<array<string, Plateau::ROW_SIZE>, Plateau::COL_SIZE> Model::getMapsoluce(){
  return plateau -> getMapsoluce();
}

array<array<bool, Plateau::ROW_SIZE>, Plateau::COL_SIZE> Model::getUnblocked(){
  return plateau -> getUnblocked();
}

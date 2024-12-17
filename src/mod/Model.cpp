#include "Model.hpp"
#include "Plateau.hpp"
#include "PlateauFactory.hpp"

using namespace std;

Model::Model() : plateau() {}

Model::Model(int i) : plateau(PlateauFactory::createPlateau(i)) {}

Model::~Model()
{
  delete plateau;
}

Plateau *Model::getPlateau() { return plateau; }

void Model::useFactory(int i) { plateau = PlateauFactory::createPlateau(i); }

bool Model::triggerBoard(const Coordonnee &c) { return plateau->trigger(c); }

array<array<string, Plateau::ROW_SIZE>, Plateau::COL_SIZE> Model::get_map_concrete()
{
  return plateau->get_map_concrete();
}

array<array<string, Plateau::ROW_SIZE>, Plateau::COL_SIZE> Model::get_map_operateur()
{
  return plateau->get_map_operateur();
}

array<array<string, Plateau::ROW_SIZE>, Plateau::COL_SIZE> Model::get_map_soluce()
{
  return plateau->get_map_soluce();
}

array<array<bool, Plateau::ROW_SIZE>, Plateau::COL_SIZE> Model::get_unblocked()
{
  return plateau->get_unblocked();
}

#include "Model.hpp"
#include "Plateau.hpp"
#include "PlateauFactory.hpp"
#include "IA.hpp"

using namespace std;

Model::Model(int i) : plateau(PlateauFactory::createPlateau(i)), ia{IA::getInstance()},tmp_soluce{}, helpOn{false} {}


Model::Model()
    : plateau(), ia{IA::getInstance()}, tmp_soluce{}, helpOn{false} {}

Model::~Model()
{
  delete plateau;
}


void Model::useFactory(int i) { plateau = PlateauFactory::createPlateau(i); }

bool Model::triggerBoard(const Coordonnee &c)
{

  bool b{plateau->trigger(c)};
  if (!tmp_soluce.empty() && b)
  {
    if (c == tmp_soluce[0])
    {
      tmp_soluce.erase(tmp_soluce.begin());
      ia.load_solution(*plateau, tmp_soluce);
    }
    else
    {
      tmp_soluce.clear();
    }
  }

  return b;
}

void Model::setLevel(int i){
  plateau = PlateauFactory::createPlateau(i);
  helpOn = false;
  tmp_soluce.clear();
}

bool Model::undoBoard()
{
  bool b{plateau->undo()};
  tmp_soluce.clear();
  return b;
}

bool Model::isWin() const
{
  return plateau->is_win();
}
bool Model::isHelpOn() const
{
  return helpOn;
}

bool Model::switchHelp()
{
  helpOn = !helpOn;
  return helpOn;
}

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

Coordonnee Model::query_solution()
{
  if (tmp_soluce.empty() && plateau!= nullptr)
  {
    tmp_soluce = ia.query_solution(*plateau);
  }
  if (tmp_soluce.empty())
  {
    return {-2, -2};
  }
  return tmp_soluce[0];
}

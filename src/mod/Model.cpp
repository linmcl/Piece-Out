#include "Model.hpp"
#include "Board.hpp"
#include "BoardFactory.hpp"
#include "IA.hpp"

using namespace std;

Model::Model(int i) : board(BoardFactory::createBoard(i)), ia{IA::getInstance()},tmp_soluce{}, helpOn{false} {}

Model::~Model()
{
  delete board;
}


void Model::useFactory(int i) { board = BoardFactory::createBoard(i); }

bool Model::triggerBoard(const Coordinate &c)
{

  bool b{board->trigger(c)};
  if (!tmp_soluce.empty() && b)
  {
    if (c == tmp_soluce[0])
    {
      tmp_soluce.erase(tmp_soluce.begin());
      ia.load_solution(*board, tmp_soluce);
    }
    else
    {
      tmp_soluce.clear();
    }
  }

  return b;
}

bool Model::undoBoard()
{
  bool b{board->undo()};
  tmp_soluce.clear();
  return b;
}

bool Model::isWin() const
{
  return board->is_win();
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

array<array<string, Board::ROW_SIZE>, Board::COL_SIZE> Model::get_map_concrete()
{
  return board->get_map_concrete();
}

array<array<string, Board::ROW_SIZE>, Board::COL_SIZE> Model::get_map_operateur()
{
  return board->get_map_operateur();
}

array<array<string, Board::ROW_SIZE>, Board::COL_SIZE> Model::get_map_soluce()
{
  return board->get_map_soluce();
}

array<array<bool, Board::ROW_SIZE>, Board::COL_SIZE> Model::get_unblocked()
{
  return board->get_unblocked();
}

Coordinate Model::query_solution()
{
  if (tmp_soluce.empty() && board!= nullptr)
  {
    tmp_soluce = ia.query_solution(*board);
  }
  if (tmp_soluce.empty())
  {
    return {-2, -2};
  }
  return tmp_soluce[0];
}

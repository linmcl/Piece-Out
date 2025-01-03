#ifndef _MODEL
#define _MODEL

#include "Board.hpp"
#include "BoardFactory.hpp"
#include "Coordinate.hpp"
#include "IA.hpp"
#include <vector>

class Model{
private:
  Board* board;
  IA& ia ; 
  std::vector<Coordinate> tmp_soluce; 
  bool helpOn;
public:
  Model(int i);
  ~Model();
  Model(const Model& ) =delete ; 
  void useFactory(int i);
  bool triggerBoard(const Coordinate& c);
  bool undoBoard();
  bool isWin()const;
  bool isHelpOn()const;
  bool switchHelp();
  
  std::array<std::array<std::string, Board::ROW_SIZE>, Board::COL_SIZE> get_map_concrete();
  std::array<std::array<std::string, Board::ROW_SIZE>, Board::COL_SIZE> get_map_operateur();
  std::array<std::array<std::string, Board::ROW_SIZE>, Board::COL_SIZE> get_map_soluce();
  std::array<std::array<bool, Board::ROW_SIZE>, Board::COL_SIZE> get_unblocked();  

  Coordinate query_solution();

};

#endif

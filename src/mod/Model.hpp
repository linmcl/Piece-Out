#ifndef _MODEL
#define _MODEL

#include "Plateau.hpp"
#include "PlateauFactory.hpp"
#include "Coordonnee.hpp"
#include "IA.hpp"
#include <vector>

class Model{
private:
  Plateau* plateau;
  IA& ia ; 
  std::vector<Coordonnee> tmp_soluce; 
  bool helpOn;
public:
  Model();
  Model(int i);
  ~Model();
  Model(const Model& ) =delete ; 
  void useFactory(int i);
  bool triggerBoard(const Coordonnee& c);
  bool undoBoard();
  bool isWin()const;
  bool isHelpOn()const;
  bool switchHelp();
  
  std::array<std::array<std::string, Plateau::ROW_SIZE>, Plateau::COL_SIZE> get_map_concrete();
  std::array<std::array<std::string, Plateau::ROW_SIZE>, Plateau::COL_SIZE> get_map_operateur();
  std::array<std::array<std::string, Plateau::ROW_SIZE>, Plateau::COL_SIZE> get_map_soluce();
  std::array<std::array<bool, Plateau::ROW_SIZE>, Plateau::COL_SIZE> get_unblocked();  

  Coordonnee query_solution();

  void setLevel(int i);


};

#endif
